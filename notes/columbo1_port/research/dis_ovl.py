"""Disassemble BAG1 Columbo's (P_PET_) character overlay. usage: dis_ovl.py <A1|B1> <base hex>"""
import capstone, struct, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
md = capstone.Cs(capstone.CS_ARCH_MIPS, capstone.CS_MODE_MIPS32+capstone.CS_MODE_LITTLE_ENDIAN)
def kids(b):
    n = struct.unpack_from('<I', b, 4)[0]
    return [b[o:o+s] for o, s in (struct.unpack_from('<II', b, 8+8*i) for i in range(n))]
side = sys.argv[1]
f = kids((ROOT/f'extracted/BAG1_USA/PLAYER1E/P_PET_{side}.DFS').read_bytes())[3]
print('DBI header', [hex(x) for x in struct.unpack_from('<4I', f, 0)])
size = struct.unpack_from('<I', f, 4)[0]; B = f[12:12+size]; base = int(sys.argv[2], 16)
for o in range(0, len(B)-3, 4):
    a = base+o; L = list(md.disasm(B[o:o+4], a))
    print('%08X  %08x  %s' % (a, struct.unpack_from('<I', B, o)[0], f'{L[0].mnemonic} {L[0].op_str}' if L else '.word'))
