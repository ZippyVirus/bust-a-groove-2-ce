"""Canary map of Game Flow (match) RAM on a private emulator.

python ram_probe.py CUE OUTDIR STAGE P1 P2 [--samples 8,20] [--full]

At the first Scene_LoadStep (0x80033324) of a VS load (nothing of the scene is loaded yet) a canary goes into:
  A  0x8009F3C0..0x800DDF88  stage arena (all; verified dead: zero at the break)
  P  0x800DDF88..0x801CC4D0  P1/P2 windows: only 4 KB pages that are entirely zero (the HUD pack staging is live)
  H  0x801CC510..sp-0x800    character overlay windows, stage overlay window, high RAM, unused stack
Samples dump RAM and report, per region, what was written since. With --full the match runs to its end.
Endpoint fixed to the private instance http://127.0.0.1:2460/mcp.
"""
import argparse, json, sys, time
from pathlib import Path
WT = Path(__file__).resolve().parents[3]   # repository root
sys.path.insert(0, str(WT / 'tools'))
from duckstation_http import NativeMCP
import relayout as R
import native_tables as N
N.layout()

ap = argparse.ArgumentParser()
ap.add_argument('cue'); ap.add_argument('out'); ap.add_argument('stage', type=int)
ap.add_argument('p1', type=int); ap.add_argument('p2', type=int)
ap.add_argument('--samples', default='8,20'); ap.add_argument('--mode', type=int, default=0)
ap.add_argument('--full', action='store_true', help='keep sampling every 20 s until the VS match state ends')
a = ap.parse_args()
OUT = Path(a.out); OUT.mkdir(parents=True, exist_ok=True)
EXE = (Path(a.cue).parent / 'files/SLUS_011.59').read_bytes()
RAM0 = 0x80000000
PAT = bytes([0xA5, 0x5A, 0xC3, 0x3C])


class G:
    def __init__(self):
        self.c = NativeMCP('http://127.0.0.1:2460/mcp', timeout=120).__enter__()
    def call(self, name, **args):
        r = self.c.call(name, args)
        if r.get('isError'):
            raise RuntimeError((name, args, r))
        return json.loads(r['content'][0]['text'])
    def raw(self, addr, n, linked=True):
        addr = R.linked(addr, EXE) if linked else addr
        return bytes.fromhex(self.call('read_memory', address=hex(addr), size=n)['data'])
    def val(self, addr, n=4, linked=True):
        return int.from_bytes(self.raw(addr, n, linked), 'little')
    def tap(self, b, slot=0, wait=.35):
        self.call('press_button', button=b, slot=slot, duration_frames=3)
        time.sleep(.10); self.call('release_button', button=b, slot=slot); time.sleep(wait)
    def ram(self, name):
        p = OUT / name
        self.call('read_memory', address=hex(RAM0), size=0x200000, path=str(p))
        return p.read_bytes()


g = G()
log = dict(cue=a.cue, stage=a.stage, p1=a.p1, p2=a.p2, mode=a.mode, events=[])
def ev(*x):
    print(*x, flush=True); log['events'].append([round(time.time(), 2)] + [str(v) for v in x])

if g.call('get_status')['state'] != 'shutdown':
    g.call('shutdown_system', save_resume_state=False)
g.call('boot_game', path=a.cue, fast_boot=True)
g.call('breakpoint', action='clear')
g.call('set_speed', speed=3)
for _ in range(80):
    if g.val(0x8005E7B4) == 7:
        break
    g.tap('Start', wait=.4)
else:
    raise SystemExit('title timeout')
time.sleep(1.5)
g.tap('Down'); g.tap('Cross', wait=1)
t = time.monotonic() + 25
while g.val(0x8005E7B4) != 13:
    if time.monotonic() > t:
        raise SystemExit('VS select timeout %d' % g.val(0x8005E7B4))
    time.sleep(.1)
time.sleep(.6)
grid = [[0, 2, 5, 1], [3, 10, 9, 8], [7, 4, 11, 6], [12, 13, 16, 14], [15, 17, 18, 19], [20, 21, 22, 23]]
pos = {v: (r, c) for r, row in enumerate(grid) for c, v in enumerate(row)}
def choose(want, side):
    for _ in range(24):
        cur = g.val(0x80096F16 + side * 32, 1, linked=False)
        if cur == want:
            return
        r, c = pos[cur]; tr, tc = pos[want]
        g.tap('Down' if r < tr else 'Up' if r > tr else 'Right' if c < tc else 'Left', slot=side)
    raise SystemExit(('select failed', want, cur))
choose(a.p1, 0); choose(a.p2, 1)
for side in (0, 1):
    g.tap('Cross', slot=side, wait=.5)
    for _ in range(a.mode):
        g.tap('Down', slot=side)
    g.tap('Cross', slot=side, wait=.6)
for _ in range(40):
    if g.val(0x80096F56, 1, linked=False) == a.stage:
        break
    g.tap('Right')
