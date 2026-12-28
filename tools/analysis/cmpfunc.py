# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The Grachten Racer decomp contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
"""Compare a compiled function against the original binary.

Usage: python3 -I cmpfunc.py ORIG.exe OBJ SYMBOL_SUBSTRING ADDR [ADDR...]
       python3 -I cmpfunc.py ORIG.exe OBJ --map map.txt   (lines: ADDR SYMBOL_SUBSTRING)
Relocated bytes are compared as wildcards. Trailing int3/nop padding is ignored.
"""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from pe import PE
from coff import COFF
import disasm as dis
import capstone


def strip_pad(code):
    end = len(code)
    while end and code[end - 1] in (0x90, 0xcc):
        end -= 1
    return end


def compare(pe, code, masked, addr):
    n = strip_pad(code)
    orig = pe.bytes(addr, n)
    diff = [i for i in range(n) if i not in masked and code[i] != orig[i]]
    # For a whole-function check, the original must also end here (next byte is padding or a new function).
    return n, diff, orig


def show(pe, code, masked, addr, n):
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    a = list(md.disasm(bytes(code[:n]), addr))
    b = dis.function(pe, addr)
    for i in range(max(len(a), len(b))):
        l = f"{a[i].mnemonic} {a[i].op_str}" if i < len(a) else ''
        r = f"{b[i].mnemonic} {b[i].op_str}" if i < len(b) else ''
        mark = '  ' if l == r else '!='
        print(f"   {mark} {l:42s} | {r}")


def main():
    pe = PE(sys.argv[1]); obj = COFF(sys.argv[2])
    if sys.argv[3] == '--map':
        pairs = [l.split() for l in open(sys.argv[4]) if l.strip() and not l.startswith('#')]
        pairs = [(p[1], int(p[0], 16)) for p in pairs]
    else:
        pairs = [(sys.argv[3], int(a, 16)) for a in sys.argv[4:]]
    funcs = list(obj.functions())
    ok = 0
    for sub, addr in pairs:
        cand = [f for f in funcs if sub in f[0]]
        if not cand:
            print(f"{addr:08x} {sub}: no symbol"); continue
        name, code, masked = cand[0]
        n, diff, orig = compare(pe, code, masked, addr)
        target = dis.function(pe, addr)
        tsize = target[-1].address + target[-1].size - addr
        pct = 100.0 * (n - len(diff)) / max(n, tsize)
        status = 'MATCH' if not diff and n == tsize else f'{pct:5.1f}%'
        ok += status == 'MATCH'
        print(f"{addr:08x} {status:6s} {name} (ours {n} bytes, orig {tsize} bytes)")
        if status != 'MATCH' and '-v' in sys.argv:
            show(pe, code, masked, addr, n)
    print(f"{ok}/{len(pairs)} matching")


if __name__ == '__main__':
    main()
