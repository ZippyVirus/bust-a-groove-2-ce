"""Sample the draw work area's lit-colour table base during a VS match (private emulator, MCP 2460).

python lit_base_probe.py CUE OUT.json STAGE P1 P2 [--costume N] [--hits 400]

Breaks at Mesh_Draw's call of Mesh_LightNormals (exe 8002961C, `jal 8003602C; addu a1, s3, a1`): s3 is the
model-wide lit table of the current work area (Stage_DrawNodeList's or a character overlay's 0x15068 frame), a1 the
mesh's first entry. Records every distinct s3 with its caller chain (ra of Mesh_Draw is read from its frame), the
largest a1 and sp. Read-only on the disc; controller input only.
"""
import argparse, json, sys, time, collections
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
ap.add_argument('--costume', type=int, default=0); ap.add_argument('--hits', type=int, default=400)
ap.add_argument('--warmup', type=float, default=12)
a = ap.parse_args()
EXE = (Path(a.cue).parent / 'files/SLUS_011.59').read_bytes()
c = NativeMCP('http://127.0.0.1:2460/mcp', timeout=120).__enter__()
def call(name, **args):
    r = c.call(name, args)
    if r.get('isError'):
        raise RuntimeError((name, args, r))
    return json.loads(r['content'][0]['text'])
def val(addr, n=4, linked=True):
    addr = R.linked(addr, EXE) if linked else addr
    return int.from_bytes(bytes.fromhex(call('read_memory', address=hex(addr), size=n)['data']), 'little')
def tap(b, slot=0, wait=.35):
    call('press_button', button=b, slot=slot, duration_frames=3); time.sleep(.1)
    call('release_button', button=b, slot=slot); time.sleep(wait)
if call('get_status')['state'] != 'shutdown':
    call('shutdown_system', save_resume_state=False)
call('boot_game', path=a.cue, fast_boot=True); call('breakpoint', action='clear'); call('set_speed', speed=3)
for _ in range(80):
    if val(0x8005E7B4) == 7: break
    tap('Start', wait=.4)
time.sleep(1.5); tap('Down'); tap('Cross', wait=1)
t = time.monotonic() + 25
while val(0x8005E7B4) != 13:
    if time.monotonic() > t: raise SystemExit('no VS select')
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
tap('Cross', wait=1)
t = time.monotonic() + 40
while val(0x8005E7B4) != 19:
    if time.monotonic() > t: raise SystemExit('no match')
    time.sleep(.2)
time.sleep(a.warmup)
call('set_speed', speed=1)
call('breakpoint', action='add', type='execute', address='0x8002961C')
bases = collections.defaultdict(lambda: dict(n=0, max_a1=0, min_sp=1 << 32, ra=collections.Counter()))
for k in range(a.hits):
    t = time.monotonic() + 3
    while call('get_status')['state'] != 'paused':
        if time.monotonic() > t: break
        time.sleep(.005)
    regs = call('read_registers', group='gpr')
    s3, a1, sp = (int(regs[x], 16) for x in ('s3', 'a1', 'sp'))
    ra = val(sp + 0x840, 4, False)                     # Mesh_Draw's frame 0x848: ra saved at +0x840
    b = bases[s3]; b['n'] += 1; b['max_a1'] = max(b['max_a1'], a1); b['min_sp'] = min(b['min_sp'], sp); b['ra'][hex(ra)] += 1
    call('continue')
call('breakpoint', action='clear'); call('continue')
out = dict(stage=a.stage, p1=a.p1, p2=a.p2, costume=a.costume, hits=a.hits,
           bases={hex(s): dict(n=b['n'], max_a1=hex(b['max_a1']), min_sp=hex(b['min_sp']), callers=dict(b['ra'].most_common(6)))
                  for s, b in sorted(bases.items())})
Path(a.out).write_text(json.dumps(out, indent=1) + '\n')
print(json.dumps(out, indent=1))
