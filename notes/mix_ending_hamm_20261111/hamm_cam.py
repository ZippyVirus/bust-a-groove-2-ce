"""Hamm-stage camera survey (user report 2026-11-10: before the last solo the camera hangs above both
dancers). Task DuckStation (DUCKSTATION_MCP_URL), cold boot, DEBUG > STAGE SELECT, both sides CPU 80,
Hamm's stage found by its ring entry. Samples the rendered pose ~15 times a second with the section
state until the result, and screenshots every section change. Output: hamm_cam_<tag>.json, shots/."""
import json, os, sys, time
from pathlib import Path
OUT = Path(__file__).resolve().parent
ROOT = OUT.parents[1]
os.environ.setdefault('DUCKSTATION_MCP_URL', 'http://127.0.0.1:2381/mcp')
sys.path.insert(0, str(ROOT / 'notes/gaso_port/runtime'))
import drv
from drv import *            # noqa  (drv also exports HERE/ROOT: keep ours in OUT)
TAG = sys.argv[1] if len(sys.argv) > 1 else 'run'
SHOTS = OUT / 'shots'; SHOTS.mkdir(exist_ok=True)

def pose():
    b = raw(0x8005E4A8, 0x1800)
    g = lambda a, n=4: int.from_bytes(b[a - 0x8005E4A8:a - 0x8005E4A8 + n], 'little', signed=True)
    return dict(clock=read(0x8008A354, 4, True), beat=g(0x8005F7C0, 2), ahead=g(0x8005FBDA, 2),
                total=g(0x8005FCA2, 2), turn=g(0x8005FB4A, 1), left=g(0x8005FB48, 2), nxt=g(0x8005FC0D, 1),
                fever=g(0x8005FBB0, 1), result=g(0x8005FBCA, 1), atk=g(0x8005E525, 1), state=read(0x8005E7B4),
                eye=[g(0x8005E538 + 4 * k) for k in range(3)], target=[g(0x8005E4A8 + 4 * k) for k in range(3)],
                **director())

# BAG1 director state of the stage's camera block (tools/frida_camera.py: state = base + 0x28CC,
# extras = state + 0x938). Hamm 801DC1B8, Frida 801DB6D8.
BASE = {'hamm': 0x801DC1B8, 'frida': 0x801DB6D8}[os.environ.get('CAM_STAGE', 'hamm')]
STATE_ = BASE + 0x28CC; EXTRA_ = STATE_ + 0x938
def director():
    st = raw(STATE_, 0x200); ex = raw(EXTRA_, 0x100)
    w = lambda b, o: int.from_bytes(b[o:o + 4], 'little', signed=True)
    return dict(dstate=w(st, 0x1408 - 0x12B0), dmode=w(st, 0x1350 - 0x12B0), d13b0=w(st, 0x13B0 - 0x12B0),
                flags=w(ex, 0), dcount=int.from_bytes(ex[0x70:0x72], 'little', signed=True),
                dlen=int.from_bytes(ex[0x90:0x92], 'little', signed=True), dpath=w(ex, 0x1C))

boot()
options()
for _ in range(4):
    tap('Down', .15)
tap('Cross', .8)
cpu_level(0, 80); cpu_level(1, 80)
options_row(0)
tap('Cross', 1); wait(0x8005E7B4, 13); time.sleep(1)
for _ in range(10):
    if read(0x80096CBC) == 3:
        break
    tap('Cross', .8)
ring = list(raw(0x800960F8, 32))
print('ring', ring, flush=True)
seen = {}
for _ in range(40):
    s, sid = read(0x80096F56, 1), read(0x80096F59, 1)
    seen[s] = sid
    tap('Right', .45)
    if len(seen) > 5 and read(0x80096F56, 1) in seen:
        break
print('slots->stage', seen, flush=True)
HAMM = int(os.environ.get('HAMM_SLOT', '-1'))  # ring slot of the stage under test
if HAMM < 0:
    raise SystemExit('set HAMM_SLOT from the list above')
for _ in range(40):
    if read(0x80096F56, 1) == HAMM:
        break
    tap('Right', .35)
time.sleep(.8); shot(f'hamm_{TAG}_stage', SHOTS)
tap('Cross', .3)
wait(0x8005E7B4, 15, 90)
rows, last, n, lastbeat = [], None, 0, -1
DENSE = int(os.environ.get('DENSE_FROM', '999'))  # screenshot every beat from here
FORCE, forced = os.environ.get('FORCE_SAME') == '1', None
t0 = time.monotonic()
while time.monotonic() - t0 < 400:
    p = pose(); p['t'] = round(time.monotonic() - t0, 2); rows.append(p)
    # FORCE_SAME=1: native turn steal (Match_UpdateFrame D2c/D2d): a side hit by an attack (MatchSide
    # +0x2E, hit_flag_b) when a solo pair starts loses both solos to the other side. P1's flag is held
    # set from ahead-beat 158 until that section starts, so P2 dances two solos in a row (as run a).
    if FORCE and forced is None and 158 <= p['ahead'] and p['turn'] == 3:
        write(0x8005FC46, bytes([1]))
    if FORCE and forced is None and p['ahead'] >= 161 and p['turn'] in (1, 2):
        forced = dict(beat=p['beat'], turn=p['turn']); print('pair starts', forced, flush=True)
    key = (p['turn'], p['fever'], p['result'], p['state'])
    if key != last or (p['beat'] >= DENSE and p['beat'] != lastbeat and p['state'] == 15):
        print(p, flush=True); last = key; lastbeat = p['beat']
        shot(f'hamm_{TAG}_{n:03d}_turn{p["turn"]}_b{p["beat"]}', SHOTS); n += 1
    if p['state'] not in (15, 19) and time.monotonic() - t0 > 30:
        break
    time.sleep(.02 if FORCE and forced is None and p['ahead'] >= 157 else .05)
(OUT / f'hamm_cam_{TAG}.json').write_text(json.dumps(dict(image=str(drv.CUE), ring=ring, slots=seen, forced=forced, rows=rows)) + '\n')
call('set_speed', speed=1)
print('rows', len(rows))
