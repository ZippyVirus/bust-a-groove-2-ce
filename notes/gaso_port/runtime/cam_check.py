"""Ported-stage camera checks on Gas-O's stage (ring slot 15), cold boots, real input.

    python cam_check.py go         Debug match: per-frame pose across the first beat ("Go")
    python cam_check.py retry      Debug match: pause > RETRY, the fly-in must play again
    python cam_check.py practice   Practice: the BAG1 director never runs; pose holds the home shot
    ... [SLOT]                     another ported stage's ring slot (12 = Frida's); no director check

The director entry (Bag1Camera_Direct) comes from the built stage report. Results go to
fixes/cam_<mode>.json next to this script.
"""
import json, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
from drv import *

OUT = HERE/'fixes'
OUT.mkdir(exist_ok=True)
REPORT = json.loads((ROOT/'BAG2_build/generated/gaso/stage/stage_report.json').read_text())
DIRECTOR = int(REPORT['camera']['base'], 16) + 0x8001859C - 0x80016EA8
HOME = ([0, 752, 4000], [0, 752, 0])


def pose():
    b = raw(0x8005E4A8, 0x1740)
    g = lambda a, n=4: int.from_bytes(b[a - 0x8005E4A8:a - 0x8005E4A8 + n], 'little', signed=True)
    return dict(clock=read(0x8008A354, 4, True), first=g(0x8005FB5A, 2), beat=g(0x8005FBDA, 2),
                flow=g(0x8005E7BC), type=g(0x8005E6A4, 2),
                eye=[g(0x8005E538 + 4 * k) for k in range(3)], target=[g(0x8005E4A8 + 4 * k) for k in range(3)])


def until_clock(lo, hi=1 << 30, seconds=120):
    end = time.monotonic() + seconds
    while True:
        c = read(0x8008A354, 4, True)
        if lo <= c < hi and read(0x8005FB5A, 2, True) > 0:
            return c
        if time.monotonic() > end:
            raise RuntimeError(('clock', c))
        time.sleep(.03)


def log(frames):
    call('pause')
    rows = []
    for _ in range(frames):
        rows.append(pose()); call('frame_step')
    call('continue')
    return rows


def jump(rows):
    d = [max(abs(a - b) for a, b in zip(r['eye'] + r['target'], p['eye'] + p['target']))
         for p, r in zip(rows, rows[1:])]
    return max(d) if d else 0


mode = sys.argv[1]
SLOT = int(sys.argv[2]) if len(sys.argv) > 2 else 15        # ring slot (15 = Gas-O's stage)
if SLOT != 15:
    DIRECTOR = None                                         # address known for Gas-O's build only
tag = '' if SLOT == 15 else f'_slot{SLOT}'
out = dict(mode=mode, slot=SLOT, director=DIRECTOR and hex(DIRECTOR))
if mode in ('go', 'retry'):
    boot(); debug_stage(SLOT, 21, p1_cpu=80)
    until_clock(560)
    rows = log(90)
    at_go = [r for r in rows if r['clock'] >= r['first']]
    out.update(go_rows=rows, max_step_after_go=jump(at_go[:40]),
               first_pose_after_go=at_go[0] if at_go else None)
    if mode == 'retry':
        time.sleep(2)
        if DIRECTOR:
            call('breakpoint', action='add', type='execute', address=hex(DIRECTOR))
            time.sleep(.5)
            out['director_runs_in_match'] = call('get_status').get('state') == 'paused'
            call('breakpoint', action='clear'); call('continue')
        tap('Start', 1.2); shot('retry_pause', OUT)
        out['pause_shot'] = 'retry_pause.png'
        # pause menu: RETRY / QUIT, the cursor starts on RETRY
        tap('Cross', .3)
        until_clock(0, 200, 60)
        rows = log(240)
        flying = [r for r in rows if (r['eye'], r['target']) != HOME and r['eye'] != [0, 0, 0]]
        out.update(retry_rows=rows, retry_flyin_frames=len(flying),
                   retry_first=rows[0])
        shot('retry_flyin' + tag, OUT)
elif mode == 'practice':
    boot(); practice(21, SLOT)
    until_clock(700)
    if DIRECTOR:
        call('breakpoint', action='add', type='execute', address=hex(DIRECTOR))
    hits = 0
    for k in range(24):                     # press command buttons for ~12 s: scoring moves BAG1's director
        tap(('Left', 'Right', 'Cross', 'Circle')[k % 4], .4)
        if call('get_status').get('state') == 'paused':
            hits += 1
            call('continue')
    call('breakpoint', action='clear')
    if call('get_status').get('state') == 'paused':
        call('continue')
    rows = log(120)
    out.update(director_hits=hits, poses={json.dumps([r['eye'], r['target']]) for r in rows}.__len__(),
               last=rows[-1], scores=[read(0x8005FBE8), read(0x8005FBEC)])
    shot('practice_hold' + tag, OUT)
(OUT/f'cam_{mode}{tag}.json').write_text(json.dumps(out, indent=0, default=str))
print(json.dumps({k: v for k, v in out.items() if not k.endswith('_rows')}, indent=1, default=str))
