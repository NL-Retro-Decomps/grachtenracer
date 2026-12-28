# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The Grachten Racer decomp contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
"""Recover MSVC RTTI: classes, base classes and vtables from a PE32 image.

Usage: python3 -I rtti.py GrachtenRacer.exe [--json out.json]
"""
import json, struct, sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from pe import PE


def bases(pe, tds, pchd):
    """Base class names from a ClassHierarchyDescriptor, excluding the class itself."""
    n, arr = pe.u32(pchd + 8), pe.u32(pchd + 12)
    out = []
    for i in range(1, n or 0):
        bcd = pe.u32(arr + 4 * i)
        td = pe.u32(bcd) if bcd else None
        if td in tds:
            out.append(tds[td])
    return out


def demangle(name):
    """'.?AVCFoo@@' -> 'CFoo' (simple class names only)."""
    if name.startswith('.?AV') or name.startswith('.?AU'):
        return name[4:].rstrip('@').replace('@', '::') if '?$' not in name else name
    return name


def main():
    pe = PE(sys.argv[1])
    data = pe.section('.data'); rdata = pe.section('.rdata')
    raw = pe.raw
    # TypeDescriptors: {vftable*, spare, ".?AV...@@"} in .data
    tds = {}
    _, dva, dsize, drp, drs = data
    i = raw.find(b'.?A', drp, drp + drs)
    while i != -1:
        name = raw[i:raw.index(b'\0', i)].decode('latin-1')
        tds[dva + (i - drp) - 8] = name
        i = raw.find(b'.?A', i + 1, drp + drs)
    # CompleteObjectLocators in .rdata: {0, offset, cdOffset, pTD, pCHD}
    _, rva, rsize, rrp, rrs = rdata
    cols = {}
    for o in range(rrp, rrp + rrs - 20, 4):
        sig, off, cdo, ptd, pchd = struct.unpack_from('<IIIII', raw, o)
        if sig == 0 and ptd in tds and pe.contains(pchd, '.rdata'):
            cols[rva + (o - rrp)] = (off, ptd, pchd)
    # vtables: a pointer to a COL followed by function pointers into .text
    text = pe.section('.text')
    vtables = []
    for o in range(rrp, rrp + rrs - 4, 4):
        p = struct.unpack_from('<I', raw, o)[0]
        if p in cols:
            vt = rva + (o - rrp) + 4
            entries = []
            while True:
                f = pe.u32(vt + 4 * len(entries))
                if f is None or not pe.contains(f, '.text'):
                    break
                if len(entries) and (vt + 4 * len(entries)) in [rva + (q - rrp) + 4 for q in []]:
                    break
                entries.append(f)
                if pe.u32(vt + 4 * len(entries)) in cols:
                    break
            off, ptd, pchd = cols[p]
            vtables.append({'class': tds[ptd], 'offset': off, 'vtable': vt, 'entries': entries,
                            'bases': bases(pe, tds, pchd)})
    out = {'type_descriptors': len(tds), 'cols': len(cols), 'vtables': vtables}
    if '--json' in sys.argv:
        json.dump(out, open(sys.argv[sys.argv.index('--json') + 1], 'w'), indent=1)
    print(f"{len(tds)} type descriptors, {len(cols)} object locators, {len(vtables)} vtables")
    for v in vtables:
        print(f"{v['vtable']:08x} {v['class']:50s} off={v['offset']:<3d} n={len(v['entries'])}")


if __name__ == '__main__':
    main()