if g.val(0x80096F56, 1, linked=False) != a.stage:
    raise SystemExit(('stage', g.val(0x80096F56, 1, linked=False)))
g.call('breakpoint', action='add', type='execute', address='0x800342B0')   # P1 package read: stage installed, staging dead
g.call('set_speed', speed=1)
g.call('press_button', button='Cross', slot=0, duration_frames=3)
time.sleep(.15); g.call('release_button', button='Cross', slot=0)
t = time.monotonic() + 60
while g.call('get_status')['state'] != 'paused':
    if time.monotonic() > t:
        raise SystemExit('no scene load break')
    time.sleep(.05)
regs = g.call('read_registers', group='gpr')
sp = int(regs['sp'], 16); ev('break', 'a0', regs['a0'], 'sp', hex(sp), 'pc', regs.get('pc'))
pre = bytearray(g.ram('ram_break.bin'))
def off(x): return x - RAM0
top = g.val(0x8008A2F8); ev('P2 top block at break', hex(top))
regions = dict(P1=(0x800DDF98, 0x80155234), P2=(0x80155234, top & ~0xF))
canary = bytearray(pre)
mask = bytearray(len(pre))          # 1 where a canary was planted
ev('arena end at break', hex(g.val(0x8008A2CC)))
for name, (lo, hi) in regions.items():
    for p in range(lo, hi, 4):
        if False:
            page = p & ~0xFFF
            if any(pre[off(max(page - 0x1000, lo)):off(min(page + 0x2000, hi))]):
                continue
        canary[off(p):off(p) + 4] = PAT; mask[off(p):off(p) + 4] = b'\x01\x01\x01\x01'
(OUT / 'canary_ram.bin').write_bytes(canary)
for name, (lo, hi) in regions.items():
    planted = sum(mask[off(lo):off(hi)]) // 4 * 4
    ev('region', name, hex(lo), hex(hi), 'planted', planted)
# write only the planted spans (contiguous runs)
i = 0; n = len(mask); writes = 0
while i < n:
    if not mask[i]:
        i += 1; continue
    j = i
    while j < n and mask[j]:
        j += 1
    piece = OUT / 'piece.bin'; piece.write_bytes(canary[i:j])
    g.call('write_memory', address=hex(RAM0 + i), path=str(piece)); writes += 1
    i = j
ev('canary spans written', writes)
(OUT / 'mask.bin').write_bytes(mask)
g.call('breakpoint', action='clear')
g.call('continue')
g.call('set_speed', speed=3 if a.full else 2)


def analyse(ram, label):
    out = {}
    for name, (lo, hi) in regions.items():
        touched = []; runs = []
        cur = None
        for p in range(lo, hi, 4):
            if not mask[off(p)]:
                continue
            t_ = ram[off(p):off(p) + 4] != PAT
            if cur and cur[0] == t_ and cur[2] == p:
                cur[2] = p + 4
            else:
                if cur: runs.append(tuple(cur))
                cur = [t_, p, p + 4]
        if cur: runs.append(tuple(cur))
        free = [(s, e) for t_, s, e in runs if not t_ and e - s >= 1024]
        used = [(s, e) for t_, s, e in runs if t_]
        out[name] = dict(first_used=hex(used[0][0]) if used else None, last_used=hex(used[-1][1]) if used else None,
                         untouched_runs_1k=[(hex(s), hex(e), e - s) for s, e in sorted(free, key=lambda r: -(r[1] - r[0]))[:8]])
    st = g.call('get_status')
    rec = dict(label=label, frame=st.get('frame_number'), state=g.val(0x8005E7B4),
               end_2CC=hex(g.val(0x8008A2CC)), stageobj_2C8=hex(g.val(0x8008A2C8)), top_2F8=hex(g.val(0x8008A2F8)),
               regions=out)
    ev('sample', json.dumps(rec))
    return rec

start = time.monotonic(); res = []
if a.full:
    k = 0
    while True:
        time.sleep(20); k += 1
        state = g.val(0x8005E7B4)
        ram = g.ram(f'ram_{k:02d}.bin')
        res.append(analyse(ram, f'{int(time.monotonic() - start)}s state {state}'))
        g.call('take_screenshot', path=str(OUT / f'shot_{k:02d}.png'))
        if state != 19 or k > 18:
            break
else:
    for s in [float(x) for x in a.samples.split(',')]:
        while time.monotonic() - start < s:
            time.sleep(.5)
        ram = g.ram(f'ram_{int(s):03d}.bin')
        res.append(analyse(ram, f'{s}s'))
    g.call('take_screenshot', path=str(OUT / 'shot.png'))
log['samples'] = res
(OUT / 'probe.json').write_text(json.dumps(log, indent=1))
_samples = sorted(f for f in OUT.glob('ram_*.bin') if f.name != 'ram_break.bin')
for f in _samples[:-1]:
    f.unlink()
