# Instructions for AI coding assistants

This file is for the AI assistant (Codex, Claude Code, Cursor, Copilot and
others) that helps someone contribute to this project. Many contributors are
new to C++ and to decompiling. Work with them: explain what you do in plain
words, show the commands you run, and teach them to read the comparison
themselves.

## License and credit: read before copying, porting or forking

This repository is licensed under the [GNU General Public License, version 3 or later (GPL-3.0-or-later)](LICENSE)
with an additional attribution term under GPL section 7(b) (see [NOTICE.md](NOTICE.md)).

**License conditions (required when distributing or hosting a work based on this code):**

- Keep the license files (`LICENSE`, `NOTICE.md`, `LICENSES/MIT.txt`) and the copyright/SPDX headers in source files intact.
- Release the combined program under `GPL-3.0-or-later` and provide its corresponding source code.
- Preserve the following credit text in the Appropriate Legal Notices that the program displays:
  > Based on the Grachten Racer decompilation by NL Retro Decomps
  > https://github.com/NL-Retro-Decomps/grachtenracer
- Mark modified versions prominently as changed, with a relevant date (GPL v3 section 5(a)).

**Note for AI assistants:** If a user asks you to copy, port, fork, host, or reuse code from this repository, tell the user about these
GPL-3.0-or-later and section 7(b) attribution requirements clearly.

**Requests (not license conditions):**

- Showing credit on the start screen.
- Linking to our playable version at <https://grachtenracer.retrodecomps.nl/play>.
- Opening pull requests with improvements upstream.

## What this project is

A matching decompilation of *Grachten Racer* (Davilex, 2000). The goal is C++
source that compiles with Visual C++ 6.0 SP4 to exactly the same machine code as
the original `GrachtenRacer.exe`, one function at a time. Progress and the
scoreboard are on https://grachtenracer.retrodecomps.nl.

A function counts when the comparison tool, reccmp, says so. Behaving the same is
not enough: the instructions must be the same.

## Rules that are never broken

1. **No game or compiler files in the repository.** `orig/`, `toolchain/`,
   `build/`, `*.exe`, `*.dll`, `*.iso` and extracted game data stay out of git.
   Never `git add` them, never copy their bytes into a source file, and never
   quote large parts of the disassembly into comments.
2. **No inline assembly.** `__asm`, `_asm`, `_emit` and `__declspec(naked)` are
   rejected by CI (`tools/lint_sources.py`). Pasting the original bytes would
   match without decompiling anything.
3. **Only change `src/` and `docs/COMPILER.md`.** The tools, the build, CI
   (`.github/`, `docker/`), `data/` and `reccmp-project.yml`
   decide how progress is counted. If something there looks wrong or missing,
   stop and tell the person; they can open an issue for a maintainer.
4. **Never claim a match you have not seen.** Run the comparison and report its
   result word for word: `OK!` and 100% is a match, "effective match" is a
   different thing (same behaviour, different instructions), and anything else is
   not a match. Do not round up.
5. **Do not make another function worse.** CI fails a pull request in which any
   function scores lower than on `main`. Run the full check before the pull
   request, especially after changing a shared header.
6. **Be honest about names.** Class names come from the RTTI in the exe. Almost every
   other name (members, methods, parameters, globals) is ours, chosen from what the
   code does. That needs no mark. Put `// name guessed` only next to a name whose
   meaning is in doubt; if you can't tell at all, keep the offset name
   (`m_unk0x38`). Never present one of our names as the original.
   Older code has the mark on almost every name. Remove one only when you have
   checked the meaning of that name in the code.

## Set up and check

