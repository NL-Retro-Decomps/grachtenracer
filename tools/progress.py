# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The Grachten Racer decomp contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
"""Combine data/functions.csv with a reccmp JSON report into project progress.

Usage:
  tools/reccmp.sh --json "$PWD/build/report.json" --silent
  python3 -I tools/progress.py build/report.json [--out build/progress.json]

Status per game function:
  matched    100% identical code
  effective  same behaviour, differs only in register allocation or ordering
  partial    annotated as FUNCTION/SYNTHETIC/TEMPLATE but not yet 100%
  stub       annotated as STUB
  todo       not annotated
Progress is weighted by function size in bytes. Library (CRT/MFC) code is left out. That goes
by the region in data/functions.csv: the game's own code also holds a few MFC functions that VC6
compiled there from headers. Those are annotated LIBRARY and count once they match.
"""
import argparse, json, subprocess, time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
FUNCTION, VTABLE = 1, 5


def load_inventory():
    rows = {}
    for line in (ROOT / 'data' / 'functions.csv').read_text().splitlines():
        if not line or line.startswith('#') or line.startswith('address|'):
            continue
        addr, size, region, hint = line.split('|', 3)
        rows[int(addr, 16)] = {'size': int(size), 'region': region, 'hint': hint}
    return rows


def status_of(entry):
    if entry.get('stub'):
        return 'stub'
    if entry['matching'] >= 1.0 and not entry.get('effective'):
        return 'matched'
    if entry.get('effective'):
        return 'effective'
    return 'partial'


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('report')
    ap.add_argument('--out', default=str(ROOT / 'build' / 'progress.json'))
    args = ap.parse_args()

    inv = load_inventory()
    report = json.loads(Path(args.report).read_text())
    by_addr = {int(e['address'], 16): e for e in report['data']}

    functions, vtables = [], []
    totals = {s: {'functions': 0, 'bytes': 0} for s in ('matched', 'effective', 'partial', 'stub', 'todo')}
    for addr, info in sorted(inv.items()):
        if info['region'] != 'game':
            continue
        e = by_addr.get(addr)
        if e is not None and e.get('type') == FUNCTION and (not e.get('library') or status_of(e) == 'matched'):
            status, name, matching = status_of(e), e['name'], round(e['matching'], 4)
        else:
            status, name, matching = 'todo', None, None
        totals[status]['functions'] += 1
        totals[status]['bytes'] += info['size']
        functions.append({'address': f'0x{addr:08x}', 'size': info['size'], 'status': status,
                          'name': name, 'matching': matching, 'hint': info['hint'] or None})
    for addr, e in sorted(by_addr.items()):
        if e.get('type') == VTABLE:
            vtables.append({'address': f'0x{addr:08x}', 'name': e['name'], 'matching': round(e['matching'], 4)})

    game_bytes = sum(t['bytes'] for t in totals.values())
    game_funcs = sum(t['functions'] for t in totals.values())
    try:
        commit = subprocess.check_output(['git', '-C', str(ROOT), 'rev-parse', 'HEAD'], text=True).strip()
    except Exception:
        commit = None
    out = {
        'generated': time.strftime('%Y-%m-%dT%H:%M:%SZ', time.gmtime()),
        'commit': commit,
        'game': {'functions': game_funcs, 'bytes': game_bytes},
        'totals': totals,
        'progress': {
            'matched_bytes_pct': round(100 * totals['matched']['bytes'] / game_bytes, 3),
            'done_bytes_pct': round(100 * (totals['matched']['bytes'] + totals['effective']['bytes']) / game_bytes, 3),
            'matched_functions_pct': round(100 * totals['matched']['functions'] / game_funcs, 3),
        },
        'vtables': vtables,
        'functions': functions,
    }
    Path(args.out).parent.mkdir(exist_ok=True)
    Path(args.out).write_text(json.dumps(out, indent=1))

    print(f"Game code: {game_funcs} functions, {game_bytes} bytes")
    for s, t in totals.items():
        print(f"  {s:9s} {t['functions']:5d} functions  {t['bytes']:7d} bytes  {100 * t['bytes'] / game_bytes:6.2f}%")
    print(f"Matched: {out['progress']['matched_bytes_pct']:.3f}% of game bytes "
          f"({out['progress']['matched_functions_pct']:.2f}% of functions)")
    print(f"Wrote {args.out}")


if __name__ == '__main__':
    main()
