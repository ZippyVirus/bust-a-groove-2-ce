"""Function-level diff JP vs USA BAG1 Hiro overlay (masked opcodes)."""
import struct,difflib
def kids(b):
    n=struct.unpack_from('<I',b,4)[0]; return [b[o:o+s] for o,s in (struct.unpack_from('<II',b,8+8*i) for i in range(n))]
E='C:/Bust a Groove 2 CE/extracted/'
def load(p,base,entries):
    d=kids(open(E+p,'rb').read())[3]; size=struct.unpack_from('<I',d,4)[0]; b=d[12:12+size]+b'\0'*4
    ws=[struct.unpack_from('<I',b,o)[0] for o in range(0,size-3,4)]
    starts=set(entries)
    for w in ws:
        if w>>26==3:
            t=(w&0x3ffffff)<<2|0x80000000
            if base<=t<base+size: starts.add(t)
    for i in range(len(ws)-2):
        if ws[i]==0x03E00008: starts.add(base+4*(i+2))
    starts={s for s in starts if base+0x18<=s<base+size-4}
    starts=sorted(starts); fns=[]
    for k,s in enumerate(starts):
        e=starts[k+1] if k+1<len(starts) else base+4*len(ws)
        fns.append((s,[ws[(a-base)//4] for a in range(s,e,4)]))
    return fns
def mask(w):
    op=w>>26
    if op in (2,3): return op<<26
    if op in (15,9,13,35,43,33,37,41,32,36,40): return w&0xFFFF0000
    return w
J=load('BAG1_JPN/PLAYER1/P_HIROA1.DFS',0x801D5888,[0x801d6458,0x801d6544,0x801d6b58,0x801d6d68,0x801d6e88])
U=load('BAG1_USA/PLAYER1E/P_HIROA1.DFS',0x801DA778,[0x801db2ec,0x801db3e4,0x801db958,0x801dbb44,0x801dbc28])
used=set()
for s,ws in J:
    best=None
    for t,vs in U:
        r=difflib.SequenceMatcher(None,[mask(x) for x in ws],[mask(x) for x in vs],autojunk=False).ratio()
        if best is None or r>best[0]: best=(r,t,len(vs))
    print(f'JP {s:08X} {len(ws)*4:5d}  ~ US {best[1]:08X} {best[2]*4:5d}  {best[0]:.2f}')
