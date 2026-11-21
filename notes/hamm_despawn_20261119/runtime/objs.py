"""Stage objects at a moment: origin (matrix translation, what Exe_FrameUpdateB projects), its projection, otz and
the routine's verdict.   objs.py <skip frames from slot 8>"""
import struct, sys
import numpy as np
from low import *

def objects():
    b = raw(0x8005E4D0, 0x20)
    m = np.array(struct.unpack_from('<9h', b, 0), float).reshape(3, 3) / 4096
    t = np.array(struct.unpack_from('<3i', b, 0x14), float)
    sp = int.from_bytes(raw(0x8008A2C8, 4), 'little')
    n = rt(sp + 1, 1)[0]
    mats = int.from_bytes(rt(sp + 0x28, 4), 'little')
    vis = rt(int.from_bytes(rt(sp + 0xC, 4), 'little'), n)
    mb = rt(mats, 32 * n)
    out = []
    for i in range(n):
        o = np.array(struct.unpack_from('<3h', mb, 32 * i + 0x14)[0:1] + struct.unpack_from('<h', mb, 32 * i + 0x18) + struct.unpack_from('<h', mb, 32 * i + 0x1C), float)
        v = m @ o + t
        z = v[2]
        sx = 256 + v[0] * 384 / z if z > 0 else None
        sy = 120 + v[1] * 384 / z if z > 0 else None
        otz = int(z) >> 2 if z > 0 else 0
        r = 0xC0000 // otz if otz else 0
        out.append(dict(i=i, origin=o.astype(int).tolist(), view=v.astype(int).tolist(), sx=sx and round(sx), sy=sy and round(sy), otz=otz, r=r, vis=vis[i]))
    return out

if __name__ == '__main__':
    call('load_state', slot=8)
    for _ in range(int(sys.argv[1])):
        call('frame_step'); wait_paused()
    for o in objects(): print(o)
    shot('objs', MY / 'shots')
