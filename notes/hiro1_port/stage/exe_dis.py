"""Disassemble executable ranges: python dis.py EXE START-END ..."""
import capstone,sys
md=capstone.Cs(capstone.CS_ARCH_MIPS,capstone.CS_MODE_MIPS32+capstone.CS_MODE_LITTLE_ENDIAN)
code=open(sys.argv[1],'rb').read()[0x800:]; base=0x80010000
for r in sys.argv[2:]:
    lo,hi=(int(x,16) for x in r.split('-'))
    for a in range(lo,hi,4):
        L=list(md.disasm(code[a-base:a-base+4],a)); print('%08X  %s'%(a, f'{L[0].mnemonic} {L[0].op_str}' if L else '?'))
    print()
