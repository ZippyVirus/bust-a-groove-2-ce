"""Sample the camera eye (from g_CameraView 8005E4D0) and the stage object visibility through a Hamm-stage match.
    eye.py <tag> [stage=14] [seconds=150]"""
import json, struct, sys, time
import numpy as np
from sboot import *

def view():
    b = raw(0x8005E4D0, 0x20)
    m = np.array(struct.unpack_from('<9h', b, 0), float).reshape(3, 3) / 4096
    t = np.array(struct.unpack_from('<3i', b, 0x14), float)
    return m, t

def eye():
    m, t = view()
    return (-np.linalg.inv(m) @ t).tolist(), m[2].tolist()          # eye position, view direction (row 2 = forward)

def vis():
    sp = int.from_bytes(raw(0x8008A2C8, 4), 'little')
    n = rt(sp + 1, 1)[0]
    if not n: return ''
    p = int.from_bytes(rt(sp + 0xC, 4), 'little')
    return ''.join(str(b) for b in rt(p, n))

if __name__ == '__main__':
    tag = sys.argv[1]; stage = int(sys.argv[2]) if len(sys.argv) > 2 else 14
    secs = float(sys.argv[3]) if len(sys.argv) > 3 else 150
    start(stage, ws=False); call('set_speed', speed=1)
    rows = []; t0 = time.monotonic()
    while time.monotonic() - t0 < secs:
        e, f = eye()
        rows.append(dict(t=round(time.monotonic() - t0, 2), beat=read(0x8005F7C0, 2), eye=[round(x) for x in e],
                         fwd=[round(x, 3) for x in f], vis=vis()))
        if not rows[-1]['vis']: break
        time.sleep(.1)
    (MY / 'shots' / f'eye_{tag}.json').write_text(json.dumps(rows) + '\n')
    ys = sorted(rows, key=lambda r: -r['eye'][1])[:10]
    for r in ys: print(r)
