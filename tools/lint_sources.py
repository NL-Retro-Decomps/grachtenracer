# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The Grachten Racer decomp contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
"""Reject source code that copies the original machine code instead of decompiling it.

Usage: python3 -I tools/lint_sources.py [src]
Inline assembly (__asm, _emit, __declspec(naked)) would let anyone paste the
original bytes and score a 100% match. So would bytes placed in the code section
by hand (#pragma code_seg, #pragma section, __declspec(allocate), linker options).

The check reads the code the way the compiler does, so the words can't be hidden:
- every file under src/ is checked, and only C/C++ source and header files may be
  there (an included .inc or .txt would otherwise go unread);
- trigraph ??/ counts as a backslash, and a backslash at the end of a line joins
  the next line, so `__a\\` + newline + `sm` is seen as __asm;
- token pasting (##) is refused: a macro could paste __asm together.

If the original really needs one of these somewhere, a maintainer allows that
line in tools/lint_allowed.txt. The list lives outside src/ on purpose: a marker in
the source itself could be typed by anyone, and CODEOWNERS makes a maintainer
review every change in tools/. Builds of pull requests read it from main.
"""
import re
import sys
from pathlib import Path

SOURCE_SUFFIXES = ('.c', '.cpp', '.h', '.hpp', '.inl')
ALLOWED = Path(__file__).with_name('lint_allowed.txt')

CHECKS = [
    (re.compile(r'\b(__asm|_asm|_emit|__emit)\b'), 'inline assembly'),
    (re.compile(r'__declspec\s*\(\s*naked\s*\)'), 'inline assembly'),
    (re.compile(r'##'), 'token pasting'),
    (re.compile(r'#\s*pragma\s+(code_seg|data_seg|const_seg|bss_seg|section|alloc_text|init_seg)\b'),
     'a section pragma'),
    (re.compile(r'#\s*pragma\s+comment\s*\(\s*linker\b'), 'a linker option'),
    (re.compile(r'__declspec\s*\(\s*allocate\b'), 'a section placement'),
]


def logical_lines(text):
    """Yield (first line number, text) per line as the preprocessor sees it."""
    text = text.replace('??/', '\\')
    start, parts = None, []
    for n, line in enumerate(text.splitlines(), 1):
        if start is None:
            start = n
        if line.endswith('\\'):
            parts.append(line[:-1])
            continue
        parts.append(line)
        yield start, ''.join(parts)
        start, parts = None, []
    if parts:
        yield start, ''.join(parts)


def load_allowed():
    """Entries are `path: line`, the path as given on the command line (src/...)
    and the line as this script prints it after joining and stripping."""
    allowed = set()
    if ALLOWED.exists():
        for entry in ALLOWED.read_text().splitlines():
            if entry.strip() and not entry.startswith('#'):
                path, _, line = entry.partition(': ')
                allowed.add((path.strip(), line.strip()))
    return allowed


def main():
    root = Path(sys.argv[1] if len(sys.argv) > 1 else 'src')
    allowed = load_allowed()
    bad = []
    for path in sorted(root.rglob('*')):
        if path.is_dir():
            continue
        if path.suffix.lower() not in SOURCE_SUFFIXES:
            bad.append(f'{path}: only C/C++ files ({", ".join(SOURCE_SUFFIXES)}) may be in {root}/')
            continue
        for n, line in logical_lines(path.read_text(errors='replace')):
            if (path.as_posix(), line.strip()) in allowed:
                continue
            for pattern, what in CHECKS:
                if pattern.search(line):
                    bad.append(f'{path}:{n}: {what}: {line.strip()}')
                    break
    if bad:
        print('Decompiled code may not copy machine code into the build (see tools/lint_sources.py):')
        print('\n'.join(bad))
        sys.exit(1)
    print('sources ok')


if __name__ == '__main__':
    main()
