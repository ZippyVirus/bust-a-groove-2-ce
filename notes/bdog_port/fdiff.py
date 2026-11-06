"""Function-by-function diff of B-Dog vs Hamm BAG1 P1 overlays (normalized listings).
Overlay-local data/bss addresses are rebased (B-Dog data/bss + 0x1D4 = Hamm's) and code
addresses replaced by function names, so only real differences remain. Read-only helper."""
import re, difflib, sys
PAIRS = [('node_map',0x801DA7C8,0x801DA7C8),('hand',0x801DA84C,0x801DA8C0),('attack',0x801DAAE4,0x801DAC14),
 ('blink',0x801DAC44,0x801DAD74),('frame',0x801DAD48,0x801DAE78),('init',0x801DB064,0x801DB164),
 ('hit',0x801DB0B0,0x801DB2F8),('dispatch',0x801DB4CC,0x801DB714),('hold',0x801DB588,0x801DB7D0),
 ('rise',0x801DB664,0x801DB8AC),('fall',0x801DB86C,0x801DBA40),('wobble',0x801DB9C8,0x801DBB9C),
 ('end',0x801DBB28,0x801DBCFC),('draw',0x801DBBD4,0x801DBDA8),('_end',0x801DBCD4,0x801DBEA8)]
def load(fn):
    L=[]
    for line in open(fn):
        m=re.match(r'([0-9A-F]{8}): ([0-9A-F]{8})  (.*)',line)
        if m: L.append((int(m.group(1),16),m.group(3)))
    return L
S=load('shop_usa_p1.lst'); H=load('ham_usa_p1.lst')
def norm(L,which):
    fn={ (p[1] if which==0 else p[2]):p[0] for p in PAIRS}
    datab = 0x801DBCD4 if which==0 else 0x801DBEA8
    out=[]
    for a,t in L:
        t=re.sub(r'0x801d[0-9a-f]{4}',lambda m: fn.get(int(m.group(0),16),'L'),t)
        m=re.search(r'; [\[=]([0-9A-F]{8})',t)
        if m:
            v=int(m.group(1),16)
            if v>=datab and v<datab+0x200: t=t[:m.start()]+'; D+%X'%(v-datab)
        t=re.sub(r'-0x4[0-9a-f]{3}\(','LO(',t); t=re.sub(r'addiu (\$\w+), (\$\w+), -0x4[0-9a-f]{3}',r'addiu \1, \2, LO',t)
        out.append((a,t))
    return out
S=norm(S,0); H=norm(H,1)
def rng(L,a,b): return [x for x in L if a<=x[0]<b]
only=sys.argv[1:] 
for i,(n,sa,ha) in enumerate(PAIRS[:-1]):
    if only and n not in only: continue
    s=rng(S,sa,PAIRS[i+1][1]); h=rng(H,ha,PAIRS[i+1][2])
    sm=difflib.SequenceMatcher(None,[t for _,t in s],[t for _,t in h],autojunk=False)
    print(f'===== {n}: BDOG {sa:08X} ({len(s)} ins)  HAMM {ha:08X} ({len(h)} ins)  ratio {sm.ratio():.3f}')
    for op,i1,i2,j1,j2 in sm.get_opcodes():
        if op=='equal': continue
        print(f'  -- {op}')
        for a,t in s[i1:i2]: print(f'   B {a:08X} {t}')
        for a,t in h[j1:j2]: print(f'   H {a:08X} {t}')
