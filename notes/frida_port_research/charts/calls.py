# find jal callers of target(s) in all BAG2 images (exe, top overlays, stage DBIs, char DBIs)
from mdis import *
targets=[int(x,16) for x in sys.argv[1:]]
ims=['b2exe']+['b2ov:%d:8008F6C0'%i for i in range(2,7)]+['b2st:%d'%e for e in range(231,246)]
def jals(data,base):
    n=len(data)//4; W=struct.unpack_from('<%dI'%n,data,0)
    for i,w in enumerate(W):
        if w>>26==3: yield base+4*i, 0x80000000|((w&0x3ffffff)<<2)
for im in ims:
    data,base=image(im)
    for a,t in jals(data,base):
        if t in targets: print(im,'%08x -> %08x'%(a,t))
# char overlays: entries 87-122, P1 copy base 801CC510 / P2 801D3B64 -> try both
for e in range(87,123):
    b=[d for p,k,n,d in rows_of(bag2_entry(e)) if k=='DBI_'][0][12:]
    for base in (0x801CC510,0x801D3B64):
        for a,t in jals(b,base):
            if t in targets: print('char%d@%x'%(e,base),'%08x -> %08x'%(a,t))
