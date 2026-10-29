from pathlib import Path
from capstone import *
c=Cs(CS_ARCH_MIPS,CS_MODE_MIPS32|CS_MODE_LITTLE_ENDIAN);b=Path('extracted/BAG1_USA/SCUS_942.63').read_bytes()[0x800:]
for i in c.disasm(b[0x16cd4-0x10000:0x16ea8-0x10000],0x80016cd4):print(f'{i.address:08X} {i.mnemonic} {i.op_str}')
