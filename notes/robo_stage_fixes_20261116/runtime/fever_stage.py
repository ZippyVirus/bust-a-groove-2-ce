"""Fever Time and result shots on each ported stage plus a native control, task DuckStation 2351 and the
test image. Cold boot, native menus: Debug Stage Select, P1 CPU 80 (project rule). The only RAM write is
P1's score two beats from the end, so Fever is reached in every run; that is stated in the results.

    python fever_matrix.py NAME RING_SLOT [SELECT_OBJECT]

Logs per half second from the last beats to the exit: flow step, Fever mode/started, XA track, chart first
beat and frames, winner, clips, camera eye/target and their distance, the camera block's flags.
"""
import json, math, os, sys, time
from pathlib import Path
HERE1 = Path(__file__).resolve().parent
ROOT1 = HERE1.parents[2]
os.environ['DUCKSTATION_MCP_URL'] = 'http://127.0.0.1:2412/mcp'
os.environ['BAG2CE_CANDIDATE'] = os.environ.get('BAG2CE_CANDIDATE') or str(ROOT1 / 'BAG2_build/tests/base-20261116')
sys.path.insert(0, str(ROOT1 / 'notes/css_variants_20261101/runtime'))
from css import *  # noqa
import drv

NAME, SLOT = sys.argv[1], int(sys.argv[2])
OBJECT = int(sys.argv[3]) if len(sys.argv) > 3 else 0
OUT = HERE1 / 'fever'; OUT.mkdir(exist_ok=True)


def s32(a):
    return read(a, 4, signed=True)


def actor_pos(side):
    import struct as _s
    p = read(0x80060E30 + 8 * side, 4)
    if not p:
        return None
    b = rt(p + 0x14B8, 12); sp = rt(p + 0x1524, 12); n = rt(p + 0x810, 12)
    return dict(cur=list(_s.unpack('<3i', b)), spawn=list(_s.unpack('<3i', sp)), node0=list(_s.unpack('<3i', n)))


def sample(t0):
    eye = [s32(0x8005E538 + 4*i) for i in range(3)]
    target = [s32(0x8005E4A8 + 4*i) for i in range(3)]
    return dict(t=round(time.monotonic()-t0, 1), step=read(0x8005E7BC), sub=read(0x8005E7C0), mode=read(0x8005FBB0, 1),
                started=read(0x8005FC81, 1), poses=read(0x8005FBCA, 1), track=read(0x8008A350, 2, signed=True),
                first=read(0x8005FB5A, 2), frames=read(0x8005FB44, 2), beats=read(0x8005FCA2, 2),
                beat=read(0x8005F7C0, 2, signed=True), clock=s32(0x8008A354), winner=read(0x8005FB89, 1),
                call=hex(read(0x80013E18)), eye=eye, target=target,
                dist=round(math.dist(eye, target)), p1=actor_pos(0), p2=actor_pos(1))


boot(speed=2)
_orig = drv.read
def _pick_stage_id(slot, obj=None, p1_cpu=None):
    # NEW 2026-11-16: SLOT is the stage id shown in the ring preview (0x80096F59), not the ring slot
    drv.options()
    for _ in range(4):
        drv.tap('Down', .15)
    drv.tap('Cross', .8)
    if p1_cpu is not None:
        drv.cpu_level(0, p1_cpu)
    drv.options_row(0)
    drv.tap('Cross', 1); drv.wait(0x8005E7B4, 13); time.sleep(1)
    if obj is not None:
        drv.choose(obj)
    for _ in range(10):
        if drv.read(0x80096CBC) == 3:
            break
        drv.tap('Cross', .8)
    for _ in range(30):
        if drv.read(0x80096F59, 1) == slot:
            break
        drv.tap('Right', .35)
    assert drv.read(0x80096F59, 1) == slot
    drv.tap('Cross', 1)
_pick_stage_id(SLOT, OBJECT, p1_cpu=80)
print('stage', rt(0x8008A2C8, 4).hex(), 'playing', read(0x8005E7B4), flush=True)
for _ in range(120):
    if 0 < read(0x8005F7C0, 2, signed=True) < 0x4000:
        break
    time.sleep(1)
call('set_speed', speed=3)
beats = read(0x8005FCA2, 2)
print('beats', beats, 'track', read(0x8008A350, 2, signed=True), flush=True)
deadline = time.monotonic() + 200
while time.monotonic() < deadline and read(0x8005F7C0, 2, signed=True) < beats - 3:
    time.sleep(.4)
call('set_speed', speed=1)
drv.write(0x8005FBE8, (60000).to_bytes(4, 'little'))
t0 = time.monotonic()
rows, shots, last = [], [], None
while time.monotonic() - t0 < 75:
    row = sample(t0)
    rows.append(row)
    key = (row['step'], row['mode'], row['started'], row['poses'], row['dist']//200)
    if (key != last or row['started']) and len(shots) < 60:
        p = shot(f'{NAME}_{len(shots):02d}', OUT)
        shots.append(dict(file=p.name, t=row['t'], step=row['step'], started=row['started'], poses=row['poses'], dist=row['dist']))
        last = key
    if row['step'] == 9 or read(STATE) not in (15, 19):
        break
    time.sleep(.5)
fever = [r for r in rows if r['started']]
result = dict(name=NAME, slot=SLOT, object=OBJECT, per_frame_call=rows[0]['call'] if rows else None,
              fever_tracks=sorted({r['track'] for r in fever}), fever_first=sorted({r['first'] for r in fever}),
              fever_frames=sorted({r['frames'] for r in fever}), fever_beats=sorted({r['beats'] for r in fever}),
              winner=sorted({r['winner'] for r in rows}), steps=sorted({r['step'] for r in rows}),
              dist_fever=[min((r['dist'] for r in fever), default=None), max((r['dist'] for r in fever), default=None)],
              dist_result=[min((r['dist'] for r in rows if r['poses'] and not r['started']), default=None),
                           max((r['dist'] for r in rows if r['poses'] and not r['started']), default=None)],
              shots=shots, score_written=60000)
(OUT / f'{NAME}.json').write_text(json.dumps(dict(result=result, rows=rows), indent=1))
print(json.dumps({k: v for k, v in result.items() if k != 'shots'}))
print([(s['t'], s['dist']) for s in shots])
