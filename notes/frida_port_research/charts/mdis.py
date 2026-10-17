"""mdis.py: capstone MIPS disassembly helper.
Images: 'b2exe' (SLUS_011.59), 'b1exe' (SCUS_942.63), 'b2ov3' (BUST2.BIN #3 @0x8008F6C0),
'b2st:<entry>' (stage DBI @0x801DB1B8), 'b1dbi:<relpath>[:base]' etc.
usage: python mdis.py IMAGE START END   |  python mdis.py IMAGE xref ADDR (find lui/addiu refs to ADDR hi/lo)"""
from common import *
import capstone
def image(name):
    if name=='b2exe':
        d=open(os.path.join(ROOT,'extracted','USA','SLUS_011.59'),'rb').read(); return d[0x800:],0x80010000
    if name=='b1exe':
        d=open(os.path.join(B1,'SCUS_942.63'),'rb').read(); return d[0x800:],0x80010000
    if name=='b2ov3':
        b=bag2_entry(3); return b[12:],0x8008F6C0
    if name.startswith('b2ov:'):
        _,e,base=name.split(':'); return bag2_entry(int(e))[12:],int(base,16)
    if name.startswith('b2st:'):
        e=int(name.split(':')[1]); b=[d for p,k,n,d in rows_of(bag2_entry(e)) if p=='/0'][0]; return b[12:],0x801DB1B8
    if name.startswith('b2ch:'):
        _,e,bs=name.split(':'); b=[d for p,k,n,d in rows_of(bag2_entry(int(e))) if k=='DBI_'][0]; return b[12:],int(bs,16)
    if name.startswith('b1:'):
        parts=name.split(':'); rel=parts[1]; sub=parts[2]; base=int(parts[3],16)
        b=open(os.path.join(B1,rel),'rb').read()
        if sub!='-': b=[d for p,k,n,d in rows_of(b) if p=='/'+sub][0]
        return b[12:],base
    raise SystemExit('bad image')
md=capstone.Cs(capstone.CS_ARCH_MIPS, capstone.CS_MODE_MIPS32+capstone.CS_MODE_LITTLE_ENDIAN)
def dis(data,base,start,end):
    out=[]
    for a in range(start,end,4):
        w=data[a-base:a-base+4]
        ins=list(md.disasm(w,a))
        out.append('%08x: %s %s'%(a,ins[0].mnemonic,ins[0].op_str) if ins else '%08x: .word %s'%(a,w[::-1].hex()))
    return out
def xrefs(data,base,target):
    """find lui hi + (addiu/lw/sw/lb..) lo pairs near each other referencing target (+-0x40)"""
    res=[]
    n=len(data)//4
    W=struct.unpack_from('<%dI'%n,data,0)
    for i,w in enumerate(W):
        if w>>26==0x0f:
            rt=(w>>16)&31; hi=w&0xffff
            for j in range(i+1,min(n,i+40)):
                v=W[j]; op=v>>26
                if op in (9,0x20,0x21,0x23,0x24,0x25,0x28,0x29,0x2b) and ((v>>21)&31)==rt:
                    lo=v&0xffff; lo=lo-0x10000 if lo&0x8000 else lo
                    addr=((hi<<16)+lo)&0xffffffff
                    if abs(addr-target)<=0x40: res.append((base+4*j,addr))
    return res
if __name__=='__main__':
    data,base=image(sys.argv[1])
    if sys.argv[2]=='xref':
        t=int(sys.argv[3],16)
        for a,v in xrefs(data,base,t): print('%08x -> %08x'%(a,v))
    else:
        s=int(sys.argv[2],16); e=int(sys.argv[3],16)
        print('\n'.join(dis(data,base,s,e)))
