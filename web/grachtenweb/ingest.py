"""Store a CI report from a build of main and award points for what it improved.

Payload (POST /api/ingest), built by tools/publish_progress.py in CI:
    {
      "commit": "<40 hex>",
      "pr": {"number": 12, "title": "...", "author": "login"} | null,
      "contributors": ["login", ...],
      "progress": <build/progress.json>
    }
"""
import re

from . import clock, db, scoring

COMMIT_RE = re.compile(r'^[0-9a-f]{40}$')
LOGIN_RE = re.compile(r'^[A-Za-z0-9](?:[A-Za-z0-9-]{0,38})$')
ADDRESS_RE = re.compile(r'^0x[0-9a-fA-F]{1,8}$')
MAX_FUNCTIONS = 50_000


class InvalidPayload(ValueError):
    pass


def is_person(login) -> bool:
    """GitHub logins of people. Bots ("name[bot]") don't match."""
    return isinstance(login, str) and bool(LOGIN_RE.match(login))


def _text(value, limit):
    if value is None:
        return None
    if not isinstance(value, str):
        raise InvalidPayload('expected a string')
    return value[:limit]


def parse(payload) -> dict:
    if not isinstance(payload, dict):
        raise InvalidPayload('payload must be an object')
    commit = payload.get('commit')
    if not isinstance(commit, str) or not COMMIT_RE.match(commit):
        raise InvalidPayload('commit must be a 40-character lowercase hex SHA')

    pr = payload.get('pr')
    if pr is not None:
        if not isinstance(pr, dict) or not isinstance(pr.get('number'), int) or pr['number'] <= 0:
            raise InvalidPayload('pr must be null or have a positive integer number')
        author = pr.get('author')
        pr = {'number': pr['number'], 'title': _text(pr.get('title'), 300),
              'author': author if is_person(author) else None}

    contributors = payload.get('contributors') or []
    if not isinstance(contributors, list) or len(contributors) > 100:
        raise InvalidPayload('contributors must be a list of at most 100 logins')
    seen, people = set(), []
    for login in contributors:
        if is_person(login) and login.lower() not in seen:
            seen.add(login.lower())
            people.append(login)

    progress = payload.get('progress')
    if not isinstance(progress, dict) or not isinstance(progress.get('functions'), list):
        raise InvalidPayload('progress must be the progress.json object')
    raw = progress['functions']
    if len(raw) > MAX_FUNCTIONS:
        raise InvalidPayload(f'more than {MAX_FUNCTIONS} functions')
    functions = {}
    for f in raw:
        if not isinstance(f, dict):
            raise InvalidPayload('each function must be an object')
        address, size, status = f.get('address'), f.get('size'), f.get('status')
        if not isinstance(address, str) or not ADDRESS_RE.match(address):
            raise InvalidPayload(f'bad function address: {address!r}')
        if not isinstance(size, int) or size <= 0:
            raise InvalidPayload(f'bad size for {address}')
        if status not in scoring.STATUSES:
            raise InvalidPayload(f'bad status for {address}: {status!r}')
        matching = f.get('matching')
        if matching is not None and not isinstance(matching, (int, float)):
            raise InvalidPayload(f'bad matching for {address}')
        functions[int(address, 16)] = {
            'size': size, 'status': status,
            'matching': None if matching is None else max(0.0, min(1.0, float(matching))),
            'name': _text(f.get('name'), 300), 'hint': _text(f.get('hint'), 300),
        }
    if not functions:
        raise InvalidPayload('progress has no functions')
    return {'commit': commit, 'pr': pr, 'contributors': people, 'functions': functions,
            'generated_at': _text(progress.get('generated'), 40)}


def store(conn, payload) -> dict:
    """Apply one report. Returns a summary; a commit seen before is ignored."""
    data = parse(payload)
    now = clock.iso(clock.now())
    with db.transaction(conn):
        if conn.execute('SELECT 1 FROM ingests WHERE commit_sha = ?', (data['commit'],)).fetchone():
            return {'status': 'duplicate', 'commit': data['commit']}

        funcs = data['functions']
        totals = {s: [0, 0] for s in scoring.STATUSES}
        for f in funcs.values():
            totals[f['status']][0] += 1
            totals[f['status']][1] += f['size']
        pr = data['pr'] or {}
        cur = conn.execute(
            'INSERT INTO ingests (commit_sha, received_at, generated_at, pr_number, pr_title, pr_author,'
            ' game_functions, game_bytes, matched_functions, matched_bytes, effective_functions, effective_bytes)'
            ' VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)',
            (data['commit'], now, data['generated_at'], pr.get('number'), pr.get('title'), pr.get('author'),
             len(funcs), sum(f['size'] for f in funcs.values()),
             totals['matched'][0], totals['matched'][1], totals['effective'][0], totals['effective'][1]))
        ingest_id = cur.lastrowid
        people = data['contributors']
        conn.executemany('INSERT INTO ingest_contributors (ingest_id, login) VALUES (?, ?)',
                         [(ingest_id, p) for p in people])

        existing = {r['address']: r for r in conn.execute('SELECT address, status, best_status FROM functions')}
        changed = awarded = 0
        points_total = 0.0
        for address, f in funcs.items():
            old = existing.pop(address, None)
            old_status = old['status'] if old else 'todo'
            best = old['best_status'] if old else 'todo'
            status = f['status']
            conn.execute(
                'INSERT INTO functions (address, size, name, hint, status, matching, best_status, changed_ingest)'
                ' VALUES (?, ?, ?, ?, ?, ?, ?, ?)'
                ' ON CONFLICT(address) DO UPDATE SET size = excluded.size, name = excluded.name,'
                ' hint = excluded.hint, status = excluded.status, matching = excluded.matching,'
                ' best_status = excluded.best_status,'
                ' changed_ingest = CASE WHEN functions.status <> excluded.status'
                '                  THEN excluded.changed_ingest ELSE functions.changed_ingest END',
                (address, f['size'], f['name'], f['hint'], status, f['matching'],
                 scoring.higher(status, best), ingest_id if status != old_status or old is None else None))
            if status != old_status:
                changed += 1
                conn.execute('INSERT INTO changes (ingest_id, address, old_status, new_status, matching)'
                             ' VALUES (?, ?, ?, ?, ?)', (ingest_id, address, old_status, status, f['matching']))
            if people:
                for kind, points in scoring.awards_for(f['size'], best, status):
                    share = points / len(people)
                    conn.executemany('INSERT INTO awards (ingest_id, address, login, kind, points)'
                                     ' VALUES (?, ?, ?, ?, ?)',
                                     [(ingest_id, address, p, kind, share) for p in people])
                    awarded += 1
                    points_total += points
            if status == 'matched':
                conn.execute("UPDATE claims SET released_at = ?, release_reason = 'matched'"
                             ' WHERE address = ? AND released_at IS NULL', (now, address))

        # Functions that left the inventory (it was regenerated).
        for address in existing:
            conn.execute("UPDATE claims SET released_at = ?, release_reason = 'removed'"
                         ' WHERE address = ? AND released_at IS NULL', (now, address))
            conn.execute('DELETE FROM functions WHERE address = ?', (address,))

    return {'status': 'stored', 'commit': data['commit'], 'ingest_id': ingest_id,
            'functions': len(funcs), 'changed': changed, 'awards': awarded,
            'points': round(points_total, 2), 'contributors': people, 'removed': len(existing)}
