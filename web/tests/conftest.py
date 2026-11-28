import re
from pathlib import Path

import httpx
import pytest
from fastapi.testclient import TestClient

from grachtenweb import clock, config
from grachtenweb.app import create_app

TOKEN = 'test-ingest-token'


def fn(address, size, status='todo', matching=None, name=None):
    return {'address': f'0x{address:08x}', 'size': size, 'status': status,
            'matching': matching, 'name': name, 'hint': None}


def payload(functions, commit='a' * 40, pr=None, contributors=('alice',)):
    return {'commit': commit, 'pr': pr, 'contributors': list(contributors),
            'progress': {'generated': '2026-11-28T12:00:00Z', 'functions': functions}}


def sha(n: int) -> str:
    return f'{n:040x}'


class GitHub(httpx.MockTransport):
    """Fake GitHub OAuth endpoints."""

    def __init__(self, login='alice', user_id=1001, accept=True):
        self.login, self.user_id, self.accept = login, user_id, accept
        super().__init__(self.handle)

    def handle(self, request):
        if request.url.path == '/login/oauth/access_token':
            return httpx.Response(200, json={'access_token': 'tok'} if self.accept else {'error': 'bad_verification_code'})
        if request.url.path == '/user':
            return httpx.Response(200, json={'login': self.login, 'id': self.user_id, 'type': 'User',
                                             'avatar_url': f'https://avatars.githubusercontent.com/u/{self.user_id}?v=4'})
        return httpx.Response(404)


@pytest.fixture(autouse=True)
def _clock():
    clock.reset()
    yield
    clock.reset()


@pytest.fixture
def settings(tmp_path: Path):
    return config.from_env({
        'GRACHTENWEB_DATA': str(tmp_path),
        'GRACHTENWEB_SECRET_KEY': 'secret',
        'GRACHTENWEB_INGEST_TOKEN': TOKEN,
        'GITHUB_CLIENT_ID': 'cid',
        'GITHUB_CLIENT_SECRET': 'csecret',
        'GRACHTENWEB_BASE_URL': 'http://testserver',
        'GRACHTENWEB_ADMINS': 'Admin',
    })


@pytest.fixture
def github():
    return GitHub()


@pytest.fixture
def app(settings, github):
    return create_app(settings, http_transport=github)


@pytest.fixture
def client(app):
    with TestClient(app) as c:
        yield c


def post_ingest(client, body, token=TOKEN, **kw):
    return client.post('/api/ingest', json=body, headers={'Authorization': f'Bearer {token}'}, **kw)


def sign_in(client, github, login='alice', user_id=1001):
    github.login, github.user_id = login, user_id
    r = client.get('/login', params={'next': '/functions'}, follow_redirects=False)
    state = re.search(r'state=([^&]+)', r.headers['location']).group(1)
    r = client.get('/auth/github/callback', params={'code': 'c', 'state': state}, follow_redirects=False)
    assert r.status_code == 303, r.text
    return r


def csrf_of(client) -> str:
    html = client.get('/functions').text
    return re.search(r'name="csrf" value="([^"]+)"', html).group(1)
