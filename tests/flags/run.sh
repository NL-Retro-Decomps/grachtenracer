#!/usr/bin/env bash
# Recompile the compiler-flag test cases with VC6 SP4 and compare against orig/GrachtenRacer.exe.
# Usage: tests/flags/run.sh ["/O2 /GX /GR"]
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
FLAGS="${1:-/O2 /GX /GR /MT}"
OUT="$ROOT/build/flagtest"; mkdir -p "$OUT"; cd "$OUT"
cp "$ROOT"/tests/flags/*.cpp .
for f in pickup module pickup2; do "$ROOT/tools/build/cl.sh" /c $FLAGS "$f.cpp" >/dev/null; done
CMP="python3 -I $ROOT/tools/analysis/cmpfunc.py $ROOT/orig/GrachtenRacer.exe"
$CMP pickup.obj  --map <(grep -v UpdateMusic "$ROOT/tests/flags/pickup_module.map")
$CMP module.obj  --map <(grep UpdateMusic "$ROOT/tests/flags/pickup_module.map")
$CMP pickup2.obj --map "$ROOT/tests/flags/pickup2.map"
