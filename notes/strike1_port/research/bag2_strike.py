"""BAG2 Strike's overlay (rows 107/108, costume 2 179/180): header, entries from the exe tables at id 1."""
import struct, sys, hashlib
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / 'tools'))
import build_frida_model as f
import test_pinky_overlay as tp
retail = f.kids(f.BAG2_BIN.read_bytes())
dbi = lambda row: next(c for c in f.kids(retail[row]) if c[:4] == b'DBI_')
exe = tp.BAG2_EXE.read_bytes()
BASES = (0x801CC510, 0x801D3B64)
OUT = Path(__file__).resolve().parent / 'bin'
for row in (107, 108, 179, 180):
    d = dbi(row)
    print(row, struct.unpack_from('<3I', d, 0)[1:], len(d), hashlib.sha256(d).hexdigest()[:16])
print('107 == 179', dbi(107) == dbi(179), '108 == 180', dbi(108) == dbi(180))
for side, (row, base) in enumerate(zip((107, 108), BASES)):
    d = dbi(row)
    (OUT / f'bag2_strike_{row}.bin').write_bytes(d[12:12 + struct.unpack_from('<I', d, 4)[0]])
    for name, (address, dims, axis) in tp.EXE_TABLES.items():
        if axis != 1:
            continue
        v = tp.word(exe, address + 4 * (side * dims[1] + 1))
        print(f'  side {side} {name:22s} {v:08X} +{v - base:#x}')
for name in ('CommandTableShort', 'CommandTableLong'):
    address, dims, axis = tp.EXE_TABLES[name]
    row = dims[1] * dims[2]
    vals = [tp.word(exe, address + 4 * (1 * row + k)) for k in range(row)]
    print(name, ['%08X' % v for v in vals])
