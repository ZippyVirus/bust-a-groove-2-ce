# exe dead-function scan: function starts never referenced (jal/j/word/lui-addiu) from exe or any DBI_ overlay in BUST2.BIN
import bag,struct,re,sys
sys.path.insert(0,'C:/Bust a Groove 2 CE/tools')
exe=bag.exe; d=exe.data; base=exe.base
TEXT_END=0x80010000+0x4E800
# gather all DBI bodies in BUST2.BIN recursively
blobs=[('exe',base,d)]
def walk(b,depth=0):
    if b[:4]==b'DFS_':
        n=struct.unpack_from('<I',b,4)[0]
        for i in range(n):
            o,s=struct.unpack_from('<II',b,8+8*i); walk(b[o:o+s],depth+1)
    elif b[:4]==b'DBI_':
        size=struct.unpack_from('<I',b,4)[0]; blobs.append(('dbi',None,b[12:12+size]))
BIN=bag.BIN
n=struct.unpack_from('<I',BIN,4)[0]
for i in range(n):
    o,s=struct.unpack_from('<II',BIN,8+8*i); walk(BIN[o:o+s])
print('blobs',len(blobs),file=sys.stderr)
refs=set()
for kind,bb,b in blobs:
    for off in range(0,len(b)-3,4):
        w=struct.unpack_from('<I',b,off)[0]
        op=w>>26
        if op in (2,3): refs.add(0x80000000|((w&0x3ffffff)<<2))
        if 0x80010000<=w<TEXT_END: refs.add(w)
    # lui/addiu pairs
    lui={}
    for off in range(0,len(b)-3,4):
        w=struct.unpack_from('<I',b,off)[0]; op=w>>26; rs=(w>>21)&31; rt=(w>>16)&31; imm=w&0xffff
        if op==0xf: lui[rt]=(imm<<16,off)
        elif op in (9,0xd) and rs in lui and off-lui[rs][1]<64:
            v=(lui[rs][0]+(imm if op==0xd else (imm-0x10000 if imm&0x8000 else imm)))&0xffffffff
            refs.add(v)
# find function starts in exe: instruction after jr ra + delay slot, skipping nops
starts=[]
W=[struct.unpack_from('<I',d,i)[0] for i in range(0,TEXT_END-base,4)]
i=0
for k in range(len(W)-2):
    if W[k]==0x03E00008:
        j=k+2
        while j<len(W) and W[j]==0: j+=1
        starts.append(base+4*j)
starts=sorted(set(starts))
# skip data (start must look like code: addiu sp or lui etc) - accept anything
dead=[]
for idx,s in enumerate(starts):
    if s>=TEXT_END: continue
    if s not in refs:
        e=starts[idx+1] if idx+1<len(starts) else TEXT_END
        # only if region has real code (contains jr ra)
        dead.append((s,e))
# merge consecutive
m=[]
for s,e in dead:
    if m and m[-1][1]>=s: m[-1][1]=e
    else: m.append([s,e])
tot=0
for s,e in m:
    tot+=e-s
    print('%08X-%08X %5d'%(s,e,e-s))
print('total',tot)

# refine: drop regions that are branch targets from outside, and report first instruction
btargets=[]
for k,w in enumerate(W):
    op=w>>26; rt=(w>>16)&31
    if op in (4,5,6,7) or (op==1):
        off=w&0xffff; off=off-0x10000 if off&0x8000 else off
        btargets.append((base+4*k, base+4*k+4+4*off))
print('---refined---')
tot=0
for s,e in m:
    if s==0x80038270: continue
    ext=[src for src,t in btargets if s<=t<e and not (s<=src<e)]
    first=W[(s-base)//4]
    ok = not ext
    if ok: tot+=e-s
    print('%08X-%08X %5d first=%08X %s'%(s,e,e-s,first,'OK' if ok else 'branched-into from %s'%','.join('%08X'%x for x in ext[:3])))
print('refined total',tot)
