# The port

Grachten Racer as a program for today's Windows and Linux, built from the source
in `src/`. The plan is in [docs/PLAN.md](../docs/PLAN.md).

**You can't play it yet.** The program reads `Media/GameInfo.iff` with the game's
own code, prints the championships, tracks and characters, and shows their
boats: the left and right arrow keys go to the next one, Escape stops. The
original code loads the models and textures and lights them; a new renderer
draws them with SDL_GPU.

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

You need Visual Studio 2022 with C++, and CMake (it comes with Visual Studio).
In a "Developer Command Prompt", in this folder:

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
| `--boat N` | start with this boat, 1 to 10 |
| `--frames N` | close the window after N frames, for tests |
| `--screenshot FILE` | with `--frames`: save the last picture as a `.bmp` file |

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
| `compat/` | what the code expects of its old compiler and MFC: `CString`, `CFile`, and in `vc6.h` the containers of VC6, which every file of the game gets |
| `compat/linux/` | the Windows types the code uses, for systems without `windows.h` |
| `platform/` | what the port does itself: finding the game's files, and the renderer (`mesdlgpu.cpp`) with its shaders |
| `tests/` | tests, with a small `GameInfo.iff` of our own |

Files with a version of their own, and why:

| File | Why |
|---|---|
| `decomp.h` | without the checks of the class sizes: today's maps and streams have other sizes |
| `engine/meround.h` | the one piece of assembly in the game, in C++ |
| `engine/metexture.cpp` | without the textures of the original renderers |
| `library/*.h` | the original imitates a newer standard library than VC6 had; here they are today's headers |
| `engine/meutil.cpp` | file names, and the log goes to the terminal |

`compat/standins.cpp` has a few small functions whose own file can't come in yet,
because the rest of it needs the whole game.

The shaders are in `platform/shaders/`. `compile.sh` there turns them into
`shaders.h` with `glslangValidator`; only somebody who changes a shader needs it.

The port is 32-bit for now, with the maths of the old x87 processor, like the
original. 64-bit comes later.
