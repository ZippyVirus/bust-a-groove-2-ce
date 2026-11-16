"""E0/E1: sample a stage match in WIDESCREEN: step byte, overlay flag, stage[0xC] visibility array, screenshot.
usage: e0_monitor.py <stage id> <tag> [seconds] [period]   (boots its own match)"""
import json, sys, time
from e0_boot import *
stage = int(sys.argv[1]); tag = sys.argv[2]; total = float(sys.argv[3]) if len(sys.argv) > 3 else 150; period = float(sys.argv[4]) if len(sys.argv) > 4 else .8
ws = '--off' not in sys.argv
def sample(i):
    p = read(0x8008A2C8, 4)             # g_StageObject (relinked)
    n = rt(p+1, 1)[0]; vis = rt(read(p+0xC, 4) if False else int.from_bytes(rt(p+0xC, 4), 'little'), n)
    d = dict(i=i, t=round(time.monotonic()-t0, 2), clock=read(0x8008A354), step=rt(0x801E4AA4, 1)[0], step2=rt(0x801E4365, 1)[0], flag=rt(0x801E67D8, 1)[0],
             flag2=rt(0x801E4366, 2).hex(), n=n, vis=''.join(str(b) for b in vis), cam=rt(0x8005E4C4, 1)[0])
    return d
start(stage, ws=ws)
call('set_speed', speed=2); call('continue')
while not read(0x8005FC06, 1): time.sleep(.3)
call('pause'); call('set_speed', speed=1); call('continue')
log = []; t0 = time.monotonic(); i = 0
while time.monotonic()-t0 < total:
    time.sleep(period); call('pause')
    d = sample(i); p = SHOTS/f'{tag}_{i:03d}.png'; call('take_screenshot', path=str(p)); log.append(d); print(d, flush=True)
    call('continue'); i += 1
    if state() not in (15, 33): break
(MY/f'{tag}_log.json').write_text(json.dumps(log, indent=1))
