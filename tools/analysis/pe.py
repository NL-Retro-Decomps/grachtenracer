# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The Grachten Racer decomp contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
"""Minimal PE32 image loader: maps sections by virtual address."""
import struct


class PE:
    def __init__(self, path):
        self.raw = open(path, 'rb').read()
        d = self.raw
        pe = struct.unpack_from('<I', d, 0x3c)[0]
        nsec = struct.unpack_from('<H', d, pe + 6)[0]
        osz = struct.unpack_from('<H', d, pe + 20)[0]
        self.base = struct.unpack_from('<I', d, pe + 24 + 28)[0]
        self.sections = []
        for i in range(nsec):
            o = pe + 24 + osz + i * 40
            name = d[o:o + 8].rstrip(b'\0').decode()
            vs, va, rs, rp = struct.unpack_from('<IIII', d, o + 8)
            self.sections.append((name, self.base + va, max(vs, rs), rp, rs))

    def section(self, name):
        return next(s for s in self.sections if s[0] == name)

    def off(self, va):
        for name, sva, size, rp, rs in self.sections:
            if sva <= va < sva + size:
                return rp + (va - sva) if va - sva < rs else None
        return None

    def u32(self, va):
        o = self.off(va)
        return None if o is None else struct.unpack_from('<I', self.raw, o)[0]

    def bytes(self, va, n):
        o = self.off(va)
        return self.raw[o:o + n]

    def cstr(self, va):
        o = self.off(va)
        return self.raw[o:self.raw.index(b'\0', o)].decode('latin-1')

    def contains(self, va, secname):
        _, sva, size, _, _ = self.section(secname)
        return sva <= va < sva + size
