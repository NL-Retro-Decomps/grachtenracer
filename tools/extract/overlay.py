# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The Grachten Racer decomp contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
"""Copy a service-pack tree over an install tree, matching existing names case-insensitively."""
import os, sys, shutil
src, dst = sys.argv[1], sys.argv[2]
def resolve(base, rel):
    cur = base
    for part in rel.split('/'):
        hit = next((e for e in os.listdir(cur) if e.lower() == part.lower()), None) if os.path.isdir(cur) else None
        cur = os.path.join(cur, hit or part)
    return cur
n = r = 0
for root, _, files in os.walk(src):
    for f in files:
        rel = os.path.relpath(os.path.join(root, f), src).replace(os.sep, '/')
        d = resolve(dst, rel); r += os.path.exists(d); n += 1
        os.makedirs(os.path.dirname(d), exist_ok=True); shutil.copy2(os.path.join(root, f), d)
print(f'{n} files copied, {r} replaced existing')
