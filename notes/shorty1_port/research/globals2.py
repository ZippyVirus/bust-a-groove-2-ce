import capstone,struct,sys
from pathlib import Path
from collections import defaultdict
md=capstone.Cs(capstone.CS_ARCH_MIPS,capstone.CS_MODE_MIPS32+capstone.CS_MODE_LITTLE_ENDIAN); md.detail=True
def kids(b):
    n=struct.unpack_from('<I',b,4)[0]; return [b[o:o+s] for o,s in (struct.unpack_from('<II',b,8+8*i) for i in range(n))]
def scan(path,base,end):
    d=kids(open(path,'rb').read())[0]; size=struct.unpack_from('<I',d,4)[0]; B=d[12:12+size]
    hi={}; g=defaultdict(list)
    for a in range(base,end,4):
        o=a-base; L=list(md.disasm(B[o:o+4],a))
        if not L: hi.clear(); continue
        i=L[0]
        if i.mnemonic=='lui': hi[i.operands[0].reg]=i.operands[1].imm<<16; continue
        ops=i.operands; r=None
        if ops and ops[-1].type==capstone.mips.MIPS_OP_MEM: r,imm=ops[-1].mem.base,ops[-1].mem.disp
        elif len(ops)==3 and ops[2].type==capstone.mips.MIPS_OP_IMM and i.mnemonic=='addiu': r,imm=ops[1].reg,ops[2].imm
        if r is not None and r in hi:
            v=(hi[r]+imm)&0xFFFFFFFF
            if not base<=v<base+0x8000: g[v].append(a)
        try: _,w=i.regs_access()
        except Exception: w=[]
        for reg in w: hi.pop(reg,None)
        if i.mnemonic in('jr','j','jal','jalr') or i.mnemonic.startswith('b'): pass
        if i.mnemonic=='jr' and i.op_str=='$ra': hi.clear()
    return g
s=scan(str(Path(__file__).resolve().parents[3]/'extracted')+'/BAG1_USA/STAGEE/ST_SYOW.DFS',0x801E17B0,0x801E4C90)
k=scan(str(Path(__file__).resolve().parents[3]/'extracted')+'/BAG1_USA/STAGEE/ST_KERY.DFS',0x801E17B0,0x801E3800)
print('Shorty stage globals (rough; * = Kelly stage does not use this exact address)')
for v in sorted(s):
    if 0x80000000<=v<0x80200000: print(('*' if v not in k else ' ')+' %08X %2d %s'%(v,len(s[v]),' '.join('%08X'%x for x in s[v][:5])))
