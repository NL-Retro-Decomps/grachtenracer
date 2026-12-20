# CI

Every pull request is built and compared against the original exe. The check
runs on the project's own server, because the VC6 compiler and `GrachtenRacer.exe`
are copyrighted and can't be downloaded in a hosted CI.

## What runs on your pull request

The check runs on the server itself, so it never runs scripts from a pull request. The workflow, the tools and the build image always come from `main`. From a fork, CI takes only the files in `src/`: they are compiled, never run, inside a container without network access. Changes to anything else in a fork's pull request (tools, `docker/`, the workflows, the website) are not tested by CI; a maintainer tests them by hand or from a branch of this repository.

1. `tools/lint_sources.py` rejects inline assembly (`__asm`, `_emit`, `__declspec(naked)`) in `src/`, and the other ways to put bytes into the code by hand: section pragmas (`#pragma code_seg`, `#pragma section`), `__declspec(allocate)` and `#pragma comment(linker, ...)`. Pasting the original's machine code would score a 100% match without decompiling anything. It reads lines as the compiler does (a `\` at the end of a line joins the next one), refuses token pasting (`##`), and allows only C/C++ files in `src/`. If the original really used assembly somewhere, a maintainer adds that line to `tools/lint_allowed.txt`.
2. The whole exe is built from `src/` with VC6 SP4 and compared function by function with reccmp.
3. The result is compared with the latest build of `main`. **The check fails if any function got worse**, for example a function that was 100% and now isn't. Getting better never fails.
4. The PR gets a summary with the progress numbers.

After a merge to `main`, the same build updates the progress on the website.

## The merge queue

An approved pull request is not merged straight into `main`: a maintainer adds it to the merge queue. The queue builds `main` with the pull request merged in, together with any pull requests ahead of it, and merges only when that build passes. Two pull requests that each pass on their own can still break each other, for example when both define the same global; the queue catches that before it reaches `main`.

The queue build treats every pull request like one from a fork: the scripts come from `main`, and only `src/` is taken from the queued changes. If the queue build fails, the pull request leaves the queue and stays open, with the failed check to look at.


### What CI leaves out

- **Two runners.** Pull requests build on the runner labelled `grachten`; the merge queue and `main` build on the one labelled `grachten-main`. A busy day of pull requests doesn't hold up the queue, and `main` still has a single runner, so its builds reach the website in order.
- **No build for changes that can't change it.** A pull request that only touches the website, the docs or Markdown files gets the `build` check at once, without a build (`tools/ci_changes.py` decides).
- **No second build of `main`.** The queue entry's commit is the commit `main` moves to, so `main` takes the queue build's report and publishes it. It builds again only when the pull request changed the tools (the queue builds with `main`'s tools) or when there is no such report.
## What a pull request may change

A second check, `guard` (`.github/workflows/pr-guard.yml`), reads the list of changed files. A contributor's pull request may change only files in `src/` and `docs/COMPILER.md`, and may not delete or rename files. If a change outside `src/`, a deleted file or a moved file is really needed, ask a maintainer in the pull request. Maintainers are listed in the repository variable `MAINTAINERS`.

Removing a function that already matched fails the regression check above, so work that is on `main` can't be removed by accident.

## Automatic approval

For authors in the repository variable `AUTO_APPROVE_USERS`, the guard workflow approves the pull request itself once `guard` passes, and turns on auto-merge. It does this as the project's GitHub App (secrets `APPROVER_APP_CLIENT_ID` and `APPROVER_APP_KEY`); without them it approves nothing. The pull request then enters the merge queue as soon as the build passes, and the queue merges it. Every new push dismisses the approval, and the next run approves again. Pull requests from everyone else wait for a maintainer's review, and changes outside `src/` always need a code owner.

## Waiting for approval

A maintainer may have to start the check for a pull request from a fork, especially your first one. Until then it shows as waiting for approval. That is normal, not a broken build.

Changes outside `src/` (the build, the tools, the workflows, the website and the function list) are always reviewed by a maintainer: they can run code on the server or change how progress is counted. See `.github/CODEOWNERS`.

## Run the same check locally

You need the same inputs as CI: the toolchain in `toolchain/vs6sp4/` (see [COMPILER.md](COMPILER.md)) and your own copy of the exe in `orig/GrachtenRacer.exe`. Then:

```sh
docker/run.sh                                      # build + reccmp + progress, same as CI
DOCKER_NETWORK=none docker/run.sh tools/check.sh   # also without network, exactly as CI
TOOLCHAIN=/path/to/vs6sp4 ORIG=/path/to/orig docker/run.sh   # inputs somewhere else
```

The report ends up in `build/report.json` and `build/progress.json`. To see which functions changed between two runs, keep a copy of the old report and run:

```sh
python3 tools/regressions.py old/report.json build/report.json
```
