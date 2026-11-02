"""Free space left in the executable's vacated character-table slots after the relink.

Vacated slots are the old homes of Main Executable tables that tools/native_tables.py
moves to the new data area. Subtracts every known re-use: tables placed in a slot
(home=), save-block instances and the load routine (tools/save_block.py), link-time
strings (native_tables.STRINGS) and the Controller Remap resident routine (8004EDCC).
Usage: python vacated_slots.py
"""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / 'tools'))
import native_tables as N  # noqa: E402
import save_block as S  # noqa: E402

N.layout()
free = []
for t in N.TABLES:
    if t.home is None and t.module == 'Main Executable':
        free.append([t.old, t.old + t.size, t.name])
used = [(t.new, t.new + t.new_size, 'table ' + t.name) for t in N.TABLES if t.home is not None]
used += [(s.new, s.new + S.NEW_SIZE, 'save ' + s.name) for s in S.INSTANCES]
used += [(a, a + len(d), 'string') for a, d in N.STRINGS.items()]
used += [(0x8004EDCC, 0x8004EDCC + 0x240, 'remap resident')]
load_size = getattr(S, 'LOAD_RECORD_SIZE', None)
used += [(S.LOAD_RECORD, S.LOAD_RECORD + 4 * len(S.load_record_code()), 'save LoadRecord')]

pieces = []
for lo, hi, name in free:
    segs = [(lo, hi)]
    for ulo, uhi, _ in used:
        nxt = []
        for a, b in segs:
            if uhi <= a or b <= ulo:
                nxt.append((a, b))
            else:
                if a < ulo:
                    nxt.append((a, ulo))
                if uhi < b:
                    nxt.append((uhi, b))
        segs = nxt
    for a, b in segs:
        pieces.append((a, b, name))
for a, b, name in sorted(pieces):
    print(f'{a:08X}-{b:08X} {b - a:5d} B  ({name})')
print('total', sum(b - a for a, b, _ in pieces))
