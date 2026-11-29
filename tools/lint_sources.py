"""Reject source code that copies the original machine code instead of decompiling it.

Usage: python3 -I tools/lint_sources.py [src]
Inline assembly (__asm, _emit, __declspec(naked)) would let anyone paste the
original bytes and score a 100% match. If a function really was written in
assembly in the original, a maintainer can allow that line by ending it with
// ASM-ALLOWED: <reason>.
"""
import re
import sys
from pathlib import Path

PATTERN = re.compile(r'\b(__asm|_asm|_emit|__emit)\b|__declspec\s*\(\s*naked\s*\)')


def main():
    root = Path(sys.argv[1] if len(sys.argv) > 1 else 'src')
    bad = []
    for path in sorted(root.rglob('*')):
        if path.suffix.lower() not in ('.c', '.cpp', '.h', '.hpp', '.inl'):
            continue
        for n, line in enumerate(path.read_text(errors='replace').splitlines(), 1):
            if PATTERN.search(line) and '// ASM-ALLOWED:' not in line:
                bad.append(f'{path}:{n}: {line.strip()}')
    if bad:
        print('Inline assembly is not allowed in decompiled code (see tools/lint_sources.py):')
        print('\n'.join(bad))
        sys.exit(1)
    print('sources ok')


if __name__ == '__main__':
    main()
