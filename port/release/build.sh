#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The Grachten Racer decomp contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
# Build the downloads for players, without any files of the game in them:
#
#   port/release/build.sh VERSION       for example v1.2
#
# They go to build/release/: a .zip for Windows and a .tar.gz for Linux. Needs only Docker.
set -euo pipefail
version="${1:?usage: port/release/build.sh VERSION}"
[[ "$version" =~ ^[A-Za-z0-9._-]+$ ]] || { echo "a version is letters, digits, dots and dashes" >&2; exit 1; }
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
out="$root/build/release"
mkdir -p "$out"

docker build --quiet -t grachtenracer-release "$root/port/release" > /dev/null
docker run --rm --user "$(id -u):$(id -g)" -e HOME=/tmp \
    -v "$root/port:/source/port:ro" -v "$root/src:/source/src:ro" -v "$root/LICENSE:/source/LICENSE:ro" \
    -v "$out:/out" grachtenracer-release bash /source/port/release/inside.sh "$version"
ls -l "$out"/*"$version"*
