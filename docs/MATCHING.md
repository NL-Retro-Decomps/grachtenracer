# Matching

A function matches when Visual C++ 6.0 compiles our C++ to exactly the same machine code as in the original `GrachtenRacer.exe`. Every function matches since 23 December 2026, so this page is now mostly for keeping it that way: a new name or a clearer piece of code in `src/` must still give the same bytes.

- New to this? [EXAMPLE.md](EXAMPLE.md) takes one function from disassembly to a match, and [LEARN.md](LEARN.md) lists videos and guides.
- [COMPILER.md](COMPILER.md) has the compiler, its flags, and what we learned about its output.
- [CONTRIBUTING.md](../CONTRIBUTING.md) has the steps from a branch to a merged pull request, and [CI.md](CI.md) what CI checks.
- The setup is in the [README](../README.md#setup).

## Build and compare

```sh
tools/check.sh                             # build + reccmp + overall progress
.venv/bin/python -I tools/build/build.py   # build/GrachtenRacer.exe + .pdb only
tools/reccmp.sh                            # score every annotated function
tools/reccmp.sh --verbose 0x0042f820       # diff one function
tools/reccmp.sh vtable                     # compare vtables
tools/reccmp.sh decomplint                 # check annotations
```

The exe is linked with `/FORCE:UNRESOLVED`, so that it can be compared while code is missing, and has no resources. `tools/add_resources.py` makes a copy you can play (see below).

## Helper scripts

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
- `tools/permute.py` tries the rewrites that COMPILER.md keeps finding (the order of two statements, parentheses, operand order, `a < b` against `b > a`, `x += y` against `x = x + y`, swapped `if`/`else` branches, `?:` against `if`/`else`, an early return against an `else`, a named temporary added or inlined, signed against unsigned, `it++` against `++it`, a declaration moved, a calculation split into steps, brackets round every argument of a call, a local copy against the global it came from, a loop limit in a local) on one function's body. Each candidate compiles its whole `.cpp` with the build's flags and is scored against the original. Better versions go to `build/permute/<addr>/` as a diff; `src/` is not changed. `--score` only scores the source as it is. It cannot change a loop's form, a header or another function (the inline budget), or pick another variable; when it runs out of rewrites it says so. Read every suggestion before you use it: a rewrite can change what the code does, and the result must still look like code a 2000 developer wrote. Confirm with `tools/check.sh`.
- Longer permuter runs can go through grind (`grind.toml`; the `grind` package from the grind-machine repository, `pip install` it into `.venv`): `grind run 0x0045e290 --hours 2` runs `tools/permute.py` here on a copy of `src/`, `tools/` and `data/` in `build/grind/`, and `grind submit 0x0045e290` queues it on the shared grind machine (`grind status`, `grind pull`, `grind cancel`; you need a token from a maintainer in `~/.config/grind/token`, and the queue is on https://grindmachine.retrodecomps.nl). Its results land in `build/grind/<name>/output-<score>-<n>/` with the same diff `permute.py` writes.
- The build generates the game's version of `<xtree>` (`std::set`/`std::map`) into `build/include/` from the toolchain's own header (`tools/build/stl_patch.py`). See [docs/COMPILER.md](COMPILER.md).

## Function inventory

`data/functions.csv` lists every function in the original exe (address, size, game or library, and an RTTI class hint such as `CPickUp::vtable+0x08`). It is generated by `tools/inventory.py` and is the denominator for progress: 6465 game functions, 704056 bytes. CRT/MFC library code (1613 functions) and EH unwind funclets are not counted.

Look up a function:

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
