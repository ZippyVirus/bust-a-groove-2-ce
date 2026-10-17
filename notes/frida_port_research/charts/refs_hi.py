# list all lui+lo constant refs in an image whose target lies in [lo,hi)
from mdis import *
im,lo,hi=sys.argv[1],int(sys.argv[2],16),int(sys.argv[3],16)
data,base=image(im)
n=len(data)//4; W=struct.unpack_from('<%dI'%n,data,0)
from collections import defaultdict
seen=defaultdict(list)
for i,w in enumerate(W):
    if w>>26==3:
        t=0x80000000|((w&0x3ffffff)<<2)
        if lo<=t<hi: seen[t].append(('jal',base+4*i))
    if w>>26==0x0f:
        rt=(w>>16)&31; h=w&0xffff
        for j in range(i+1,min(n,i+30)):
            v=W[j]; op=v>>26
            if op in (9,0x20,0x21,0x23,0x24,0x25,0x28,0x29,0x2b) and ((v>>21)&31)==rt:
                l=v&0xffff; l=l-0x10000 if l&0x8000 else l
                a=((h<<16)+l)&0xffffffff
                if lo<=a<hi: seen[a].append((['lb','lh','lw','lbu','lhu','sb','sh','sw','addiu'][[0x20,0x21,0x23,0x24,0x25,0x28,0x29,0x2b,9].index(op)],base+4*j))
            if op==0x0f and ((v>>16)&31)==rt: break
for a in sorted(seen):
    print('%08x'%a, ' '.join('%s@%08x'%x for x in sorted(set(seen[a]))[:8]))
