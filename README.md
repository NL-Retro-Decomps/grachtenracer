<div align="center">

# Grachten Racer

**A 100% matching decompilation and modern cross-platform port of *Grachten Racer* (Davilex, 2000).**

[![Build and compare](https://github.com/NL-Retro-Decomps/grachtenracer/actions/workflows/build.yml/badge.svg)](https://github.com/NL-Retro-Decomps/grachtenracer/actions/workflows/build.yml)
[![Port CI](https://github.com/NL-Retro-Decomps/grachtenracer/actions/workflows/port.yml/badge.svg)](https://github.com/NL-Retro-Decomps/grachtenracer/actions/workflows/port.yml)
[![Play in Browser](https://img.shields.io/badge/Play-In%20Browser-007ec6?logo=webassembly&logoColor=white)](https://grachtenracer.retrodecomps.nl/play)
[![Progress](https://img.shields.io/badge/Matching-100%25%20(6465%2F6465)-brightgreen)](https://grachtenracer.retrodecomps.nl/functions)
[![License: GPL v3+](https://img.shields.io/badge/License-GPLv3%2B-blue.svg)](LICENSE)

<!-- status -->
| Matching | Port | Progress |
|---|---|---|
| 6465 of 6465 functions (100%) | [Play in the browser](https://grachtenracer.retrodecomps.nl/play) | [All functions](https://grachtenracer.retrodecomps.nl/functions) |
<!-- /status -->

<img src="docs/media/cover.jpg" width="260" height="260" alt="Box cover of Grachten Racer">

</div>

> [!IMPORTANT]
> **The game is not included.** You need your own copy of *Grachten Racer*. The only game artwork here is the box cover: Davilex's artwork, shown to identify the game.

A community decompilation of *Grachten Racer* (Davilex, 2000): the C++ of `GrachtenRacer.exe`, which compiles to the exact same machine code as the original, function by function. A port of that source runs the game natively on today's Windows and Linux, and right in the browser via WebAssembly.

https://github.com/user-attachments/assets/c5147448-6a5f-4e31-b687-ada2d2a5e3b5

## Highlights

| Feature | Details |
|---|---|
| 🎯 **100% Matching Decomp** | All 6,465 functions compile byte-for-byte with VC6 SP4, verified by `reccmp` |
| 🌐 **Play in the Browser** | WebAssembly build at [grachtenracer.retrodecomps.nl/play](https://grachtenracer.retrodecomps.nl/play) — drop in your CD, `Setup.EXE`, or install folder |
| 🖥️ **Native Linux & Windows** | Modern `SDL_GPU` renderer and custom audio mixer built directly from `src/` |
| ✨ **Original & Enhanced Modes** | Press `F5` in-game to toggle between 2000 visuals and extended draw distance, fog, and smooth edges |
| 🎮 **Gamepad Support** | Plug-and-play controller support alongside keyboard and original joystick modes |

## Play

**In the browser:** play at <https://grachtenracer.retrodecomps.nl/play> with your own copy of the game (the installed folder, `Setup.EXE` from the CD, or a CD image).

**On Linux:** point the launcher at the folder where the game is installed (the one containing `Media`):

```sh
port/play.sh <game folder>
port/play.sh <game folder> --track 1 --character 1     # jump straight into a race
```

It builds the port on the first run (requires CMake and a 32-bit compiler). See [port/README.md](port/README.md) for required packages, controls, gamepad options, and Windows/browser build instructions.

## How it works

One shared C++ codebase (`src/`) powers both the byte-exact 2000 build and the modern cross-platform ports:

```mermaid
flowchart LR
    SRC["src/ (C++ Source)"]

    subgraph Matching["Matching Decompilation"]
        VC6["Visual C++ 6.0 SP4 (Wine)"]
        CMP["reccmp vs orig/GrachtenRacer.exe"]
        SCORE["100% Byte-Exact Match"]
        VC6 --> CMP --> SCORE
    end

    subgraph Port["Modern Port (port/ + SDL_GPU)"]
        LIN["Linux (Native)"]
        WIN["Windows (Native)"]
        WEB["Browser (Emscripten / Wasm)"]
    end

    SRC --> VC6
    SRC --> LIN
    SRC --> WIN
    SRC --> WEB
```

## Matching decompilation

Every function of the game compiles to the original's exact bytes with the compiler of 2000: Visual C++ 6.0 with Service Pack 4. [reccmp](https://github.com/isledecomp/reccmp) compares them, and CI rejects a change that makes one worse. The [website](https://grachtenracer.retrodecomps.nl) has every function and the scoreboard of the people who matched them.

```sh
tools/check.sh                             # build, compare every function, print the progress
tools/reccmp.sh --verbose 0x0042f820       # diff one function
```

[docs/MATCHING.md](docs/MATCHING.md) describes the workflow, the other scripts and the annotations in the source, and [docs/COMPILER.md](docs/COMPILER.md) the compiler and its flags.

<details>
<summary><strong>Setup & Docker instructions (for building the matching decompilation)</strong></summary>

For the port you only need what [port/README.md](port/README.md#build-on-linux) lists. To build and compare the original program you need Wine (32-bit), Python 3.10+ and 7-Zip on Linux, and the game and the compiler, which are both still under copyright. Copies are preserved on archive.org and abandonware sites.

- **The game.** Any boxed Grachten Racer CD, for example second hand on Marktplaats or eBay. After installing, check `GrachtenRacer.exe` against the SHA-1 in the setup below: that tells you it's the version we decompile.
- **The compiler.** Visual C++ 6.0 **Professional or Enterprise**, on its own or as part of Visual Studio 6.0 Professional or Enterprise, also second hand. The Standard edition has no optimizer and can't match. You also need **Service Pack 4**: the release version and SP5 give different code. [docs/COMPILER.md](docs/COMPILER.md) has the exact versions.
- **No compiler?** You can still match functions on decomp.me, which has the same compiler in the browser: see [docs/DECOMPME.md](docs/DECOMPME.md).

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

`tools/setup.sh` says what is still missing, and checks that your version of the game is ours. [docs/CI.md](docs/CI.md) describes how CI does this.

### Docker

The same build runs in a container (Wine, Python and reccmp; no Microsoft files inside):

```sh
docker/run.sh        # mounts toolchain/vs6sp4 and orig/ read-only, runs tools/check.sh
```

</details>

## Layout

| Path | Contents |
|---|---|
| `src/` | The matching decompilation: `engine/` has the `ME...` classes, `game/` the game itself |
| `port/` | The port to Windows, Linux and the browser; [port/README.md](port/README.md) is its manual |
| `tools/` | Setup, build, comparison, disassembly and the permuter |
| `data/` | The list of all functions |
| `docs/` | [The plan](docs/PLAN.md), [matching](docs/MATCHING.md), [the compiler](docs/COMPILER.md), [a worked example](docs/EXAMPLE.md), [guides to learn from](docs/LEARN.md) and [CI](docs/CI.md) |
| `docker/` | The container that CI builds in |
| `tests/` | Tests of the compiler's flags |

The website with the progress and the scoreboard is in [decomp-web](https://github.com/NL-Retro-Decomps/decomp-web), shared by our decomp projects.

## Contributing

All functions match, so the work is now the port and clearer names in the source. [docs/PLAN.md](docs/PLAN.md) has the plan, and [CONTRIBUTING.md](CONTRIBUTING.md) says how to help.

<details>
<summary><strong>Credits & Acknowledgements</strong></summary>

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

</details>

## License

The code we wrote (the C++ in `src/`, the port and the tools) is under the [GNU General Public License, version 3 or later (GPL-3.0-or-later)](LICENSE), held by the contributors, with an additional attribution term under GPL section 7(b) (see [NOTICE.md](NOTICE.md)). Any work containing this material must preserve the credit text ("Based on the Grachten Racer decompilation by NL Retro Decomps / https://github.com/NL-Retro-Decomps/grachtenracer") in its Appropriate Legal Notices. New contributions come in under GPL-3.0-or-later with this term.

Earlier versions published under the MIT License retain their notice in [LICENSES/MIT.txt](LICENSES/MIT.txt). Third-party code (such as `port/third_party/pl_mpeg` under MIT) keeps its own license. The license does not cover:

- the game itself and the box cover, which remain Davilex's.

This is a fan project to preserve and understand the game. It is not affiliated with Davilex or its successors.
