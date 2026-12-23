"""Read-side queries for the pages."""
from . import scoring

PAGE_SIZE = 100
SORTS = {
    'address': 'f.address',
    'size': 'f.size, f.address',
    '-size': 'f.size DESC, f.address',
    'matching': 'COALESCE(f.matching, -1) DESC, f.address',
}
CLAIM_FILTERS = ('any', 'unclaimed', 'claimed', 'mine')


# Good first functions: small virtual methods of a class whose name is known from
# RTTI (their hint reads 'Class::vtable+0x..'). A preset of the normal filters.
STARTER_QUERY = 'q=vtable%2B&status=todo&claim=unclaimed&min=12&max=64&sort=size'


def latest_ingest(conn):
    return conn.execute('SELECT * FROM ingests ORDER BY id DESC LIMIT 1').fetchone()


def totals(conn) -> dict:
    out = {s: {'functions': 0, 'bytes': 0} for s in scoring.STATUSES}
    for r in conn.execute('SELECT status, COUNT(*) n, SUM(size) b FROM functions GROUP BY status'):
        out[r['status']] = {'functions': r['n'], 'bytes': r['b']}
    return out


def history(conn) -> list:
    """Matched and effective share per ingest, oldest first."""
    return [dict(r) for r in conn.execute(
        'SELECT id, commit_sha, received_at, pr_number, matched_bytes, effective_bytes, game_bytes,'
        ' matched_functions, game_functions FROM ingests ORDER BY id')]


