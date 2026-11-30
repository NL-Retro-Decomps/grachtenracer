#!/usr/bin/env bash
# Run a VC6 SP4 tool (CL, LINK, LIB, ...) under Wine. Usage: tools/build/msvc.sh TOOL [args...]
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
T="${MSVC6_ROOT:-$ROOT/toolchain/vs6sp4}"
TOOL="$1"; shift
export WINEDEBUG=-all
export WINEPREFIX="${WINEPREFIX:-$HOME/.local/share/grachten-racer-re/wineprefix}"
export WINEARCH=win32
mkdir -p "$WINEPREFIX"
# Wine maps drive Z: to the Unix root; converting here saves a Wine process per path.
w() { local p; p="$(cd "$1" && pwd -P)"; printf 'Z:%s' "${p//\//\\}"; }
export WINEPATH="$(w "$T/VC98/BIN");$(w "$T/COMMON/MSDEV98/BIN")"
export INCLUDE="$(w "$T/VC98/INCLUDE");$(w "$T/VC98/MFC/INCLUDE")"
export LIB="$(w "$T/VC98/LIB");$(w "$T/VC98/MFC/LIB")"
exec wine "$T/VC98/BIN/$TOOL.EXE" /nologo "$@" 2> >(grep -vE 'winediag|systray|explorer' >&2)
