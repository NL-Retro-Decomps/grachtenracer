# The port

Grachten Racer as a program for today's Windows and Linux, built from the source
in `src/`. The plan is in [docs/PLAN.md](../docs/PLAN.md).

**You can play the game.** The menus, the championship, quick races,
sightseeing, the high scores, the demo and the credits work. All of that is the
original code; a new renderer draws it with SDL_GPU
and a new mixer plays the sounds.

In the menus the arrow keys choose, Enter goes on, Escape goes back and F1 explains.
In a race:

| Key | What it does |
|---|---|
| arrow keys | steer, faster, slower |
| Ctrl or Space | use the power-up you picked up |
| Z or Enter | throw it away |
| P | pause, with the whole map |
| F1 | help |
| F5 | switch between the original and the enhanced game |
| Escape | asks whether to stop |

### With a gamepad

Plug it in, before the game starts or during it. With an Xbox controller (others have the same
buttons in the same places):

| Button | In a race | In the menus |
|---|---|---|
| left stick or D-pad | steer, faster, slower | choose |
| right trigger, left trigger | faster, slower | |
| A | use the power-up | go on |
| B | throw it away | go back |
| X, LB or RB | look back | |
| Y | the next distance of the camera (the keys 1 to 4) | help |
| Start | pause | go on |
| Back | asks whether to stop | go back |

In the options menu, set "Besturing" to "Joystick" to steer a little or a lot with the stick and
the triggers. That is the original's own option, kept per player. With "Toetsenbord" the gamepad
works too, but as if you press the arrow keys.

For a new player A fills in the name "Speler", and A again accepts it; another name needs a keyboard.

A joystick needs "Joystick" to steer. All its buttons use the power-up, as in the original, and the
other things in a race stay on the keyboard. With several gamepads the one on which you last pressed
a button counts.

## Original or enhanced

The game looks as it did in 2000, unless you choose otherwise: in the options menu, under
"Geavanceerde instellingen", "Spel" goes from "Origineel" to "Verbeterd". Then you can set
these, with the left and right arrow keys:

| Setting | Choices |
|---|---|
| Zicht (how far you see) | as in the original (150 metres), 400 metres, 800 metres, the whole track |
| Mist (the fog) | as in the original, light, off |
| Randen (edges) | as in the original, smooth ("Glad"), extra smooth ("Extra glad") |
| Texturen (textures) | as in the original, sharp ("Scherp") where you see them at an angle, such as streets and quays |
| Water | as in the original, fine ("Fijn"): waves in the distance too, where the original's water is flat |

"Verbeterd" starts with 800 metres, light fog, smooth edges, sharp textures and fine water. "Extra glad" also smooths
railings and trees, but asks much more of the graphics card: it draws the picture twice as wide and twice as high. The original's fog begins at a certain part of
the view, so a longer view pushes it away too. Only the picture changes: the boats and the rules are the
same, and so are the high scores. F5 switches during a race.

## The window and your files

Alt+Enter switches full screen on and off, in the menus too. The next time the game
starts the way you left it. On a Steam Deck it always starts in full screen.

The window can have any shape. The game was made for screens of 4 by 3. On a wider
one the menus keep that shape, with black beside them, and a race shows more of the
canal at both sides, with the instruments and the map at the edges. On a narrower one
there is black above and below.

With `--fly` there is no game but a camera to fly through the track: the arrow keys
and the mouse, Shift to go slower, Ctrl for up and down, Page Up and Page Down for
the other tracks. With `--boat 1` the program shows the boats of the characters,
and the left and right arrow keys go to the next one. Escape stops both.

The profiles, the settings and the high scores are saved in a folder of your own, when
the game is back in its main menu and when it stops:

| System | Folder |
|---|---|
| Linux | `~/.local/share/Grachten Racer` |
| Windows | `%APPDATA%\Grachten Racer` |

They are the same files as the original's (`profile.iff`, `highscore.iff` and
`GrachtenRacer.cfg`). The first time, the port reads the ones that the original left in
the game's folder, so you keep your profiles and times. It never changes those.
Full screen and the enhanced game are in a file of the port, `port.cfg`.

You need your own copy of the game, installed. No game files are in this
repository. Without `--game` the program looks for `Media` next to itself. If that isn't there,
it asks for the folder where the game is installed and copies the game from it, once, to the
folder `Game` in the folder of the table above (about 150 MB). It never changes your own folder.
To choose again, delete that folder `Game`.

