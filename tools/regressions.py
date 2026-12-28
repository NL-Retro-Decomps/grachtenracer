# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The Grachten Racer decomp contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
"""Compare two reccmp JSON reports and fail if any function got worse.

Usage: python3 -I tools/regressions.py BASE.json NEW.json
Exit code 1 if a function's score dropped or a previously compared function disappeared.
A 100% match that becomes an effective match counts as a drop: the website gives
an effective match half the points. Between two effective matches the raw
percentage is not compared, since it only reflects register allocation.
"""
import json, sys


def load(path):
    return {e['address']: e for e in json.load(open(path))['data'] if e.get('type') == 1 and not e.get('library')}


def score(e):
    """A sortable score: (2, 1.0) for a 100% match, (1, 0) for an effective match, (0, raw) otherwise."""
    if e.get('effective'):
        return (1, 0.0)
    if e['matching'] >= 1.0:
        return (2, 1.0)
    return (0, e['matching'])


def label(e):
    if e.get('effective'):
        return f"effective ({100 * e['matching']:.1f}%)"
    return f"{100 * e['matching']:.1f}%"


def lower(n, b):
    return score(n)[0] < score(b)[0] or (score(n)[0] == score(b)[0] and score(n)[1] < score(b)[1] - 1e-9)


def main():
    base, new = load(sys.argv[1]), load(sys.argv[2])
    worse, gone, better, added = [], [], [], []
    for a, b in base.items():
        n = new.get(a)
        if n is None:
            if not b.get('stub'):
                gone.append(b)
        elif not b.get('stub') and lower(n, b):
            worse.append((b, n))
        elif lower(b, n):
            better.append((b, n))
    added = [n for a, n in new.items() if a not in base]
    for b, n in better:
        print(f"improved  {b['address']} {n['name']}: {label(b)} -> {label(n)}")
    for n in added:
        print(f"new       {n['address']} {n['name']}: {'stub' if n.get('stub') else label(n)}")
    for b, n in worse:
        print(f"REGRESSED {b['address']} {n['name']}: {label(b)} -> {label(n)}")
    for b in gone:
        print(f"REMOVED   {b['address']} {b['name']} (was {label(b)})")
    if worse or gone:
        sys.exit(1)
    print('no regressions')


if __name__ == '__main__':
    main()
