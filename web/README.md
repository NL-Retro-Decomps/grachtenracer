# Website

The site at grachtenracer.retrodecomps.nl: progress, the function list with claims, and the scoreboard. FastAPI with SQLite, server-rendered pages, and small scripts: the chart tooltip, the number keys of the menu, the milestones, the map of all functions on the functions page (its data comes from `/api/map`), and the Play page around the game. The look is described in [DESIGN.md](DESIGN.md). The fonts are self-hosted; `tools/subset_fonts.py` makes them from the upstream files.

## Run it locally

```sh
cd web
uv venv && uv pip install -r requirements.txt -r requirements-dev.txt
.venv/bin/python -m pytest -q tests
GRACHTENWEB_DATA=/tmp/grachtenweb GRACHTENWEB_SECRET_KEY=dev GRACHTENWEB_INGEST_TOKEN=dev \
  .venv/bin/python -m grachtenweb serve --port 8000
```

To work on the milestone celebrations, run the simulator: the real pages on a made-up database, with a panel to reach each checkpoint, and a reload when a template, style or script changes. `http://127.0.0.1:8001/#celebrate` replays the latest checkpoint.

```sh
.venv/bin/python -m grachtenweb sim --port 8001
```

For the Play page, first build the browser version ([port/README.md](../port/README.md#build-for-a-browser)) and start the site or the simulator with `GRACHTENWEB_PLAY=../build/web/site`. The `Dockerfile` does both; the comment at its top has the command.

The site starts empty. To fill it, post a build's `progress.json` (from the `reccmp-report` artifact of a CI run) using the same script CI uses:

```sh
GITHUB_TOKEN=$(gh auth token) GITHUB_REPOSITORY=NL-Retro-Decomps/grachtenracer \
GITHUB_SHA=$(git rev-parse HEAD) PROGRESS_URL=http://localhost:8000/api/ingest PROGRESS_TOKEN=dev \
  python3 tools/publish_progress.py path/to/progress.json
```

Sign-in needs a GitHub OAuth App whose callback URL is `<base url>/auth/github/callback`. Without one, everything except claiming works.

## Settings

| Variable | Meaning |
|---|---|
| `GRACHTENWEB_DATA` | Data directory (default `/data`). The database is `db/grachten.sqlite3`, the backup snapshot `backup/grachten.sqlite3`. |
| `GRACHTENWEB_SECRET_KEY` | Signs session cookies. Without it, sign-ins end when the site restarts. |
| `GRACHTENWEB_INGEST_TOKEN` | Bearer token CI sends to `/api/ingest`. Empty turns the endpoint off. |
| `GITHUB_CLIENT_ID`, `GITHUB_CLIENT_SECRET` | The OAuth App for sign-in. Empty turns sign-in off. |
| `GRACHTENWEB_BASE_URL` | Public address, e.g. `https://grachtenracer.retrodecomps.nl`. Cookies are marked secure when it starts with https. |
| `GRACHTENWEB_ADMINS` | Comma-separated GitHub logins that may open `/admin`. |
| `GRACHTENWEB_REPO` | `owner/name` for links (default `NL-Retro-Decomps/grachtenracer`). |
| `GRACHTENWEB_PLAY` | Folder with the browser version of the game. Without it there is no Play page. The full image sets it. |
| `GRACHTENWEB_ENV` | `staging` shows a banner. |

## How progress arrives

Every build of `main` runs `tools/publish_progress.py`, which sends the commit, its pull request, the people to credit and `progress.json` to `/api/ingest`. The site compares each function with the previous build and awards points for first matches (see the scoreboard page for the rules). A commit it has seen before is ignored, so a re-run does no harm.

## Backups

`python -m grachtenweb snapshot` writes a consistent copy of the database to `backup/grachten.sqlite3`; the server's backup job runs it before each backup and saves only that folder. After a restore, the restore script writes a timestamp to `backup/.restored`. On its next start the site replaces its database with the snapshot once and remembers that timestamp, so later restarts keep newer data.

## Tests

`docker build --target test web` runs them the way CI does (`.github/workflows/web.yml`, on the project's own runner).
