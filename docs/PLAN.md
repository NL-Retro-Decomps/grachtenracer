# Grachten Racer decompilation: project plan

Status: updated 2026-11-29. The toolchain, the CI and the website are running; matching has started.

## 1. What we are working with

Facts taken from `Grachten_Racer.iso` (Davilex, October 2000):

| Item | Finding |
|---|---|
| Installer | `Setup.EXE`, a Wise installer (77 MB). It unpacks with a simple deflate+CRC32 scanner; no Windows needed. |
| Main binary | `GrachtenRacer.exe`, 1.34 MB, built 2000-10-13, image base `0x400000`, SHA-1 `47095d93715433ebafb8e2f585716186d070ff32` |
| `.text` size | `0xEA942` (about 940 KB of code, including statically linked MFC, CRT and STL) |
| Compiler | MSVC 6.0 (linker 6.0). The Rich header shows about 181 C++ objects built with C2 build 8799 (the game code) and older builds for library objects. The exact service pack has to be confirmed by compiling test functions. |
| Debug info | No PDB, but **RTTI is enabled**: 249 class names are in the binary, so we have the class names and vtables. |
| Runtime libraries | MFC and the C++ standard library are **statically linked**, so a large share of `.text` is library code that can be identified automatically. |
| Graphics, input, audio | DirectDraw/Direct3D (DX6/7 era), DirectInput, Aureal A3D, all loaded at runtime (not in the import table). Also `SoftDrv.dll` and `softdrv2.dll` (software rasterizer DLLs, both 2000 or earlier). |
| Engine | An in-house engine with the `ME` prefix (`MEWorld`, `MEModel`, `MED3D`, `MEAudioManager`, `MESplineNavigator`, `MEIFFOStream`...). The game layer uses the `C` prefix (`CRaceModule`, `CBoatControl`, `CRacerAIController`, `CLevelEditor`...). |
| Data | `Media/` tree: `.iff` (levels, paths, bounds, water), `.meo` (models), `Texturedb.dat/.idx`, `.wav`, MPEG-1 movies. Locations: Amsterdam, Venice, Goodstuff. |

**Why this target is a good fit:** the engine is a single small exe from one compiler, RTTI gives class names, and there is a shipped level editor (`CLevelEditor`). LEGO Island (isledecomp) worked under the same conditions: MSVC, Win32, DirectX, one exe, no symbols.

**Not yet known:**
- About 47 MB of the installer did not unpack as deflate streams (probably stored data). This needs checking before asset tooling.
- ~~The exact VC6 service pack and compiler flags.~~ Done: VC6 Pro SP4, `/O2 /GX /GR /MT`. See [COMPILER.md](COMPILER.md).
- Whether other releases exist (patches, a demo, other languages). A second build helps a lot with matching.

## 2. Strategy: 100% matching decompilation

The only goal for now: a **complete matching decompilation** of `GrachtenRacer.exe` in C++98, compiled with MSVC 6. A modern port is out of scope until this is finished.

Contributors write C++ that, when compiled with the original compiler, produces **byte-identical machine code** for each function.

Why matching:
- It gives an **objective score per function** (0-100% match). The scoreboard needs this. Without matching, nobody can check whether a contribution is correct.
- Reviewing gets cheaper: a 100% match is correct by definition, so review only covers naming and readability.
- The result is a verified source of truth for anything that comes later.

Rule: a function counts as "done" only when it is 100% matching. Functions that are logically equal but differ in register allocation or ordering are tracked as `effective`. They count toward progress, but they are listed separately so they can be finished later. The project is finished when every non-library function is at 100% and the rebuilt exe matches the original.

## 3. Tooling

