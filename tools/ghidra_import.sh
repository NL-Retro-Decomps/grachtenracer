#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The Grachten Racer decomp contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
# Optional: load the decomp's names and types into a Ghidra project of the
# original exe, so Ghidra's pseudo-code shows our classes, members and
# function names. Usage: tools/ghidra_import.sh [project-dir [project-name]]
#
# Needs Ghidra (GHIDRA_INSTALL_DIR) and the JDK it asks for. The first run
# analyses orig/GrachtenRacer.exe into the project, which takes several
# minutes. Later runs only import again: do that after pulling main, with
# a fresh build (tools/check.sh). The project holds the original exe: it
# stays on your machine and out of git (*.gpr and *.rep/ are ignored).
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
DIR="${1:-$ROOT/ghidra}"
NAME="${2:-grachten}"
: "${GHIDRA_INSTALL_DIR:?set GHIDRA_INSTALL_DIR to the folder Ghidra is unpacked in}"

case "$DIR" in
*/.*) echo "Ghidra refuses project paths with a folder that starts with '.': $DIR" >&2; exit 1 ;;
esac
if [[ ! -e "$ROOT/build/GrachtenRacer.pdb" ]]; then
    echo "No build/GrachtenRacer.pdb yet: run tools/check.sh first." >&2
    exit 1
fi

mkdir -p "$DIR"
if [[ ! -e "$DIR/$NAME.gpr" ]]; then
    echo "Analysing orig/GrachtenRacer.exe into $DIR/$NAME.gpr (several minutes; log in $DIR/$NAME-analyze.log)"
    "$GHIDRA_INSTALL_DIR/support/analyzeHeadless" "$DIR" "$NAME" -import "$ROOT/orig/GrachtenRacer.exe" \
        -processor x86:LE:32:default -cspec windows > "$DIR/$NAME-analyze.log" 2>&1
fi

# A Ghidra project opens in one process at a time: close it in Ghidra (and
# stop any pyghidra-mcp server on it) before importing.
cd "$ROOT/build" # reccmp-build.yml, which names the recompiled exe and PDB, is here
exec "${RECCMP_VENV:-$ROOT/.venv}/bin/reccmp-ghidra-import" --target GRACHTEN \
    --local-project-dir "$DIR" --local-project-name "$NAME" --file /GrachtenRacer.exe
