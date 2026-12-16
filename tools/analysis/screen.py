"""List unclaimed game functions with tags that hint how hard they are to match,
or (--partials) the claimed ones that are close to 100%.

Usage: python3 -I tools/analysis/screen.py [--min-size N] [--max-size N] [--clean] [--calls ADDR]
       python3 -I tools/analysis/screen.py --partials [--max-lines N] [--min-size N] [--max-size N]

Reads data/functions.csv, build/report.json (run tools/check.sh first) and
orig/GrachtenRacer.exe. A function is unclaimed when the report has no entry
for it. Tags:

  stl        calls a claimed std:: vector, list, deque or algorithm (sort,
             _Destroy, _Ucopy, ...). Our build inlines helpers the game calls
             out of line (vector insert, _Destroy, sort), so these usually cap
             below 100% (docs/COMPILER.md).
  tree       uses a std::set/std::map: calls a claimed _Tree function or the
             game's out-of-line _Min/_Max (found by shape), or has the inlined
             iterator increment (mov a, [b + 4]; cmp b, [a + 8]). Write them
             with the game's <xtree> (tools/build/stl_patch.py); they still cap
             a little below 100%, as the game calls _Min out of line.
  stl?/tree? calls an unclaimed function that itself calls one of those, which
             is how vector growth (_Ucopy, _Ufill) usually shows up.
  iostream   calls a claimed iostream function. Not a blocker: the game's
             iostream is VC6 SP4's own (<ostream>), see gameinfo.cpp's writers.
  jumptable  has a `jmp [reg*4 + table]` switch; not a blocker, the
             sizes in functions.csv include the table.
  todo:N     calls N functions that nobody has claimed yet.

--clean keeps only functions without stl or tree tags (and their ? forms).
--calls ADDR keeps only functions that call ADDR (for example a reader's Close).

--partials lists claimed game functions below 100% (stubs and effective
matches left out), fewest differing lines first, with what the diff consists of:

  names      the lines differ only in a symbol's name: a wrong callee, or a
             global or vtable that is not annotated yet
  order      the same instructions with registers ignored, in another order
             or with other registers: source order, temporaries, parentheses
             (docs/COMPILER.md; tools/permute.py tries these)
  stack      as order, but stack offsets differ too: the frame layout
  fpu        x87 instructions differ: float expression shape, parentheses
  padding    only nop/int3 after the function in the original: a size in
             data/functions.csv that includes alignment padding. The inventory
             cuts padding since #556, so this means a size to fix in
             tools/analysis/functions.py, not in src/
  code       anything else
  jumptable  the original has a switch table; its entries differ as long as the
             code in front of them has another length

--max-lines N (default 20) hides functions with more differing lines.
The "left" column is the bytes still to win: size * (1 - score).
"""
import argparse, csv, json, os, re, sys
from collections import Counter
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from pe import PE
from disasm import function
import capstone

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
STL_RE = re.compile(r'std::(vector|list|deque|sort|_Sort|_Insertion|_Unguarded|_Median|_Destroy'
                    r'|_Ucopy|_Ufill|uninitialized|copy|fill)|vector<|list<|deque<')
TREE_RE = re.compile(r'std::(_Tree|set|map|multiset|multimap)\b|_Tree<|set<|map<')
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


REG_RE = re.compile(r'\b(e?[abcd]x|e?[sd]i|e?[sb]p|[abcd][lh])\b')
OFF_RE = re.compile(r'([-+]) 0x[0-9a-f]+\]')
NAME_RE = re.compile(r'\S.*? \((FUNCTION|DATA|VTABLE|STRING|FLOAT|OFFSET|POINTER|UNK|IMPORT|THUNK|LIBRARY)\)')


def diff_lines(entry):
    """The original-only and recomp-only lines of a reccmp report entry, without source refs."""
    orig, recomp = [], []
    for _, blocks in entry.get('diff', []):
        for block in blocks:
            orig += [line[1] for line in block.get('orig', [])]
            recomp += [line[1].split(' \t(')[0] for line in block.get('recomp', [])]
    return orig, recomp


def diff_kind(orig, recomp):
    if not recomp and all(l.strip() in ('nop', 'int3') for l in orig):
        return 'padding'
    def norm(lines, regex, repl):
        return Counter(regex.sub(repl, l) for l in lines)
    if len(orig) == len(recomp) and norm(orig, NAME_RE, 'NAME') == norm(recomp, NAME_RE, 'NAME'):
        return 'names'
    regs = lambda lines: Counter(REG_RE.sub('R', l) for l in lines)
    if regs(orig) == regs(recomp):
        return 'order'
    stack = lambda lines: Counter(OFF_RE.sub(r'\1 OFF]', REG_RE.sub('R', l)) for l in lines)
    if stack(orig) == stack(recomp):
        return 'stack'
    if any(l.startswith('f') for l in orig + recomp):
        return 'fpu'
    return 'code'


