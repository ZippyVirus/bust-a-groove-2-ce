import sys,struct
from pathlib import Path
sys.path.insert(0,'tools')
import capstone
b=Path('BAG2_build/generated/hamm/ST_HAM.bin').read_bytes()
md=capstone.Cs(capstone.CS_ARCH_MIPS,capstone.CS_MODE_MIPS32+capstone.CS_MODE_LITTLE_ENDIAN)
for o in range(4,0x26a8,4):
    w=struct.unpack_from('<I',b,o)[0]
    if w>>26 in (35,43) and w&65535 in (12,20,24,28,240,232) and (w>>21)&31!=29:
        print(hex(0x801e17b0+o),[(i.mnemonic,i.op_str) for i in md.disasm(b[o:o+4],0x801e17b0+o)])
