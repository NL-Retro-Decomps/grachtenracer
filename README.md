# grachten-racer-re

A community decompilation of *Grachten Racer* (Davilex, 2000). The goal is a 100% matching C++ decompilation of `GrachtenRacer.exe`.

You need your own copy of the game. This repository does not contain any original game files.

See [docs/PLAN.md](docs/PLAN.md) for the plan and [docs/COMPILER.md](docs/COMPILER.md) for the toolchain and flags.

## Setup (Linux)

Requirements: Wine (32-bit), Python 3.10+, 7-Zip.

1. Put `GrachtenRacer.exe` from your own copy in `orig/` (SHA-1 `47095d93715433ebafb8e2f585716186d070ff32`).
2. Set up Visual C++ 6.0 Professional + SP4 in `toolchain/vs6sp4/` (see [docs/COMPILER.md](docs/COMPILER.md)).
3. Install reccmp:
   ```sh
   python3 -m venv .venv
   .venv/bin/pip install -r requirements.txt
   .venv/bin/reccmp-project detect --search-path orig
   ```

## Build and compare

```sh
.venv/bin/python -I tools/build/build.py   # build/GrachtenRacer.exe + .pdb
tools/reccmp.sh                            # score every annotated function
tools/reccmp.sh --verbose 0x0042f820       # diff one function
tools/reccmp.sh vtable                     # compare vtables
tools/reccmp.sh decomplint                 # check annotations
```

The recompiled exe does not run yet. It is linked with `/FORCE:UNRESOLVED` so that partly decompiled code can be compared.

## Annotations

Code in `src/` uses [reccmp annotations](https://github.com/isledecomp/reccmp/blob/master/docs/annotations.md) with the target `GRACHTEN`:

```cpp
// FUNCTION: GRACHTEN 0x0042f820
int CModule::UpdateMusic()
```

Use `STUB` for functions that have only a placeholder body, `SYNTHETIC` for compiler-generated functions, `LIBRARY` for CRT/MFC code, and `GLOBAL` / `VTABLE` for data. Unknown members are named `m_unk0x<offset>`, and unknown virtual functions `VTable0x<offset>`.
