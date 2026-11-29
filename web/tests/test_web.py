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
    assert '<span class="hero-number">33%</span>' in home  # 160 of 478 bytes
    assert '<polyline class="line"' in home  # two builds: a chart
    assert 'CPickUp::CPickUp' in home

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
