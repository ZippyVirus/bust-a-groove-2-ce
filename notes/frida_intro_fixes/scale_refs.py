from pathlib import Path
import struct
from capstone import *
c=Cs(CS_ARCH_MIPS,CS_MODE_MIPS32|CS_MODE_LITTLE_ENDIAN)
for path,fields in [('extracted/USA/SLUS_011.59',(0x14e4,0x1510)),('extracted/BAG1_USA/SCUS_942.63',(0x43a8,0x43b8))]:
 b=Path(path).read_bytes()[0x800:];print(path)
 for off in range(0,len(b)-4,4):
  w=struct.unpack_from('<I',b,off)[0]
  if w>>26==43 and w&65535 in fields:
   print('ref')
   for i in c.disasm(b[max(0,off-32):off+24],0x80010000+max(0,off-32)):print(f'{i.address:08X} {i.mnemonic} {i.op_str}')