| Need | Tool |
|---|---|
| Original compiler | **Confirmed: Visual C++ 6.0 Professional + SP4** (cl 12.00.8804, c1xx 12.00.8867, c2 12.00.8799 from the SP4 `msvcep.dll`). Our test objects get the same Rich header builds as the game (C++ 8799, C runtime 8797, linker 8034, MASM 7299). Runs under Wine from the gitignored `toolchain/vs6sp4/`, built from the VS6 Pro RTM ISO plus the SP4 CD (`tools/extract/mdf2iso.py`, `overlay.py`). The Docker image (`docker/`) has only Wine, Python and reccmp; the toolchain is mounted at run time. |
| Per-function compare | [reccmp](https://github.com/isledecomp/reccmp): you annotate functions with `// FUNCTION: GRACHTEN 0x00401000`, it recompiles the whole exe and scores each function against the original. It is made for this setup (MSVC, PE, no symbol splitting). |
| Interactive scratch | **decomp.me.** Its `msvc6.4` preset ("Microsoft Visual C/C++ 6.0 SP4") has the same `CL.EXE`, `C1XX.DLL` and `C2.DLL` as `toolchain/vs6sp4`, byte for byte (checked 2026-11-29), so the public site can be used and self-hosting is not needed for the compiler. Its package has the C, C++ and Windows headers but not MFC: a scratch that needs `CString` declares the parts it uses in the context. Contributors iterate in the browser and paste the result into a PR. |
| Disassembly | Ghidra, with a shared **Ghidra Server** on the VPS so names, types and vtables stay in sync. Import RTTI with a script (e.g. Ghidra's built-in RTTI analyzer for MSVC). |
| Library code | Identify MFC/CRT/STL functions with FLIRT/FID signatures built from the VC6 libs. Mark them `LIBRARY` so they are excluded from the score. |

## 4. Repository layout

```
grachtenracer/
  orig/            (gitignored) your own GrachtenRacer.exe, checked by SHA-1
  toolchain/       (gitignored) Visual C++ 6.0 + SP4
  build/           (gitignored) the rebuilt exe, the PDB and the reccmp reports
  src/
    engine/        ME* classes (MEAudioManager, ...)
    game/          C* classes (CPickUp, CModule, ...)
    library/       annotations for runtime library functions (CRT, MFC); not decompiled
    stubs/         a temporary WinMain so the partial exe links
    decomp.h       DECOMP_SIZE_ASSERT and placeholder types
  data/
    functions.csv  every function in the original exe: the denominator for progress
  tools/
    analysis/      PE, RTTI, disassembly and function tools
    build/         the VC6 build under Wine
    extract/       Wise installer and ISO extraction (from your CD to orig/)
    check.sh       build, compare and compute progress
    decompme_target.py   a function's target assembly for decomp.me
  tests/flags/     the test cases that confirmed the compiler flags
  docker/          the Wine and reccmp build image (no Microsoft files)
  web/             the website (FastAPI, SQLite)
  docs/            the plan, CI, the compiler notes, the worked example, decomp.me, learning
  .github/workflows/
    build.yml      build + reccmp on every pull request and on main
    web.yml        the website's tests
```

Build mode: **whole-program recompile** (like isledecomp). `src/` is compiled and linked into one exe with a PDB, with `/FORCE:UNRESOLVED` so partial code links. reccmp compares each annotated function. The total to compare against comes from the function inventory (`data/functions.csv`), not from stubs, so no one has to write thousands of placeholder functions. The rebuilt exe will run once enough of the game is decompiled.

## 5. Collaboration website (VPS)

Parts:

1. **Progress page**: overall % of game code matched (bytes and functions), split by `engine/` and `game/`, with a progress-over-time chart. CI produces the data: on every merge to `main`, a GitHub Action runs reccmp and posts the JSON to the site.
2. **Scoreboard**: points per matched function, credited to the GitHub author of the PR that took it to 100%. Weight by function size (bytes), so one 2 KB function counts for more than one getter. Tiny functions also count toward a "functions matched" count.
3. **Function browser**: a list of every function (address, size, class, status, current % and who is working on it). Filter by "small and unclaimed" so newcomers can start easily.
4. **Claim system**: a contributor claims a function for 7 days (log in with GitHub OAuth). This avoids duplicate work. Claims expire on their own.
5. **decomp.me link**: one click from a function to a decomp.me scratch with the target asm and current context headers already loaded. Not built: [DECOMPME.md](DECOMPME.md) and `tools/decompme_target.py` cover this for now.
6. **Docs**: how to set up, how to get the binary from your own CD, coding and naming rules.

Built (2026-11-29) at [grachtenracer.retrodecomps.nl](https://grachtenracer.retrodecomps.nl), in `web/`: FastAPI with SQLite, server-rendered pages, GitHub OAuth, behind nginx with TLS. Parts 1 to 4 and 6 are live; part 5 (the decomp.me link) is not built yet. The hub at retrodecomps.nl links it with the other Dutch decomp projects. Keep the site **read-only with respect to the repo**: GitHub PRs stay the only way code gets in, and the site just reads CI results. This keeps review in one place and makes the scoreboard hard to cheat.

Anti-gaming rules: points only for merged PRs; a function's points go only to the PR that first takes it to 100%; trivial functions (< 8 bytes, thunks) score 0 or a minimum.

## 6. Legal and distribution

- Never commit or host the ISO, exe, DLLs or `Media/`. Contributors use their own copy; the build checks the SHA-1.
- The repo contains only original code that we wrote, plus tools. This follows the standard decomp model (isledecomp, the N64 decomps).
- Davilex no longer exists, but the copyright likely still belongs to someone (a curator or successor). Find out who before any public announcement. Do not use Davilex or game logos on the website beyond describing the project. One exception, decided by the owner on 2026-11-29: the box cover, small, in the website's title band and at the top of the README, credited to Davilex.
- License for our code: MIT, held by the contributors (decided 2026-11-29, the same for every NL-Retro-Decomps repository). It does not cover the game, the box cover or the fonts.
- Rights: decided 2026-11-29 not to ask Visma/Davilex for permission in advance, but to be easy to reach. A rights holder opens a GitHub issue; we take the repository and the site private while we talk and follow a reasonable request. The site and README make no legal claims, only state the facts (no game files, own copy, not affiliated). Background: Davilex Software B.V. still exists (bought by Visma in 2017); the games division was sold off in the early 2000s, and it is not known who holds the game rights now.

## 7. Milestones

| # | Milestone | Done when |
|---|---|---|
| M0 | Bootstrap | Repo, extractor script, Ghidra project with RTTI and vtables imported, library functions marked (done except Ghidra: the RTTI, the inventory and the library split come from our own tools in `tools/analysis/`) |
| M1 | Toolchain | VC6 in Docker builds the exe in CI, and the service pack and flags are confirmed by matching small functions by hand (done: the self-hosted runner builds every PR, see CI.md) |
| M2 | Inventory and scoring | Every function is listed with its size in `data/functions.csv` (done: 6467 game functions, 702093 bytes). reccmp scores every annotated function and `tools/progress.py` computes byte-weighted progress (done) |
| M3 | Website v1 | Progress page and scoreboard fed by CI. GitHub login and claims (done) |
| M4 | Open to contributors | CONTRIBUTING.md, decomp.me instance, a list of starter functions, public announcement (CONTRIBUTING.md, the worked example, AGENTS.md and the starter list are done; decomp.me works with the public site; the announcement is next) |
| M5 | Engine core | `ME*` math, IFF streams, world and model at 100% |
| M6 | File format docs | `.iff`, `.meo` and `Texturedb` documented, with Python readers |
| M7 | Game code | Every game function is at 100% |
| M8 | Complete | No `effective` functions left. The rebuilt exe is byte-identical to the original (apart from the timestamp and checksum) |

M0 to M2 are solo work. Start inviting people once M3 is up; with an empty scoreboard and no build, contributors leave quickly.

## 8. Next concrete steps

1. Announce the project (M4).
2. Match the `ME*` engine core (M5): math, IFF streams, world and model.
3. Give the extractor real file names from the Wise script, and find out what the 47 MB of the installer that did not unpack holds. Both matter only for the file format work (M6).

## 9. Decisions still open

- Are `SoftDrv.dll` and `softdrv2.dll` in scope? Recommendation: not until the exe is done.
- Is the level editor (`CLevelEditor`) a priority? It is a strong pull for modders.

Decided: the project is "Grachten Racer decomp" at grachtenracer.retrodecomps.nl, under the GitHub organisation NL-Retro-Decomps.

## 10. Out of scope (for now)

A modern port to another language or platform layer (for example SDL3 with a modern renderer). We come back to this after M8.
