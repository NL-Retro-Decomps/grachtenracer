# Grachten Racer decomp

<p align="center"><img src="web/grachtenweb/static/cover.jpg" width="300" height="300" alt="Box cover of Grachten Racer"></p>

A community decompilation of *Grachten Racer* (Davilex, 2000). The goal is a 100% matching C++ decompilation of `GrachtenRacer.exe`.

You need your own copy of the game. This repository does not contain any original game files. The only game artwork in it is the box cover above: Davilex's artwork, shown to identify the game.

To help, start with [CONTRIBUTING.md](CONTRIBUTING.md); [issue #22](https://github.com/NL-Retro-Decomps/grachtenracer/issues/22) has easy first functions. See [docs/PLAN.md](docs/PLAN.md) for the plan and [docs/COMPILER.md](docs/COMPILER.md) for the toolchain and flags.

## Getting the game and the compiler

Neither is in this repository: the game and the compiler are still under copyright, even though they are no longer sold. Copies are preserved on archive.org and abandonware sites. We name them but don't link to downloads, with one exception: the page of the coming browser version will link to the CD on archive.org (see [docs/PLAN.md](docs/PLAN.md#the-browser-version)).

- **The game.** Any boxed Grachten Racer CD, for example second hand on Marktplaats or eBay. After installing, check `GrachtenRacer.exe` against the SHA-1 in the setup below: that tells you it's the version we decompile.
- **The compiler.** Visual C++ 6.0 **Professional or Enterprise**, on its own or as part of Visual Studio 6.0 Professional or Enterprise, also second hand. The Standard edition has no optimizer and can't match. You also need **Service Pack 4**: the release version and SP5 give different code. [docs/COMPILER.md](docs/COMPILER.md) has the exact versions.
- **No compiler?** You can still match functions on decomp.me, which has the same compiler in the browser: see [docs/DECOMPME.md](docs/DECOMPME.md).

## Setup (Linux)

Requirements: Wine (32-bit), Python 3.10+, 7-Zip.

1. Put `GrachtenRacer.exe` from your own copy in `orig/` (SHA-1 `47095d93715433ebafb8e2f585716186d070ff32`).
   No installed game? `python3 -I tools/extract/wise_extract.py Setup.EXE ../game` unpacks the `Setup.EXE` from your CD into a new folder, exe included, without running it. Choose a folder outside the repository.
2. Set up Visual C++ 6.0 Professional + SP4 in `toolchain/vs6sp4/` (see [docs/COMPILER.md](docs/COMPILER.md)).
3. Install reccmp:
   ```sh
   python3 -m venv .venv
   .venv/bin/pip install -r requirements.txt
   .venv/bin/reccmp-project detect --search-path orig
   ```
   `requirements.txt` pins reccmp to a commit of our fork, and the pin moves when the fork
   gets a fix (for example #557, calls to folded copies). After a `git pull` that changes
   `requirements.txt`, reinstall it, or your scores differ from CI's: a plain
   `pip install -r requirements.txt` keeps the old commit, because the version number stays
   the same.
   ```sh
   .venv/bin/pip install --force-reinstall --no-deps -r requirements.txt
   ```

## Docker

The same build runs in a container (Wine, Python and reccmp; no Microsoft files inside):

```sh
docker/run.sh        # mounts toolchain/vs6sp4 and orig/ read-only, runs tools/check.sh
```

CI uses this on a self-hosted runner. See [docs/CI.md](docs/CI.md).

## Build and compare

```sh
tools/check.sh                             # build + reccmp + overall progress
.venv/bin/python -I tools/build/build.py   # build/GrachtenRacer.exe + .pdb only
tools/reccmp.sh                            # score every annotated function
tools/reccmp.sh --verbose 0x0042f820       # diff one function
tools/reccmp.sh vtable                     # compare vtables
tools/reccmp.sh decomplint                 # check annotations
```

The recompiled exe does not run yet. It is linked with `/FORCE:UNRESOLVED` so that partly decompiled code can be compared.

### Helper scripts

```sh
tools/baseline.sh                          # compare your build with main's, as CI does (needs gh)
tools/worktree.sh my-branch                # a second checkout on its own branch, ready to build
tools/probe.sh test.cpp Walk               # compile a test file with the build's flags, print Walk's assembly
python3 -I tools/analysis/screen.py --clean  # unwritten functions and stubs with good odds, largest first
python3 -I tools/analysis/screen.py --partials  # claimed functions close to 100%, with what still differs
python3 -I tools/permute.py 0x0045e290      # try small rewrites of one function's source for 10 minutes
python3 -I tools/regressions.py OLD.json NEW.json  # what CI's regression check runs
```

- `tools/baseline.sh` downloads the report of main's newest CI build and runs `tools/regressions.py` against your `build/report.json` (run `tools/check.sh` first). A function that drops from 100% to an effective match counts as a regression.
- `tools/worktree.sh` makes a git worktree that shares this checkout's `orig/`, `toolchain/` and `.venv` through links. Use one per task, so that two people or AI sessions never switch branches under each other. Remove it with `git worktree remove <path>`.
- `tools/probe.sh` writes the full listing to `build/probe/`. Add `--engine` for the engine's flags, or `-- /Ob2` for extra compiler options. It is the quick way to test a guess about the compiler before changing `src/`.
- `tools/add_resources.py` makes a copy of our build that you can play, `build/play/GrachtenRacer.exe` (run `tools/check.sh` first). It adds the dialogs, icons and other resources from your own `orig/GrachtenRacer.exe`. Put the copy in a copy of your installed game, in place of its `GrachtenRacer.exe`; the game needs its `Media` folder there. Never commit or share the file: it contains game data.
- `tools/analysis/screen.py` lists the functions nobody has written yet, stubs included, with the odds of a match: how many written functions that call the same C++ library helpers match. It also counts the unwritten functions each one calls. With `--partials` it lists the claimed functions below 100% instead, fewest differing lines first, and says what the diff consists of (`names`, `order`, `stack`, `fpu`, `padding`, `code`). Its docstring explains the tags.
- `tools/permute.py` tries the rewrites that docs/COMPILER.md keeps finding (the order of two statements, parentheses, operand order, `a < b` against `b > a`, `x += y` against `x = x + y`, swapped `if`/`else` branches, `?:` against `if`/`else`, an early return against an `else`, a named temporary added or inlined, signed against unsigned, `it++` against `++it`, a declaration moved) on one function's body. Each candidate compiles its whole `.cpp` with the build's flags and is scored against the original. Better versions go to `build/permute/<addr>/` as a diff; `src/` is not changed. `--score` only scores the source as it is. It cannot change a loop's form, a header or another function (the inline budget), or pick another variable; when it runs out of rewrites it says so. Read every suggestion before you use it: a rewrite can change what the code does, and the result must still look like code a 2000 developer wrote. Confirm with `tools/check.sh`.
- Longer permuter runs can go through grind (`grind.toml`; the `grind` package from the grind-machine repository, `pip install` it into `.venv`): `grind run 0x0045e290 --hours 2` runs `tools/permute.py` here on a copy of `src/`, `tools/` and `data/` in `build/grind/`, and `grind submit 0x0045e290` queues it on the shared grind machine (`grind status`, `grind pull`, `grind cancel`; you need a token from a maintainer in `~/.config/grind/token`, and the queue is on https://grindmachine.retrodecomps.nl). Its results land in `build/grind/<name>/output-<score>-<n>/` with the same diff `permute.py` writes.
- The build generates the game's version of `<xtree>` (`std::set`/`std::map`) into `build/include/` from the toolchain's own header (`tools/build/stl_patch.py`). See [docs/COMPILER.md](docs/COMPILER.md).

## Ghidra (optional)

[Ghidra](https://ghidra-sre.org)'s pseudo-code is easier to read than the disassembly once it knows our names. reccmp can load every class, member, vtable and function name of the decomp into a Ghidra project of the original exe:

```sh
export GHIDRA_INSTALL_DIR=~/ghidra_12.1.4_PUBLIC   # Ghidra 11+, with the JDK it asks for
tools/check.sh                                      # the import reads build/GrachtenRacer.pdb
tools/ghidra_import.sh                              # first run: analyses the exe into ghidra/grachten.gpr
```

Open `ghidra/grachten.gpr` in Ghidra, or point an AI assistant at it with [pyghidra-mcp](https://github.com/clearbluejar/pyghidra-mcp). Run `tools/check.sh` and `tools/ghidra_import.sh` again after pulling main. Close the project first: Ghidra opens a project in one program at a time. The project contains the original exe, so it stays on your machine (`ghidra/`, `*.gpr` and `*.rep/` are ignored by git). The pseudo-code helps you see what a function does; it is not the source. Write the C++ the way the original developers would have, and let reccmp decide.

Where the pseudo-code misleads, check the disassembly (`tools/analysis/disasm.py`):

- **Parameter types.** When the original reuses a parameter's stack slot for a local (a float written into the slot of a pointer, say), Ghidra may give the parameter that local's type. Our declaration in `src/` is the better guide.
- **Calls through unknown members.** A virtual call through a member we haven't typed yet (still `m_unk0x0c[0x14]` bytes) can show up as a wrong chain of fields. The `mov`/`call [reg + slot]` lines show which object and which vtable slot it really is.
- **Temporaries and stack slots.** Ghidra merges variables that share a slot, so one `local_54` can be two different things in the source, and it cannot tell a temporary from a named local. That difference changes the frame size and the slots; only the reccmp diff shows it.

## Function inventory

`data/functions.csv` lists every function in the original exe (address, size, game or library, and an RTTI class hint such as `CPickUp::vtable+0x08`). It is generated by `tools/inventory.py` and is the denominator for progress: 6465 game functions, 704056 bytes. CRT/MFC library code (1613 functions) and EH unwind funclets are not counted.

Pick a function to work on:

```sh
grep '|game|CPickUp' data/functions.csv          # functions of one class
awk -F'|' '$3=="game" && $2<40' data/functions.csv | head   # small ones
python3 -I tools/analysis/disasm.py orig/GrachtenRacer.exe 0x00427f40
```

## Annotations

Code in `src/` uses [reccmp annotations](https://github.com/isledecomp/reccmp/blob/master/docs/annotations.md) with the target `GRACHTEN`:

```cpp
// FUNCTION: GRACHTEN 0x0042f820
int CModule::UpdateMusic()
```

Use `STUB` for functions that have only a placeholder body, `SYNTHETIC` for compiler-generated functions, `LIBRARY` for CRT/MFC code, and `GLOBAL` / `VTABLE` for data. Unknown members are named `m_unk0x<offset>`, and unknown virtual functions `VTable0x<offset>`.

## Credits and sources

This project builds on the work of others:

- **[isledecomp](https://github.com/isledecomp/isle)**, the LEGO Island decomp, showed how a matching decomp of a Visual C++ game on Windows works. We copied its approach: recompile the whole exe and compare it function by function. Our annotations and naming conventions (`m_unk0x..`, `VTable0x..`) come from it too.
- **[reccmp](https://github.com/isledecomp/reccmp)**, from the isledecomp team, compares our build with the original and scores every function. We run a [fork](https://github.com/NL-Retro-Decomps/reccmp) with a few patches. `reccmp-ghidra-import` loads our names and types into Ghidra.
- **[SMSG-decomp](https://github.com/SMSG-decomp)**: [MSVC6-decomp](https://github.com/SMSG-decomp/MSVC6-decomp) and [MSVC6-tooling](https://github.com/SMSG-decomp/MSVC6-tooling) document how Visual C++ 6.0 inlines code, allocates registers and orders floats. Several notes in [docs/COMPILER.md](docs/COMPILER.md) come from them, including how much inlining C2 allows per function.
- **[decomp.me](https://decomp.me)** has the same VC6 SP4 compiler (`msvc6.4`) for scratches in the browser ([docs/DECOMPME.md](docs/DECOMPME.md)).
- **[decomp-permuter](https://github.com/simonlindholm/decomp-permuter)** gave the idea for `tools/permute.py`, which prints its status line in the same format.
- **[f3decomp.com](https://f3decomp.com)** gave us the idea for the website, with progress and a contributor scoreboard.
- **[Ghidra](https://ghidra-sre.org)** (NSA) for disassembly and pseudo-code, and **[pyghidra-mcp](https://github.com/clearbluejar/pyghidra-mcp)** to let AI assistants read the Ghidra project.
- **[Capstone](https://www.capstone-engine.org)** disassembles the exe in `tools/analysis/`.
- **[Wine](https://www.winehq.org)** runs the 2000 compiler on Linux.
- The website runs on **[FastAPI](https://fastapi.tiangolo.com)**, **[Jinja](https://jinja.palletsprojects.com)** and **[uvicorn](https://github.com/encode/uvicorn)**, with the fonts **[Barlow](https://github.com/jpt/barlow)** and **[Bungee](https://github.com/djrrb/Bungee)**.
- The guides, videos and references in [docs/LEARN.md](docs/LEARN.md), by MattKC, Decomp Academy, decmp.dev, the Animal Crossing decomp, Low Level, Hack@UCF, the University of Virginia, Microsoft, Wikibooks, nora.codes and the Decompilation Wiki.

## License

The code we wrote (the C++ in `src/`, the tools and the website) is under the [MIT license](LICENSE), held by the contributors. It does not cover:

- the game itself and the box cover, which remain Davilex's;
- the fonts in `web/grachtenweb/static/fonts/`, which keep their SIL Open Font License (the license texts are next to them).

This is a fan project to preserve and understand the game. It is not affiliated with Davilex or its successors.
