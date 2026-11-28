"""Disassemble a Studio-plan component range (capstone).  usage: dis.py ROW START COUNT"""
import sys
from pathlib import Path
import capstone

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import hamm_studio as hs                                    # noqa: E402
import stage11_view as sv                                   # noqa: E402

p = hs.Plan()
rows = sv.components(p)
row, start, count = sys.argv[1], int(sys.argv[2], 16), int(sys.argv[3])
name = rows[int(row)] if row.isdigit() and int(row) else (sv.MAIN if row == '0' else row)
c = next(c for c in p.m['components'] if c['name'] == name)
base, size = int(c['base'], 16), c['size']
data = p.get(name, start, count * 4)
md = capstone.Cs(capstone.CS_ARCH_MIPS, capstone.CS_MODE_MIPS32 + capstone.CS_MODE_LITTLE_ENDIAN)
print('==', name)
for i in md.disasm(data, start):
    print(f'{i.address:08X} {i.bytes[::-1].hex()} {i.mnemonic} {i.op_str}')
