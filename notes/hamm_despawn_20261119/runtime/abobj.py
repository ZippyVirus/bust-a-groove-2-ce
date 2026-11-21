"""Which stage objects does Exe_FrameUpdateB drop that would show? A whole match on Hamm's stage (WIDESCREEN off);
every <gap> s the CPU stops after VSync, a state is saved (slot 9) and 2 frames are drawn as built and with the
routine's GTE-flag and x/y range rejects removed (every object with an origin in the depth window admitted).
    abobj.py <tag> [samples=30] [gap=3.5]
Writes shots/<tag>.json (diff pixels, objects that differ) and the PNG pairs where the picture differs."""
import json, sys, time
from sboot import *
sys.path.insert(0, str(MY.parents[1] / 'widescreen_perf_20261115/runtime'))
from ab import wait_paused, sync_pause
from PIL import Image, ImageChops
from eye import eye, vis
SHOTS = MY / 'shots'
REJECTS = (0x8002F31C, 0x8002F340, 0x8002F34C, 0x8002F360, 0x8002F36C)

def diffpx(a, b):
    d = ImageChops.difference(Image.open(a).convert('RGB'), Image.open(b).convert('RGB')).convert('L')
    return sum(1 for v in d.getdata() if v > 24)

if __name__ == '__main__':
    tag = sys.argv[1]; n = int(sys.argv[2]) if len(sys.argv) > 2 else 30
    gap = float(sys.argv[3]) if len(sys.argv) > 3 else 3.5
    start(14, ws=False); call('set_speed', speed=1)
    orig = {a: raw(a, 4) for a in REJECTS}
    rows = []
    for k in range(n):
        time.sleep(gap)
        if not read(0x8005FC06, 1): break
        sync_pause(); call('save_state', slot=9)
        res = {}
        for arm, nop in (('built', 0), ('all', 1)):
            call('load_state', slot=9)
            for a in REJECTS:
                call('write_memory', address=hex(a), data='00000000' if nop else orig[a].hex())
            for _ in range(2):
                call('frame_step'); wait_paused()
            p = SHOTS / f'{tag}_{k:02d}_{arm}.png'
            call('take_screenshot', path=str(p))
            res[arm] = (p, vis())
        for a in REJECTS:
            call('write_memory', address=hex(a), data=orig[a].hex())
        call('load_state', slot=9)
        px = diffpx(res['built'][0], res['all'][0])
        e, f = eye()
        row = dict(k=k, beat=read(0x8005F7C0, 2), eye=[round(x) for x in e], fwd=[round(x, 2) for x in f],
                   px=px, built=res['built'][1], all=res['all'][1])
        if not px:
            for arm in res: res[arm][0].unlink()
        rows.append(row); print(row, flush=True)
        call('continue')
    (SHOTS / f'{tag}.json').write_text(json.dumps(rows, indent=1) + '\n')
