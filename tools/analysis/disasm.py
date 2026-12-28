# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The Grachten Racer decomp contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
"""Disassemble functions from a PE32 image.

Usage: python3 -I disasm.py IMAGE ADDR [ADDR ...]
The function end is found by following branches and switch tables: it stops at a ret/jmp past the
furthest local target. The tables behind the code are not printed.
"""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from pe import PE
import capstone


def function(pe, va, limit=0x4000):
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    code = pe.bytes(va, limit)
    out, far = [], va
    for ins in md.disasm(code, va):
        out.append(ins)
        if ins.group(capstone.CS_GRP_JUMP) and ins.operands and ins.operands[0].type == capstone.x86.X86_OP_IMM:
            t = ins.operands[0].imm
            if va <= t < va + limit:
                far = max(far, t)
        if ins.mnemonic == 'jmp' and ins.operands[0].type == capstone.x86.X86_OP_MEM and ins.operands[0].mem.scale == 4:
            table = ins.operands[0].mem.disp
            while va < table < va + limit and va <= (pe.u32(table) or 0) < va + limit:
                far = max(far, pe.u32(table))
                table += 4
        end = ins.address + ins.size
        if ins.mnemonic in ('ret', 'retn') or (ins.mnemonic == 'jmp' and ins.id and end > far):
            if end > far:
                break
    return out


def fmt(ins):
    return f"{ins.address:08x}  {ins.bytes.hex():24s} {ins.mnemonic} {ins.op_str}"


if __name__ == '__main__':
    pe = PE(sys.argv[1])
    for a in sys.argv[2:]:
        va = int(a, 16)
        ins = function(pe, va)
        size = ins[-1].address + ins[-1].size - va
        print(f"; function {va:08x} size {size}")
        for i in ins:
            print(fmt(i))
        print()
