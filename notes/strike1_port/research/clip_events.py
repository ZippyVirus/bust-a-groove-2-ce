"""List BAG1 Strike's clip events (P_STRIA2 child 1, identical JP/USA): type 1 hand codes, 0x10 attacks, 2 sounds."""
import struct, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / 'tools'))
import bag2anim
from extract import kids

def events(clip):
    off = struct.unpack_from('<I', clip, 0)[0]
    if len(clip) < 8 or off == 0 or off + 4 > len(clip):
        return []
    r = off + struct.unpack_from('<I', clip, off)[0]
    p = r + 4 + 2 * struct.unpack_from('<H', clip, r + 2)[0]
    out = []
    while struct.unpack_from('<H', clip, p)[0]:
        out.append(struct.unpack_from('<3H', clip, p))
        p += 6
    return out

def clips(region='BAG1_JPN'):
    return bag2anim.clip_list(kids((ROOT / 'extracted' / region / 'PLAYER2/P_STRIA2.DFS').read_bytes())[1])[0]

if __name__ == '__main__':
    cs = clips()
    types = {}
    for i, c in enumerate(cs):
        ev = events(c)
        nframes = None
        if ev:
            print(i, [(hex(t), f, v if t != 1 else hex(v)) for t, f, v in ev])
        for t, f, v in ev:
            types.setdefault(t, set()).add(v)
    for t, vs in sorted(types.items()):
        print('type', hex(t), sorted(hex(v) for v in vs))