def partials(a, funcs, pe):
    report = json.load(open(os.path.join(ROOT, 'build', 'report.json')))['data']
    rows = []
    for e in report:
        va = int(e['address'], 16)
        size, region, _ = funcs.get(va, (0, '', ''))
        if region != 'game' or e.get('stub') or e.get('effective') or e['matching'] >= 1.0:
            continue
        if not a.min_size <= size <= a.max_size:
            continue
        orig, recomp = diff_lines(e)
        lines = len(orig) + len(recomp)
        if lines > a.max_lines:
            continue
        kind = diff_kind(orig, recomp)
        if any(i.mnemonic == 'jmp' and i.operands[0].type == capstone.x86.X86_OP_MEM
               and i.operands[0].mem.scale == 4 and i.operands[0].mem.disp
               for i in function(pe, va, size + 16) if i.address < va + size):
            kind += ' jumptable'
        rows.append((lines, -size, va, size, e['matching'], kind, e.get('name', '')))
    print(f'{"address":10s} {"size":>6s} {"score":>7s} {"left":>5s} {"lines":>5s}  {"kind":15s} name')
    for lines, _, va, size, score, kind, name in sorted(rows):
        print(f'0x{va:08x} {size:6d} {100 * score:6.2f}% {round(size * (1 - score)):5d} {lines:5d}  {kind:15s} {name[:90]}')
    print(f'{len(rows)} functions, {sum(r[3] for r in rows)} bytes', file=sys.stderr)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--partials', action='store_true')
    ap.add_argument('--max-lines', type=int, default=20)
    ap.add_argument('--min-size', type=int)
    ap.add_argument('--max-size', type=int, default=1 << 20)
    ap.add_argument('--clean', action='store_true')
    ap.add_argument('--calls', type=lambda s: int(s, 16))
    a = ap.parse_args()
    if a.min_size is None:
        a.min_size = 0 if a.partials else 100

    funcs = load_functions()
    pe = PE(os.path.join(ROOT, 'orig', 'GrachtenRacer.exe'))
    if a.partials:
        return partials(a, funcs, pe)
    claimed = load_report()

    def scan(va, size):
        callees, jumptable, tree_inc = set(), False, False
        prev = None
        for ins in function(pe, va, size + 16):
            if ins.address >= va + size:
                break
            # The iterator increment of VC6's <xtree>: _P = _Parent(_Ptr); _Ptr == _Right(_P).
            m = re.match(r'(\w+), dword ptr \[(\w+) \+ 4\]$', prev.op_str) if prev and prev.mnemonic == 'mov' else None
            if m and ins.mnemonic == 'cmp' and ins.op_str == f'{m.group(2)}, dword ptr [{m.group(1)} + 8]':
                tree_inc = True
            prev = ins
            if ins.mnemonic == 'call' and ins.operands[0].type == capstone.x86.X86_OP_IMM:
                callees.add(ins.operands[0].imm)
            elif ins.mnemonic == 'jmp' and ins.operands[0].type == capstone.x86.X86_OP_MEM \
                    and ins.operands[0].mem.scale == 4 and ins.operands[0].mem.disp:
                jumptable = True
        return callees, jumptable, tree_inc

    def is_min_max(va, size):
        # _Min/_Max: load the child, test its _Isnil byte, loop while it is clear.
        if size > 40:
            return False
        ops = [i.mnemonic for i in function(pe, va, size)]
        return ops[:10] == ['mov', 'mov', 'mov', 'test', 'jne', 'mov', 'mov', 'mov', 'test', 'je']

    min_max = {va for va, (size, region, hint) in funcs.items() if region == 'game' and is_min_max(va, size)}

    def calls_named(callees, regex):
        return any(regex.search(claimed[c]) for c in callees if c in claimed)

    # One level of propagation: an unclaimed helper that calls named STL code.
    helpers = {'stl': set(), 'tree': set()}
    for va, (size, region, hint) in funcs.items():
        if region == 'game' and va not in claimed:
            callees, _, tree_inc = scan(va, size)
            if calls_named(callees, STL_RE):
                helpers['stl'].add(va)
            if calls_named(callees, TREE_RE) or callees & min_max or tree_inc:
                helpers['tree'].add(va)

    rows = []
    for va, (size, region, hint) in sorted(funcs.items()):
        if region != 'game' or va in claimed or not a.min_size <= size <= a.max_size:
            continue
        callees, jumptable, tree_inc = scan(va, size)
        if a.calls is not None and a.calls not in callees:
            continue
        tags = []
        for tag, regex in (('stl', STL_RE), ('tree', TREE_RE)):
            if calls_named(callees, regex) or (tag == 'tree' and (callees & min_max or tree_inc)):
                tags.append(tag)
            elif callees & helpers[tag]:
                tags.append(tag + '?')
        if calls_named(callees, IO_RE):
            tags.append('iostream')
        if jumptable:
            tags.append('jumptable')
        if a.clean and any(t not in ('iostream', 'jumptable') for t in tags):
            continue
        todo = sum(1 for c in callees if c not in claimed and funcs.get(c, (0, 'game'))[1] == 'game')
        tags.append(f'todo:{todo}')
        rows.append((size, va, hint, tags))
    for size, va, hint, tags in sorted(rows, reverse=True):
        print(f'0x{va:08x} {size:6d}  {" ".join(tags):28s} {hint}')
    print(f'{len(rows)} functions', file=sys.stderr)


if __name__ == '__main__':
    main()
