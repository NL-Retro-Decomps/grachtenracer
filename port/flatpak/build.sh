#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The Grachten Racer decomp contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
# Build the Flatpak of the port as one file, to try it before a release:
#
#   port/flatpak/build.sh
#
# The file goes to build/flatpak/. It has no game files in it and is not signed. Needs flatpak with
# Flathub; what it builds with is installed for you alone (about 3 GB):
#
#   flatpak install --user flathub org.flatpak.Builder
set -euo pipefail
id=nl.retrodecomps.grachtenracer
here="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
out="$(cd "$here/../.." && pwd)/build/flatpak"
mkdir -p "$out"

flatpak run org.flatpak.Builder --user --install-deps-from=flathub --force-clean --ccache \
    --state-dir="$out/state" --repo="$out/repo" "$out/app" "$here/$id.yml"
flatpak build-bundle --runtime-repo=https://flathub.org/repo/flathub.flatpakrepo \
    "$out/repo" "$out/$id.flatpak" "$id"
ls -l "$out/$id.flatpak"
