"""Black-screen check: one VS match, screenshots + state + GPU display state every few seconds (private emulator).

python black_probe.py CUE OUTDIR STAGE P1 P2 [--seconds 90] [--every 10]
"""
import argparse, json, sys, time
from pathlib import Path
WT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(WT / 'tools'))
from duckstation_http import NativeMCP
import relayout as R
import native_tables as N
N.layout()
ap = argparse.ArgumentParser()
ap.add_argument('cue'); ap.add_argument('out'); ap.add_argument('stage', type=int)
ap.add_argument('p1', type=int); ap.add_argument('p2', type=int)
ap.add_argument('--seconds', type=float, default=90); ap.add_argument('--every', type=float, default=10)
ap.add_argument('--costume', type=int, default=0)
a = ap.parse_args()
OUT = Path(a.out).resolve(); OUT.mkdir(parents=True, exist_ok=True)
EXE = (Path(a.cue).parent / 'files/SLUS_011.59').read_bytes()
c = NativeMCP('http://127.0.0.1:2460/mcp', timeout=120).__enter__()
def call(n, **k):
    r = c.call(n, k)
    if r.get('isError'):
        raise RuntimeError(r)
    return json.loads(r['content'][0]['text'])
def val(addr, n=4, linked=True):
    addr = R.linked(addr, EXE) if linked else addr
    return int.from_bytes(bytes.fromhex(call('read_memory', address=hex(addr), size=n)['data']), 'little')
def tap(b, slot=0, wait=.35):
    call('press_button', button=b, slot=slot, duration_frames=3); time.sleep(.1)
    call('release_button', button=b, slot=slot); time.sleep(wait)
if call('get_status')['state'] != 'shutdown':
    call('shutdown_system', save_resume_state=False)
call('boot_game', path=str(Path(a.cue).resolve()), fast_boot=True); call('breakpoint', action='clear')
call('set_speed', speed=3)
for _ in range(80):
    if val(0x8005E7B4) == 7: break
    tap('Start', wait=.4)
time.sleep(1.5); tap('Down'); tap('Cross', wait=1)
t = time.monotonic() + 25
while val(0x8005E7B4) != 13:
    if time.monotonic() > t: raise SystemExit('no select')
    time.sleep(.1)
time.sleep(.6)
grid = [[0, 2, 5, 1], [3, 10, 9, 8], [7, 4, 11, 6], [12, 13, 16, 14], [15, 17, 18, 19], [20, 21, 22, 23]]
pos = {v: (r, k) for r, row in enumerate(grid) for k, v in enumerate(row)}
for side, want in ((0, a.p1), (1, a.p2)):
    for _ in range(24):
        cur = val(0x80096F16 + side * 32, 1, False)
        if cur == want: break
        r, k = pos[cur]; tr, tk = pos[want]
        tap('Down' if r < tr else 'Up' if r > tr else 'Right' if k < tk else 'Left', slot=side)
for side in (0, 1):
    tap('Cross', slot=side, wait=.5)
    for _ in range(a.costume): tap('Down', slot=side)
    tap('Cross', slot=side, wait=.6)
for _ in range(40):
    if val(0x80096F56, 1, False) == a.stage: break
    tap('Right')
call('set_speed', speed=1)
tap('Cross', wait=.5)
start = time.monotonic(); rows = []
while time.monotonic() - start < a.seconds:
    time.sleep(a.every)
    st = call('get_status')
    shot = OUT / f'shot_{int(time.monotonic() - start):03d}.png'
    call('take_screenshot', path=str(shot))
    gpu = call('get_gpu_state', aspect='crtc')
    row = dict(t=round(time.monotonic() - start), frame=st.get('frame_number'), state=val(0x8005E7B4),
               flow=[val(0x8005E7B8), val(0x8005E7BC), val(0x8005E7C0)], arena_end=hex(val(0x8008A2CC)),
               stage_byte=val(0x8008A308, 1), shot_bytes=shot.stat().st_size, crtc=json.dumps(gpu)[:300])
    rows.append(row); print(json.dumps(row), flush=True)
(OUT / 'black.json').write_text(json.dumps(rows, indent=1) + '\n')
