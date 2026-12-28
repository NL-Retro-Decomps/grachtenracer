# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The Grachten Racer decomp contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
"""Write the target assembly of one original function for a decomp.me scratch.

Usage: .venv/bin/python -I tools/decompme_target.py 0x004a33f0 [--name DECORATED] [--no-build]

The output is GNU assembler in Intel syntax, ready to paste into decomp.me's
"Target assembly" box (see docs/DECOMPME.md). Addresses become names:

- jumps inside the function go to local labels, and switch tables after the
  function become .long lines that point at those labels;
- float and double constants get the name the compiler gives them
  (__real@4@... and __real@8@...);
- other functions and data get their decorated name when our build has them:
  after tools/check.sh, the names come from build/GrachtenRacer.pdb (read once
  with cvdump under Wine and kept in build/publics.json) and build/report.json.
  Anything else becomes FUN_<address> or DAT_<address>; the list at the top
  says which, so you can replace them with the names your C++ uses.

The function itself is named by --name, by our build, or FUN_<address>. Use the
same name as the diff label on decomp.me.
"""
import argparse
import json
import math
import os
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools' / 'analysis'))
from pe import PE  # noqa: E402
import capstone  # noqa: E402
from capstone import x86  # noqa: E402

ORIG = ROOT / 'orig' / 'GrachtenRacer.exe'
BUILD = ROOT / 'build'

# Library functions found so far (docs/COMPILER.md). Our build does not
# always contain them, so they are listed here.
KNOWN = {
    0x4d75d5: '??3@YAXPAX@Z',             # operator delete
    0x4b747f: '__purecall',
    0x4b85f2: '_rand',
    0x4d711d: '??0CString@@QAE@PBD@Z',    # CString::CString(LPCTSTR)
    0x4d6e24: '??0CString@@QAE@ABV0@@Z',  # CString::CString(const CString&)
}


def function_size(address):
    for line in (ROOT / 'data' / 'functions.csv').read_text().splitlines():
        if line.startswith('#') or line.startswith('address'):
            continue
        fields = line.split('|')
        if int(fields[0], 16) == address:
            return int(fields[1])
    sys.exit(f'0x{address:08x} is not the start of a function in data/functions.csv')


def real_name(value, width):
    """The compiler's name for a float (width 4) or double (width 8) constant:
    the value as an 80-bit x87 number in hex."""
    sign = 0x8000 if math.copysign(1.0, value) < 0 else 0
    value = abs(value)
    if value == 0:
        exponent, mantissa = 0, 0
    else:
        m, e = math.frexp(value)          # value = m * 2**e, 0.5 <= m < 1
        exponent, mantissa = e - 1 + 16383, int(m * 2 ** 64)
    return f'__real@{width}@{sign | exponent:04x}{mantissa:016x}'


def build_names():
    """Decorated names of our build, keyed by the original's address."""
    report, pdb = BUILD / 'report.json', BUILD / 'GrachtenRacer.pdb'
    if not (report.is_file() and pdb.is_file()):
        return {}
    cache = BUILD / 'publics.json'
    if cache.is_file() and cache.stat().st_mtime >= pdb.stat().st_mtime:
        publics = json.loads(cache.read_text())
    else:
        print('Reading the names in build/GrachtenRacer.pdb (once per build)...', file=sys.stderr)
        from reccmp.cvdump.runner import Cvdump
        result = Cvdump(str(pdb)).publics().run()
        publics = [[p.section, p.offset, p.name] for p in result.publics]
        cache.write_text(json.dumps(publics))
    ours = PE(str(BUILD / 'GrachtenRacer.exe'))
    by_recomp = {}
    for section, offset, name in publics:
        if 1 <= section <= len(ours.sections):
            by_recomp.setdefault(ours.sections[section - 1][1] + offset, name)
    names = {}
    for entry in json.loads(report.read_text())['data']:
        recomp = entry.get('recomp')
        if recomp and int(recomp, 16) in by_recomp:
            names[int(entry['address'], 16)] = by_recomp[int(recomp, 16)]
    return names


