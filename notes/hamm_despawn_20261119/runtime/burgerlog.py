"""A whole Hamm-stage match: every ~0.1 s the camera view, visibility of objects 1..7 (the 3D burger stack, left of
the stage) and their origins; frames where a layer is culled although its origin projects inside the picture
(+-200 px) are flagged and screenshotted.   burgerlog.py <tag> [seconds=200]"""
import json, struct, sys, time
import numpy as np
from sboot import *

def view():
    b = raw(0x8005E4D0, 0x20)
    return (np.array(struct.unpack_from('<9h', b, 0), float).reshape(3, 3) / 4096,
            np.array(struct.unpack_from('<3i', b, 0x14), float))

tag = sys.argv[1]; secs = float(sys.argv[2]) if len(sys.argv) > 2 else 200
start(14, ws=False); call('set_speed', speed=1)
sp = int.from_bytes(raw(0x8008A2C8, 4), 'little')
mats = int.from_bytes(rt(sp + 0x28, 4), 'little')
visp = int.from_bytes(rt(sp + 0xC, 4), 'little')
org = [np.array(struct.unpack_from('<hxxhxxh', rt(mats + 32 * i + 0x14, 10)), float) for i in range(33)]
rows, t0, nshot = [], time.monotonic(), 0
while time.monotonic() - t0 < secs and read(0x8005FC06, 1):
    m, t = view(); v = rt(visp, 33)
    flag = []
    for i in range(1, 8):
        p = m @ org[i] + t
        if p[2] > 0:
            sx, sy = 256 + p[0] * 384 / p[2], 120 + p[1] * 384 / p[2]
            if -200 < sx < 712 and -200 < sy < 440 and not v[i]:
                flag.append((i, round(sx), round(sy), int(p[2]) >> 2))
        elif not v[i] and p[2] > -800:
            flag.append((i, 'behind', int(p[2])))
    r = dict(t=round(time.monotonic() - t0, 2), beat=read(0x8005F7C0, 2), vis=''.join(map(str, v)), flag=flag)
    rows.append(r)
    if flag:
        print(r, flush=True)
        if nshot < 40:
            shot(f'{tag}_{nshot:02d}', MY / 'shots'); nshot += 1
    time.sleep(.08)
(MY / 'shots' / f'{tag}.json').write_text(json.dumps(rows) + '\n')
print('samples', len(rows), 'flagged', sum(1 for r in rows if r['flag']))
