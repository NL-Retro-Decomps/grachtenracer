import base64
import gzip
import json
import re

from grachtenweb import app as webapp, clock

from .conftest import TOKEN, csrf_of, fn, payload, post_ingest, sha, sign_in


def seed(client, extra=()):
    base = [fn(0x401000, 120, 'matched', 1.0, 'CPickUp::CPickUp'), fn(0x401100, 40, 'effective', 0.95),
            fn(0x401200, 6, 'partial', 0.5), fn(0x401300, 300), fn(0x401400, 12, 'stub')]
    r = post_ingest(client, payload(base, commit=sha(1), pr={'number': 3, 'title': 'First', 'author': 'alice'}))
    assert r.status_code == 201, r.text
    base[1] = fn(0x401100, 40, 'matched', 1.0)
    r = post_ingest(client, payload(base + list(extra), commit=sha(2), contributors=['bob', 'alice'],
                                    pr={'number': 4, 'title': 'Second', 'author': 'bob'}))
    assert r.status_code == 201, r.text


# --- API -------------------------------------------------------------------------

def test_ingest_needs_the_token(client):
    body = payload([fn(0x401000, 10)], commit=sha(1))
    assert post_ingest(client, body, token='wrong').status_code == 401
    assert client.post('/api/ingest', json=body).status_code == 401
    assert post_ingest(client, body).status_code == 201
    assert post_ingest(client, body).status_code == 200  # same commit again


def test_ingest_rejects_bad_json_and_payloads(client):
    h = {'Authorization': f'Bearer {TOKEN}'}
    assert client.post('/api/ingest', content=b'{not json', headers=h).status_code == 400
    r = post_ingest(client, {'commit': 'nope'})
    assert r.status_code == 422 and 'commit' in r.json()['error']


def test_ingest_accepts_gzip(client):
    body = gzip.compress(json.dumps(payload([fn(0x401000, 10)], commit=sha(1))).encode())
    r = client.post('/api/ingest', content=body, headers={'Authorization': f'Bearer {TOKEN}',
                                                         'Content-Encoding': 'gzip',
                                                         'Content-Type': 'application/json'})
    assert r.status_code == 201, r.text


def test_ingest_stops_unpacking_at_the_limit(client, monkeypatch):
    from grachtenweb import app as app_module
    monkeypatch.setattr(app_module, 'MAX_INGEST_BYTES', 1000)
    body = gzip.compress(b' ' * 6000)  # unpacks to more than 5 x the limit
    r = client.post('/api/ingest', content=body, headers={'Authorization': f'Bearer {TOKEN}',
                                                          'Content-Encoding': 'gzip',
                                                          'Content-Type': 'application/json'})
    assert r.status_code == 413


def test_ingest_disabled_without_token(settings, github):
    from dataclasses import replace
    from fastapi.testclient import TestClient
    with TestClient(webapp.create_app(replace(settings, ingest_token=''), http_transport=github)) as c:
        assert post_ingest(c, payload([fn(1, 1)], commit=sha(1))).status_code == 503


def test_summary(client):
    assert client.get('/api/summary').json() == {'updated': None}
    seed(client)
    s = client.get('/api/summary').json()
    assert s['matched'] == {'functions': 2, 'bytes': 160}
    assert s['game'] == {'functions': 5, 'bytes': 478}


def test_summary_can_be_read_by_other_sites(client):
    # The hub at retrodecomps.nl reads it from the browser.
    assert client.get('/api/summary').headers['access-control-allow-origin'] == '*'
    seed(client)
    r = client.get('/api/summary', headers={'Origin': 'https://retrodecomps.nl'})
    assert r.headers['access-control-allow-origin'] == '*'
    # Only the summary: the other API endpoints stay same-site.
    assert 'access-control-allow-origin' not in client.get('/api/map').headers


# --- Pages ---------------------------------------------------------------------------

