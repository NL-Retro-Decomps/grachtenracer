# CI setup

CI cannot download the VC6 compiler or the original exe: both are copyrighted. So the workflow (`.github/workflows/build.yml`) runs on a **self-hosted runner** on the project VPS, which keeps both on disk. The Docker image (`docker/Dockerfile`) contains only free software (Wine, Python, reccmp). The toolchain and the original exe are mounted read-only when the container runs.

## What the workflow does

| Event | Steps |
|---|---|
| Pull request | Build + reccmp in the container (no network), compare with the latest successful `main` run, **fail on any regression**, and write a summary on the PR |
| Push to `main` | Build + reccmp, store `report.json` / `progress.json` as an artifact (the baseline for PRs), and POST `progress.json` to the website if `PROGRESS_URL` is set |

## Runner setup

The runner is set up by the `grachten_runner` role in the infra repo (retrodecomps). It:
- creates the user `ghrunner`, which has no sudo and is not in the `docker` group;
- runs **rootless Docker** for that user, so a job can't get root on the host;
- installs the GitHub Actions runner as the `grachten-runner` service, registered on this repository with the label `grachten`. The org is on GitHub Free, which has no runner groups; a repository runner only takes this repository's jobs;
- creates `/srv/grachten/{toolchain,orig}`, readable only by `ghrunner`, and checks the exe's SHA-1.

By hand, once:
1. Upload the inputs:
   ```
   /srv/grachten/toolchain/vs6sp4/    # VC6 Pro + SP4, see COMPILER.md
   /srv/grachten/orig/GrachtenRacer.exe
   ```
2. Register the runner with a one-time token (valid for an hour):
   ```sh
   ansible-playbook sync.yml --tags grachten_runner \
     -e grachten_runner_token=$(gh api -X POST repos/NL-Retro-Decomps/grachtenracer/actions/runners/registration-token --jq .token)
   ```
3. Repository → Settings → Secrets and variables → Actions:
   - variable `GRACHTEN_TOOLCHAIN` = `/srv/grachten/toolchain/vs6sp4`
   - variable `GRACHTEN_ORIG` = `/srv/grachten/orig`
   - later, for the website: variable `PROGRESS_URL` and secret `PROGRESS_TOKEN`

## Security: read this before opening the repo

A pull request can change any file, including `tools/check.sh` and the workflow itself, and that code runs on the VPS. Someone could, for example, print the compiler's bytes to the job log, or try to attack the host.

What is already in place:
- The build runs in a container with **no network** (`DOCKER_NETWORK=none`), as your uid, with the toolchain and the original exe mounted **read-only**.
- The workflow token only has `contents: read` and `actions: read`.

- Workflow runs from PRs by **all external contributors** need approval (Settings → Actions → General). Read the diff of every PR before approving its CI run, especially changes in `tools/`, `docker/` and `.github/`.
- The default workflow token is read-only and can't approve PRs.
- The runner user has no other access on the VPS and uses rootless Docker.

Optional, stronger: an ephemeral runner (a fresh VM or container per job).

## Running the same build locally

```sh
docker/run.sh                     # same as CI: build + reccmp + progress
DOCKER_NETWORK=none docker/run.sh tools/check.sh
TOOLCHAIN=/path/to/vs6sp4 ORIG=/path/to/orig docker/run.sh
```
