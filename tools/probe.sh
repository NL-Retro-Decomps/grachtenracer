#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The Grachten Racer decomp contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
# Compile a small test file the way the build compiles src/, and print a function's assembly.
# Use it to test a guess about the compiler ("does a reference local change the registers?")
# without touching src/ or running the whole check.
# Usage: tools/probe.sh FILE.cpp [NAME] [--engine] [-- EXTRA_CL_FLAGS...]
#   FILE.cpp  any C++ file; it can #include project headers as "engine/mevector3.h" etc.
#   NAME      print only functions whose decorated or plain name contains NAME
#             (default: every function in the listing)
#   --engine  use the engine's flags (no _MBCS), as for src/engine/
#   EXTRA     more CL options after --, for example: -- /Ob2   or   -- /DTRY_B
# The listing (with source lines) is written to build/probe/<file>.asm.
# Example: tools/probe.sh /tmp/t.cpp Walk
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
FILE="${1:?usage: tools/probe.sh FILE.cpp [NAME] [--engine] [-- EXTRA_CL_FLAGS...]}"; shift
NAME=""; ENGINE=0; EXTRA=()
while [ $# -gt 0 ]; do
    case "$1" in
        --engine) ENGINE=1; shift ;;
        --) shift; EXTRA=("$@"); break ;;
        *) NAME="$1"; shift ;;
    esac
done
[ -f "$FILE" ] || { echo "no such file: $FILE" >&2; exit 1; }

# The flags and the generated STL headers (build/include/) come from tools/build/build.py itself.
FLAGS=$(cd "$ROOT" && python3 -I - "$ENGINE" <<'PY'
import sys
sys.path.insert(0, 'tools/build')
import build
build.BUILD.mkdir(exist_ok=True)
build.stl_long_names()
print(' '.join(build.ENGINE_CFLAGS if sys.argv[1] == '1' else build.CFLAGS))
PY
)
w() { local p; p="$(cd "$(dirname "$1")" && pwd -P)/$(basename "$1")"; printf 'Z:%s' "${p//\//\\}"; }
OUT="$ROOT/build/probe"
mkdir -p "$OUT"
base="$(basename "${FILE%.*}")"
ASM="$OUT/$base.asm"
rm -f "$ASM"
# shellcheck disable=SC2086
"$ROOT/tools/build/msvc.sh" CL /c $FLAGS "${EXTRA[@]}" "/I$(w "$ROOT/src")" "/I$(w "$ROOT/build/include")" \
    "/FAs" "/Fa$(w "$ASM")" "/Fo$(w "$OUT/$base.obj")" "/Fd$(w "$OUT/$base.pdb")" "$(w "$FILE")" \
    | tr -d '\r' | grep -v -e "^$(basename "$FILE")\$" -e 'C4786' -e 'while compiling class-template' || true
[ -f "$ASM" ] || { echo "compile failed" >&2; exit 1; }

# Print each function (PROC ... ENDP) whose name matches, without the listing's comment lines.
awk -v name="$NAME" '
    { sub(/\r$/, "") }
    / PROC NEAR/ { show = (name == "" || index($0, name) > 0) }
    show && !/^;/ && !/^[ \t]*$/ { print }
    / ENDP/ { if (show) print ""; show = 0 }
' "$ASM"
echo "listing: build/probe/$base.asm" >&2
