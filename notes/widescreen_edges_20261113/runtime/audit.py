"""Culling audit (step 4 harness): WIDESCREEN on, one stage, sample the song at fixed intervals. At each sample, from one
save state, build the frame twice through the stage-visibility breakpoint (8002F418): once as the game computes it,
once with every stage object forced visible, show each after 4 frame steps (the frame built at the breakpoint is on screen
then) and count changed pixels per band. A difference is scenery the origin test dropped that the wide view can see.
usage: audit.py <stage id> <tag> [samples] [interval s]   (image: env BAG2CE_CANDIDATE, default tests/ws-edges-ref)"""
import sys, json
from e1_force import *
from PIL import Image
import numpy as np
stage = int(sys.argv[1]); tag = sys.argv[2]; samples = int(sys.argv[3]) if len(sys.argv) > 3 else 20; gap = float(sys.argv[4]) if len(sys.argv) > 4 else 6.0
SHOT = lambda s: SHOTS/f'{tag}_{s}.png'
def build(force, n):
    """force: every object whose origin is in front of the camera (view depth passes 8002F300) is made visible; objects
    behind or nearer than the depth limit stay as the game decides (forcing those draws near-plane garbage)."""
    call('load_state', slot=1)
    mask = None
    if force:
        mask = bytearray(n)
        call('breakpoint', action='add', type='execute', address='0x8002F300')
        for _ in range(n):
            call('continue'); wait_paused(); r = regs()
            i = int(r['s2'], 16); otz = int(r['v1'], 16)
            if 0x60 <= otz < 0x1060: mask[i] = 1
        call('breakpoint', action='remove', type='execute', address='0x8002F300')
    call('breakpoint', action='add', type='execute', address=hex(BP)); call('continue'); wait_paused()
    sp = int(regs()['sp'], 16)
    if force:
        cur = rt(sp+0x10, n); call('write_memory', address=hex(sp+0x10), data=bytes(a or b for a, b in zip(cur, mask)).hex())
    call('breakpoint', action='remove', type='execute', address=hex(BP))
    for _ in range(5): call('frame_step'); time.sleep(.2)
    call('take_screenshot', path=str(SHOT('tmp'))); return np.asarray(Image.open(SHOT('tmp')).convert('RGB')).astype(int)
start(stage)
call('set_speed', speed=2); call('continue')
while not read(0x8005FC06, 1): time.sleep(.3)
call('set_speed', speed=1)
res = []
for s in range(samples):
    time.sleep(gap); call('pause')
    n = rt(read(0x8008A2C8)+1, 1)[0]; flag = rt(0x801E67D8, 1)[0] if stage == 5 else -1
    call('save_state', slot=1)
    a = build(False, n); b = build(True, n)
    d = abs(a-b).sum(2) > 30
    r = dict(sample=s, step=rt(0x801E4AA4, 1)[0] if stage == 5 else -1, tunnel_flag=flag, left=int(d[88:576, :105].sum()), right=int(d[88:576, 770:].sum()), mid=int(d[88:576, 105:770].sum()))
    res.append(r); print(r, flush=True)
    if r['left'] or r['right']:
        Image.fromarray(a.astype('uint8')).save(SHOT(f'{s:02d}_normal')); Image.fromarray(b.astype('uint8')).save(SHOT(f'{s:02d}_forced'))
    if (r['left'] or r['right']) and '--stop' in sys.argv:
        print('HOLE kept in slot 1'); call('load_state', slot=1); break
    call('load_state', slot=1); call('continue')
    if state() not in (15, 33): break
json.dump(res, open(MY/f'audit_{tag}.json', 'w'), indent=1)
