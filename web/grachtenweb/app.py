"""The website: progress, function browser, scoreboard, claims, admin, CI ingest."""
import base64
import hashlib
import hmac
import json
import logging
import math
import mimetypes
import secrets
import zlib
from pathlib import Path
from urllib.parse import quote, urlencode

from fastapi import Depends, FastAPI, Form, HTTPException, Request
from fastapi.responses import FileResponse, HTMLResponse, JSONResponse, RedirectResponse, Response
from fastapi.staticfiles import StaticFiles
from fastapi.templating import Jinja2Templates
from markupsafe import Markup, escape
from starlette.concurrency import run_in_threadpool
from starlette.exceptions import HTTPException as StarletteHTTPException
from starlette.middleware.sessions import SessionMiddleware

from . import auth, chart, claims, clock, config, db, fx, ingest, queries, scene, scoring

# Python's own MIME table has no woff2, and the slim image has no system one to add it.
mimetypes.add_type('font/woff2', '.woff2')
mimetypes.add_type('application/wasm', '.wasm')

log = logging.getLogger(__name__)
HERE = Path(__file__).parent
MAX_INGEST_BYTES = 20 * 1024 * 1024

CSP = ("default-src 'self'; img-src 'self' https://avatars.githubusercontent.com https://github.com; "
       "style-src 'self'; style-src-attr 'unsafe-inline'; script-src 'self'; form-action 'self' https://github.com; "
       "frame-ancestors 'none'; base-uri 'none'")

# The browser version of the game is WebAssembly.
PLAY_CSP = CSP.replace("script-src 'self'", "script-src 'self' 'wasm-unsafe-eval'")
PLAY_FILES = ('cd.js', 'game.js', 'grachtenracer.js', 'grachtenracer.wasm', 'savedgames.js')

STATUS_LABELS = {
    'matched': 'Matched',
    'effective': 'Effective',
    'partial': 'In progress',
    'stub': 'Stub',
    'todo': 'To do',
}


# --- helpers -------------------------------------------------------------------

def parse_address(text: str) -> int:
    t = text.lower().removeprefix('0x')
    if not t or len(t) > 8 or any(c not in '0123456789abcdef' for c in t):
        raise HTTPException(404)
    return int(t, 16)


def hexaddr(address: int) -> str:
    return f'0x{address:08x}'


def scoped(name: str) -> Markup:
    """A C++ name that may wrap after each '::' instead of in the middle of a word."""
    return Markup('::<wbr>').join(escape(name).split('::'))


def safe_next(target: str | None) -> str:
    """Only local paths, so a link can't send people to another site after sign-in."""
    if not target or not target.startswith('/') or target.startswith('//') or '\\' in target:
        return '/'
    return target


def fmt_int(n) -> str:
    return f'{int(n or 0):,}'


def fmt_points(p) -> str:
    p = float(p or 0)
    return f'{p:,.0f}' if p == int(p) else f'{p:,.1f}'


def fmt_pct(part, whole, digits=None) -> str:
    if not whole:
        return '0%'
    v = 100 * part / whole
    if digits is None:
        digits = 3 if v < 1 else 1 if v < 10 else 0
    return f'{v:.{digits}f}%'


def fmt_match(matching: float) -> str:
    """A function's score with one decimal, rounded down: only a full match shows 100%."""
    if matching >= 1:
        return '100%'
    return f'{min(math.floor(1000 * matching + 1e-6) / 10, 99.9):.1f}%'


def fmt_date(text) -> str:
    return clock.parse(text).strftime('%-d %b %Y') if text else ''


def fmt_datetime(text) -> str:
    return clock.parse(text).strftime('%-d %b %Y, %H:%M UTC') if text else ''


