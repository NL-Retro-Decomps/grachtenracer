#!/usr/bin/env bash
# Run a reccmp tool against the current build. Usage: tools/reccmp.sh [reccmp args...]
# Examples: tools/reccmp.sh                    (score every annotated function)
#           tools/reccmp.sh --verbose 0x42f820 (diff one function)
#           tools/reccmp.sh --html build/report.html
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
export WINEDEBUG=-all
export WINEPREFIX="${WINEPREFIX:-$HOME/.local/share/grachten-racer-re/wineprefix}"
TOOL=reccmp
if [[ "${1:-}" =~ ^(vtable|datacmp|decomplint|stackcmp|roadmap)$ ]]; then TOOL="$1"; shift; fi
cd "$ROOT/build"
exec "${RECCMP_VENV:-$ROOT/.venv}/bin/reccmp-$TOOL" --target GRACHTEN "$@" 2> >(grep -vE 'winediag|systray|explorer' >&2)
