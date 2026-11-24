"""Which archive rows and executable words differ between two builds (prelink and files). NEW CE 2026-11-23.

python image_diff.py OLD_BUILD NEW_BUILD
"""
import struct, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[3] / 'tools'))
from hiro_jp import table, entry

old, new = Path(sys.argv[1]), Path(sys.argv[2])
for part in ('prelink', 'files'):
    a = (old / part / 'BUST2.BIN').read_bytes(); b = (new / part / 'BUST2.BIN').read_bytes()
    ta, tb = table(a), table(b)
    rows = [i for i in range(max(len(ta), len(tb))) if i >= len(ta) or i >= len(tb) or entry(a, ta, i) != entry(b, tb, i)]
    print(f'{part}/BUST2.BIN: rows {len(ta)} / {len(tb)}, differing rows {rows}, sizes {len(a)} / {len(b)}')
    for i in rows:
        ea, eb = entry(a, ta, i), entry(b, tb, i)
        print(f'  row {i}: {len(ea)} -> {len(eb)} bytes')
    ea, eb = (old / part / 'SLUS_011.59').read_bytes(), (new / part / 'SLUS_011.59').read_bytes()
    n = min(len(ea), len(eb)) // 4
    wa, wb = struct.unpack(f'<{n}I', ea[:4 * n]), struct.unpack(f'<{n}I', eb[:4 * n])
    diff = [0x80010000 + 4 * i - 0x800 for i in range(n) if wa[i] != wb[i]]
    print(f'{part}/SLUS_011.59: {len(diff)} words differ', [f'{x:08X}: {wa[(x - 0x80010000 + 0x800) // 4]:08X} -> '
                                                          f'{wb[(x - 0x80010000 + 0x800) // 4]:08X}' for x in diff[:8]])
