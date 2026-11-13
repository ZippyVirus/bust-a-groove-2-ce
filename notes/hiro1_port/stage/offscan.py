"""List every instruction in an executable whose immediate offset equals one of the given values (read-only).
    python offscan.py EXE HEX[,HEX..]"""
import capstone,sys
md=capstone.Cs(capstone.CS_ARCH_MIPS,capstone.CS_MODE_MIPS32+capstone.CS_MODE_LITTLE_ENDIAN)
code=open(sys.argv[1],'rb').read()[0x800:]; base=0x80010000
vals=[int(x,16) for x in sys.argv[2].split(',')]
for a in range(base,base+len(code)-4,4):
    w=int.from_bytes(code[a-base:a-base+4],'little')
    if w>>26 in (8,9,32,33,35,36,37,40,41,43) and (w&0xFFFF) in vals:
        L=list(md.disasm(code[a-base:a-base+4],a)); print('%08X %s %s'%(a,L[0].mnemonic,L[0].op_str) if L else '%08X ?'%a)