The music during a race isn't among the installed files: the original plays it from
the audio tracks 2, 3 and 4 of the CD. To hear it, save those tracks of your own CD as
`.wav` files, in a folder `Music` next to `Media`: `Music/Track02.wav`,
`Music/Track03.wav` and `Music/Track04.wav`. Without them the races have no music. The
music of the menus is an ordinary file of the game and always plays.

The intro and the video at the end of the last championship are not installed either. The
port looks for them in `Media/Movies` of the game's folder and then on the CD, or on a
mounted image of it: `Intro.mpg` and `Winner.mpg`. Copy that folder from your CD to see them
without it. Space, Escape, Enter or a click skips a video. Without the files, or when the
settings of the original say to skip the videos, the game goes on without them.

## Make the downloads

```sh
port/release/build.sh v1.2
```

This builds the Windows and the Linux program in a container (it needs only Docker) and puts a
`.zip` and a `.tar.gz` in `build/release/`. They have no game files in them: players put the
program next to the `Media` folder of their own copy. `release/README.txt` goes along and
explains that. The program is called `grachtenracer-port`, because on Windows
`grachtenracer.exe` would replace the original's `GrachtenRacer.exe`.

## Make the Flatpak

```sh
flatpak install --user flathub org.flatpak.Builder
port/flatpak/build.sh
```

This makes `build/flatpak/nl.retrodecomps.grachtenracer.flatpak`, one file to try the port with
as a Flatpak, for the Steam Deck among others. Install it with `flatpak install --user` and that file. It isn't
signed. The Flatpak can't see your folders; it asks for the one with your game and keeps a copy, with
your profiles, in `~/.var/app/nl.retrodecomps.grachtenracer/data/Grachten Racer`.

## Build on Linux

You need CMake 3.24 or newer and a compiler for 32-bit programs. On Ubuntu:

```sh
sudo dpkg --add-architecture i386
sudo apt update
sudo apt install cmake g++-multilib pkg-config libx11-dev:i386 libxext-dev:i386 \
    libxcursor-dev:i386 libxi-dev:i386 libxfixes-dev:i386 libxrandr-dev:i386 libxss-dev:i386 \
    libpulse-dev:i386 libasound2-dev:i386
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
32-bit package of your NVIDIA driver). Without the last two packages above the
program can be built too, but it may have no sound.

## Build on Windows

You need Visual Studio 2022 with C++, and CMake (it comes with Visual Studio).
In a "Developer Command Prompt", in this folder:

```bat
cmake --preset windows
cmake --build --preset windows
ctest --preset windows
```

## Build for a browser

The page for players is `/play` on the site ([decomp-web](https://github.com/NL-Retro-Decomps/decomp-web)). To build it yourself you need
[Emscripten](https://emscripten.org) 7.0.5. In this folder:

```sh
emcmake cmake -S . -B ../build/web -DCMAKE_BUILD_TYPE=Release
cmake --build ../build/web -j 8
ctest --test-dir ../build/web
python3 -m http.server --bind 127.0.0.1 --directory ../build/web/site 8000
```

Then open <http://127.0.0.1:8000> and choose your game: the folder where it is installed, the
`Setup.EXE` from the CD, an `.iso`, or a `.cue` together with its `.bin` files. Only the last
has the race music. The page copies the files into the storage of your browser, about 145 MB
without music, and sends nothing anywhere. An `.iso` or `.cue` also has the videos, 9 MB more; the
`Setup.EXE` doesn't.
Your profiles, settings and high scores are kept there too. `?options=--track 1 --character 1`
behind the address gives the program the options below.

- `web/game.js` keeps the files, starts the game and does full screen. A page needs that
  file, `cd.js`, `savedgames.js`, `grachtenracer.js` and `grachtenracer.wasm`; the comment above the class says how.
- `web/cd.js` reads the CD images and unpacks the installer.
- `web/savedgames.js` packs the saved games into a `.zip` file and reads them back. The files
  in it are the ones of the save folder, so they work in the other versions too.
- `web/index.html` is a bare page to try it with.
- The browser draws with WebGL 2.
- Alt+Enter is full screen here too, but the browser doesn't remember it. In Firefox and
  Safari Escape leaves full screen before the game gets it.

## Options

| Option | What it does |
|---|---|
| `--game FOLDER` | the installed game, the folder with `Media` in it; without it, the folder of the program, or else the copy of the game you choose |
| `--saves FOLDER` | keep the profiles, settings and high scores in this folder, which has to be there |
| `--list` | print the tracks and characters, without a window |
| `--track N` | no menus, only a race on this track, 1 for the first that `--list` prints |
| `--character N` | with `--track`: race as this character, 1 for the first that `--list` prints |
| `--autopilot` | the computer steers your boat too, for tests; saves nothing without `--saves` |
| `--fly` | fly through the track instead |
| `--boat N` | show the boats instead, starting with this one, 1 to 10 |
| `--window 640x480` | start in a window of this size, also when you left the game in full screen; without it the window is 1024x768 |
| `--frames N` | close the window after N frames, for tests |
| `--screenshot FILE` | with `--frames`: save the last picture as a `.bmp` file |
| `--race-log FILE`, `--keys` | write down a race, to compare it with the original: see [compare/README.md](compare/README.md) |

## How it is put together

The files in `src/` have to stay as they are for Visual C++ 6.0, so the port
doesn't change them to suit itself. The build copies `src/` to a folder of its
own and puts the files of `port/src/` on top. A file that can be used as it is
comes from `src/`; a file that can't has a version with the same name in
`port/src/`. Always edit the files in `src/` or `port/src/`, not the copies in
`build/`. `CMakeLists.txt` lists the `.cpp` files the port uses so far. Where one
line is all that has to change, `patch_source` in there changes it in the copy.

| Folder | What is in it |
|---|---|
| `src/` | our versions of files of the game |
| `compat/` | what the code expects of its old compiler and MFC: `CString`, `CFile`, and in `vc6.h` the containers of VC6, which every file of the game gets |
| `compat/linux/` | the Windows types the code uses, for systems without `windows.h` |
| `chooser.cpp` | the window that asks where the game is |
| `platform/` | what the port does itself: finding the game's files, the renderers (`meframe.cpp` collects a frame, `mesdlgpu.cpp` draws it on Windows and Linux, `mewebgl.cpp` in a browser) with their shaders, the keyboard and mouse (`mesdlinput.cpp`), gamepads and joysticks (`mesdljoystick.cpp`), the clock and the random numbers (`clock.cpp`), wide screens (`widescreen.h`), the settings of the enhanced game (`settings.h`), the sound (`mixer.cpp` mixes, `mesdlaudio.cpp` is what the game sees of it), and the videos (`movie.cpp`) |
| `third_party/` | the decoder of the videos, [pl_mpeg](https://github.com/phoboslab/pl_mpeg) (MIT) |
| `flatpak/` | the package for Flatpak: how it is built, its icon and its text in the app stores |
| `web/` | the browser version around the program: reading a CD image, storage, starting, full screen, and a bare page |
| `compare/` | the comparison of a race with the original |
| `release/` | the script and the container that make the downloads |
| `tests/` | tests, with a small `GameInfo.iff` and video of our own |

Files with a version of their own, and why:

| File | Why |
|---|---|
| `decomp.h` | without the checks of the class sizes: today's maps and streams have other sizes |
| `engine/meround.h` | the one piece of assembly in the game, in C++ |
| `engine/metexture.cpp` | without the textures of the original renderers |
| `library/*.h` | the original imitates a newer standard library than VC6 had; here they are today's headers |
| `engine/meutil.cpp` | file names, and the log goes to the terminal |
| `engine/mecpu.cpp`, `engine/med3denum.cpp` | the game looks at the processor and the Direct3D drivers to choose its settings; here it hears that both are fast |
| `engine/medisplayconfig.cpp`, `engine/audio/meaudioconfig.cpp` | the settings, without the renderers and the sound driver they start; `main.cpp` starts ours |
| `engine/memixer.h` | the volume knobs of Windows; only the one of the music is left |
| `game/advanceddlg.h` | empty: the MFC dialogs |
| `game/enhancedmenu.*` | new: the settings in their place |
| `game/music.cpp` | the music comes from files, not from the CD |
| `game/grachtenapp.cpp` | the application object, without MFC |
| `game/moviemodule.*` | the videos without DirectShow: `platform/movie.cpp` decodes them |

Not in the port: the original's renderers, its DirectInput, A3D and Windows
drivers, the MFC windows and dialogs, and the level editor.

How loud a boat is from afar is our guess. The original left that to the A3D library,
and we found no description of its formula. The port uses the usual one: half as loud at
twice the distance, made slower by the numbers in the game's `audioinfo.iff`.

The shaders are in `platform/shaders/`. `compile.sh` there turns them into
`shaders.h` with `glslangValidator`; only somebody who changes a shader needs it.

The port is 32-bit for now, with the maths of the old x87 processor, like the
original. 64-bit comes later.
