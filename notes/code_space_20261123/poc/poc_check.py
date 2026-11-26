"""Runtime checks of the code-space PoC disc on a PRIVATE DuckStation (explicit endpoint, controller input only).

python poc_check.py CUE OUTDIR SCENARIO [args]
  vs STAGE P1 P2 [--retry] [--requeue]   VS match; optional pause > RETRY, then quit to select and a second VS
  demo                                   idle at the title until the attract demo plays
  oneplayer                              1P game from the title, first match
  practice                               Practice from the title menu
Each check reads: frame counter 801FDFF0 (advances only while the high-RAM hook runs), the whole image
801F8000..801FE000 against the expected bytes, the rewritten call site 80092C7C, and the carried copy (must be zero).
"""
import argparse, hashlib, json, struct, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
WT = HERE.parents[2]
sys.path.insert(0, str(WT / 'tools')); sys.path.insert(0, str(HERE))
from duckstation_http import NativeMCP
import relayout as R
import native_tables as N
import make_poc as P
N.layout()

ap = argparse.ArgumentParser()
ap.add_argument('cue'); ap.add_argument('out'); ap.add_argument('scenario')
ap.add_argument('rest', nargs='*')
ap.add_argument('--retry', action='store_true'); ap.add_argument('--requeue', action='store_true')
ap.add_argument('--endpoint', default='http://127.0.0.1:2460/mcp')
a = ap.parse_args()
OUT = Path(a.out).resolve(); OUT.mkdir(parents=True, exist_ok=True)
EXE = (Path(a.cue).parent / 'files/SLUS_011.59').read_bytes()
EXPECT = bytearray(P.image())


class G:
    def __init__(self):
        self.c = NativeMCP(a.endpoint, timeout=120).__enter__()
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
    def state(self): return self.val(0x8005E7B4)
    def tap(self, b, slot=0, wait=.35):
        self.call('press_button', button=b, slot=slot, duration_frames=3)
        time.sleep(.10); self.call('release_button', button=b, slot=slot); time.sleep(wait)


g = G(); log = dict(scenario=a.scenario, args=a.rest, cue=a.cue, checks=[])
disc = Path(a.cue).with_suffix('.bin')
def ev(*x): print(*x, flush=True)

def check(label, shot=True):
    img = bytearray(g.raw(P.HIGH, P.SIZE, False))
    counter = struct.unpack_from('<I', img, P.SIZE - 0x10)[0]
    cmp = bytearray(img); struct.pack_into('<I', cmp, P.SIZE - 0x10, 0)
    diff = [P.HIGH + k for k in range(0, P.SIZE, 4) if cmp[k:k + 4] != EXPECT[k:k + 4]]
    site = g.val(P.SITE_LOAD, 4, False)
    carried = g.raw(P.IMAGE_AT, 64, False)
    rec = dict(label=label, frame=g.call('get_status').get('frame_number'), state=g.state(), counter=counter,
               image_words_differing=len(diff), first_diff=[hex(d) for d in diff[:6]],
               site=hex(site), site_is_wrapper=site == P.jal(P.HIGH), site_is_stub=site == P.jal(P.CARRY),
               frame_site=hex(g.val(P.SITE_FRAME, 4, False)), end_2CC=hex(g.val(0x8008A2CC)),
               carried_head=carried[:16].hex())
    ev('CHECK', json.dumps(rec)); log['checks'].append(rec)
    if shot:
        g.call('take_screenshot', path=str(OUT / f'{len(log["checks"]):02d}_{label.replace(" ", "_")}.png'))
    return rec

def boot():
    if g.call('get_status')['state'] != 'shutdown':
        g.call('shutdown_system', save_resume_state=False)
    g.call('boot_game', path=a.cue, fast_boot=True)
    g.call('breakpoint', action='clear')
    g.call('set_speed', speed=3)
    for _ in range(80):
        if g.state() == 7:
            break
        g.tap('Start', wait=.4)
    else:
        raise SystemExit('title timeout')
    time.sleep(1.5)
    check('title (before any Game Flow install)')

