"""Settings, read from environment variables (see web/README.md)."""
import logging
import os
import secrets
from dataclasses import dataclass
from pathlib import Path

log = logging.getLogger(__name__)


@dataclass(frozen=True)
class Settings:
    db_path: Path
    backup_dir: Path
    secret_key: str
    ingest_token: str
    github_client_id: str
    github_client_secret: str
    base_url: str
    admins: frozenset
    repo: str
    environment: str
    secure_cookies: bool
    play_dir: Path | None = None  # the browser version of the port; without it there is no Play page

    @property
    def login_enabled(self) -> bool:
        return bool(self.github_client_id and self.github_client_secret)

    @property
    def repo_url(self) -> str:
        return f'https://github.com/{self.repo}'

    def is_admin(self, login) -> bool:
        return bool(login) and login.lower() in self.admins


def from_env(env=None) -> Settings:
    env = os.environ if env is None else env
    data = Path(env.get('GRACHTENWEB_DATA', '/data'))
    secret_key = env.get('GRACHTENWEB_SECRET_KEY', '')
    if not secret_key:
        log.warning('GRACHTENWEB_SECRET_KEY is not set: sessions end when the app restarts')
        secret_key = secrets.token_urlsafe(32)
    base_url = env.get('GRACHTENWEB_BASE_URL', 'http://localhost:8000').rstrip('/')
    return Settings(
        db_path=Path(env.get('GRACHTENWEB_DB', data / 'db' / 'grachten.sqlite3')),
        backup_dir=Path(env.get('GRACHTENWEB_BACKUP_DIR', data / 'backup')),
        secret_key=secret_key,
        ingest_token=env.get('GRACHTENWEB_INGEST_TOKEN', ''),
        github_client_id=env.get('GITHUB_CLIENT_ID', ''),
        github_client_secret=env.get('GITHUB_CLIENT_SECRET', ''),
        base_url=base_url,
        admins=frozenset(a.strip().lower() for a in env.get('GRACHTENWEB_ADMINS', '').split(',') if a.strip()),
        repo=env.get('GRACHTENWEB_REPO', 'NL-Retro-Decomps/grachtenracer'),
        environment=env.get('GRACHTENWEB_ENV', 'development'),
        secure_cookies=base_url.startswith('https://'),
        play_dir=Path(env['GRACHTENWEB_PLAY']) if env.get('GRACHTENWEB_PLAY') else None,
    )
