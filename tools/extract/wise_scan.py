# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The Grachten Racer decomp contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
import sys, zlib, struct, os
data = open(sys.argv[1],'rb').read(); out = sys.argv[2]; mv = memoryview(data)
def try_at(pos):
    d = zlib.decompressobj(-15); chunks=[]; p=pos
    try:
        while not d.eof and p < len(data):
            chunks.append(d.decompress(mv[p:p+65536])); p += 65536
            if sum(map(len,chunks)) > 64<<20: return None
    except zlib.error: return None
    if not d.eof: return None
    buf = b''.join(chunks); used = p - pos - len(d.unused_data)
    if pos+used+4 > len(data): return None
    crc = struct.unpack_from('<I', data, pos+used)[0]
    if crc != zlib.crc32(buf): return None
    return buf, used
pos = 0x3a00; n = 0
while pos < len(data):
    r = try_at(pos)
    if r:
        buf, used = r
        ext = 'exe' if buf[:2]==b'MZ' else 'bin'
        open(os.path.join(out, f'{n:04d}_{pos:08x}.{ext}'),'wb').write(buf); n+=1
        pos += used + 4
    else: pos += 1
print('streams', n)
