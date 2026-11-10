import sys, struct
from pathlib import Path
import capstone as c
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT/'tools'))
import hiro_jp as H
md = c.Cs(c.CS_ARCH_MIPS, c.CS_MODE_MIPS32 | c.CS_MODE_LITTLE_ENDIAN)
EX = Path(H.ROOT)/'extracted'
us, jp = (EX/'USA/BUST2.BIN').read_bytes(), (EX/'JPN/BUST2.BIN').read_bytes()
BASE = 0x801CA810
a = H.children(H.entry(us, H.table(us), 95))[1][12:]; b = H.children(H.entry(jp, H.table(jp), 61))[1][12:]
def dump(blob, s, e):
    for i in md.disasm(blob[s-BASE:e-BASE], s): print(f'   {i.address:08X} {i.mnemonic} {i.op_str}')
print('US #3'); dump(a, 0x801CAD3C, 0x801CAD84)
print('JP #3'); dump(b, 0x801CAD3C, 0x801CADF0)
print('US #34'); dump(a, 0x801CE80C, 0x801CE8D0)
print('JP #34'); dump(b, 0x801CE860, 0x801CE918)
# who references #3
for name, blob, f in (('US', a, 0x801CAD3C), ('JP', b, 0x801CAD3C)):
    print(name, 'callers', [hex(BASE+k*4) for k in range(len(blob)//4) if struct.unpack_from('<I', blob, k*4)[0] == 0x0C000000 | (f >> 2) & 0x3FFFFFF])
