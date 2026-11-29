# CI

Every pull request is built and compared against the original exe. The check
runs on the project's own server, because the VC6 compiler and `GrachtenRacer.exe`
are copyrighted and can't be downloaded in a hosted CI.

## What runs on your pull request

1. `tools/lint_sources.py` rejects inline assembly (`__asm`, `_emit`, `__declspec(naked)`) in `src/`. Pasting the original's machine code would score a 100% match without decompiling anything. If the original really used assembly somewhere, a maintainer can allow that line with `// ASM-ALLOWED: <reason>`.
2. The whole exe is built from `src/` with VC6 SP4 and compared function by function with reccmp. The build runs in a container without network access.
3. The result is compared with the latest build of `main`. **The check fails if any function got worse**, for example a function that was 100% and now isn't. Getting better never fails.
4. The PR gets a summary with the progress numbers.

After a merge to `main`, the same build updates the progress on the website.

## Waiting for approval

CI runs on the project's own server, so a maintainer reads the changes of every pull request from a fork before approving its CI run, and again after each new push. Until then the check shows as waiting for approval. That is normal, not a broken build.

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
