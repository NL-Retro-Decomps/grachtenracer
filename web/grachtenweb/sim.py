"""python -m grachtenweb sim: the website with made-up progress behind it, for working on the milestone celebrations.

usage: python -m grachtenweb sim [--host 127.0.0.1] [--port 8001] [--data DIR]

Serves the real app (templates, styles and scripts as they are) on a throwaway database: a made-up game of 1,500
functions and a history of builds by made-up contributors, about 34% matched. Nothing of the real site's data is
read. The home page gets a dev panel (static/milestones.js): one button per checkpoint, which adds made-up builds
until the matched share reaches it, and buttons to replay, to forget what the browser has seen and to start over.

For live work: templates, styles and scripts are read again on every request, and the page asks /sim/version every
second and reloads when one of them changed; a change to a .py file restarts the server (uvicorn's reload)."""
import os
import random
import tempfile
from datetime import datetime, timedelta, timezone
from pathlib import Path

from . import config, db

HERE = Path(__file__).resolve().parent
# made-up logins, none of them a real contributor's
PEOPLE = ['canal-coder', 'bridgekeeper', 'waterfiets', 'stroopwafel99', 'de-pont', 'sluiswachter', 'gracht-gnome',
          'speedboot', 'kade-kat']
FUNCTIONS = 1500
START = 34                       # the made-up history ends here, in matched %


GIPHY_KEY_FILE = Path('~/.config/grind/giphy-key').expanduser()      # the grind machine's, if there is one


def settings_for(data: Path):
    key = os.environ.get('GIPHY_API_KEY', '')
    if not key and GIPHY_KEY_FILE.is_file():
        key = GIPHY_KEY_FILE.read_text().strip()
    return config.from_env({'GRACHTENWEB_DATA': str(data), 'GRACHTENWEB_SECRET_KEY': 'sim',
                            'GRACHTENWEB_INGEST_TOKEN': 'sim', 'GRACHTENWEB_ENV': 'sim', 'GIPHY_API_KEY': key})


def add_functions(conn) -> None:
    """The made-up game's functions, all still to do; the same sizes every time."""
    rng = random.Random(2000)
    address = 0x401000
    for n in range(FUNCTIONS):
        size = int(rng.lognormvariate(4.6, .9)) + 8
        conn.execute("INSERT INTO functions (address, size, name, hint, status, best_status)"
                     " VALUES (?, ?, ?, '', 'todo', 'todo')", (address, size, f'FUN_{address:08x}'))
        address += size + (16 - size % 16) % 16


def seed(conn) -> None:
    """The made-up game, with builds over the past 120 days up to START% matched."""
    add_functions(conn)
    reach(conn, START, days_back=120)


def game_bytes(conn) -> int:
    return conn.execute('SELECT SUM(size) FROM functions').fetchone()[0]


def reach(conn, at: int, days_back: float = 0) -> None:
    """Add builds, three per checkpoint stretch, each matching some functions for made-up people, until the
    matched bytes reach AT% of the game. With DAYS_BACK the builds are spread over that many past days."""
    total = game_bytes(conn)
    goal = -(-total * at // 100)
    matched = conn.execute("SELECT COALESCE(SUM(size), 0) FROM functions WHERE status = 'matched'").fetchone()[0]
    if matched >= goal:
        return
    rng = random.Random()
    todo = [dict(r) for r in conn.execute("SELECT address, size, status FROM functions WHERE status != 'matched'"
                                          " ORDER BY random()")]
    builds = max(1, (goal - matched) * 30 // total)
    per_build = -(-(goal - matched) // builds)
    now = datetime.now(timezone.utc)
    for b in range(builds):
        when = now - timedelta(days=days_back * (builds - b - 1) / builds) if days_back else now
        target = min(goal, matched + per_build)
        people = rng.sample(PEOPLE, rng.randint(1, 3))
        row = conn.execute('SELECT COALESCE(MAX(id), 0) + 1 FROM ingests').fetchone()[0]
        done = []
        while matched < target and todo:
            f = todo.pop()
            matched += f['size']
            done.append(f)
        conn.execute('INSERT INTO ingests (id, commit_sha, received_at, pr_number, pr_title, pr_author,'
                     ' game_functions, game_bytes, matched_functions, matched_bytes, effective_functions,'
                     ' effective_bytes) VALUES (?, ?, ?, ?, ?, ?, ?, ?, 0, ?, 0, 0)',
                     (row, f'{rng.getrandbits(160):040x}', when.strftime('%Y-%m-%dT%H:%M:%SZ'), 800 + row,
                      'Made-up build', people[0], FUNCTIONS, total, matched))
        conn.execute('UPDATE ingests SET matched_functions = (SELECT COUNT(*) FROM functions'
                     " WHERE status = 'matched') + ? WHERE id = ?", (len(done), row))
        for login in people:
            conn.execute('INSERT INTO ingest_contributors (ingest_id, login) VALUES (?, ?)', (row, login))
        for f in done:
            conn.execute("UPDATE functions SET status = 'matched', best_status = 'matched', matching = 1,"
                         ' changed_ingest = ? WHERE address = ?', (row, f['address']))
            conn.execute("INSERT INTO changes (ingest_id, address, old_status, new_status, matching)"
                         " VALUES (?, ?, ?, 'matched', 1)", (row, f['address'], f['status']))
            conn.execute("INSERT INTO awards (ingest_id, address, login, kind, points) VALUES (?, ?, ?, 'matched', ?)",
                         (row, f['address'], rng.choice(people), f['size']))
        if matched >= goal:
            break


def reset(conn) -> None:
    """Back to 0%: no builds, every function to do."""
    for table in ('awards', 'changes', 'ingest_contributors', 'functions', 'ingests'):
        conn.execute(f'DELETE FROM {table}')
    add_functions(conn)


def version() -> str:
    """The newest change of a template, style or script."""
    newest = max(p.stat().st_mtime_ns for d in ('templates', 'static') for p in (HERE / d).rglob('*') if p.is_file())
    return str(newest)


def make_app():
    """The app for uvicorn's factory: the real one on the sim database, plus the /sim routes."""
    from .app import create_app
    settings = settings_for(Path(os.environ['GRACHTENWEB_SIM_DATA']))
    db.init(settings)
    conn = db.connect(settings.db_path)
    with db.transaction(conn):
        if not conn.execute('SELECT 1 FROM functions LIMIT 1').fetchone():
            seed(conn)
    conn.close()
    app = create_app(settings)

    def run(fn, *a):
        c = db.connect(settings.db_path)
        try:
            with db.transaction(c):
                fn(c, *a)
        finally:
            c.close()

    @app.get('/sim/reach')
    def sim_reach(at: int):
        run(reach, max(1, min(100, at)))
        return {'ok': True}

    @app.get('/sim/reset')
    def sim_reset():
        run(reset)
        return {'ok': True}

    @app.get('/sim/version')
    def sim_version():
        return {'version': version()}

    return app


def main(host: str, port: int, data: str | None) -> None:
    import uvicorn
    os.environ['GRACHTENWEB_SIM_DATA'] = data or tempfile.mkdtemp(prefix='grachtenweb-sim-')
    print(f'simulator on http://{host}:{port}/ (data in {os.environ["GRACHTENWEB_SIM_DATA"]})')
    uvicorn.run('grachtenweb.sim:make_app', factory=True, host=host, port=port, reload=True,
                reload_dirs=[str(HERE)], access_log=False)
