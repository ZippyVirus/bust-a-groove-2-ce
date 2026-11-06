"""Which archive rows can any reader name in the built candidate? Union of every row table a reader indexes
and every immediate at a reader site (per ROW_AUDIT.md); prints the rows no reader can produce."""
import struct, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import modules
ROOT = Path(__file__).resolve().parents[4]
exe = (ROOT / 'BAG2_build/candidate/files/SLUS_011.59').read_bytes()
mods = {n: (b, d) for n, b, d in modules.cand()}
def H(a, n, mod=None):
    if mod is None:
        return list(struct.unpack_from(f'<{n}H', exe, 0x800 + a - 0x80010000))
    b, d = mods[mod]
    return list(struct.unpack_from(f'<{n}H', d, a - b))
src = {}
def add(name, vals):
    for v in vals:
        src.setdefault(v, set()).add(name)
add('mode 80052CBC', H(0x80052CBC, 9))
add('CharAnimBlock (moved 8005F238, reader 8003144C)', H(0x8005F238, 25 * 2))   # candidate data-area copies
add('CharOverlayRows (moved 8005F2F8)', H(0x8005F2F8, 4 * 2 * 32))
add('CharModelRows (moved 8005F4F8)', H(0x8005F4F8, 4 * 2 * 32))
lp = [i for i in range(0x8005E000, 0x80060000, 4)]
add('LoadPortraits (moved 8005F6F8, reader 80033390)', H(0x8005F6F8, 2 * 32))
add('ending host 80056808 (+overflow into 80056850[0..13])', H(0x80056808, 36 + 14))
add('ending P2 model 800568E0', H(0x800568E0, 24))
add('ending P1 model 80056910', H(0x80056910, 36))
add('stage 80056958', H(0x80056958, 13))
add('stage random 80056974', H(0x80056974, 3))
add('immediates', [0, 1, 7, 8, 9, 10, 11, 12, 13, 14, 246, 40, 43, 212, 156, 37, 41, 42, 46, 47, 48, 49, 50, 134, 136, 138, 130, 132, 38, 39])
add('Stage Play lists 80099AB8..80099BDC', H(0x80099AB8, (0x80099BDC - 0x80099AB8) // 2, 'Stage Play'))
add('Stage Play props 80099C24', H(0x80099C24, 18 * 6, 'Stage Play'))
add('added-stage list rows', [150, 210, 230])
free = [r for r in range(501) if r not in src]
print('rows no reader can name:', free)
for r in (0, 1, 152, 154, 158, 161, 162, 410, 468, 500, 440):
    print(r, sorted(src.get(r, [])))
