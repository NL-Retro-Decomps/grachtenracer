"""List unclaimed game functions with tags that hint how hard they are to match.

Usage: python3 -I tools/analysis/screen.py [--min-size N] [--max-size N] [--clean] [--calls ADDR]

Reads data/functions.csv, build/report.json (run tools/check.sh first) and
orig/GrachtenRacer.exe. A function is unclaimed when the report has no entry
for it. Tags:

  stl        calls a claimed function whose name is a std:: container or
             algorithm (vector, list, _Tree, sort, ...). The game's STL is not
             VC6 SP4's, so these usually cap below 100% (docs/COMPILER.md).
  stl?       calls an unclaimed function that itself calls one of those, which
             is how vector growth (_Ucopy, _Ufill) usually shows up.
  iostream   calls a claimed iostream function (basic_ostream, operator<<, ...).
  jumptable  has a `jmp [reg*4 + table]` switch; functions.csv sizes stop at
             the ret, so the table bytes are not compared.
  todo:N     calls N functions that nobody has claimed yet.

--clean keeps only functions without stl, iostream or jumptable tags.
--calls ADDR keeps only functions that call ADDR (for example a reader's Close).
"""
import argparse, csv, json, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from pe import PE
from disasm import function
import capstone

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
STL_RE = re.compile(r'std::(vector|list|_Tree|set|map|deque|sort|_Sort|_Insertion|_Unguarded|_Median|_Destroy'
                    r'|_Ucopy|_Ufill|uninitialized|copy|fill)|vector<|_Tree<|list<|deque<')
IO_RE = re.compile(r'basic_(ostream|istream|ios|streambuf|filebuf|ofstream|ifstream)|ios_base|operator<<|operator>>')


def load_functions():
    with open(os.path.join(ROOT, 'data', 'functions.csv')) as f:
        rows = [l for l in f if not l.startswith('#')]
    out = {}
    for r in csv.DictReader(rows, delimiter='|'):
        out[int(r['address'], 16)] = (int(r['size']), r['region'], r['hint'])
    return out


def load_report():
    d = json.load(open(os.path.join(ROOT, 'build', 'report.json')))
    return {int(e['address'], 16): e.get('name', '') for e in d['data']}


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--min-size', type=int, default=100)
    ap.add_argument('--max-size', type=int, default=1 << 20)
    ap.add_argument('--clean', action='store_true')
    ap.add_argument('--calls', type=lambda s: int(s, 16))
    a = ap.parse_args()

    funcs, claimed = load_functions(), load_report()
    pe = PE(os.path.join(ROOT, 'orig', 'GrachtenRacer.exe'))

    def scan(va, size):
        callees, jumptable = set(), False
        for ins in function(pe, va, size + 16):
            if ins.address >= va + size:
                break
            if ins.mnemonic == 'call' and ins.operands[0].type == capstone.x86.X86_OP_IMM:
                callees.add(ins.operands[0].imm)
            elif ins.mnemonic == 'jmp' and ins.operands[0].type == capstone.x86.X86_OP_MEM \
                    and ins.operands[0].mem.scale == 4 and ins.operands[0].mem.disp:
                jumptable = True
        return callees, jumptable

    def calls_named(callees, regex):
        return any(regex.search(claimed[c]) for c in callees if c in claimed)

    # One level of propagation: an unclaimed helper that calls named STL code.
    stl_helpers = set()
    for va, (size, region, hint) in funcs.items():
        if region == 'game' and va not in claimed and calls_named(scan(va, size)[0], STL_RE):
            stl_helpers.add(va)

    rows = []
    for va, (size, region, hint) in sorted(funcs.items()):
        if region != 'game' or va in claimed or not a.min_size <= size <= a.max_size:
            continue
        callees, jumptable = scan(va, size)
        if a.calls is not None and a.calls not in callees:
            continue
        tags = []
        if calls_named(callees, STL_RE):
            tags.append('stl')
        elif callees & stl_helpers:
            tags.append('stl?')
        if calls_named(callees, IO_RE):
            tags.append('iostream')
        if jumptable:
            tags.append('jumptable')
        if a.clean and tags:
            continue
        todo = sum(1 for c in callees if c not in claimed and funcs.get(c, (0, 'game'))[1] == 'game')
        tags.append(f'todo:{todo}')
        rows.append((size, va, hint, tags))
    for size, va, hint, tags in sorted(rows, reverse=True):
        print(f'0x{va:08x} {size:6d}  {" ".join(tags):28s} {hint}')
    print(f'{len(rows)} functions', file=sys.stderr)


if __name__ == '__main__':
    main()