def wait_state(want, limit, tap=None):
    t = time.monotonic() + limit
    while g.state() not in want:
        if time.monotonic() > t:
            raise SystemExit(f'state {g.state()} not in {want}')
        if tap:
            g.tap(tap, wait=.5)
        else:
            time.sleep(.2)

grid = [[0, 2, 5, 1], [3, 10, 9, 8], [7, 4, 11, 6], [12, 13, 16, 14], [15, 17, 18, 19], [20, 21, 22, 23]]
pos = {v: (r, c) for r, row in enumerate(grid) for c, v in enumerate(row)}
def choose(want, side):
    for _ in range(24):
        cur = g.val(0x80096F16 + side * 32, 1, False)
        if cur == want:
            return
        r, c = pos[cur]; tr, tc = pos[want]
        g.tap('Down' if r < tr else 'Up' if r > tr else 'Right' if c < tc else 'Left', slot=side)
    raise SystemExit(('select failed', want))

COSTUME = int(a.rest[3]) if a.scenario == 'vs' and len(a.rest) > 3 else 0   # Down presses at the costume step

def vs_from_select(stage, p1, p2):
    time.sleep(.6)
    choose(p1, 0); choose(p2, 1)
    for side in (0, 1):
        g.tap('Cross', slot=side, wait=.5)
        for _ in range(COSTUME):
            g.tap('Down', slot=side)
        g.tap('Cross', slot=side, wait=.6)
    for _ in range(40):
        if g.val(0x80096F56, 1, False) == stage:
            break
        g.tap('Right')
    g.tap('Cross', wait=1)
    wait_state({19}, 30)

def play(seconds, label):
    time.sleep(seconds)
    return check(label)

if a.scenario == 'vs':
    stage, p1, p2 = (int(x) for x in a.rest[:3])
    boot()
    g.tap('Down'); g.tap('Cross', wait=1); wait_state({13}, 25)
    vs_from_select(stage, p1, p2)
    c1 = play(25, f'VS stage {stage} 25s')
    c2 = play(25, f'VS stage {stage} 50s')
    if a.retry:
        g.tap('Start', wait=1); check('paused')
        g.tap('Cross', wait=2)                      # RETRY is the first pause item
        time.sleep(15); check('after RETRY 15s')
        play(20, 'after RETRY 35s')
    if a.requeue:
        g.tap('Start', wait=1); g.tap('Down', wait=.4); g.tap('Cross', wait=2)   # QUIT
        seen = []
        t = time.monotonic() + 60
        while time.monotonic() < t and g.state() not in (13, 7):
            seen.append(g.state()); g.tap('Cross', wait=1.0)
        ev('after QUIT states', sorted(set(seen)), 'now', g.state())
        check('left the match (Game Flow left)')
        if g.state() == 7:
            g.tap('Down'); g.tap('Cross', wait=1)
        wait_state({13}, 30)
        vs_from_select(stage, p1, p2)
        play(25, 'second VS after re-install 25s')
elif a.scenario == 'demo':
    boot()
    t = time.monotonic() + 120; seen = set()
    while time.monotonic() < t:
        s = g.state(); seen.add(s)
        if s != 7:
            break
        time.sleep(1)
    ev('left title to state', g.state(), seen)
    time.sleep(20); check('attract demo 20s')
    time.sleep(20); check('attract demo 40s')
elif a.scenario == 'oneplayer':
    boot()
    g.tap('Cross', wait=1.5)
    time.sleep(2); check('1P after title Cross')
    for _ in range(6):                               # character select: accept defaults
        g.tap('Cross', wait=1.2)
    time.sleep(20); check('1P 20s')
    time.sleep(30); check('1P 50s')
elif a.scenario == 'practice':
    boot()
    for _ in range(int(a.rest[0]) if a.rest else 2):
        g.tap('Down')
    g.tap('Cross', wait=1.5); time.sleep(2); check('practice menu')
    for _ in range(6):
        g.tap('Cross', wait=1.2)
    time.sleep(20); check('practice 20s')
    time.sleep(30); check('practice 50s')
log['disc_sha256_head'] = hashlib.sha256(disc.read_bytes()[:1 << 20]).hexdigest()
(OUT / 'check.json').write_text(json.dumps(log, indent=1) + '\n', newline='\n')