def test_pages_before_any_data(client):
    home = client.get('/')
    assert home.status_code == 200
    assert 'The race has not started yet' in home.text
    assert 'No functions yet' in client.get('/functions').text
    assert 'Nobody has points yet' in client.get('/scoreboard').text


def test_pages_with_data(client):
    seed(client)
    home = client.get('/').text
    assert '<p class="ro-value">33<span>%</span>' in home  # 160 of 478 bytes
    assert '<polyline class="line"' in home  # two builds: a chart
    assert 'CPickUp::<wbr>CPickUp' in home  # long C++ names may wrap after ::

    page = client.get('/functions', params={'status': 'open', 'sort': 'size'}).text
    assert page.index('0x00401200') < page.index('0x00401400') < page.index('0x00401300')
    assert '0x00401000' not in page

    assert '0x00401000' in client.get('/functions', params={'q': '401000'}).text
    assert 'No functions match' in client.get('/functions', params={'q': 'nothing-like-this'}).text

    board = client.get('/scoreboard').text
    # alice: 120 for 0x401000 and 20 for making 0x401100 effective (PR #3), plus half of the
    # remaining 20 when PR #4 (bob and alice) made it match. bob gets the other 10.
    assert re.search(r'alice.*?<strong>150</strong>', board, re.S)
    assert re.search(r'bob.*?<strong>10</strong>', board, re.S)

    detail = client.get('/functions/0x00401100')
    assert detail.status_code == 200 and 'PR #4' in detail.text
    assert client.get('/functions/401100', follow_redirects=False).headers['location'] == '/functions/0x00401100'
    assert client.get('/functions/0x00999999').status_code == 404
    assert client.get('/functions/zzz').status_code == 404

    assert client.get('/contributors/alice').status_code == 200
    assert client.get('/contributors/nobody').status_code == 404


def test_only_a_full_match_shows_100_percent(client):
    scores = {0x402000: (0.9963662790697675, '99.6%'), 0x402010: (0.99999, '99.9%'), 0x402020: (0.29, '29.0%'),
              0x402030: (0.0, '0.0%'), 0x402040: (1.0, '100%')}
    extra = [fn(a, 16, 'matched' if m == 1 else 'partial', m) for a, (m, _) in scores.items()]
    seed(client, extra)
    page = client.get('/functions').text
    for address, (_, shown) in scores.items():
        row = re.search(rf'<tr>(?:(?!</tr>).)*0x{address:08x}.*?</tr>', page, re.S)[0]
        assert f'<td class="num">{shown}</td>' in row
        detail = client.get(f'/functions/0x{address:08x}').text
        assert f'<dt>Match</dt><dd>{shown}</dd>' in detail


def test_title_band_shows_the_latest_build_on_every_page(client):
    assert 'No build of main has reported yet' in client.get('/scoreboard').text
    seed(client)
    for path in ('/functions', '/scoreboard', '/functions/0x00401100', '/functions/0x00999999'):
        page = client.get(path).text
        assert '<p class="ro-value">33<span>%</span>' in page, path
        assert '<dd>2<span> / 5</span></dd>' in page, path  # matched functions of all


def test_checkpoint():
    assert webapp.checkpoint(160, 478) == {'at': 40, 'bytes': 192, 'to_go': 32, 'toward': 100 * 16 / 48}
    assert webapp.checkpoint(0, 478)['at'] == 10
    assert webapp.checkpoint(100, 1000) == {'at': 20, 'bytes': 200, 'to_go': 100, 'toward': 0}
    assert webapp.checkpoint(478, 478) is None
    assert webapp.checkpoint(0, 0) is None


def test_home_shows_the_next_checkpoint(client):
    seed(client)
    home = client.get('/').text
    assert 'Next checkpoint: 40%' in home
    assert '<strong>32</strong> to go' in home


