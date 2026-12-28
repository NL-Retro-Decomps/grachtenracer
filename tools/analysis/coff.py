# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The Grachten Racer decomp contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
"""Minimal COFF (.obj) reader for MSVC 6 objects: sections, symbols, relocations."""
import struct


class COFF:
    def __init__(self, path):
        d = self.raw = open(path, 'rb').read()
        machine, nsec, _, symptr, nsym, optsz, _ = struct.unpack_from('<HHIIIHH', d, 0)
        strtab = symptr + nsym * 18
        def name(raw8):
            if raw8[:4] == b'\0\0\0\0':
                o = strtab + struct.unpack_from('<I', raw8, 4)[0]
                return d[o:d.index(b'\0', o)].decode('latin-1')
            return raw8.rstrip(b'\0').decode('latin-1')
        self.sections = []
        for i in range(nsec):
            o = 20 + optsz + i * 40
            sname = name(d[o:o + 8])
            size, ptr, relptr, _, nrel = struct.unpack_from('<IIIIH', d, o + 16)
            relocs = [struct.unpack_from('<IIH', d, relptr + k * 10) for k in range(nrel)]
            self.sections.append({'name': sname, 'data': d[ptr:ptr + size], 'relocs': relocs})
        self.symbols = []
        i = 0
        while i < nsym:
            o = symptr + i * 18
            sname = name(d[o:o + 8])
            value, secnum, typ, cls, naux = struct.unpack_from('<IhHBB', d, o + 8)
            self.symbols.append({'name': sname, 'value': value, 'section': secnum, 'type': typ, 'class': cls, 'index': i})
            i += 1 + naux

    def functions(self):
        """Yield (symbol name, code bytes, relocated byte offsets) for each function symbol."""
        for s in self.symbols:
            if s['section'] > 0 and (s['type'] >> 4) == 2 and s['class'] in (2, 3):
                sec = self.sections[s['section'] - 1]
                starts = sorted(x['value'] for x in self.symbols if x['section'] == s['section'] and (x['type'] >> 4) == 2 and x['class'] in (2, 3))
                nxt = next((v for v in starts if v > s['value']), len(sec['data']))
                code = sec['data'][s['value']:nxt]
                masked = set()
                for va, _, typ in sec['relocs']:
                    if s['value'] <= va < nxt:
                        masked.update(range(va - s['value'], va - s['value'] + 4))
                yield s['name'], code, masked
