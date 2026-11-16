import struct,sys,capstone
from capstone import mips
def kids(b):
    n=struct.unpack_from('<I',b,4)[0]; return [b[o:o+s] for o,s in (struct.unpack_from('<II',b,8+8*i) for i in range(n))]
path,base=sys.argv[1],int(sys.argv[2],16)
d=kids(open(path,'rb').read())[0]
hdr=struct.unpack_from('<3I',d,0); size,bss=struct.unpack_from('<II',d,4)
body=d[12:12+size]
print('DBI hdr',[hex(x) for x in hdr],'size',size,'bss',bss,'load',hex(base),'end of data %08X'%(base+size),'end bss %08X'%(base+size+bss))
md=capstone.Cs(capstone.CS_ARCH_MIPS,capstone.CS_MODE_MIPS32+capstone.CS_MODE_LITTLE_ENDIAN); md.detail=True
jalr=[];ext=set();hi={};ptrs=set();fields={}
for off in range(0,size-3,4):
    a=base+off; L=list(md.disasm(body[off:off+4],a))
    if not L: continue
    i=L[0]
    if i.mnemonic=='jalr' or (i.mnemonic=='jr' and i.op_str!='$ra'): jalr.append((hex(a),i.mnemonic,i.op_str))
    if i.mnemonic=='jal':
        t=i.operands[0].imm
        if not base<=t<base+size: ext.add(t)
    if i.mnemonic=='lui': hi[i.operands[0].reg]=i.operands[1].imm<<16
    elif i.mnemonic in('addiu','ori') and len(i.operands)==3 and i.operands[1].reg in hi:
        v=(hi[i.operands[1].reg]+(i.operands[2].imm if i.mnemonic=='addiu' else i.operands[2].imm))&0xFFFFFFFF
        if base<=v<base+size: ptrs.add(v)
print('indirect jumps',jalr)
print('exe calls',sorted(hex(t) for t in ext))
print('in-body addresses formed by lui pairs',len(ptrs))
# static code-pointer words in data
words=[(base+o,struct.unpack_from('<I',body,o)[0]) for o in range(0,size-3,4)]
cw=[(hex(a),hex(v)) for a,v in words if base<=v<base+size and v%4==0]
print('in-body pointer words',len(cw),cw[:60])
