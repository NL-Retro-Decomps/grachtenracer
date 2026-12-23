# The port

Grachten Racer as a program for today's Windows and Linux, built from the source
in `src/`. The plan is in [docs/PLAN.md](../docs/PLAN.md).

**You can't play it yet.** The program reads `Media/GameInfo.iff` with the game's
own code, prints the championships, tracks and characters, and opens an empty
window.

You need your own copy of the game, installed. No game files are in this
repository.

## Build on Linux

You need CMake 3.24 or newer and a compiler for 32-bit programs. On Ubuntu:

```sh
sudo dpkg --add-architecture i386
sudo apt update
sudo apt install cmake g++-multilib pkg-config libx11-dev:i386 libxext-dev:i386 \
    libxcursor-dev:i386 libxi-dev:i386 libxfixes-dev:i386 libxrandr-dev:i386 libxss-dev:i386
```

Then, in this folder:

```sh
cmake --preset linux
cmake --build --preset linux -j 8
ctest --preset linux
../build/port/grachtenracer --game /path/to/the/installed/game
```

The first `cmake` downloads SDL 3.4.22 and checks its hash. The window needs a
Vulkan driver for 32-bit programs (on Ubuntu `mesa-vulkan-drivers:i386`, or the
32-bit package of your NVIDIA driver).

## Build on Windows

This has not been tried yet. The preset is for Visual Studio 2022:

```bat
cmake --preset windows
cmake --build --preset windows
ctest --preset windows
```

## Options

| Option | What it does |
|---|---|
| `--game FOLDER` | the installed game, the folder with `Media` in it; without it, the folder of the program |
| `--list` | print the tracks and characters, without a window |
| `--frames N` | close the window after N frames, for tests |

## How it is put together

The files in `src/` have to stay as they are for Visual C++ 6.0, so the port
doesn't change them to suit itself. The build copies `src/` to a folder of its
own and puts the files of `port/src/` on top. A file that can be used as it is
comes from `src/`; a file that can't has a version with the same name in
`port/src/`. Always edit the files in `src/` or `port/src/`, not the copies in
`build/`. `CMakeLists.txt` lists the `.cpp` files the port uses so far.

| Folder | What is in it |
|---|---|
| `src/` | our versions of files of the game |
| `compat/` | a small `CString` in place of MFC's |
| `compat/linux/` | the Windows types the code uses, for systems without `windows.h` |
| `platform/` | what the port does itself: finding the game's files |
| `tests/` | tests, with a small `GameInfo.iff` of our own |

Files with a version of their own, and why:

| File | Why |
|---|---|
| `game/gameinfo.h`, `game/gameinfo.cpp` | the original copies the layout of VC6's `std::vector`; here they are vectors |
| `game/gameinfoparams.cpp`, `game/gameinfoparamsopen.cpp` | the original changes the inside of VC6's `std::map` |
| `engine/memath.cpp` | the original needs the renderer; only the two functions that don't are here |
| `engine/meutil.cpp` | file names, and the log goes to the terminal |

The port is 32-bit for now, with the maths of the old x87 processor, like the
original. 64-bit comes later.