def days_left(text) -> int:
    seconds = (clock.parse(text) - clock.now()).total_seconds()
    return max(0, -(-int(seconds) // 86400))


def class_name(text: str) -> str:
    """Readable form of an MSVC RTTI type name such as .?AV?$codecvt@DDH@std@@."""
    t = text.removeprefix('.')
    if t.startswith(('?AV', '?AU')):
        t = t[3:]
        if t.startswith('?$'):
            return t[2:].split('@', 1)[0] + '<…>'
        return '::'.join(reversed([p for p in t.split('@') if p]))
    return text


def function_label(row) -> str:
    """The function's name, or a readable hint from the inventory when it has none yet."""
    if row['name']:
        return row['name']
    hint = row['hint'] or ''
    if hint.startswith('shared:'):
        classes = [class_name(c) for c in hint[7:].split(',') if c]
        if len(classes) <= 2:
            return 'shared by ' + ' and '.join(classes)
        return f'shared by {classes[0]}, {classes[1]} and {len(classes) - 2} more'
    return hint or 'unnamed'


def label_title(row) -> str:
    """Full list for a shared-function hint, shown on hover."""
    hint = row['hint'] or ''
    if not row['name'] and hint.startswith('shared:'):
        return 'Identical code used by: ' + ', '.join(class_name(c) for c in hint[7:].split(',') if c)
    return ''


def checkpoint(matched: int, game: int) -> dict | None:
    """The next 10% mark of the game code, and how far the matched bytes are on the way there."""
    if not game or matched >= game:
        return None
    at = (int(100 * matched / game) // 10 + 1) * 10
    start = math.ceil(game * (at - 10) / 100)
    end = math.ceil(game * at / 100)
    return {'at': at, 'bytes': end, 'to_go': end - matched, 'toward': 100 * (matched - start) / (end - start)}


STATUS_CODES = {'matched': 'm', 'effective': 'e', 'partial': 'p', 'stub': 's', 'todo': 't'}


def city_map(rows) -> dict:
    """Every game function in address order, compact, for the map on the functions page."""
    base = rows[0]['address'] if rows else 0
    steps, sizes, status, names, hints, prev = [], [], [], {}, {}, base
    for i, r in enumerate(rows):
        steps.append(r['address'] - prev)
        prev = r['address']
        sizes.append(r['size'])
        status.append(STATUS_CODES.get(r['status'], 't'))
        if r['name']:
            names[i] = r['name']
        elif r['hint']:
            hints[i] = function_label(r)
    return {'base': base, 'step': steps, 'size': sizes, 'status': ''.join(status), 'name': names, 'hint': hints}


def avatar(login, url=None, size=40) -> str:
    if url:
        return f'{url}{"&" if "?" in url else "?"}s={size * 2}'
    return f'https://github.com/{quote(login)}.png?size={size * 2}'


class VersionedFiles(StaticFiles):
    """Files under an address that changes with their content, so a browser may keep them."""

    def file_response(self, *args, **kwargs):
        response = super().file_response(*args, **kwargs)
        response.headers['Cache-Control'] = 'public, max-age=31536000, immutable'
        return response


def play_address(folder: Path | None) -> str | None:
    """Where the site serves the browser version from, or None when it isn't there."""
    if not folder:
        return None
    missing = [name for name in PLAY_FILES if not (folder / name).is_file()]
    if missing:
        log.warning('no Play page: %s has no %s', folder, ', '.join(missing))
        return None
    digest = hashlib.sha256()
    for name in PLAY_FILES:
        digest.update((folder / name).read_bytes())
    return f'/play/files/{digest.hexdigest()[:16]}/'


# --- app -----------------------------------------------------------------------

class HeadAsGet:
    """Answer HEAD like GET without the body, so uptime checks that use HEAD work."""

    def __init__(self, app):
        self.app = app

    async def __call__(self, scope, receive, send):
        if scope['type'] != 'http' or scope['method'] != 'HEAD':
            return await self.app(scope, receive, send)

        async def send_headers_only(message):
            if message['type'] == 'http.response.body':
                message = {**message, 'body': b''}
            await send(message)

        await self.app({**scope, 'method': 'GET'}, receive, send_headers_only)


def create_app(settings=None, http_transport=None) -> FastAPI:
    settings = settings or config.from_env()
    db.init(settings)

    app = FastAPI(docs_url=None, redoc_url=None, openapi_url=None)
    app.state.settings = settings
    app.add_middleware(SessionMiddleware, secret_key=settings.secret_key, session_cookie='grachten_session',
                       max_age=30 * 86400, same_site='lax', https_only=settings.secure_cookies)

    @app.middleware('http')
    async def security_headers(request: Request, call_next):
        response = await call_next(request)
        response.headers['Content-Security-Policy'] = PLAY_CSP if request.url.path == '/play' else CSP
        response.headers['X-Content-Type-Options'] = 'nosniff'
        response.headers['Referrer-Policy'] = 'same-origin'
        response.headers['X-Frame-Options'] = 'DENY'
        if settings.secure_cookies:
            response.headers['Strict-Transport-Security'] = 'max-age=31536000'
        return response

    app.add_middleware(HeadAsGet)
    app.mount('/static', StaticFiles(directory=HERE / 'static'), name='static')
    play_files = play_address(settings.play_dir)
    if play_files:
        app.mount(play_files.rstrip('/'), VersionedFiles(directory=settings.play_dir), name='play')
    templates = Jinja2Templates(directory=HERE / 'templates')
    env = templates.env
    env.filters.update(int=fmt_int, match=fmt_match, points=fmt_points, date=fmt_date, datetime=fmt_datetime,
                       hexaddr=hexaddr, days_left=days_left, scoped=scoped)
    env.globals.update(pct=fmt_pct, label=function_label, label_title=label_title, avatar=avatar, status_labels=STATUS_LABELS,
                       statuses=scoring.STATUSES, starter_query=queries.STARTER_QUERY, settings=settings, claim_days=claims.CLAIM_DAYS,
                       max_claims=claims.MAX_OPEN, tiny_size=scoring.TINY_SIZE, tiny_points=scoring.TINY_POINTS,
                       scene=scene.SCENE, play_files=play_files)

    def get_conn():
        conn = db.connect(settings.db_path)
        try:
            yield conn
        finally:
            conn.close()

    def current_login(request: Request):
        return request.session.get('login')

    def csrf_token(request: Request) -> str:
        token = request.session.get('csrf')
        if not token:
            token = request.session['csrf'] = secrets.token_urlsafe(24)
        return token

    def check_csrf(request: Request, token: str):
        expected = request.session.get('csrf', '')
        if not token or not expected or not hmac.compare_digest(token, expected):
            raise HTTPException(403, 'The form expired. Reload the page and try again.')

    def flash(request: Request, kind: str, text: str):
        request.session.setdefault('flash', []).append({'kind': kind, 'text': text})

    def latest_build(conn=None):
        """The newest build of main, for the readout in the title band of every page."""
        if conn is not None:
            return queries.latest_ingest(conn)
        try:
            own = db.connect(settings.db_path)
        except Exception:  # an error page must still render without the database
            return None
        try:
            return queries.latest_ingest(own)
        except Exception:
            return None
        finally:
            own.close()

    def render(request: Request, name: str, ctx=None, status=200, conn=None):
        login = current_login(request)
        base = {'login': login, 'is_admin': settings.is_admin(login), 'csrf': csrf_token(request),
                'race': latest_build(conn),
                'flashes': request.session.pop('flash', []), 'path': request.url.path,
                'full_path': request.url.path + (f'?{request.url.query}' if request.url.query else '')}
        return templates.TemplateResponse(request, name, {**base, **(ctx or {})}, status_code=status)

    def require_login(request: Request):
        login = current_login(request)
        if not login:
            raise HTTPException(401)
        return login

    @app.exception_handler(StarletteHTTPException)
    async def http_error(request: Request, exc: StarletteHTTPException):
        if request.url.path.startswith('/api/'):
            return JSONResponse({'error': exc.detail}, status_code=exc.status_code)
        if exc.status_code == 401:
            # After signing in, come back to the page the form was on, not to the POST URL.
            target = request.url.path
            if request.method != 'GET':
                referer = request.headers.get('referer', '')
                base = str(request.base_url).rstrip('/')
                target = referer[len(base):] if referer.startswith(base + '/') else '/'
            return RedirectResponse('/login?' + urlencode({'next': safe_next(target)}), status_code=303)
        messages = {
            403: 'You are not allowed to do this.',
            404: 'There is nothing at this address.',
        }
        detail = exc.detail if isinstance(exc.detail, str) and exc.detail not in ('Not Found', 'Forbidden') \
            else messages.get(exc.status_code, 'Something went wrong.')
        return render(request, 'error.html', {'code': exc.status_code, 'message': detail}, exc.status_code)

    # --- pages ---------------------------------------------------------------

    @app.get('/', response_class=HTMLResponse)
    def home(request: Request, conn=Depends(get_conn)):
        latest = queries.latest_ingest(conn)
        totals = queries.totals(conn)
        game_bytes = sum(t['bytes'] for t in totals.values())
        game_functions = sum(t['functions'] for t in totals.values())
        return render(request, 'home.html', {
            'latest': latest, 'totals': totals, 'game_bytes': game_bytes, 'game_functions': game_functions,
            'checkpoint': checkpoint(totals['matched']['bytes'], game_bytes),
            'chart': chart.progress_chart(queries.history(conn)),
            'finishes': queries.recent_finishes(conn, limit=8), 'top': queries.scoreboard(conn, limit=5),
            'milestones': queries.milestones(conn), 'sounds': fx.sounds(),
        }, conn=conn)

    @app.get('/functions', response_class=HTMLResponse)
    def functions(request: Request, q: str = '', status: str = '', claim: str = 'any',
                  min: str = '', max: str = '', sort: str = 'address', page: int = 1, conn=Depends(get_conn)):
        def size(text):
            return int(text) if text.strip().isdigit() else None
        claims.expire(conn)
        login = current_login(request)
        claim = claim if claim in queries.CLAIM_FILTERS else 'any'
        if claim == 'mine' and not login:
            claim = 'any'
        filters = dict(q=q[:100], status=status, claim=claim, min_size=size(min), max_size=size(max), login=login)
        result = queries.functions(conn, **filters, sort=sort if sort in queries.SORTS else 'address', page=page)
        params = {k: v for k, v in {'q': q, 'status': status, 'claim': claim if claim != 'any' else '',
                                    'min': min, 'max': max, 'sort': sort if sort != 'address' else ''}.items() if v}
        latest = queries.latest_ingest(conn)
        map_filter = None
        if latest and any(k != 'sort' for k in params):
            mask, hits = queries.map_mask(conn, **filters)
            map_filter = {'mask': base64.b64encode(mask).decode(), 'hits': hits}
        return render(request, 'functions.html', {
            **result, 'filters': {'q': q, 'status': status, 'claim': claim, 'min': min, 'max': max, 'sort': sort},
            'query': urlencode(params), 'has_data': latest is not None, 'latest': latest,
            'map_filter': map_filter,
            'my_open': len(claims.open_for(conn, login)) if login else 0,
        }, conn=conn)

    @app.get('/functions/{address}', response_class=HTMLResponse)
    def function_page(request: Request, address: str, conn=Depends(get_conn)):
        addr = parse_address(address)
        if address != hexaddr(addr):
            return RedirectResponse(f'/functions/{hexaddr(addr)}', status_code=301)
        claims.expire(conn)
        detail = queries.function_detail(conn, addr)
        if detail is None:
            raise HTTPException(404, 'This address is not a game function in the inventory.')
        login = current_login(request)
        return render(request, 'function.html', {
            **detail, 'my_open': len(claims.open_for(conn, login)) if login else 0,
            'search_url': f'{settings.repo_url}/search?' + urlencode({'q': f'0x{addr:x}', 'type': 'code'}),
        }, conn=conn)

    @app.get('/scoreboard', response_class=HTMLResponse)
    def scoreboard(request: Request, conn=Depends(get_conn)):
        return render(request, 'scoreboard.html', {'rows': queries.scoreboard(conn)}, conn=conn)

    @app.get('/how', response_class=HTMLResponse)
    def how(request: Request, conn=Depends(get_conn)):
        return render(request, 'how.html', conn=conn)

    @app.get('/manual', response_class=HTMLResponse)
    def manual(request: Request, conn=Depends(get_conn)):
        return render(request, 'manual.html', conn=conn)

    @app.get('/play', response_class=HTMLResponse)
    def play(request: Request, conn=Depends(get_conn)):
        if not play_files:
            raise HTTPException(404)
        return render(request, 'play.html', conn=conn)

    @app.get('/contributors/{login}', response_class=HTMLResponse)
    def contributor(request: Request, login: str, conn=Depends(get_conn)):
        if not ingest.is_person(login):
            raise HTTPException(404)
        claims.expire(conn)
        info = queries.contributor(conn, login)
        if info['login'] is None:
            raise HTTPException(404, 'This person has no credited functions here yet.')
        if info['login'] != login:
            return RedirectResponse(f'/contributors/{info["login"]}', status_code=301)
        return render(request, 'contributor.html', {**info, 'open_claims': claims.open_for(conn, login)}, conn=conn)

    # --- claims --------------------------------------------------------------

    def back_to(address: int, back: str) -> RedirectResponse:
        target = safe_next(back) if back else f'/functions/{hexaddr(address)}'
        return RedirectResponse(target, status_code=303)

    @app.post('/functions/{address}/claim')
    def claim_function(request: Request, address: str, csrf: str = Form(''), back: str = Form(''),
                       conn=Depends(get_conn)):
        login = require_login(request)
        check_csrf(request, csrf)
        addr = parse_address(address)
        try:
            claims.claim(conn, login, addr)
            flash(request, 'ok', f'You claimed {hexaddr(addr)} for {claims.CLAIM_DAYS} days.')
        except claims.ClaimError as e:
            flash(request, 'error', str(e))
        return back_to(addr, back)

    @app.post('/claims/{claim_id}/release')
    def release_claim(request: Request, claim_id: int, csrf: str = Form(''), back: str = Form(''),
                      conn=Depends(get_conn)):
        login = require_login(request)
        check_csrf(request, csrf)
        try:
            addr = claims.release(conn, claim_id, login, settings.is_admin(login))
            flash(request, 'ok', f'Released your claim on {hexaddr(addr)}.')
            return back_to(addr, back)
        except claims.ClaimError as e:
            flash(request, 'error', str(e))
            return RedirectResponse(safe_next(back), status_code=303)

    @app.post('/claims/{claim_id}/extend')
    def extend_claim(request: Request, claim_id: int, csrf: str = Form(''), back: str = Form(''),
                     conn=Depends(get_conn)):
        login = require_login(request)
        check_csrf(request, csrf)
        try:
            addr = claims.extend(conn, claim_id, login)
            flash(request, 'ok', f'Your claim on {hexaddr(addr)} now runs {claims.CLAIM_DAYS} more days.')
            return back_to(addr, back)
        except claims.ClaimError as e:
            flash(request, 'error', str(e))
            return RedirectResponse(safe_next(back), status_code=303)

    # --- sign-in -------------------------------------------------------------

    @app.get('/login')
    def login(request: Request, next: str = '/'):
        if not settings.login_enabled:
            raise HTTPException(503, 'Signing in with GitHub is not set up on this site yet.')
        state = secrets.token_urlsafe(24)
        request.session['oauth_state'] = state
        request.session['next'] = safe_next(next)
        return RedirectResponse(auth.authorize_url(settings, state), status_code=303)

    @app.get('/auth/github/callback')
    def github_callback(request: Request, code: str = '', state: str = '', error: str = '',
                        conn=Depends(get_conn)):
        expected = request.session.pop('oauth_state', None)
        target = safe_next(request.session.pop('next', '/'))
        if error:
            flash(request, 'error', 'Signing in was cancelled.')
            return RedirectResponse(target, status_code=303)
        if not expected or not state or not hmac.compare_digest(state, expected) or not code:
            raise HTTPException(400, 'This sign-in link is no longer valid. Sign in again.')
        try:
            user = auth.fetch_user(settings, code, transport=http_transport)
        except auth.LoginFailed as e:
            flash(request, 'error', str(e))
            return RedirectResponse(target, status_code=303)
        now = clock.iso(clock.now())
        with db.transaction(conn):
            # A renamed GitHub account keeps its id: follow the rename.
            conn.execute('UPDATE users SET login = ? WHERE github_id = ? AND login <> ?',
                         (user['login'], user['id'], user['login']))
            conn.execute('INSERT INTO users (login, github_id, avatar_url, created_at, last_login_at)'
                         ' VALUES (?, ?, ?, ?, ?) ON CONFLICT(login) DO UPDATE SET github_id = excluded.github_id,'
                         ' avatar_url = excluded.avatar_url, last_login_at = excluded.last_login_at',
                         (user['login'], user['id'], user['avatar_url'], now, now))
        request.session.clear()
        request.session['login'] = user['login']
        flash(request, 'ok', f'Signed in as {user["login"]}.')
        return RedirectResponse(target, status_code=303)

    @app.post('/logout')
    def logout(request: Request, csrf: str = Form('')):
        check_csrf(request, csrf)
        request.session.clear()
        return RedirectResponse('/', status_code=303)

    # --- admin ---------------------------------------------------------------

    def require_admin(request: Request) -> str:
        login = require_login(request)
        if not settings.is_admin(login):
            raise HTTPException(403)
        return login

    @app.get('/admin', response_class=HTMLResponse)
    def admin(request: Request, conn=Depends(get_conn)):
        require_admin(request)
        claims.expire(conn)
        return render(request, 'admin.html', {
            'open_claims': conn.execute('SELECT c.*, f.size, f.name, f.hint FROM claims c LEFT JOIN functions f'
                                        ' ON f.address = c.address WHERE c.released_at IS NULL'
                                        ' ORDER BY c.created_at DESC').fetchall(),
            'ingests': conn.execute('SELECT * FROM ingests ORDER BY id DESC LIMIT 20').fetchall(),
            'hidden': conn.execute('SELECT * FROM hidden_logins ORDER BY login').fetchall(),
            'restored_at': db.get_meta(conn, 'restored_at'),
        }, conn=conn)

    @app.post('/admin/hide')
    def admin_hide(request: Request, login: str = Form(''), csrf: str = Form(''), conn=Depends(get_conn)):
        admin_login = require_admin(request)
        check_csrf(request, csrf)
        target = login.strip()
        if not ingest.is_person(target):
            flash(request, 'error', 'That is not a GitHub login.')
        else:
            with db.transaction(conn):
                conn.execute('INSERT OR IGNORE INTO hidden_logins (login, hidden_at, hidden_by) VALUES (?, ?, ?)',
                             (target, clock.iso(clock.now()), admin_login))
            flash(request, 'ok', f'{target} no longer shows on the scoreboard. Their points stay recorded.')
        return RedirectResponse('/admin', status_code=303)

    @app.post('/admin/unhide')
    def admin_unhide(request: Request, login: str = Form(''), csrf: str = Form(''), conn=Depends(get_conn)):
        require_admin(request)
        check_csrf(request, csrf)
        with db.transaction(conn):
            conn.execute('DELETE FROM hidden_logins WHERE login = ?', (login.strip(),))
        flash(request, 'ok', f'{login.strip()} shows on the scoreboard again.')
        return RedirectResponse('/admin', status_code=303)

    # --- API -----------------------------------------------------------------

    @app.post('/api/ingest')
    async def api_ingest(request: Request):
        if not settings.ingest_token:
            raise HTTPException(503, 'ingest is not configured')
        header = request.headers.get('authorization', '')
        token = header[7:] if header.lower().startswith('bearer ') else ''
        if not token or not hmac.compare_digest(token, settings.ingest_token):
            raise HTTPException(401, 'bad or missing token')
        if int(request.headers.get('content-length') or 0) > MAX_INGEST_BYTES:
            raise HTTPException(413, 'payload too large')
        body = await request.body()
        if len(body) > MAX_INGEST_BYTES:
            raise HTTPException(413, 'payload too large')
        try:
            if request.headers.get('content-encoding', '').lower() == 'gzip':
                # Stop unpacking at the limit, so a small upload can't fill the memory.
                unpacker = zlib.decompressobj(16 + zlib.MAX_WBITS)
                body = unpacker.decompress(body, 5 * MAX_INGEST_BYTES + 1)
                if len(body) > 5 * MAX_INGEST_BYTES or unpacker.unconsumed_tail:
                    raise HTTPException(413, 'payload too large')
            payload = json.loads(body)
        except (OSError, ValueError, zlib.error):
            raise HTTPException(400, 'body is not JSON') from None

        def run():
            conn = db.connect(settings.db_path)
            try:
                return ingest.store(conn, payload)
            finally:
                conn.close()
        try:
            result = await run_in_threadpool(run)
        except ingest.InvalidPayload as e:
            raise HTTPException(422, str(e)) from None
        log.info('ingest %s', result)
        return JSONResponse(result, status_code=200 if result['status'] == 'duplicate' else 201)

    @app.get('/api/summary')
    def api_summary(conn=Depends(get_conn)):
        # Public numbers without cookies, so any site may read them: the hub at
        # retrodecomps.nl shows the matched share from here.
        headers = {'Access-Control-Allow-Origin': '*'}
        latest = queries.latest_ingest(conn)
        if latest is None:
            return JSONResponse({'updated': None}, headers=headers)
        return JSONResponse({
            'updated': latest['received_at'], 'commit': latest['commit_sha'],
            'game': {'functions': latest['game_functions'], 'bytes': latest['game_bytes']},
            'matched': {'functions': latest['matched_functions'], 'bytes': latest['matched_bytes']},
            'effective': {'functions': latest['effective_functions'], 'bytes': latest['effective_bytes']},
            'matched_bytes_pct': round(100 * latest['matched_bytes'] / latest['game_bytes'], 3),
        }, headers=headers)

    @app.get('/api/map')
    def api_map(request: Request, conn=Depends(get_conn)):
        """Data for the map on the functions page. It changes only when a build of main reports."""
        latest = queries.latest_ingest(conn)
        if latest is None:
            return {'ingest': None}
        # The commit as well as the build number: a database restored from a backup reuses numbers.
        etag = f'"map-{latest["id"]}-{latest["commit_sha"][:12]}"'
        headers = {'ETag': etag, 'Cache-Control': 'no-cache'}
        # A proxy that compresses the response may hand the browser a weak (W/) copy of the tag.
        sent = [t.strip().removeprefix('W/') for t in request.headers.get('if-none-match', '').split(',')]
        if etag in sent:
            return Response(status_code=304, headers=headers)
        return JSONResponse({'ingest': latest['id'], **city_map(queries.map_rows(conn))}, headers=headers)

    # Browsers ask for /favicon.ico at the root whatever the page links to.
    @app.get('/favicon.ico', include_in_schema=False)
    def favicon():
        return FileResponse(HERE / 'static' / 'favicon.ico', media_type='image/x-icon',
                            headers={'Cache-Control': 'public, max-age=86400'})

    @app.get('/healthz')
    def healthz(conn=Depends(get_conn)):
        conn.execute('SELECT 1').fetchone()
        return {'ok': True}

    return app
