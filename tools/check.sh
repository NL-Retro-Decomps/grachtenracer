#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The Grachten Racer decomp contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
# Build, compare with reccmp, and compute progress. Usage: tools/check.sh
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"
"${PYTHON:-.venv/bin/python}" -I tools/build/build.py
tools/reccmp.sh --json "$ROOT/build/report.json" --silent > /dev/null
"${PYTHON:-python3}" -I tools/progress.py build/report.json
