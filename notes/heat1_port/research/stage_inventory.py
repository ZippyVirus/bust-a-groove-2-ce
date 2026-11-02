"""Inventory of BAG1 Heat's stage (Gas-O's stage_inventory.py with index 0) (STAGEE/ST_HEAT.DFS): children, DBI layout, entries from the BAG1
stage tables, every indirect jump, every exe call and every stage-object (0x79D4) load.
Writes stage_body.asm next to this script."""
import struct, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT/'tools'))
import build_frida_model as f
import capstone
OLD = 0x801E17B0
fk = f.kids((f.BAG1/'STAGEE/ST_HEAT.DFS').read_bytes())
for i, c in enumerate(fk):
    print(i, len(c), c[:4].hex(), c[:4])
dbi = fk[0]; size, bss = struct.unpack_from('<II', dbi, 4)
print('DBI size', hex(size), 'bss', hex(bss), 'end', hex(OLD+size+bss))
body = dbi[12:12+size]+bytes(-size%4); size += -size%4
e = (f.BAG1/'SCUS_942.63').read_bytes()[0x800:]
w = lambda a: struct.unpack_from('<I', e, a-0x80010000)[0]
print('DRAW 80056D7C[0]', hex(w(0x80056D7C+0)), 'INIT 80058FC4[0]', hex(w(0x80058FC4+0)))
print('tex records 80058F94[0]', hex(w(0x80058F94)), 'next stage', hex(w(0x80058F98)))
print('chart 800513DC[0]', hex(w(0x800513DC+0)))
md = capstone.Cs(capstone.CS_ARCH_MIPS, capstone.CS_MODE_MIPS32 | capstone.CS_MODE_LITTLE_ENDIAN)
out = []
for i in range(0, size, 4):
    a = OLD+i; v = struct.unpack_from('<I', body, i)[0]
    ins = list(md.disasm(body[i:i+4], a))
    t = f'{ins[0].mnemonic} {ins[0].op_str}' if ins else f'.word 0x{v:08X}'
    out.append(f'{a:08X} {v:08X}  {t}')
    if v >> 26 == 0 and v & 63 in (8, 9) and (v >> 21) & 31 != 31:
        print('indirect', hex(a), t)
(Path(__file__).parent/'stage_body.asm').write_text('\n'.join(out)+'\n')
calls = {}
for i in range(0, size, 4):
    v = struct.unpack_from('<I', body, i)[0]
    if v >> 26 in (2, 3):
        t = 0x80000000 | (v & 0x3FFFFFF) << 2
        if not OLD <= t < OLD+size+bss:
            calls.setdefault(t, []).append(OLD+i)
for t, s in sorted(calls.items()):
    print('exe call', hex(t), len(s), [hex(x) for x in s[:4]])
