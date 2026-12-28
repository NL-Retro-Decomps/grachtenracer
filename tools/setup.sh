#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The Grachten Racer decomp contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
# Check what this computer has for the matching decompilation and for the port. Changes nothing.
#
#   tools/setup.sh [--port]      --port: only what the port needs
#
# Exit 0 when everything is there. The README, "Setup", explains how to get what is missing.
set -u
cd "$(dirname "$0")/.."
missing=0
ok()   { echo "  ok       $1"; }
miss() { echo "  MISSING  $1"; echo "           $2"; missing=1; }
have() { command -v "$1" >/dev/null 2>&1; }

echo "The port:"
if have cmake; then ok cmake; else miss cmake "install CMake 3.24 or newer"; fi
if echo 'int main() { return 0; }' | c++ -m32 -x c++ - -o /dev/null 2>/dev/null; then ok "a 32-bit C++ compiler"
else miss "a 32-bit C++ compiler" "Debian and Ubuntu: g++-multilib (port/README.md, \"Build on Linux\")"; fi

if [ "${1:-}" != --port ]; then
    echo "The matching decompilation:"
    if have wine; then ok wine; else miss wine "it runs the compiler of 2000 (32-bit)"; fi
    if [ -x .venv/bin/reccmp-project ]; then ok "reccmp in .venv"
    else miss "reccmp in .venv" "python3 -m venv .venv && .venv/bin/pip install -r requirements.txt"; fi
    if [ -e reccmp-user.yml ]; then ok reccmp-user.yml
    else miss reccmp-user.yml ".venv/bin/reccmp-project detect --search-path orig"; fi
    if [ -d toolchain/vs6sp4/VC98 ]; then ok toolchain/vs6sp4
    else miss toolchain/vs6sp4 "Visual C++ 6.0 Professional with SP4 (docs/COMPILER.md)"; fi
    sum=$(sed -n 's/^ *sha256: *//p' reccmp-project.yml)
    if [ ! -f orig/GrachtenRacer.exe ]; then miss orig/GrachtenRacer.exe "copy it from your installed game"
    elif [ "$(sha256sum orig/GrachtenRacer.exe | cut -d' ' -f1)" = "$sum" ]; then ok orig/GrachtenRacer.exe
    else miss orig/GrachtenRacer.exe "this is another version, or it was changed: copy it again from the game"; fi
fi
[ $missing -eq 0 ] && echo "Everything is there."
exit $missing
