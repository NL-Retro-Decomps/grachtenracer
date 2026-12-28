# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The Grachten Racer decomp contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
"""Discover every function in the .text section of a PE32 image (MSVC 6 code).

Seeds: the entry point, vtable entries, direct call targets, and pointers from data into .text.
From each seed the code is followed (jumps, jump tables) to find the function's extent;
trailing alignment padding (nop, int3) is not part of a function. The tables of a switch that
VC6 puts behind the code (the jump table, and the byte table that picks an entry of it) are.

Usage: python3 -I functions.py IMAGE [--csv out.csv]
"""
import re, struct, sys, os
from collections import deque
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from pe import PE
import capstone
from capstone import x86

PAD = (0x90, 0xcc)
# The prolog of a function with __try: push -1; push <scope table>; push <handler>; mov eax, fs:[0]
SEH_PROLOG = re.compile(rb'\x6a\xff\x68(....)\x68....\x64\xa1\0\0\0\0', re.S)


class Analyzer:
    def __init__(self, path, try_end=None):
        """try_end: read the scope tables of __try only for functions below this address
        (default: all of them)."""
        self.pe = PE(path)
        _, self.tva, self.tsize, rp, rs = self.pe.section('.text')
        self.code = self.pe.raw[rp:rp + rs]
        self.tend = self.tva + len(self.code)
        self.md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        self.md.detail = True
        self.md.skipdata = False
        self.cache = {}
        self.fill_gaps = '--no-fill-gaps' not in sys.argv
        self.except_blocks = self.read_scope_tables(try_end or self.tend)

    def in_text(self, a):
        return self.tva <= a < self.tend

    def read_scope_tables(self, try_end):
        """Find the __except filters and handlers: {address of the prolog's push -1: [blocks]}.

        Only the scope table points to them, but they are part of the function with the __try:
        they use its stack frame, and its PDB size includes them. A scope is (enclosing scope,
        filter, handler). The filter of a __finally is 0; that block is called and is left alone."""
        tables = {}
        for m in SEH_PROLOG.finditer(self.code):
            table = struct.unpack('<I', m[1])[0]
            if not self.in_text(table):  # C++ exception handling pushes a stub in .text instead
                tables[self.tva + m.start()] = table
        out = {}
        for at, table in tables.items():
            if at >= try_end:
                continue
            blocks, p, n = [], table, 0
            while p == table or p not in tables.values():
                outer, filt, handler = (self.pe.u32(p + 4 * k) for k in range(3))
                if handler is None or not self.in_text(handler) or not (outer == 0xffffffff or outer < n):
                    break
                if filt:
                    blocks += [filt, handler]
                p, n = p + 12, n + 1
            out[at] = blocks
        return out

    def insn(self, a):
        if a not in self.cache:
            off = a - self.tva
            got = next(self.md.disasm(self.code[off:off + 16], a), None)
            self.cache[a] = got
        return self.cache[a]

    def jump_table(self, ins):
        """Read `jmp dword ptr [reg*4 + table]` targets."""
        op = ins.operands[0]
        if op.type != x86.X86_OP_MEM or op.mem.scale != 4 or op.mem.base != 0:
            return []
        table, out = op.mem.disp, []
        while len(out) < 512:
            t = self.pe.u32(table + 4 * len(out))
            if t is None or not self.in_text(t):
                break
            out.append(t)
        return out

    def trace(self, start, starts):
        """Follow code from start. Returns (covered addresses, call targets, end)."""
        seen, calls, todo = set(), set(), deque([start])
        blocks = set()
        while todo:
            a = todo.popleft()
            while self.in_text(a) and a not in seen:
                if a != start and a in starts and a not in blocks:
                    break  # ran into another function
                ins = self.insn(a)
                if ins is None:
                    break
                seen.add(a)
                for t in self.except_blocks.get(a, ()):
                    blocks.add(t); todo.append(t)
                nxt = a + ins.size
                m = ins.mnemonic
                if m in ('push', 'mov'):
                    for op in ins.operands:
                        if op.type == x86.X86_OP_IMM and self.in_text(op.imm) and self.boundary(op.imm):
                            calls.add(op.imm)  # function address taken (callback)
                if m == 'call':
                    op = ins.operands[0]
                    if op.type == x86.X86_OP_IMM and self.in_text(op.imm):
                        calls.add(op.imm)
                elif m == 'jmp':
                    op = ins.operands[0]
                    if op.type == x86.X86_OP_IMM:
                        t = op.imm
                        if self.in_text(t) and t >= start and t not in starts:
                            blocks.add(t); todo.append(t)
                        elif self.in_text(t):
                            calls.add(t)  # tail call
                    elif op.type == x86.X86_OP_MEM:
                        for t in self.jump_table(ins):
                            blocks.add(t); todo.append(t)
                    break
                elif m.startswith('j') or m.startswith('loop'):
                    op = ins.operands[0]
                    if op.type == x86.X86_OP_IMM and self.in_text(op.imm):
                        blocks.add(op.imm); todo.append(op.imm)
                elif m in ('ret', 'retf', 'int3', 'hlt'):
                    break
                a = nxt
        end = max((x + self.insn(x).size for x in seen), default=start)
        return seen, calls, end

    def seeds(self, vtable_entries):
        """Returns (certain starts, addresses that data in .rdata / .data may point to)."""
        pe = self.pe
        s = set()
        hdr = struct.unpack_from('<I', pe.raw, 0x3c)[0]
        s.add(pe.base + struct.unpack_from('<I', pe.raw, hdr + 24 + 16)[0])
        s.update(vtable_entries)
        # pointers from .rdata / .data into .text that sit right after padding or a return
        pointed = set()
        for sec in ('.rdata', '.data'):
            _, va, size, rp, rs = pe.section(sec)
            for o in range(rp, rp + rs - 3, 4):
                t = struct.unpack_from('<I', pe.raw, o)[0]
                # The end of the string "MSWHEEL_ROLLMSG" reads as 0x0047534d, which is padding.
                if self.in_text(t) and self.boundary(t) and self.code[t - self.tva] not in PAD:
                    pointed.add(t)
        for blocks in self.except_blocks.values():
            pointed.difference_update(blocks)
        return s, pointed - s

    def boundary(self, a):
        """True if a looks like a function start (after padding/ret, or 16-byte aligned after padding)."""
        if a == self.tva:
            return True
        prev = self.code[a - self.tva - 1]
        if prev in PAD or prev == 0xc3:
            return True
        if a - self.tva >= 3 and self.code[a - self.tva - 3] == 0xc2:
            return True
        return False

    def inside_insn(self, a, code):
        """True if a is in the middle of an instruction of code (instruction addresses)."""
        return a not in code and any(x in code and x + self.insn(x).size > a for x in range(a - 14, a))

    def run(self, vtable_entries):
        starts, pointed = self.seeds(vtable_entries)
        funcs, code = {}, set()
        todo = deque(sorted(starts))
        while todo:
            a = todo.popleft()
            if a in funcs:
                continue
            seen, calls, end = self.trace(a, starts)
            funcs[a] = end
            code |= seen
            for c in calls:
                if c not in starts:
                    starts.add(c); todo.append(c)
            if not todo and pointed:
                # Data can look like a pointer: the key name "ESC" reads as 0x00435345. Such an
                # address in the middle of an instruction found so far is not a function.
                more = {t for t in pointed if t not in starts and not self.inside_insn(t, code)}
                pointed = set()
                starts |= more
                todo.extend(sorted(more))
        # Retrace now that all starts are known, so functions stop at their neighbours.
        for a in sorted(funcs):
            _, _, funcs[a] = self.trace(a, starts)
        self.clamp(funcs)
        self.split_tail_jumps(funcs, starts)
        tabled = self.add_switch_tables(funcs, starts)
        if not self.fill_gaps:
            return funcs
        # Fill gaps: code after padding that nothing references (e.g. unreferenced virtuals).
        changed = True
        while changed:
            changed = False
            order = sorted(funcs)
            for i, a in enumerate(order):
                e = funcs[a]
                nxt = order[i + 1] if i + 1 < len(order) else self.tend
                g = e
                while g < nxt and self.code[g - self.tva] in PAD:
                    g += 1
                # A switch table can end right where the next function starts, without padding.
                after_code = g > e or a in tabled
                if g < nxt and g not in funcs and g % 16 == 0 and after_code and self.insn(g) is not None:
                    starts.add(g)
                    _, calls, end = self.trace(g, starts)
                    funcs[g] = end
                    changed = True
        self.clamp(funcs)
        self.trim_padding(funcs)
        return funcs

    def split_tail_jumps(self, funcs, starts):
        """Give a function its own entry when only the stub right before it jumps to it.

        A global object's exit code is `mov ecx, <object>; jmp <destructor>`. When the linker
        put the destructor right behind it, trace() takes the jump for a branch inside one
        function. They are two functions when the jump goes to the first 16-byte boundary
        behind the code and its padding, when nothing before it leaves the stack changed or
        branches past the padding, and when nothing behind it branches back."""
        for a in sorted(funcs):
            code = sorted(x for x in self.trace(a, starts)[0] if x < funcs[a])
            for x in code:
                ins = self.insn(x)
                if ins.mnemonic in ('push', 'pop', 'leave') or 'esp' in ins.op_str:
                    break
                if ins.mnemonic != 'jmp' or ins.operands[0].type != x86.X86_OP_IMM:
                    continue
                t = ins.operands[0].imm
                if not x < t < funcs[a] or t % 16 or t in starts:
                    continue
                e = max(y + self.insn(y).size for y in code if y < t)
                if e == t or any(self.code[p - self.tva] not in PAD for p in range(e, t)):
                    continue
                if any(self.branches_across(y, t) for y in code if y != x):
                    continue
                starts.add(t)
                funcs[t] = self.trace(t, starts)[2]
                funcs[a] = e
                break

    def branches_across(self, a, border):
        """True if the jump at a goes from one side of border to the other."""
        ins = self.insn(a)
        if not ins.mnemonic.startswith('j') or ins.operands[0].type != x86.X86_OP_IMM:
            return False
        return (a < border) != (ins.operands[0].imm < border)

    def add_switch_tables(self, funcs, starts):
        """Count the switch tables that VC6 puts right behind a function's code.

        The PDB sizes of our build include them, so without this a function with such a switch
        could never compare equal. A jump table runs while its entries point into the function;
        a byte table while its values are entries of the jump table. Returns the functions that
        have tables."""
        order = sorted(funcs)
        tabled = set()
        for i, a in enumerate(order):
            code_end = funcs[a]
            limit = order[i + 1] if i + 1 < len(order) else self.tend
            if code_end >= limit:
                continue
            seen, _, _ = self.trace(a, starts)
            jump, byte = {}, set()
            for x in seen:
                ins = self.insn(x)
                for op in ins.operands:
                    if op.type != x86.X86_OP_MEM or not code_end <= op.mem.disp < limit:
                        continue
                    if ins.mnemonic == 'jmp' and op.mem.scale == 4:
                        jump[op.mem.disp] = 0
                    elif op.size == 1 and ins.mnemonic in ('mov', 'movzx'):
                        byte.add(op.mem.disp)
            tables = sorted([*jump, *byte])
            end = code_end
            for k, t in enumerate(tables):
                stop = tables[k + 1] if k + 1 < len(tables) else limit
                p = t
                if t in jump:
                    while p + 4 <= stop and a <= self.pe.u32(p) < code_end:
                        p += 4
                    jump[t] = (p - t) // 4
                else:
                    entries = max((jump[j] for j in jump if j < t), default=0)
                    while p < stop and self.code[p - self.tva] < entries:
                        p += 1
                end = max(end, p)
            if end > code_end:
                funcs[a] = end
                tabled.add(a)
        return tabled

    def trim_padding(self, funcs):
        """Leave the alignment padding after a function out of its size.

        A trace can run over the nops that follow a call that does not return (a throw) or
        reach its neighbour and be clamped there; either way the size then ends in padding.
        The PDB sizes of our build never include padding, so reccmp would list every one of
        those nops as a difference. Only whole padding instructions are cut: the function's
        code, decoded from its start, must end exactly where the padding begins."""
        for a, e in funcs.items():
            k = e
            while k > a and self.code[k - 1 - self.tva] in PAD:
                k -= 1
            if k == e or k == a:
                continue
            off = a - self.tva
            end = a
            for ins in self.md.disasm(self.code[off:k - self.tva], a):
                end = ins.address + ins.size
            if end == k:
                funcs[a] = k

    @staticmethod
    def clamp(funcs):
        order = sorted(funcs)
        for i, a in enumerate(order[:-1]):
            funcs[a] = min(funcs[a], order[i + 1])


def main():
    import json
    img = sys.argv[1]
    a = Analyzer(img)
    vt = []
    rtti = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'rtti.py')
    import subprocess, tempfile
    with tempfile.NamedTemporaryFile(suffix='.json') as f:
        subprocess.run([sys.executable, '-I', rtti, img, '--json', f.name], check=True, capture_output=True)
        for v in json.load(open(f.name))['vtables']:
            vt.extend(v['entries'])
    funcs = a.run(vt)
    covered = sum(e - s for s, e in funcs.items())
    print(f'{len(funcs)} functions, {covered} of {len(a.code)} .text bytes covered ({100 * covered / len(a.code):.1f}%)')
    if '--csv' in sys.argv:
        out = sys.argv[sys.argv.index('--csv') + 1]
        with open(out, 'w') as f:
            f.write('address|size\n')
            for s in sorted(funcs):
                f.write(f'{s:08x}|{funcs[s] - s}\n')


if __name__ == '__main__':
    main()