def quoted(name):
    return name if re.fullmatch(r'[A-Za-z_.$][\w.$]*', name) else f'"{name}"'


# add, or, adc, sbb, and, sub, xor, cmp and mov have two encodings for
# "register, register". The assembler picks one; {load} or {store} asks for the
# one the original has.
TWO_WAY = {*range(0x00, 0x04), *range(0x08, 0x0c), *range(0x10, 0x14), *range(0x18, 0x1c),
           *range(0x20, 0x24), *range(0x28, 0x2c), *range(0x30, 0x34), *range(0x38, 0x3c),
           *range(0x88, 0x8c)}


# Capstone and GNU as spell a few instructions differently.
GAS_NAMES = {'popal': 'popad', 'pushal': 'pushad'}

FULL_IMMEDIATE = {0x81, 0x69, 0x05, 0x0d, 0x15, 0x1d, 0x25, 0x2d, 0x35, 0x3d}


def unwritable(ins):
    """True for the few encodings GNU as can't be asked for in text."""
    ops = ins.operands
    # fadd st(0), st(0) and friends exist twice; as always picks the D8 form.
    if ins.opcode[0] in (0xdc, 0xde) and len(ops) == 2 and ins.op_str == 'st(0), st(0)':
        return True
    # An immediate written in full (81, 69, or the short eax/ax forms such as
    # 3D for cmp) where a 1-byte one would fit: as always picks the 1-byte form.
    if ins.opcode[0] in FULL_IMMEDIATE and ops and ops[-1].type == x86.X86_OP_IMM:
        bits = ops[-1].size * 8
        value = ops[-1].imm & ((1 << bits) - 1)
        if value >> (bits - 1):
            value -= 1 << bits
        return -128 <= value <= 127
    # A segment prefix on an instruction without a memory operand does nothing,
    # and the disassembly drops it (this happens in data that decodes as code).
    if any(b in (0x26, 0x2e, 0x36, 0x3e, 0x64, 0x65) for b in ins.prefix) \
            and not any(op.type == x86.X86_OP_MEM for op in ops):
        return True
    return False


def encoding(ins, branch):
    """Pseudo prefixes that make the assembler pick the original's encoding."""
    hints = []
    if len(ins.operands) == 2 and all(op.type == x86.X86_OP_REG for op in ins.operands):
        if ins.opcode[0] in TWO_WAY:
            hints.append('{load}' if ins.opcode[0] & 2 else '{store}')
    if branch and ins.operands and ins.operands[0].type == x86.X86_OP_IMM and ins.mnemonic != 'call':
        # A jump can be short (1-byte offset) or near (4-byte offset).
        hints.append('{disp8}' if ins.size == 2 else '{disp32}')
    elif any(op.type == x86.X86_OP_MEM for op in ins.operands) and ins.modrm is not None:
        # [esp] can be written with no offset, a 1-byte 0 or a 4-byte 0.
        mod = ins.modrm >> 6
        if mod == 1:
            hints.append('{disp8}')
        elif mod == 2:
            hints.append('{disp32}')
    return ''.join(h + ' ' for h in hints)


