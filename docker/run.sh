#!/usr/bin/env bash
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
exec docker run --rm \
    --network "${DOCKER_NETWORK:-bridge}" \
    -u "$(id -u):$(id -g)" -e HOME=/tmp \
    -v "$ROOT:/work" \
    -v "$TOOLCHAIN:/toolchain/vs6sp4:ro" \
    -v "$ORIG:/work/orig:ro" \
    "$IMAGE" "$@"
