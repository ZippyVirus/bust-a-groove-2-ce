"""E1b: from the state in slot 1, force each normally-culled stage object visible alone; report pixels changed per band.
Frame timing: the frame built at the 8002F418 breakpoint is on screen after 4 frame_steps (checked with a hide-all control)."""
import json, sys
from e1_force import *
from PIL import Image, ImageChops
import numpy as np
n = rt(read(0x8008A2C8)+1, 1)[0]
def run(mask):
    call('load_state', slot=1)
    call('breakpoint', action='add', type='execute', address=hex(BP)); call('continue'); wait_paused()
    sp = int(regs()['sp'], 16)
    cur = rt(sp+0x10, n)
    if mask is not None: call('write_memory', address=hex(sp+0x10), data=bytes(a or b for a, b in zip(cur, mask)).hex())
    call('breakpoint', action='remove', type='execute', address=hex(BP))
    for k in range(5): call('frame_step'); time.sleep(.25)
    call('take_screenshot', path=str(SHOTS/'po.png'))
    return cur, np.asarray(Image.open(SHOTS/'po.png').convert('RGB')).astype(int)
cur, base = run(None); print('normal vis', ''.join(str(b) for b in cur))
out = {}
for i in range(n):
    if cur[i]: continue
    m = bytearray(n); m[i] = 1
    _, img = run(bytes(m)); d = abs(img-base).sum(2) > 30
    out[i] = dict(left=int(d[:, :105].sum()), mid=int(d[:, 105:770].sum()), right=int(d[:, 770:].sum()))
    print(i, out[i], flush=True)
call('load_state', slot=1)
json.dump(dict(vis=''.join(str(b) for b in cur), culled=out), open(MY/(sys.argv[1] if len(sys.argv)>1 else 'e1_perobject.json'), 'w'), indent=1)
