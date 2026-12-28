#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The Grachten Racer decomp contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
# Build the port when needed, and play it.
#
#   port/play.sh <game folder> [options]
#
# <game folder> is where the game is installed, the folder with Media in it. It is only read; your profiles and
# high scores go to ~/.local/share/Grachten Racer. port/README.md lists the options and the packages to install.
set -e
[ $# -ge 1 ] || { sed -n '5,10s/^# \{0,1\}//p' "$0"; exit 1; }
here=$(cd "$(dirname "$0")" && pwd)
game=$(cd "$1" && pwd)
shift
[ -d "$game/Media" ] || { echo "$game does not look like the installed game: it has no folder Media" >&2; exit 1; }
if [ ! -x "$here/../build/port/grachtenracer" ]; then
    (cd "$here" && cmake --preset linux && cmake --build --preset linux -j "$(nproc)")
fi
exec "$here/../build/port/grachtenracer" --game "$game" "$@"
