#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The Grachten Racer decomp contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
# Container entry: checks the mounted inputs and runs the command (default: tools/check.sh).
set -euo pipefail
cd /work
[ -f "$MSVC6_ROOT/VC98/BIN/CL.EXE" ] || { echo "VC6 SP4 toolchain not mounted at $MSVC6_ROOT" >&2; exit 2; }
[ -f orig/GrachtenRacer.exe ] || { echo "Original exe not mounted at /work/orig/GrachtenRacer.exe" >&2; exit 2; }
echo "47095d93715433ebafb8e2f585716186d070ff32  orig/GrachtenRacer.exe" | sha1sum -c --quiet

# Wine only accepts a prefix owned by the current user. The container runs as the
# caller's uid, so copy the prepared prefix once per container.
if [ "$(stat -c %u "$WINEPREFIX")" != "$(id -u)" ]; then
    cp -r /opt/wineprefix /tmp/wineprefix
    export WINEPREFIX=/tmp/wineprefix
fi

# reccmp-user.yml is per user and gitignored; write it if it is missing.
[ -f reccmp-user.yml ] || printf 'targets:\n  GRACHTEN:\n    path: orig/GrachtenRacer.exe\n' > reccmp-user.yml
exec "$@"
