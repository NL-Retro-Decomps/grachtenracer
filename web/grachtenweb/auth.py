"""Sign in with GitHub (OAuth web flow).

Only the public profile is read (no scopes), to learn the login. The access
token is used once and not stored.
"""
from urllib.parse import urlencode

import httpx

AUTHORIZE_URL = 'https://github.com/login/oauth/authorize'
TOKEN_URL = 'https://github.com/login/oauth/access_token'
USER_URL = 'https://api.github.com/user'


class LoginFailed(Exception):
    pass


def callback_url(settings) -> str:
    return f'{settings.base_url}/auth/github/callback'


def authorize_url(settings, state: str) -> str:
    return AUTHORIZE_URL + '?' + urlencode({
        'client_id': settings.github_client_id,
        'redirect_uri': callback_url(settings),
        'state': state,
        'allow_signup': 'true',
    })


def fetch_user(settings, code: str, transport=None) -> dict:
    """Exchange the OAuth code and return {'login', 'id', 'avatar_url'}."""
    with httpx.Client(transport=transport, timeout=15) as http:
        r = http.post(TOKEN_URL, headers={'Accept': 'application/json'}, data={
            'client_id': settings.github_client_id,
            'client_secret': settings.github_client_secret,
            'code': code,
            'redirect_uri': callback_url(settings),
        })
        token = r.json().get('access_token') if r.status_code == 200 else None
        if not token:
            raise LoginFailed('GitHub did not accept the sign-in. Try again.')
        r = http.get(USER_URL, headers={'Authorization': f'Bearer {token}',
                                        'Accept': 'application/vnd.github+json',
                                        'X-GitHub-Api-Version': '2022-11-28'})
        if r.status_code != 200:
            raise LoginFailed('Could not read your GitHub profile. Try again.')
        user = r.json()
    if user.get('type') == 'Bot' or not isinstance(user.get('login'), str) or not isinstance(user.get('id'), int):
        raise LoginFailed('This GitHub account cannot sign in here.')
    return {'login': user['login'], 'id': user['id'], 'avatar_url': user.get('avatar_url')}
