"""Screenshots across a Debug Stage Select match on one stage, WIDESCREEN on (2026-11-16).

    tunnel_shots.py <tag> [stage=5] [seconds=110] [every=3]

Image: env BAG2CE_CANDIDATE. On Shorty's stage (5) each shot records the stage step (801E4365) and the
tunnel flag (801E67D8; steps 11..14). Shots in shots/<tag>_NN.png, log shots/<tag>.json.
"""
import json, sys, time
from sboot import *

tag = sys.argv[1]
stage = int(sys.argv[2]) if len(sys.argv) > 2 else 5
seconds = float(sys.argv[3]) if len(sys.argv) > 3 else 110
every = float(sys.argv[4]) if len(sys.argv) > 4 else 3
SHOTS = MY / 'shots'; SHOTS.mkdir(exist_ok=True)
start(stage, ws=True)
call('set_speed', speed=1)
log = []
t0 = time.time(); k = 0
while time.time() - t0 < seconds:
    info = dict(k=k, t=round(time.time() - t0, 1), beat=read(0x8005F7C0, 2))
    if stage == 5:
        info.update(step=rt(0x801E4365, 1)[0], tunnel=rt(0x801E67D8, 1)[0])
    p = SHOTS / f'{tag}_{k:02d}.png'
    call('take_screenshot', path=str(p))
    info['shot'] = p.name
    log.append(info); print(info, flush=True)
    k += 1
    time.sleep(every)
(SHOTS / f'{tag}.json').write_text(json.dumps(log, indent=1) + '\n')
