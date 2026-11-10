import capstone,struct,sys
md=capstone.Cs(capstone.CS_ARCH_MIPS,capstone.CS_MODE_MIPS32+capstone.CS_MODE_LITTLE_ENDIAN); md.detail=True
def kids(b):
    n=struct.unpack_from('<I',b,4)[0]; return [b[o:o+s] for o,s in (struct.unpack_from('<II',b,8+8*i) for i in range(n))]
d=kids(open(sys.argv[1],'rb').read())[0]; size=struct.unpack_from('<I',d,4)[0]; body=d[12:12+size]; base=int(sys.argv[2],16); code_end=int(sys.argv[3],16)
hi={}; out=[]
for o in range(0,code_end-base,4):
    L=list(md.disasm(body[o:o+4],base+o))
    if not L: continue
    i=L[0]
    if i.mnemonic=='lui': hi[i.operands[0].reg]=(i.operands[1].imm<<16, base+o)
    elif i.mnemonic in('addiu','ori','lw','sw','lh','sh','lb','sb','lbu','lhu') and len(i.operands)>=2:
        ops=i.operands
        if ops[-1].type==capstone.mips.MIPS_OP_MEM:
            r=ops[-1].mem.base; imm=ops[-1].mem.disp
        elif len(ops)==3 and ops[2].type==capstone.mips.MIPS_OP_IMM: r=ops[1].reg; imm=ops[2].imm
        else: continue
        if r in hi:
            v=(hi[r][0]+imm)&0xFFFFFFFF
            if base<=v<base+size+0x2000: out.append((v,base+o,i.mnemonic))
from collections import defaultdict
g=defaultdict(list)
for v,a,m in out: g[v].append((hex(a),m))
for v in sorted(g): print('%08X %s %s'%(v,'CODE' if v<code_end else ('data' if v<base+size else 'bss'), g[v][:4]))