def test_map_api(client):
    assert client.get('/api/map').json() == {'ingest': None}
    seed(client)
    r = client.get('/api/map')
    data = r.json()
    assert data['base'] == 0x401000 and data['step'] == [0, 0x100, 0x100, 0x100, 0x100]
    assert data['size'] == [120, 40, 6, 300, 12]
    assert data['status'] == 'mmpts'
    assert data['name'] == {'0': 'CPickUp::CPickUp'} and data['hint'] == {}
    assert r.headers['cache-control'] == 'no-cache'
    again = client.get('/api/map', headers={'If-None-Match': r.headers['etag']})
    assert again.status_code == 304 and again.content == b''
    assert client.get('/api/map', headers={'If-None-Match': 'W/' + r.headers['etag']}).status_code == 304
    assert client.get('/api/map', headers={'If-None-Match': '"map-1-000000000000"'}).status_code == 200


def test_map_lights_up_the_filtered_functions(client):
    seed(client)
    page = client.get('/functions').text
    assert 'class="city"' in page and 'data-mask' not in page
    assert 'data-mask' not in client.get('/functions', params={'sort': 'size'}).text

    page = client.get('/functions', params={'status': 'open'}).text
    mask = base64.b64decode(re.search(r'data-mask="([^"]+)"', page).group(1))
    assert mask == bytes([0b00111000])  # the third, fourth and fifth function by address
    assert '<strong>3</strong> of the 5 functions pass your filters' in page
    page = client.get('/functions', params={'q': 'CPickUp'}).text
    assert '<strong>1</strong> of the 5 functions passes your filters' in page


def test_fonts_are_served(client):
    for name in ('bungee', 'barlow', 'barlow-semibold', 'barlow-bold'):
        r = client.get(f'/static/fonts/{name}.woff2')
        assert r.status_code == 200 and r.headers['content-type'] == 'font/woff2', name
        assert r.content[:4] == b'wOF2'
    assert 'font-display: swap' in client.get('/static/site.css').text


def test_box_cover_is_shown_and_served(client):
    assert 'src="/static/cover-small.jpg"' in client.get('/').text
    for name in ('cover.jpg', 'cover-small.jpg'):
        r = client.get(f'/static/{name}')
        assert r.status_code == 200 and r.headers['content-type'] == 'image/jpeg', name


def test_favicon_is_linked_and_served(client):
    page = client.get('/').text
    assert 'href="/static/favicon-32.png"' in page and 'href="/static/apple-touch-icon.png"' in page
    for path in ('/static/favicon-32.png', '/static/apple-touch-icon.png'):
        r = client.get(path)
        assert r.status_code == 200 and r.headers['content-type'] == 'image/png', path
    r = client.get('/favicon.ico')
    assert r.status_code == 200 and r.headers['content-type'] == 'image/x-icon'
    assert r.content[:4] == b'\x00\x00\x01\x00'


def test_site_status_tab(client):
    assert 'href="https://status.retrodecomps.nl/" data-key="6"' in client.get('/').text


def test_good_first_functions(client):
    starter = fn(0x401500, 30)
    starter['hint'] = 'CPickUp::vtable+0x08'
    too_big = fn(0x401600, 200)
    too_big['hint'] = 'CPickUp::vtable+0x0c'
    seed(client, extra=[starter, too_big])
    link = '/functions?' + webapp.queries.STARTER_QUERY
    assert link.replace('&', '&amp;') in client.get('/').text
    page = client.get(link).text
    assert '0x00401500' in page
    assert '0x00401600' not in page  # over 64 bytes
    assert '0x00401300' not in page  # no class hint


def test_head_requests_are_answered_like_get(client):
    for path in ('/', '/healthz', '/functions', '/static/site.css'):
        r = client.head(path)
        assert r.status_code == 200, path
        assert r.content == b''
    assert client.head('/functions/0x00999999').status_code == 404


def test_security_headers(client):
    r = client.get('/')
    assert "default-src 'self'" in r.headers['content-security-policy']
    assert r.headers['x-frame-options'] == 'DENY'


# --- Sign-in and claims -----------------------------------------------------------------

