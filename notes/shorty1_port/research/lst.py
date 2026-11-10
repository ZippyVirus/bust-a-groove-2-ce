import capstone,struct,sys
md=capstone.Cs(capstone.CS_ARCH_MIPS,capstone.CS_MODE_MIPS32+capstone.CS_MODE_LITTLE_ENDIAN)
def kids(b):
    n=struct.unpack_from('<I',b,4)[0]; return [b[o:o+s] for o,s in (struct.unpack_from('<II',b,8+8*i) for i in range(n))]
d=kids(open(sys.argv[1],'rb').read())[0]; size=struct.unpack_from('<I',d,4)[0]; B=d[12:12+size]; base=int(sys.argv[2],16)
for r in sys.argv[3:]:
    lo,hi=(int(x,16) for x in r.split('-'))
    for a in range(lo,hi,4):
        o=a-base; L=list(md.disasm(B[o:o+4],a)); print('%08X  %s'%(a, f'{L[0].mnemonic} {L[0].op_str}' if L else '.word %08x'%struct.unpack_from('<I',B,o)[0]))
    print()
