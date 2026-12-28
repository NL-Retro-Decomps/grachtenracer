# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The Grachten Racer decomp contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
"""List game functions that nobody has written yet, with how often functions like them match,
or (--partials) the written ones that are close to 100%.

Usage: python3 -I tools/analysis/screen.py [--min-size N] [--max-size N] [--clean] [--calls ADDR]
       python3 -I tools/analysis/screen.py --partials [--max-lines N] [--min-size N] [--max-size N]

Reads data/functions.csv, build/report.json (run tools/check.sh first) and
orig/GrachtenRacer.exe. Unwritten means no entry in the report, or a STUB.

The "odds" column is measured, not a guess: of the written functions that call
the same C++ library helper, how many match (effective matches included). A
function that calls several helpers gets the lowest of their numbers, and the
helper is named behind it. A helper counts from 5 written functions on. Large
functions match less often, so the odds are never higher than the share of
written functions of about the same size (half to double) that match. Low odds mean that our build tends to inline what the game calls, or the
other way round (docs/COMPILER.md). Tags:

  stub       claimed in src/ as a STUB: the class and the signature are there
  asm        has cpuid, rdtsc or an frndint in an ebp frame: inline assembly in
             the original, which this project does not allow. Skip it.
  jumptable  has a `jmp [reg*4 + table]` switch; not a blocker, the sizes in
             functions.csv include the table.
  todo:N     calls N functions that nobody has written yet

vector::insert has two entries: "(EH)" when the caller has an exception frame,
where push_back gives the original's call, and "(no EH)" when it has none.

--clean keeps only functions with odds of 30% or more and without the asm tag.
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
MIN_WRITTEN = 5    # written functions a helper needs before its number counts
MIN_SAMPLE = 100   # smaller functions match too easily to say much
CLEAN_ODDS = 0.3


def load_functions():
    with open(os.path.join(ROOT, 'data', 'functions.csv')) as f:
        rows = [l for l in f if not l.startswith('#')]
    out = {}
    for r in csv.DictReader(rows, delimiter='|'):
        out[int(r['address'], 16)] = (int(r['size']), r['region'], r['hint'])
    return out


def load_report():
    d = json.load(open(os.path.join(ROOT, 'build', 'report.json')))
    return {int(e['address'], 16): e for e in d['data']}


def helper_name(name):
    """`vector::insert` for `std::vector<A,std::allocator<A> >::insert(...)`, None outside std."""
    name = re.sub(r'\boperator(<<|>>|<|>|->)', 'operator', name)
    depth, plain = 0, ''
    for c in name:
        if c in '<(':
            depth += 1
        elif c in '>)':
            depth -= 1
        elif depth == 0:
            plain += c
    m = re.match(r'(?:class |struct )?std::(.+)', plain)
    return m.group(1).strip() if m else None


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
    report = load_report()
    written = {va: e for va, e in report.items() if not e.get('stub')}
    names = {va: helper_name(e.get('name') or '') for va, e in report.items()}

    def scan(va, size):
        """The direct callees, the std:: helpers among them, and whether there is a jump table or assembly."""
        callees, jumptable, asm = set(), False, False
        code = [i for i in function(pe, va, size + 16) if i.address < va + size]
        eh_frame = any('fs:[0]' in i.op_str for i in code[:12])
        ebp_frame = [i.mnemonic + ' ' + i.op_str for i in code[:2]] == ['push ebp', 'mov ebp, esp']
        for ins in code:
            if ins.mnemonic == 'call' and ins.operands[0].type == capstone.x86.X86_OP_IMM:
                callees.add(ins.operands[0].imm)
            elif ins.mnemonic == 'jmp' and ins.operands[0].type == capstone.x86.X86_OP_MEM \
                    and ins.operands[0].mem.scale == 4 and ins.operands[0].mem.disp:
                jumptable = True
            elif ins.mnemonic in ('cpuid', 'rdtsc') or (ins.mnemonic == 'frndint' and ebp_frame):
                asm = True
        helpers = {names[c] for c in callees if names.get(c)}
        if 'vector::insert' in helpers:
            helpers.remove('vector::insert')
            helpers.add('vector::insert (EH)' if eh_frame else 'vector::insert (no EH)')
        return callees, helpers, jumptable, asm

    # How often the written functions match, by the helpers they call.
    count, sizes = {}, []
    for va, e in written.items():
        size, region, _ = funcs.get(va, (0, '', ''))
        if region != 'game' or size < MIN_SAMPLE or e.get('type') != 1 or names[va]:
            continue
        matched = bool(e.get('effective') or e['matching'] >= 1.0)
        sizes.append((size, matched))
        for h in scan(va, size)[1]:
            c = count.setdefault(h, [0, 0])
            c[0] += matched
            c[1] += 1

    def size_odds(size):
        near = [m for s, m in sizes if size / 2 <= s <= size * 2]
        if len(near) < MIN_WRITTEN:
            near = [m for _, m in sorted(sizes)[-MIN_WRITTEN:]]
        return sum(near) / len(near) if near else 0

    rows = []
    for va, (size, region, hint) in sorted(funcs.items()):
        if region != 'game' or va in written or not a.min_size <= size <= a.max_size:
            continue
        callees, helpers, jumptable, asm = scan(va, size)
        if a.calls is not None and a.calls not in callees:
            continue
        known = [(count[h][0] / count[h][1], h) for h in helpers if count.get(h, [0, 0])[1] >= MIN_WRITTEN]
        odds, hardest = min([*known, (size_odds(size), '')])
        if a.clean and (asm or odds < CLEAN_ODDS):
            continue
        tags = [t for t, on in (('stub', va in report), ('asm', asm), ('jumptable', jumptable)) if on]
        todo = sum(1 for c in callees if c not in written and funcs.get(c, (0, 'library'))[1] == 'game')
        tags.append(f'todo:{todo}')
        why = f'{hardest} {count[hardest][0]}/{count[hardest][1]}' if hardest else ''
        rows.append((size, va, 0 if asm else odds, why, tags, (report.get(va) or {}).get('name') or hint))
    print(f'{"address":10s} {"size":>6s} {"odds":>5s}  {"hardest helper":34s} {"tags":20s} name or hint')
    for size, va, odds, why, tags, name in sorted(rows, reverse=True):
        print(f'0x{va:08x} {size:6d} {100 * odds:4.0f}%  {why[:34]:34s} {" ".join(tags):20s} {name[:80]}')
    print(f'{len(rows)} functions, {sum(r[0] for r in rows)} bytes', file=sys.stderr)


if __name__ == '__main__':
    main()
