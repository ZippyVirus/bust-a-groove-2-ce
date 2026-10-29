from pathlib import Path
from capstone import *
b=Path('extracted/USA/SLUS_011.59').read_bytes()[0x800:];c=Cs(CS_ARCH_MIPS,CS_MODE_MIPS32|CS_MODE_LITTLE_ENDIAN)
for start,end in [(0x80031880,0x80031b00),(0x80013fc4,0x80014058)]:
 for i in c.disasm(b[start-0x80010000:end-0x80010000],start):print(f'{i.address:08X} {i.mnemonic} {i.op_str}')
