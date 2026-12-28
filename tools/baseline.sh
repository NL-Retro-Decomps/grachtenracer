#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The Grachten Racer decomp contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
# Compare the current build with main, the way CI does, without building main yourself.
# Usage: tools/baseline.sh            (download main's report, then run tools/regressions.py)
#        tools/baseline.sh --download (only download it to build/baseline/report.json)
# Needs the GitHub CLI (gh), logged in. Run tools/check.sh first so build/report.json is current.
# CI's build.yml uploads build/report.json as the artifact `reccmp-report` for every push to main;
# this takes the newest successful one, as the "Check for regressions against main" step does.
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
REPO="${GRACHTEN_REPO:-NL-Retro-Decomps/grachtenracer}"
OUT="$ROOT/build/baseline"

read -r run_id sha < <(gh run list --repo "$REPO" --workflow build.yml --branch main --event push \
    --status success --limit 1 --json databaseId,headSha --jq '.[0] | "\(.databaseId) \(.headSha)"')
if [ -z "${run_id:-}" ]; then echo "No successful build of main found" >&2; exit 1; fi
rm -rf "$OUT"
gh run download "$run_id" --repo "$REPO" --name reccmp-report --dir "$OUT"
echo "baseline: main at ${sha:0:7} (run $run_id) -> build/baseline/report.json"

if [ "${1:-}" = "--download" ]; then exit 0; fi
if [ ! -f "$ROOT/build/report.json" ]; then echo "No build/report.json: run tools/check.sh first" >&2; exit 1; fi
exec python3 -I "$ROOT/tools/regressions.py" "$OUT/report.json" "$ROOT/build/report.json"
