Grachten Racer for today's Windows and Linux
============================================

This is only the program. You need your own copy of the game (Davilex, 2000).
It is a fan project, not affiliated with Davilex.


1. Put the files together
-------------------------

Put the program in the folder where the game is installed, or copy the game's
folder "Media" next to the program. It has to look like this:

    Media/                       from your copy of the game
    grachtenracer-port.exe       Windows
    grachtenracer-port           Linux

Or start the program anywhere else: it asks for the folder where the game is
installed, and copies the game from there once (about 150 MB). The copy is in the
folder "Game", next to your profiles (see "Keys" below for where that is).

The program has another name than the original GrachtenRacer.exe, so both can be
in one folder.

Not installed by the original, and not required:

    Media/Movies/Intro.mpg, Winner.mpg      the videos, from the folder
                                            Media/Movies of the CD
    Music/Track02.wav, Track03.wav,         the music during the races, from
    Track04.wav                             the audio tracks 2 to 4 of the CD


2. Start it
-----------

Windows: open grachtenracer-port.exe. It isn't signed, so Windows can warn you
the first time.

Linux: open grachtenracer-port, or in a terminal: ./grachtenracer-port
It is a 32-bit program and needs the 32-bit libraries of your system. "No such
file or directory" or "No available video device" means they are missing:

    Ubuntu, Debian  sudo dpkg --add-architecture i386 && sudo apt update
                    sudo apt install libc6:i386 libx11-6:i386 libxext6:i386 \
                        libxcursor1:i386 libxi6:i386 libxfixes3:i386 \
                        libxrandr2:i386 libxss1:i386 libpulse0:i386 \
                        libvulkan1:i386 mesa-vulkan-drivers:i386

With an NVIDIA card you need the 32-bit part of NVIDIA's own driver instead of
mesa-vulkan-drivers. Other systems have the same libraries under other names.


Keys
----

In the menus: arrow keys, Enter, Escape. In a race:

    arrow keys         steer, faster, slower
    Ctrl or Space      use the power-up
    Z or Enter         throw it away
    P                  pause, with the map
    F1                 help
    F5                 original or enhanced picture
    Escape             stop
    Alt+Enter          full screen, also in the menus

Gamepads work too.

Your profiles and high scores are in %APPDATA%\Grachten Racer (Windows) or
~/.local/share/Grachten Racer (Linux). The game's own files are never changed.

More, and the source: https://github.com/NL-Retro-Decomps/grachtenracer
