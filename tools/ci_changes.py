#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The Grachten Racer decomp contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
"""Tell CI whether a change can alter the build: the file names it changed on stdin, one per line.

Usage: ci_changes.py [--outside-src] < names

Prints `build` when one of the files is a build input, else `skip`:
  - without options: any file outside the paths below that never reach the build (the docs,
    Markdown at the top, the repository's GitHub settings except build.yml)
  - --outside-src: the same, src/ left out too: does the change touch the build's tools or setup?
An empty list prints `build`: no list means CI could not tell (an API error), and building is always safe.
"""
import re
import sys

NOT_BUILT = re.compile(r'^(docs/|[^/]+\.md$|LICENSE$|\.gitignore$|\.github/(?!workflows/build\.yml$))')
SRC = re.compile(r'^src/')


def needs_build(names, outside_src=False):
    names = [n.strip() for n in names if n.strip()]
    if not names:
        return True
    return any(not NOT_BUILT.match(n) and not (outside_src and SRC.match(n)) for n in names)


if __name__ == '__main__':
    print('build' if needs_build(sys.stdin, '--outside-src' in sys.argv[1:]) else 'skip')
