#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The Grachten Racer decomp contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
# Build and run the container against this checkout.
# Usage: docker/run.sh [command...]       (default: tools/check.sh)
# Env:   TOOLCHAIN=path/to/vs6sp4 (default: toolchain/vs6sp4)
#        ORIG=path/to/dir/with/GrachtenRacer.exe (default: orig)
#        DOCKER_NETWORK=none to run without network access (used in CI)
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
TOOLCHAIN="$(realpath "${TOOLCHAIN:-$ROOT/toolchain/vs6sp4}")"
ORIG="$(realpath "${ORIG:-$ROOT/orig}")"
IMAGE="${IMAGE:-grachten-racer-re-build}"
docker build -q -t "$IMAGE" -f "$ROOT/docker/Dockerfile" "$ROOT" >/dev/null
# Rootless Docker (the CI runner) maps the container's root to the calling user,
# so root in the container can write the checkout. Rootful Docker runs as the
# caller's uid instead.
if docker info --format '{{join .SecurityOptions " "}}' 2>/dev/null | grep -q rootless; then
    USER_ARGS=(-u 0:0)
else
    USER_ARGS=(-u "$(id -u):$(id -g)")
fi
exec docker run --rm \
    --network "${DOCKER_NETWORK:-bridge}" \
    "${USER_ARGS[@]}" -e HOME=/tmp \
    -v "$ROOT:/work" \
    -v "$TOOLCHAIN:/toolchain/vs6sp4:ro" \
    -v "$ORIG:/work/orig:ro" \
    "$IMAGE" "$@"
