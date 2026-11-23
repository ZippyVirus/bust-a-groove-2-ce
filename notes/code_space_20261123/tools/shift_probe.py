"""Two experiments at the first Scene_LoadStep break of a VS load (private emulator, port 2460).

python shift_probe.py CUE OUTDIR STAGE P1 P2 --shift N        move the stage arena base (0x8008A304) up by N bytes
python shift_probe.py CUE OUTDIR STAGE P1 P2 --watch ADDR...  stop at the first write to each address; report pc/ra

With --shift, records 0x8008A2CC (arena end) and checks the 16-byte shared-archive record at 0x800DDF88 and the
first words of the P1 package at 0x800DDF98 against an unshifted reference read at the break, then plays --seconds.
"""
import argparse, json, sys, time
from pathlib import Path
sys.path.insert(0, str(Path(__file__).parent))
WT = Path(__file__).resolve().parents[3]   # repository root
sys.path.insert(0, str(WT / 'tools'))
from duckstation_http import NativeMCP
import relayout as R
import native_tables as N
N.layout()

ap = argparse.ArgumentParser()
ap.add_argument('cue'); ap.add_argument('out'); ap.add_argument('stage', type=int)
ap.add_argument('p1', type=int); ap.add_argument('p2', type=int)
ap.add_argument('--shift', type=lambda x: int(x, 0), default=0)
ap.add_argument('--watch', nargs='*', default=[])
ap.add_argument('--seconds', type=float, default=40)
a = ap.parse_args()
OUT = Path(a.out); OUT.mkdir(parents=True, exist_ok=True)
EXE = (Path(a.cue).parent / 'files/SLUS_011.59').read_bytes()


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
    def wait_pause(self, limit):
        t = time.monotonic() + limit
        while self.call('get_status')['state'] != 'paused':
            if time.monotonic() > t:
                return False
            time.sleep(.05)
        return True


g = G(); log = dict(args=vars(a), events=[])
def ev(*x):
    print(*x, flush=True); log['events'].append([str(v) for v in x])

if g.call('get_status')['state'] != 'shutdown':
    g.call('shutdown_system', save_resume_state=False)
g.call('boot_game', path=a.cue, fast_boot=True)
g.call('breakpoint', action='clear')
g.call('set_speed', speed=3)
for _ in range(80):
    if g.val(0x8005E7B4) == 7:
        break
    g.tap('Start', wait=.4)
time.sleep(1.5)
g.tap('Down'); g.tap('Cross', wait=1)
t = time.monotonic() + 25
while g.val(0x8005E7B4) != 13:
    if time.monotonic() > t:
        raise SystemExit('VS select timeout')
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
    raise SystemExit(('select failed', want))
choose(a.p1, 0); choose(a.p2, 1)
for side in (0, 1):
    g.tap('Cross', slot=side, wait=.5); g.tap('Cross', slot=side, wait=.6)
for _ in range(40):
    if g.val(0x80096F56, 1, linked=False) == a.stage:
        break
    g.tap('Right')
g.call('breakpoint', action='add', type='execute', address='0x80033324')
g.call('set_speed', speed=1)
g.call('press_button', button='Cross', slot=0, duration_frames=3)
time.sleep(.15); g.call('release_button', button='Cross', slot=0)
if not g.wait_pause(60):
    raise SystemExit('no break')
g.call('breakpoint', action='clear')
base = g.val(0x8008A304)
ev('break; arena base', hex(base))
if a.shift:
    new = base + a.shift
    g.call('write_memory', address=hex(R.linked(0x8008A304, EXE)), data=new.to_bytes(4, 'little').hex())
    ev('arena base moved to', hex(g.val(0x8008A304)))
for w in a.watch:
    g.call('breakpoint', action='add', type='write', address=w)
g.call('continue')
if a.watch:
    hits = []
    for _ in range(len(a.watch) * 3):
        if not g.wait_pause(90):
            ev('no more watch hits'); break
        regs = g.call('read_registers', group='all')
        pc = regs.get('pc'); ra = regs.get('ra'); sp = regs.get('sp')
        dis = g.call('disassemble', address=pc, count=1)
        ev('watch hit pc', pc, 'ra', ra, 'sp', sp, json.dumps(dis)[:160])
        hits.append(dict(pc=pc, ra=ra, sp=sp, regs={k: regs[k] for k in ('a0', 'a1', 'a2', 'a3', 'v0', 'v1', 's0', 's1') if k in regs}))
        for w in a.watch:
            try:
                g.call('breakpoint', action='remove', type='write', address=w)
            except RuntimeError:
                pass
        g.call('continue')
        break
    log['hits'] = hits
    g.call('breakpoint', action='clear')
    g.call('continue') if g.call('get_status')['state'] == 'paused' else None
g.call('set_speed', speed=2)
time.sleep(a.seconds)
rec = dict(state=g.val(0x8005E7B4), base=hex(g.val(0x8008A304)), end_2CC=hex(g.val(0x8008A2CC)),
           stageobj=hex(g.val(0x8008A2C8)), shared_rec=g.raw(0x800DDF88, 16, False).hex(),
           p1_head=g.raw(0x800DDF98, 16, False).hex(), song_E668=hex(g.val(0x8005E668)), song_E66C=hex(g.val(0x8005E66C)),
           frame=g.call('get_status').get('frame_number'))
ev('after', json.dumps(rec))
log['after'] = rec
g.call('take_screenshot', path=str(OUT / 'shot.png'))
(OUT / 'shift.json').write_text(json.dumps(log, indent=1))
