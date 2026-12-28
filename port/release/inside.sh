#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The Grachten Racer decomp contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
# The part of build.sh that runs in the container.
set -euo pipefail
version="$1"
jobs=$(( ($(nproc) + 1) / 2 )) # for each of the two builds

build() { # NAME, cmake options
    local name="$1"; shift
    cmake -S /source/port -B "/out/$name" -DCMAKE_BUILD_TYPE=Release "$@"
    cmake --build "/out/$name" -j "$jobs"
}
# Without this path pkg-config misses the 32-bit PulseAudio.
PKG_CONFIG_LIBDIR=/usr/lib/i386-linux-gnu/pkgconfig:/usr/share/pkgconfig \
    build linux -DCMAKE_C_FLAGS=-m32 -DCMAKE_CXX_FLAGS=-m32 -DCMAKE_EXE_LINKER_FLAGS="-static-libstdc++ -static-libgcc" > /out/linux.log 2>&1 & linux=$!
build windows -DCMAKE_TOOLCHAIN_FILE=/source/port/release/mingw.cmake \
    -DCMAKE_EXE_LINKER_FLAGS=-static > /out/windows.log 2>&1 & windows=$!
failed=0
wait $linux || { tail -30 /out/linux.log >&2; failed=1; }
wait $windows || { tail -30 /out/windows.log >&2; failed=1; }
[ $failed = 0 ] || exit 1
# SDL leaves out what it can't find, and only says so in the log.
for part in X11 PULSEAUDIO ALSA LIBUDEV DBUS; do
    grep -Eq "SDL_$part +\(Wanted: ON\): ON" /out/linux.log || { echo "SDL was built without $part" >&2; exit 1; }
done
# On a copy: they write in the game's folder and in the current one, and the source is read-only here.
rm -rf /tmp/game
cp -r /source/port/tests/game /tmp/game
(cd /tmp && /out/linux/port_tests /tmp/game)
/out/linux/grachtenracer --list --game /tmp/game > /dev/null

pack() { # NAME, program, strip, name of the program for the player
    local folder="grachtenracer-$version-$1"
    rm -rf "/out/pack-$1"
    mkdir -p "/out/pack-$1/$folder"
    cd "/out/pack-$1/$folder"
    "$3" -o "$4" "$2"
    chmod 755 "$4"
    cp /source/port/release/README.txt README-port.txt
    cp /source/LICENSE /source/NOTICE.md .
    mkdir -p LICENSES
    cp /source/LICENSES/MIT.txt LICENSES/
    {
        echo "The port of Grachten Racer"; echo
        cat /source/NOTICE.md
        printf '\n\n==== GNU General Public License v3.0 ====\n\n'
        cat /source/LICENSE
        printf '\n\n==== Earlier MIT License ====\n\n'
        cat /source/LICENSES/MIT.txt
        printf '\n\n==== SDL 3 ====\n\n'
        cat "/out/$1/_deps/sdl3-src/LICENSE.txt"
        printf '\n\n==== pl_mpeg ====\n\n'
        cat /source/port/third_party/pl_mpeg/LICENSE
        printf '\n\n==== The GCC libraries (with the GCC Runtime Library Exception) ====\n\n'
        cat /usr/share/doc/gcc-11-base/copyright
        if [ "$1" = windows ]; then
            printf '\n\n==== MinGW-w64 ====\n\n'
            cat /usr/share/doc/mingw-w64-common/copyright
        fi
    } > LICENSES-port.txt
    cd ..
}
pack linux /out/linux/grachtenracer strip grachtenracer-port
rm -f "/out/grachtenracer-$version-linux.tar.gz"
tar --owner=0 --group=0 -czf "/out/grachtenracer-$version-linux.tar.gz" ./*
pack windows /out/windows/grachtenracer.exe i686-w64-mingw32-strip grachtenracer-port.exe
sed -i 's/$/\r/' ./*/*.txt
rm -f "/out/grachtenracer-$version-windows.zip"
zip -qr "/out/grachtenracer-$version-windows.zip" ./*
