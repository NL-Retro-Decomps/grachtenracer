# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The Grachten Racer decomp contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
"""Convert an Alcohol 120% .mdf (raw 2448-byte Mode 1 sectors with subchannel) to a 2048-byte ISO."""
import sys
src, dst = sys.argv[1], sys.argv[2]
with open(src, 'rb') as f, open(dst, 'wb') as o:
    head = f.read(16); f.seek(0)
    assert head[:12] == b'\x00' + b'\xff' * 10 + b'\x00' and head[15] == 1, 'not raw Mode 1'
    while (b := f.read(2448)) and len(b) == 2448:
        o.write(b[16:16 + 2048])
