from pathlib import Path
from capstone import *
c=Cs(CS_ARCH_MIPS,CS_MODE_MIPS32|CS_MODE_LITTLE_ENDIAN)
for file,a,b in [('extracted/USA/SLUS_011.59',0x8002b4a0,0x8002b530),('extracted/BAG1_USA/SCUS_942.63',0x80032140,0x800321a0)]:
 d=Path(file).read_bytes()[0x800:]
 for i in c.disasm(d[a-0x80010000:b-0x80010000],a):print(f'{i.address:08X} {i.mnemonic} {i.op_str}')
