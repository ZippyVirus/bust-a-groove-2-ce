"""Dump BAG1 clip 70 (victim pose) of a BAG1 character: header, tracks, root streams, events, hex."""
import struct, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[4]
MAIN = Path('C:/Bust a Groove 2 CE')
sys.path.insert(0, str(ROOT/'tools'))
import bag2anim as anim
import build_frida_model as f

name = sys.argv[1] if len(sys.argv) > 1 else 'P_HEATA2.DFS'
c = anim.clip_list(f.kids((MAIN/'extracted/BAG1_USA/PLAYER2'/name).read_bytes())[1])[0][70]
off, frames = struct.unpack_from('<IH', c, 0)
print(name, 'len', len(c), 'off', off, 'frames', frames, 'step', c[6], 'tracks', list(c[8:8 + c[7]]))
p = off + 4
for k in 'xyz':
    size, start = struct.unpack_from('<Hh', c, p)
    print(' root', k, 'at', p, 'size', size, 'start', start, 'deltas', c[p + 4:p + size].hex())
    p += size
r = off + struct.unpack_from('<I', c, off)[0]
n = struct.unpack_from('<H', c, r + 2)[0]
q = r + 4 + 2 * n
ev = []
while struct.unpack_from('<H', c, q)[0]:
    ev.append(struct.unpack_from('<3H', c, q)); q += 6
print(' event area at', r, 'head', c[r:r + 4].hex(), 'n', n, 'events', ev, 'end', q + 2, 'of', len(c))
print(c.hex())
