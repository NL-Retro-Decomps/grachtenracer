"""Compare two reccmp JSON reports and fail if any function got worse.

Usage: python3 -I tools/regressions.py BASE.json NEW.json
Exit code 1 if a function's score dropped or a previously compared function disappeared.
"""
import json, sys


def load(path):
    return {e['address']: e for e in json.load(open(path))['data'] if e.get('type') == 1 and not e.get('library')}


def score(e):
    return 1.0 if e.get('effective') else e['matching']


def main():
    base, new = load(sys.argv[1]), load(sys.argv[2])
    worse, gone, better, added = [], [], [], []
    for a, b in base.items():
        n = new.get(a)
        if n is None:
            if not b.get('stub'):
                gone.append(b)
        elif not b.get('stub') and score(n) < score(b) - 1e-9:
            worse.append((b, n))
        elif score(n) > score(b) + 1e-9:
            better.append((b, n))
    added = [n for a, n in new.items() if a not in base]
    for b, n in better:
        print(f"improved  {b['address']} {n['name']}: {100 * score(b):.1f}% -> {100 * score(n):.1f}%")
    for n in added:
        print(f"new       {n['address']} {n['name']}: {'stub' if n.get('stub') else f'{100 * score(n):.1f}%'}")
    for b, n in worse:
        print(f"REGRESSED {b['address']} {n['name']}: {100 * score(b):.1f}% -> {100 * score(n):.1f}%")
    for b in gone:
        print(f"REMOVED   {b['address']} {b['name']} (was {100 * score(b):.1f}%)")
    if worse or gone:
        sys.exit(1)
    print('no regressions')


if __name__ == '__main__':
    main()
