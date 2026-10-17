import struct, capstone, os
ROOT = os.path.join(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))), 'extracted', 'USA') + os.sep
EXE=open(ROOT+'SLUS_011.59','rb').read()
BIN=open(ROOT+'BUST2.BIN','rb').read()
EXE_BASE=0x80010000
def exe_bytes(): return EXE[0x800:]
def entry(i, data=BIN):
    o,s=struct.unpack_from('<II',data,8+8*i); return data[o:o+s]
def entry_off(i):
    return struct.unpack_from('<II',BIN,8+8*i)
def ovl(i):
    e=entry(i); assert e[:4]==b'DBI_'; size=struct.unpack_from('<I',e,4)[0]; return e[12:12+size]
class Mem:
    def __init__(s, base, data): s.base=base; s.data=data
    def u8(s,a): return s.data[a-s.base]
    def u16(s,a): return struct.unpack_from('<H',s.data,a-s.base)[0]
    def s16(s,a): return struct.unpack_from('<h',s.data,a-s.base)[0]
    def u32(s,a): return struct.unpack_from('<I',s.data,a-s.base)[0]
    def has(s,a): return s.base<=a<s.base+len(s.data)
exe=Mem(EXE_BASE, exe_bytes())
OVL={n:Mem(0x8008F6C0, ovl(n)) for n in (2,3,4,5,6)}
md=capstone.Cs(capstone.CS_ARCH_MIPS, capstone.CS_MODE_MIPS32+capstone.CS_MODE_LITTLE_ENDIAN)
md.detail=False
class _I:
    def __init__(s,a,mn,op): s.address=a; s.mnemonic=mn; s.op_str=op
def dis(m, a, n):
    out=[]
    for k in range(n):
        off=a-m.base+4*k
        if off+4>len(m.data): break
        r=list(md.disasm(m.data[off:off+4], a+4*k))
        out.append(r[0] if r else _I(a+4*k,'.word','0x%08X'%int.from_bytes(m.data[off:off+4],'little')))
    return out
def pdis(m,a,n):
    for i in dis(m,a,n): print('%08X: %-8s %s'%(i.address,i.mnemonic,i.op_str))
def xrefs(m, target, window=40):
    """find lui+addiu/lw/sw/etc pairs computing address near target (hi/lo) ; returns list of (addr, insn, computed)"""
    import collections
    res=[]
    d=m.data
    lui={}
    for off in range(0,len(d)-3,4):
        w=struct.unpack_from('<I',d,off)[0]
        op=w>>26; rs=(w>>21)&31; rt=(w>>16)&31; imm=w&0xffff; simm=imm-0x10000 if imm&0x8000 else imm
        a=m.base+off
        if op==0x0f: lui[rt]=(imm<<16, a); continue
        if op in (0x09,0x23,0x21,0x25,0x20,0x24,0x2b,0x29,0x28,0x22,0x26,0x2a,0x2e) and rs in lui and a-lui[rs][1]<window*4:
            v=(lui[rs][0]+simm)&0xffffffff
            if target[0]<=v<target[1]: res.append((a,v,op))
    return res