def disassemble(pe, start, end):
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    return list(md.disasm(pe.bytes(start, end - start), start))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    ap.add_argument('address', help='address of the function, for example 0x004a33f0')
    ap.add_argument('--name', help="the function's decorated name, for example ?SetVolume@MENullAudioManager@@UAEXM@Z")
    ap.add_argument('--no-build', action='store_true', help="don't read names from our build")
    args = ap.parse_args()

    start = int(args.address, 16)
    end = start + function_size(start)
    pe = PE(str(ORIG))
    image_end = max(va + size for _, va, size, _, _ in pe.sections)
    names = {} if args.no_build else build_names()
    names = {**KNOWN, **names}

    # Switch tables sit after the code, inside the function's size. Code ends
    # where the first table starts.
    code_end = end
    for ins in disassemble(pe, start, end):
        if ins.address >= code_end:
            break
        for op in ins.operands:
            if op.type == x86.X86_OP_MEM and start <= op.mem.disp < end and op.mem.base == 0:
                code_end = min(code_end, op.mem.disp)
    instructions = [i for i in disassemble(pe, start, code_end) if i.address < code_end]

    labels = {}

    def label(address):
        return labels.setdefault(address, f'.L{address:x}')

    tables = []   # (address, ['.long .Lx', ...] or ['.byte ...'])
    pos = code_end
    while pos + 4 <= end and start <= pe.u32(pos) < code_end:
        tables.append((pos, f'.long {label(pe.u32(pos))}'))
        pos += 4
    if pos < end:
        tables.append((pos, '.byte ' + ', '.join(f'0x{b:02x}' for b in pe.bytes(pos, end - pos))))

    placeholders = []

    def symbol(address, fpu_width=None):
        if start <= address < end:
            return label(address)
        if address in names:
            return quoted(names[address])
        if fpu_width and pe.contains(address, '.rdata'):
            fmt = '<f' if fpu_width == 4 else '<d'
            return quoted(real_name(struct.unpack(fmt, pe.bytes(address, fpu_width))[0], fpu_width))
        kind = 'FUN' if pe.contains(address, '.text') else 'DAT'
        name = f'{kind}_{address:08x}'
        if name not in placeholders:
            placeholders.append(name)
        return name

    lines = []
    covered = instructions[-1].address + instructions[-1].size if instructions else start
    for ins in instructions:
        text = ins.op_str
        branch = ins.group(capstone.CS_GRP_JUMP) or ins.group(capstone.CS_GRP_CALL)
        for op in ins.operands:
            if op.type == x86.X86_OP_IMM and branch:
                text = text.replace(f'0x{op.imm:x}', symbol(op.imm), 1)
            elif op.type == x86.X86_OP_IMM and pe.base <= op.imm < image_end:
                text = text.replace(f'0x{op.imm:x}', f'offset {symbol(op.imm)}', 1)
            elif op.type == x86.X86_OP_MEM and pe.base <= op.mem.disp < image_end:
                fpu = op.size if ins.mnemonic.startswith('f') and op.size in (4, 8) else None
                text = text.replace(f'0x{op.mem.disp:x}', symbol(op.mem.disp, fpu), 1)
        outside_short = branch and ins.size == 2 and ins.operands and ins.operands[0].type == x86.X86_OP_IMM \
            and not start <= ins.operands[0].imm < end
        if outside_short:
            # A 1-byte jump out of the function can't point at a name in an object
            # file; keep the original bytes.
            raw = ', '.join(f'0x{b:02x}' for b in ins.bytes)
            lines.append((ins.address, f'.byte {raw}  # {ins.mnemonic} {ins.op_str}'))
        elif unwritable(ins) and text == ins.op_str:
            raw = ', '.join(f'0x{b:02x}' for b in ins.bytes)
            lines.append((ins.address, f'.byte {raw}  # {ins.mnemonic} {ins.op_str}'))
        else:
            mnemonic = GAS_NAMES.get(ins.mnemonic, ins.mnemonic)
            lines.append((ins.address, encoding(ins, branch) + f'{mnemonic} {text}'.strip()))
    if covered < code_end:
        # Bytes that don't decode as a whole instruction (the inventory's size
        # can end inside one, or the range holds data).
        lines.append((covered, '.byte ' + ', '.join(f'0x{b:02x}' for b in pe.bytes(covered, code_end - covered))))

    own = args.name or names.get(start) or f'FUN_{start:08x}'
    out = []
    if placeholders:
        out.append('# Not yet named: replace these with the decorated names your C++ uses')
        out.append('# (decomp.me shows them in its output after you compile).')
        for name in placeholders:
            out.append(f'#   {name}')
        out.append('')
    out.append(f'.globl {quoted(own)}')
    out.append(f'{quoted(own)}:')
    for address, text in lines + tables:
        if address in labels:
            out.append(f'{labels[address]}:')
        out.append(f'    {text}')
    print('\n'.join(out))
    print(f'Diff label: {own}', file=sys.stderr)


if __name__ == '__main__':
    main()
