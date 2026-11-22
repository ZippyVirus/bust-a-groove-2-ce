"""Baseline for random_rt.py 1p (NEW CE driver, 2026-11-21): the ONE PLAYER select with a dancer picked directly by d-pad
path (argv: select object, default 21 Gas-O; 'force=N': every route's first rival set to route value N right after the
choice, to try a mirror match), then the state and stored ids for 45 s and screenshots. Same emulator and environment
as random_rt.py. (Circle is back on this screen since round 5, so costume 2 cannot be picked with it.)"""
import json, sys, time
from pathlib import Path
ME = Path(__file__).resolve().parent
sys.path.insert(0, str(ME.parents[2] / 'notes/gaso_port/runtime'))
import drv
from drv import read, tap, call, shot, boot, wait, choose, cursor

obj = int(sys.argv[1]) if len(sys.argv) > 1 else 21
button = 'Cross'
force = next((int(a[6:]) for a in sys.argv[2:] if a.startswith('force=')), None)
boot(speed=3)
tap('Cross', 1.5)
wait(0x8005E7B4, 13, 20)
time.sleep(1.5)
call('set_speed', speed=1)
choose(obj)
tap(button, .8)
if force is not None:
    for row in range(4):                                     # g_RouteTable rows of 17 (Studio 800526AC, write relinks)
        drv.write(0x800526AC + row * 17, bytes((force,)))
tap('Cross', .5)
out = dict(case='pick_1p', obj=obj, force=force, cursor=cursor(0))
t0, samples = time.monotonic(), []
while time.monotonic() - t0 < 45:
    samples.append((round(time.monotonic() - t0, 1), read(0x8005E7B4), read(0x8005FB90, 4), read(0x8005FB94, 4)))
    if len(samples) in (8, 20):
        shot(f'pick1p_{obj}_{len(samples)}', ME / 'shots')
    time.sleep(2)
out['samples'] = samples
shot(f'pick1p_{obj}_end', ME / 'shots')
print(json.dumps(out))
path = ME / 'random_rt.json'
log = json.loads(path.read_text()) if path.exists() else []
log.append(out)
path.write_text(json.dumps(log, indent=1) + '\n', newline='\n')
