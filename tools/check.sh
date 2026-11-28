#!/usr/bin/env bash
# Build, compare with reccmp, and compute progress. Usage: tools/check.sh
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"
"${PYTHON:-.venv/bin/python}" -I tools/build/build.py
tools/reccmp.sh --json "$ROOT/build/report.json" --silent > /dev/null
"${PYTHON:-python3}" -I tools/progress.py build/report.json
