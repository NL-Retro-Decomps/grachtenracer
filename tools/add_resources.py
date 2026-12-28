#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The Grachten Racer decomp contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
"""Make a copy of our build that can be started: add the original's resources.

Usage: python3 -I tools/add_resources.py [output.exe]    (default: build/play/GrachtenRacer.exe)

The build has no resource section, so the dialogs, icons, version and texts the
game loads from its exe are missing. They belong to the game and may not be in
this repository, so this script copies them from your own orig/GrachtenRacer.exe.

build/GrachtenRacer.exe, which reccmp compares, is only read. The copy contains
game data: never commit or share it.
"""
import hashlib
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
ORIGINAL = ROOT / 'orig' / 'GrachtenRacer.exe'
BUILT = ROOT / 'build' / 'GrachtenRacer.exe'
SHA1 = '47095d93715433ebafb8e2f585716186d070ff32'

RESOURCE_DIRECTORY = 2    # index in the optional header's data directories
READ_INITIALIZED = 0x40000040


def align(value, step):
    return (value + step - 1) // step * step


class Pe:
    """The header fields of a 32-bit PE file that this script needs."""

    def __init__(self, data, name):
        self.data = data
        self.pe = struct.unpack_from('<I', data, 0x3c)[0]
        if data[:2] != b'MZ' or data[self.pe:self.pe + 4] != b'PE\0\0':
            sys.exit(f'{name}: not a PE file')
        self.count, optional_size = struct.unpack_from('<H12xH', data, self.pe + 6)
        self.optional = self.pe + 24
        if struct.unpack_from('<H', data, self.optional)[0] != 0x10b:
            sys.exit(f'{name}: not a 32-bit PE file')
        self.table = self.optional + optional_size
        self.section_step, self.file_step = struct.unpack_from('<II', data, self.optional + 32)
        self.headers_size = struct.unpack_from('<I', data, self.optional + 60)[0]
        self.directory = self.optional + 96 + 8 * RESOURCE_DIRECTORY

    def sections(self):
        for i in range(self.count):
            at = self.table + 40 * i
            name = bytes(self.data[at:at + 8]).rstrip(b'\0')
            yield (name, *struct.unpack_from('<IIII', self.data, at + 8))  # virtual size, rva, raw size, raw offset


def move_resources(section, root, old_rva, new_rva):
    """Correct the addresses of the resources for the section's new place."""
    seen = set()

    def walk(directory):
        if directory in seen:
            return
        seen.add(directory)
        named, numbered = struct.unpack_from('<HH', section, directory + 12)
        for i in range(named + numbered):
            target = struct.unpack_from('<I', section, directory + 16 + 8 * i + 4)[0]
            if target & 0x80000000:
                walk(root + (target & 0x7fffffff))
            elif root + target not in seen:
                entry = root + target
                seen.add(entry)
                rva = struct.unpack_from('<I', section, entry)[0]
                if not old_rva <= rva < old_rva + len(section):
                    sys.exit(f'a resource lies outside the resource section (rva {rva:#x})')
                struct.pack_into('<I', section, entry, rva - old_rva + new_rva)

    walk(root)


def add_resources(original, built):
    source = Pe(original, ORIGINAL.name)
    target = Pe(bytearray(built), BUILT.name)
    data = target.data
    directory_rva, directory_size = struct.unpack_from('<II', original, source.directory)
    for _, virtual_size, rva, raw_size, raw in source.sections():
        if rva <= directory_rva < rva + max(virtual_size, raw_size):
            break
    else:
        sys.exit('the original has no resource section')
    if struct.unpack_from('<I', data, target.directory)[0]:
        sys.exit('our build already has resources')
    header = target.table + 40 * target.count
    if header + 40 > target.headers_size or any(data[header:header + 40]):
        sys.exit('no room for another section header')

    section = bytearray(original[raw:raw + min(virtual_size, raw_size)])
    new_rva = max(align(r + max(v, s), target.section_step) for _, v, r, s, _ in target.sections())
    move_resources(section, directory_rva - rva, rva, new_rva)

    new_raw = align(len(data), target.file_step)
    size = align(len(section), target.file_step)
    data.extend(bytes(new_raw - len(data)))
    data.extend(section + bytes(size - len(section)))
    struct.pack_into('<8sIIIIIIHHI', data, header, b'.rsrc', len(section), new_rva, size, new_raw, 0, 0, 0, 0,
                     READ_INITIALIZED)
    struct.pack_into('<H', data, target.pe + 6, target.count + 1)
    initialized = struct.unpack_from('<I', data, target.optional + 8)[0]
    struct.pack_into('<I', data, target.optional + 8, initialized + size)
    struct.pack_into('<I', data, target.optional + 56, align(new_rva + len(section), target.section_step))
    struct.pack_into('<I', data, target.optional + 64, 0)  # the checksum; 0 means none
    struct.pack_into('<II', data, target.directory, directory_rva - rva + new_rva, directory_size)
    return bytes(data), len(section)


def main():
    output = Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / 'build' / 'play' / 'GrachtenRacer.exe'
    for path in (ORIGINAL, BUILT):
        if not path.exists():
            sys.exit(f'{path} is missing' + (' (run tools/check.sh first)' if path == BUILT else ''))
        if output.exists() and output.samefile(path):
            sys.exit(f'refusing to overwrite {path}')
    original = ORIGINAL.read_bytes()
    if hashlib.sha1(original).hexdigest() != SHA1:
        sys.exit(f'{ORIGINAL} is not the expected version (SHA-1 {SHA1})')
    data, size = add_resources(original, BUILT.read_bytes())
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_bytes(data)
    print(f'{output}: our build with {size} bytes of resources. Never commit or share this file.')


if __name__ == '__main__':
    main()
