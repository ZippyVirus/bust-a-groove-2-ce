# xrefs to an address range in all BAG2 images
from mdis import *
lo=int(sys.argv[1],16); hi=int(sys.argv[2],16) if len(sys.argv)>2 else lo+1
ims=['b2exe']+['b2ov:%d:8008F6C0'%i for i in range(2,7)]+['b2st:%d'%e for e in range(231,246)]
def scan(data,base,tag):
    n=len(data)//4; W=struct.unpack_from('<%dI'%n,data,0)
    for i,w in enumerate(W):
        if w>>26==0x0f:
            rt=(w>>16)&31; h=w&0xffff
            for j in range(i+1,min(n,i+30)):
                v=W[j]; op=v>>26
                if op in (9,0x20,0x21,0x23,0x24,0x25,0x28,0x29,0x2b) and ((v>>21)&31)==rt:
                    l=v&0xffff; l=l-0x10000 if l&0x8000 else l
                    a=((h<<16)+l)&0xffffffff
                    if lo<=a<hi: print(tag,'%08x'%(base+4*j),{9:'addiu',0x20:'lb',0x21:'lh',0x23:'lw',0x24:'lbu',0x25:'lhu',0x28:'sb',0x29:'sh',0x2b:'sw'}[op],'%08x'%a)
                if (op==0x0f and ((v>>16)&31)==rt) or v==0x03e00008: break
for im in ims:
    d,b=image(im); scan(d,b,im)
seenb=set()
for e in list(range(87,123)):
    b=[d for p,k,n,d in rows_of(bag2_entry(e)) if k=='DBI_'][0][12:]
    scan(b,0x801CC510 if e%2==0 else 0x801D3B64,'char%d'%e)