def milestones(conn) -> list:
    """Every 10% checkpoint the matched bytes have reached, oldest first, as the home page counts them.

    A checkpoint is reached by the first build of main whose matched bytes are at least that share of the game
    code; a later drop does not take it back. Its people are everyone with points in the builds since the previous
    checkpoint (several checkpoints reached by one build share that stretch), most points first, without hidden
    logins. 100% is everyone's: its people are all who earned points up to then, with their totals. at, received_at, pr_number, commit_sha, people: [{login, points, avatar_url}]."""
    out, reached, start = [], 0, 0
    for r in conn.execute('SELECT id, received_at, pr_number, commit_sha, matched_bytes, game_bytes'
                          ' FROM ingests ORDER BY id'):
        if not r['game_bytes']:
            continue
        top = min(100, r['matched_bytes'] * 10 // r['game_bytes'] * 10)
        if top <= reached:
            continue
        people = milestone_people(conn, start, r['id'])
        while reached < top:
            reached += 10
            out.append({'at': reached, 'received_at': r['received_at'], 'pr_number': r['pr_number'],
                        'commit_sha': r['commit_sha'],
                        'people': milestone_people(conn, 0, r['id']) if reached == 100 else people})
        start = r['id']
    return out


def milestone_people(conn, after, until) -> list:
    """Everyone with points in the builds after AFTER up to and including UNTIL, most points first."""
    return [{'login': p['login'], 'points': round(p['points'], 1), 'avatar_url': p['avatar_url']}
            for p in conn.execute(
        'SELECT a.login, SUM(a.points) points, u.avatar_url FROM awards a LEFT JOIN users u ON u.login = a.login'
        ' WHERE a.ingest_id > ? AND a.ingest_id <= ? AND a.login NOT IN (SELECT login FROM hidden_logins)'
        ' GROUP BY a.login ORDER BY points DESC, MIN(a.id)', (after, until))]


def recent_finishes(conn, limit=12) -> list:
    rows = conn.execute(
        "SELECT ch.address, ch.new_status, ch.old_status, i.id ingest_id, i.received_at, i.pr_number,"
        " i.commit_sha, f.size, f.name, f.hint FROM changes ch JOIN ingests i ON i.id = ch.ingest_id"
        " LEFT JOIN functions f ON f.address = ch.address"
        " WHERE ch.new_status IN ('matched', 'effective') ORDER BY ch.ingest_id DESC, f.size DESC LIMIT ?",
        (limit,)).fetchall()
    people = credited(conn, {r['ingest_id'] for r in rows})
    return [dict(r, people=people.get(r['ingest_id'], [])) for r in rows]


def credited(conn, ingest_ids) -> dict:
    out = {}
    if not ingest_ids:
        return out
    marks = ','.join('?' * len(ingest_ids))
    for r in conn.execute(f'SELECT ingest_id, login FROM ingest_contributors WHERE ingest_id IN ({marks})'
                          ' ORDER BY login', tuple(ingest_ids)):
        out.setdefault(r['ingest_id'], []).append(r['login'])
    return out


def scoreboard(conn, limit=None) -> list:
    sql = ("SELECT a.login, SUM(a.points) points,"
           " COUNT(DISTINCT CASE WHEN a.kind = 'matched' THEN a.address END) matched,"
           " COUNT(DISTINCT CASE WHEN a.kind = 'effective' THEN a.address END) effective,"
           " MAX(i.received_at) last_at, u.avatar_url"
           " FROM awards a JOIN ingests i ON i.id = a.ingest_id"
           " LEFT JOIN users u ON u.login = a.login"
           " WHERE a.login NOT IN (SELECT login FROM hidden_logins)"
           " GROUP BY a.login ORDER BY points DESC, last_at ASC")
    rows = conn.execute(sql + (' LIMIT ?' if limit else ''), (limit,) if limit else ()).fetchall()
    out, rank, prev = [], 0, None
    for n, r in enumerate(rows, 1):
        points = round(r['points'], 1)
        if points != prev:
            rank, prev = n, points
        out.append(dict(r, points=points, rank=rank))
    return out


def contributor(conn, login):
    awards = conn.execute(
        'SELECT a.address, a.kind, a.points, i.received_at, i.pr_number, i.commit_sha, f.size, f.name, f.hint,'
        ' f.status FROM awards a JOIN ingests i ON i.id = a.ingest_id LEFT JOIN functions f ON f.address = a.address'
        ' WHERE a.login = ? ORDER BY a.id DESC', (login,)).fetchall()
    user = conn.execute('SELECT * FROM users WHERE login = ?', (login,)).fetchone()
    canonical = user['login'] if user else (
        conn.execute('SELECT login FROM awards WHERE login = ? LIMIT 1', (login,)).fetchone() or [None])[0]
    hidden = conn.execute('SELECT 1 FROM hidden_logins WHERE login = ?', (login,)).fetchone() is not None
    return {'login': canonical, 'user': user, 'awards': awards, 'hidden': hidden,
            'points': round(sum(a['points'] for a in awards), 1)}


# Functions with the open claim on each, if any. The filters below add a WHERE.
WITH_CLAIMS = ' FROM functions f LEFT JOIN claims c ON c.address = f.address AND c.released_at IS NULL'


def _filter(q='', status='', claim='any', min_size=None, max_size=None, login=None):
    """The WHERE clause and its arguments for the function list's filters."""
    where, args = [], []
    if status in scoring.STATUSES:
        where.append('f.status = ?')
        args.append(status)
    elif status == 'open':
        where.append("f.status <> 'matched'")
    if q:
        text = q.strip()
        addr = None
        try:
            addr = int(text, 16)
        except ValueError:
            pass
        clause = '(f.name LIKE ? ESCAPE \'\\\' OR f.hint LIKE ? ESCAPE \'\\\')'
        like = '%' + text.replace('\\', '\\\\').replace('%', '\\%').replace('_', '\\_') + '%'
        if addr is not None:
            where.append(f'({clause} OR f.address = ?)')
            args += [like, like, addr]
        else:
            where.append(clause)
            args += [like, like]
    if min_size is not None:
        where.append('f.size >= ?')
        args.append(min_size)
    if max_size is not None:
        where.append('f.size <= ?')
        args.append(max_size)
    if claim == 'unclaimed':
        where.append('c.id IS NULL')
    elif claim == 'claimed':
        where.append('c.id IS NOT NULL')
    elif claim == 'mine' and login:
        where.append('c.login = ?')
        args.append(login)
    return (' WHERE ' + ' AND '.join(where)) if where else '', args


def functions(conn, *, sort='address', page=1, **filters) -> dict:
    sql_where, args = _filter(**filters)
    base = WITH_CLAIMS + sql_where
    total = conn.execute('SELECT COUNT(*)' + base, args).fetchone()[0]
    pages = max(1, -(-total // PAGE_SIZE))
    page = min(max(1, page), pages)
    rows = conn.execute(
        'SELECT f.*, c.id claim_id, c.login claim_login, c.expires_at claim_expires' + base
        + f' ORDER BY {SORTS.get(sort, SORTS["address"])} LIMIT ? OFFSET ?',
        args + [PAGE_SIZE, (page - 1) * PAGE_SIZE]).fetchall()
    return {'rows': rows, 'total': total, 'page': page, 'pages': pages}


def function_detail(conn, address):
    f = conn.execute('SELECT f.*, c.id claim_id, c.login claim_login, c.created_at claim_created,'
                     ' c.expires_at claim_expires FROM functions f LEFT JOIN claims c'
                     ' ON c.address = f.address AND c.released_at IS NULL WHERE f.address = ?',
                     (address,)).fetchone()
    if f is None:
        return None
    changes = conn.execute('SELECT ch.*, i.received_at, i.pr_number, i.commit_sha FROM changes ch'
                           ' JOIN ingests i ON i.id = ch.ingest_id WHERE ch.address = ? ORDER BY ch.ingest_id DESC',
                           (address,)).fetchall()
    awards = conn.execute('SELECT a.login, a.kind, a.points, i.pr_number FROM awards a'
                          ' JOIN ingests i ON i.id = a.ingest_id WHERE a.address = ? ORDER BY a.id',
                          (address,)).fetchall()
    return {'function': f, 'changes': changes, 'awards': awards,
            'value': scoring.value(f['size'])}


def map_rows(conn) -> list:
    return conn.execute('SELECT address, size, status, name, hint FROM functions ORDER BY address').fetchall()


def map_mask(conn, **filters) -> tuple[bytes, int]:
    """One bit per game function in address order, set when the function passes the filters."""
    sql_where, args = _filter(**filters)
    hits = {r[0] for r in conn.execute('SELECT f.address' + WITH_CLAIMS + sql_where, args)}
    order = [r[0] for r in conn.execute('SELECT address FROM functions ORDER BY address')]
    bits = bytearray((len(order) + 7) // 8)
    for i, address in enumerate(order):
        if address in hits:
            bits[i >> 3] |= 0x80 >> (i & 7)
    return bytes(bits), len(hits)

