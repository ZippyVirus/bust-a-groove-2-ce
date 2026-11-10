import capstone,struct,sys
from collections import defaultdict
md=capstone.Cs(capstone.CS_ARCH_MIPS,capstone.CS_MODE_MIPS32+capstone.CS_MODE_LITTLE_ENDIAN); md.detail=True
def kids(b):
    n=struct.unpack_from('<I',b,4)[0]; return [b[o:o+s] for o,s in (struct.unpack_from('<II',b,8+8*i) for i in range(n))]
d=kids(open(sys.argv[1],'rb').read())[0]; size=struct.unpack_from('<I',d,4)[0]; body=d[12:12+size]; base=int(sys.argv[2],16)
def one(o):
    L=list(md.disasm(body[o:o+4],base+o)); return L[0] if L else None
sites=defaultdict(list)
for o in range(0,size-3,4):
    i=one(o)
    if i and i.mnemonic=='jal' and not base<=i.operands[0].imm<base+size: sites[i.op_str].append(hex(base+o))
for k,v in sorted(sites.items()): print(k,len(v),v[:6])
for a in [int(x,16) for x in sys.argv[3:]]:
    for o in range(a-base,a-base+0x30,4):
        i=one(o); print(hex(base+o), f'{i.mnemonic} {i.op_str}' if i else '.word %08x'%struct.unpack_from('<I',body,o)[0])
    print()
last=max(o for o in range(0,size-3,4) if struct.unpack_from('<I',body,o)[0]==0x03E00008)
print('last jr ra at %08X'%(base+last))
