# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The Grachten Racer decomp contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
import sys, struct
d=open(sys.argv[1],'rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]
r=d.find(b'Rich',0,pe); key=struct.unpack_from('<I',d,r+4)[0]
s=d.find(struct.pack('<I',0x536e6144^key),0,r)
for o in range(s+16,r,8):
    a,c=struct.unpack_from('<II',d,o); a^=key; c^=key
    print(f'  prodid {a>>16:3d} build {a&0xffff:5d} count {c}')
opt=pe+24; nsec=struct.unpack_from('<H',d,pe+6)[0]; osz=struct.unpack_from('<H',d,pe+20)[0]
secs=[struct.unpack_from('<IIII',d,pe+24+osz+i*40+8) for i in range(nsec)]
def off(rva):
    for vs,va,rs,rp in secs:
        if va<=rva<va+max(vs,rs): return rva-va+rp
imp=struct.unpack_from('<I',d,opt+96+8)[0]
o=off(imp)
while True:
    oft,_,_,name,ft=struct.unpack_from('<IIIII',d,o)
    if not name: break
    n=d[off(name):d.index(b'\0',off(name))].decode()
    t=off(oft or ft); fns=[]
    while True:
        v=struct.unpack_from('<I',d,t)[0]
        if not v: break
        fns.append(f'#{v&0xffff}' if v&0x80000000 else d[off(v)+2:d.index(b'\0',off(v)+2)].decode()); t+=4
    print(n,len(fns),' '.join(fns[:12]))
    o+=20
