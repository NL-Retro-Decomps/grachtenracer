#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The Grachten Racer decomp contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
# Make a ready-to-build git worktree: a second checkout of the repository on its own branch,
# sharing this checkout's game, compiler and Python environment.
# Usage: tools/worktree.sh BRANCH [PATH]
#   BRANCH  the branch to work on. A new one starts from origin/main; an existing local or
#           remote branch is checked out as it is.
#   PATH    where to put it (default: next to this checkout, named <checkout>-<branch>).
# Run it from a checkout that is set up (README, "Setup"): it links .venv, orig/ and toolchain/
# from here and copies reccmp-user.yml, so tools/check.sh works in the new folder at once.
# Use one worktree per task, so that two people or AI sessions never switch branches under each
# other. Remove it with: git worktree remove PATH
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BRANCH="${1:?usage: tools/worktree.sh BRANCH [PATH]}"
DEST="${2:-$(dirname "$ROOT")/$(basename "$ROOT")-${BRANCH//\//-}}"

for need in .venv orig toolchain reccmp-user.yml; do
    if [ ! -e "$ROOT/$need" ]; then
        echo "$ROOT/$need is missing: set this checkout up first (README, \"Setup\")" >&2
        exit 1
    fi
done
if [ -e "$DEST" ]; then echo "$DEST already exists" >&2; exit 1; fi

git -C "$ROOT" fetch --quiet origin
if git -C "$ROOT" show-ref --verify --quiet "refs/heads/$BRANCH"; then
    git -C "$ROOT" worktree add --quiet "$DEST" "$BRANCH"
elif git -C "$ROOT" show-ref --verify --quiet "refs/remotes/origin/$BRANCH"; then
    git -C "$ROOT" worktree add --quiet --track -b "$BRANCH" "$DEST" "origin/$BRANCH"
else
    git -C "$ROOT" worktree add --quiet --no-track -b "$BRANCH" "$DEST" origin/main
fi

# The shared parts are links to this checkout's real folders (resolved, so a worktree made from
# a worktree still points at the originals). build/ is not shared: each worktree builds its own.
for link in .venv orig toolchain; do
    ln -s "$(readlink -f "$ROOT/$link")" "$DEST/$link"
done
cp "$ROOT/reccmp-user.yml" "$DEST/reccmp-user.yml"

echo "worktree ready: $DEST (branch $BRANCH, from $(git -C "$DEST" log -1 --format='%h %s'))"
echo "next: cd $DEST && tools/check.sh"
