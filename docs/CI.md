# CI setup

CI cannot download the VC6 compiler or the original exe: both are copyrighted. So the workflow (`.github/workflows/build.yml`) runs on a **self-hosted runner** on the project VPS, which keeps both on disk. The Docker image (`docker/Dockerfile`) contains only free software (Wine, Python, reccmp). The toolchain and the original exe are mounted read-only when the container runs.

## What the workflow does

| Event | Steps |
|---|---|
| Pull request | Build + reccmp in the container (no network), compare with the latest successful `main` run, **fail on any regression**, and write a summary on the PR |
| Push to `main` | Build + reccmp, store `report.json` / `progress.json` as an artifact (the baseline for PRs), and POST `progress.json` to the website if `PROGRESS_URL` is set |

## Runner setup (once, on the VPS)

1. Create a user for the runner, e.g. `ghrunner`, and add it to the `docker` group.
2. Put the inputs in place, readable by that user:
   ```
   /srv/grachten/toolchain/vs6sp4/    # VC6 Pro + SP4, see COMPILER.md
   /srv/grachten/orig/GrachtenRacer.exe
   ```
3. Install the GitHub Actions runner (repository → Settings → Actions → Runners → New self-hosted runner) and give it the labels `self-hosted, linux, grachten`. Run it as a service.
4. Install `gh` and `python3` on the host (used for the baseline download and the summary).
5. Repository → Settings → Secrets and variables → Actions:
   - variable `GRACHTEN_TOOLCHAIN` = `/srv/grachten/toolchain/vs6sp4`
   - variable `GRACHTEN_ORIG` = `/srv/grachten/orig`
   - later, for the website: variable `PROGRESS_URL` and secret `PROGRESS_TOKEN`

## Security: read this before opening the repo

A pull request can change any file, including `tools/check.sh` and the workflow itself, and that code runs on the VPS. Someone could, for example, print the compiler's bytes to the job log, or try to attack the host.

What is already in place:
- The build runs in a container with **no network** (`DOCKER_NETWORK=none`), as your uid, with the toolchain and the original exe mounted **read-only**.
- The workflow token only has `contents: read` and `actions: read`.

What you must also do:
- Repository → Settings → Actions → General → **"Require approval for all outside collaborators"**. Read the diff of every PR from someone new before approving its CI run. Pay special attention to changes in `tools/`, `docker/` and `.github/`.
- Use a dedicated runner user with no other access on the VPS. Don't run the runner on the same user as the website or the database.
- Optional, stronger: an ephemeral runner (a fresh VM or container per job).

## Running the same build locally

```sh
docker/run.sh                     # same as CI: build + reccmp + progress
DOCKER_NETWORK=none docker/run.sh tools/check.sh
TOOLCHAIN=/path/to/vs6sp4 ORIG=/path/to/orig docker/run.sh
```
