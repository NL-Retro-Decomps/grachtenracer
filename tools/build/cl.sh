#!/usr/bin/env bash
# Run the VC6 SP4 compiler under Wine. Usage: tools/build/cl.sh [cl args...]
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
T="${MSVC6_ROOT:-$ROOT/toolchain/vs6sp4}"
export WINEDEBUG=-all
export WINEPREFIX="${WINEPREFIX:-$HOME/.local/share/grachten-racer-re/wineprefix}"
export WINEARCH=win32
mkdir -p "$WINEPREFIX"
export WINEPATH="$(winepath -w "$T/VC98/BIN" 2>/dev/null);$(winepath -w "$T/COMMON/MSDEV98/BIN" 2>/dev/null)"
export INCLUDE="$(winepath -w "$T/VC98/INCLUDE" 2>/dev/null);$(winepath -w "$T/VC98/MFC/INCLUDE" 2>/dev/null)"
export LIB="$(winepath -w "$T/VC98/LIB" 2>/dev/null);$(winepath -w "$T/VC98/MFC/LIB" 2>/dev/null)"
exec wine "$T/VC98/BIN/CL.EXE" /nologo "$@" 2> >(grep -vE 'winediag|systray|explorer' >&2)