def test_sign_in_and_claim(client, github):
    seed(client)
    r = sign_in(client, github, 'carol', 1003)
    assert r.headers['location'] == '/functions'
    assert 'Signed in as carol' in client.get('/functions').text
    token = csrf_of(client)

    r = client.post('/functions/0x00401300/claim', data={'csrf': token}, follow_redirects=False)
    assert r.status_code == 303
    page = client.get('/functions/0x00401300').text
    assert 'claimed this function' in page and 'Extend 7 days' in page

    mine = client.get('/functions', params={'claim': 'mine'}).text
    assert '0x00401300' in mine and '0x00401200' not in mine

    claim_id = re.search(r'/claims/(\d+)/release', page).group(1)
    r = client.post(f'/claims/{claim_id}/release', data={'csrf': token}, follow_redirects=False)
    assert r.status_code == 303
    assert 'Nobody has claimed it' in client.get('/functions/0x00401300').text


def test_forms_need_csrf_and_sign_in(client, github):
    seed(client)
    r = client.post('/functions/0x00401300/claim', data={}, follow_redirects=False)
    assert r.status_code == 303 and r.headers['location'].startswith('/login')
    sign_in(client, github)
    r = client.post('/functions/0x00401300/claim', data={'csrf': 'forged'})
    assert r.status_code == 403


def test_oauth_state_must_match(client):
    client.get('/login', follow_redirects=False)
    r = client.get('/auth/github/callback', params={'code': 'c', 'state': 'other'})
    assert r.status_code == 400


def test_failed_github_exchange_shows_an_error(client, github):
    github.accept = False
    r = client.get('/login', follow_redirects=False)
    state = re.search(r'state=([^&]+)', r.headers['location']).group(1)
    page = client.get('/auth/github/callback', params={'code': 'c', 'state': state}).text
    assert 'GitHub did not accept the sign-in' in page


def test_next_cannot_leave_the_site():
    assert webapp.safe_next('//evil.example/x') == '/'
    assert webapp.safe_next('https://evil.example') == '/'
    assert webapp.safe_next('/\\evil') == '/'
    assert webapp.safe_next('/functions?q=1') == '/functions?q=1'


def test_admin(client, github):
    seed(client)
    assert client.get('/admin', follow_redirects=False).status_code == 303
    sign_in(client, github, 'alice', 1001)
    assert client.get('/admin').status_code == 403

    client.post('/logout', data={'csrf': csrf_of(client)})
    sign_in(client, github, 'admin', 1002)
    token = csrf_of(client)
    assert client.get('/admin').status_code == 200
    client.post('/admin/hide', data={'csrf': token, 'login': 'alice'})
    board = client.get('/scoreboard').text
    assert '/contributors/alice' not in board and '/contributors/bob' in board
    client.post('/admin/unhide', data={'csrf': token, 'login': 'alice'})
    assert '/contributors/alice' in client.get('/scoreboard').text


def test_how_page_explains_the_project(client):
    page = client.get('/how')
    assert page.status_code == 200
    for anchor in ('goal', 'loop', 'example', 'hard', 'people', 'numbers', 'notice'):
        assert f'id="{anchor}"' in page.text and f'href="#{anchor}"' in page.text
    assert 'href="/how" data-key="4" aria-current="page"' in page.text
    assert '/blob/main/docs/LEARN.md' in page.text
    assert '/issues/22' in page.text
    assert 'href="/how" data-key="4"' in client.get('/').text
    assert 'href="/manual"' in page.text


def test_manual_page_has_chapters_and_glossary(client):
    page = client.get('/manual')
    assert page.status_code == 200
    for anchor in ('source', 'assembly', 'matching', 'hard', 'tools', 'first', 'glossary'):
        assert f'id="{anchor}"' in page.text and f'href="#{anchor}"' in page.text
    assert 'href="/manual" data-key="5" aria-current="page"' in page.text
    # every glossary link in the chapters has its entry
    import re
    for target in set(re.findall(r'href="#(g-[a-z0-9-]+)"', page.text)):
        assert f'id="{target}"' in page.text, target
    assert '/blob/main/docs/EXAMPLE.md' in page.text
