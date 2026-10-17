# find instruction sequences computing x*K for K of interest (shift/add/sub idioms)
import bag,struct,sys
INTEREST={9,18,19,36,38,72,76,0x98,0x90,13,26,52,14,28}
def scan(name,m):
    d=m.data; n=len(d)//4
    W=[struct.unpack_from('<I',d,4*i)[0] for i in range(n)]
    out=[]
    for i in range(n):
        w=W[i]
        if w>>26!=0 or (w&0x3f)!=0: continue  # sll
        rd=(w>>11)&31; rt=(w>>16)&31; sa=(w>>6)&31
        if rd==0 or rt==0 or sa==0: continue
        mul={rd:1<<sa, rt:1}; src=rt
        best=None
        for j in range(i+1,min(n,i+10)):
            x=W[j]; op=x>>26
            if op!=0: 
                # other writes kill
                rtx=(x>>16)&31
                if op in (0x08,0x09,0x0c,0x0d,0x0e,0x0f,0x0a,0x0b,0x20,0x21,0x23,0x24,0x25,0x22,0x26) and rtx in mul and rtx!=src: del mul[rtx]
                if op in (0x08,0x09,0x0c,0x0d,0x0e,0x0f,0x0a,0x0b,0x20,0x21,0x23,0x24,0x25,0x22,0x26) and rtx==src: break
                continue
            f=x&0x3f; rs_=(x>>21)&31; rt_=(x>>16)&31; rd_=(x>>11)&31; sa_=(x>>6)&31
            if f==0 and rt_ in mul: mul[rd_]=mul[rt_]<<sa_
            elif f==0x21 and rs_ in mul and rt_ in mul: mul[rd_]=mul[rs_]+mul[rt_]
            elif f==0x23 and rs_ in mul and rt_ in mul: mul[rd_]=mul[rs_]-mul[rt_]
            else:
                if rd_==src: break
                if rd_ in mul: del mul[rd_]
                continue
            if rd_!=src and mul.get(rd_) in INTEREST and (j-i)>=2:
                best=(j,mul[rd_])
        if best: out.append((m.base+4*i,m.base+4*best[0],best[1]))
    return out
mods=[('exe',bag.exe)]+[('o%d'%k,v) for k,v in bag.OVL.items()]
for name,m in mods:
    r=scan(name,m)
    # dedupe by end addr
    seen=set()
    for a,b,k in r:
        if b in seen: continue
        seen.add(b); print('%s %08X..%08X x%d'%(name,a,b,k))