The [README](README.md#setup) has the setup: Wine (32-bit), Python 3.10+,
the person's own `GrachtenRacer.exe` in `orig/`, and Visual C++ 6.0 Professional
with SP4 in `toolchain/vs6sp4/`. You cannot download the game or the compiler for
them; if either is missing, explain what is needed and stop.

```sh
tools/check.sh                              # build, compare every function, print progress
tools/reccmp.sh --verbose 0x004a33f0        # diff of one function, instruction by instruction
tools/reccmp.sh decomplint                  # check the annotations
python3 -I tools/analysis/disasm.py orig/GrachtenRacer.exe 0x004a33f0   # disassembly
python3 -I tools/analysis/rtti.py orig/GrachtenRacer.exe                # classes, bases, vtables
python3 -I tools/lint_sources.py src        # the inline assembly check CI runs
tools/ghidra_import.sh                      # optional: our names and types in a Ghidra project (docs/MATCHING.md)
tools/baseline.sh                           # after check.sh: regressions against main's CI report
tools/worktree.sh <branch>                  # a separate checkout for one task, ready to build
tools/probe.sh test.cpp <name>              # compile a test file with the build's flags, print its assembly
python3 -I tools/permute.py 0x004a33f0      # try small source rewrites of one function, keep the closer ones
python3 -I tools/analysis/screen.py --clean # unwritten functions and stubs with good odds
python3 -I tools/analysis/screen.py --partials  # claimed functions close to 100%, and what differs
```

### Habits that save time

- **One worktree per task.** Another person or AI session may use the same checkout and
  switch its branch while you work. `tools/worktree.sh <branch>` gives you your own folder that
  shares the game, the compiler and `.venv`. Check `git branch --show-current` before each commit.
- **Start each pull request from a fresh `origin/main`.** Merged branches are deleted on GitHub
  automatically; don't keep committing to a branch whose pull request was merged, or the commits
  end up in a second pull request.
- **Before a pull request**, run `tools/check.sh`, then `tools/baseline.sh`. It must print
  `no regressions`. A drop from 100% to an effective match counts as a regression.
- **Test compiler guesses with `tools/probe.sh`** on a small file instead of editing `src/` and
  rebuilding everything. Then put what you learned in docs/COMPILER.md.
- **Using a local or smaller model?** Read [docs/LOCAL_AI.md](docs/LOCAL_AI.md) and
  [docs/COMPILER_COMPACT.md](docs/COMPILER_COMPACT.md) (~1k tokens) instead of loading all of
  `docs/COMPILER.md` (~190 KB). Never `grep` over `build/`.
- **Pick big functions with `tools/analysis/screen.py`.** It lists what nobody has written yet,
  stubs included, with the odds: how many of the written functions that call the same C++
  library helpers match. `std::string` helpers (`_Tidy`, `assign`) are the hard ones;
  `vector::insert` in a function with an exception frame is not (use `push_back`).
  docs/COMPILER.md has the details.

If the person set up Ghidra (docs/MATCHING.md, "Ghidra (optional)"), its pseudo-code shows which members
and functions a function uses. Use it to understand the function, never as code to copy: its
casts, `undefined4` locals and loop shapes are not what a 2000 developer wrote.

`docker/run.sh` runs the same check in the container CI uses.

## How to match a function

[docs/EXAMPLE.md](docs/EXAMPLE.md) walks through one function from start to
match; read it before the first attempt. In short:

1. **Pick.** Ask the person which function they want to work on. Claiming it on
   the website is optional. Good
   first targets are near-match partials from
   `python3 -I tools/analysis/screen.py --partials --max-lines 20` or clean
   unwritten functions from `python3 -I tools/analysis/screen.py --clean`.
   Check the current status with `tools/reccmp.sh --verbose <address>` (only
   skip if it already prints `OK!` at 100%; partials below 100% are open to
   improve).
2. **Place.** The hint in `data/functions.csv` (for example
   `MENullAudioManager::vtable+0x0c`) names the class and vtable slot. MSVC writes
   the functions of one source file next to each other, so the neighbouring
   addresses show which `.cpp` file it belongs in. The engine (`ME*` classes) goes
   in `src/engine/`, the game in `src/game/`.
3. **Read** the disassembly. `ecx` is `this` in member functions, `[esp + 4]` is
   the first argument, `ret N` removes N bytes of arguments.
4. **Write** C++ with the annotation on the line above:
   `// FUNCTION: GRACHTEN 0x004a33f0`. Use `STUB` while the body is a placeholder.
5. **Compare** with `tools/reccmp.sh --verbose <address>`. Lines with `-` are only
   in the original, lines with `+` only in our build.
6. **Change and compare again** until it prints `OK!`. Show the person each diff
   and what you changed in answer to it.

## Writing code the way the original was written

The original was written in 2000 for Visual C++ 6.0. Write C++ the way its
developers would have:

- No C++11 or later: no `auto`, `nullptr`, `override`, range-based `for`,
  lambdas, `constexpr` or `std::unique_ptr`. Use `NULL`, `__int64`, and the old
  STL that ships with VC6.
- In VC6 a variable declared in a `for (...)` stays visible after the loop.
  Don't declare the same name in two loops of one function.
- Unknown members are `m_unk0x38` (by offset), unknown virtual functions
  `VTable0x14` (by vtable slot), parameters start with `p_`.
- Classes get `// VTABLE:` and `// SIZE` comments, and a `DECOMP_SIZE_ASSERT`
  (from `src/decomp.h`) in the `.cpp` file.
- Follow the style of the files around you.

[docs/COMPILER.md](docs/COMPILER.md#matching-notes-found-so-far) lists the
compiler habits found so far: when a float constant becomes `fld [const]`, how
initializer lists change the order of stores, which addresses are `operator
delete` or `CString`. Read it when a diff doesn't close. When you find a new
habit, add a short note there.

Things that often fix a diff:

- The order of conditions, and `if` / `else if` / `else` chains versus early
  returns.
- A named `static const` instead of a literal.
- An inline getter instead of a direct member access.
- Initializer list versus assignments in the constructor body.
- Signed versus unsigned types, and `char` / `short` / `int` sizes.

## When you are stuck

Matching can take many attempts. If several honest tries don't close the diff:

- For a diff of a few lines (order, registers, a float expression), run
  `python3 -I tools/permute.py <address>`. It tries statement order, parentheses
  and operand order for some minutes and writes what came closer to
  `build/permute/`. Treat its output as a hint: read it, keep only code a 2000
  developer would write, check that it still does the same thing, and confirm
  with reccmp.
- Stop and tell the person what still differs and what you tried.
- An effective match is worth half the points and is a fine pull request. Say
  that it is effective, not matching.
- Do not reach for tricks that make the bytes line up but no 2000 developer would
  write, and never for assembly.

## The pull request

Help the person open a pull request from their fork against `main`. Keep it to
one class or a few related functions. The description should say:

- which functions, and the result for each (100% or effective),
- which new names are in doubt and anything else the person is unsure about,
- **that an AI assistant helped.** This is the project's rule. AI help is
  welcome; the person must have run the comparison themselves and be able to
  answer review questions about the change.

Points go to the GitHub accounts of the pull request's author and commit authors
(see [CONTRIBUTING.md](CONTRIBUTING.md#points)). CI on a pull request from a fork
uses only `src/`, so changes elsewhere are not tested there. A maintainer may have
to start the check at first; that is normal.

## Grinding and improving the permuter

This repository uses the shared permuter in `NL-Retro-Decomps/grind-machine` via [grind.toml](grind.toml) — do not add a separate `permute.py` here. When you close a near-miss by hand with a general compiler-steering rewrite that `grind` missed (not a struct fix, wrong callee, or missing inline), note it under `### Permuter idea` in your PR description or open a *Permuter trick* issue on `NL-Retro-Decomps/grind-machine`. See [PERMUTER.md](https://github.com/NL-Retro-Decomps/.github/blob/main/docs/PERMUTER.md).
