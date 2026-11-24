"""VS stage check for the stage-overlay limit (private DuckStation, controller input only), NEW CE 2026-11-23.

python stage_probe.py BUILD_DIR OUTDIR STAGE P1 P2 [--port 2587] [--costume N] [--cpu-vs LEVEL] [--seconds 300]

Boots the build, picks P1/P2 on the VS select (cell values = character ids, Heat 0, Kitty-N 7, Hiro 8), moves the
stage cursor to STAGE (byte 80096F56, as notes/code_space_20261123/tools/black_probe.py) and plays until the match
leaves game state 19 (or --seconds). Every sample: game state, COP0 (cause/EPC), which disc stage row is in the stage
window (the row whose package matches RAM best), how many words of that package differ from the disc, how many of
those lie in its code ranges (Studio/builder-owned code: wrappers, camera C, floor clipper, BAG1 code), and the
lowest address written past the package (the draw work area is expected there). Screenshots every sample.
"""
import argparse, json, struct, sys, time
from pathlib import Path
WT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(WT / 'tools'))
from duckstation_http import NativeMCP
import relayout as R
import native_tables as N
import stage_overlay_limit as S
N.layout()

ap = argparse.ArgumentParser()
ap.add_argument('build'); ap.add_argument('out'); ap.add_argument('stage', type=int)
ap.add_argument('p1', type=int); ap.add_argument('p2', type=int)
ap.add_argument('--port', type=int, default=2587); ap.add_argument('--costume', type=int, default=0)
ap.add_argument('--cpu-vs', type=int, help='Options > DEBUG > CPU LEVEL for both sides before VS')
ap.add_argument('--seconds', type=float, default=300); ap.add_argument('--every', type=float, default=10)
ap.add_argument('--speed', type=float, default=3)
ap.add_argument('--campaign', type=float, help='instead of VS: 1P game as Heat, P1 CPU 80, for this many minutes')
a = ap.parse_args()
BUILD = Path(a.build).resolve(); OUT = Path(a.out).resolve(); OUT.mkdir(parents=True, exist_ok=True)
EXE = (BUILD / 'files/SLUS_011.59').read_bytes()
ARCHIVE = (BUILD / 'files/BUST2.BIN').read_bytes()
PACKAGES = {row: d[12:12 + struct.unpack_from('<I', d, 4)[0]] for row, d in S.stage_candidates(ARCHIVE).items()
            if row in {r for r, *_ in S.stage_overlays(ARCHIVE)}}
CODE = {   # code ranges whose words must never change at run time (builders' layouts, 2026-11-23)
    49: [(0x801DB2B8, 0x801DB8B8), (0x801DB8C0, 0x801DB9B8), (0x801DBCB0, 0x801DBDB8), (0x801DBFD0, 0x801DC1B8),
         (0x801DDFD0, 0x801DE9C0), (0x801E10D0, 0x801E1780), (0x801E17B4, 0x801E3E58), (0x801E8B58, 0x801E955C),
         (0x801E9560, 0x801E95EC)],
    210: [(0x801DB2B8, 0x801DB8B8), (0x801DBAC0, 0x801DC8CC), (0x801E1780, 0x801E17B0), (0x801E1808, 0x801E5388)],
}

c = NativeMCP(f'http://127.0.0.1:{a.port}/mcp', timeout=120).__enter__()
def call(n, **k):
    r = c.call(n, k)
    if r.get('isError'):
        raise RuntimeError((n, k, r))
    return json.loads(r['content'][0]['text'])
def raw(addr, n, linked=True):
    addr = R.linked(addr, EXE) if linked else addr
    out = b''
    while n > 0:
        k = min(n, 0x1000)                         # 32 KB reads time out over MCP
        out += bytes.fromhex(call('read_memory', address=hex(addr), size=k)['data'])
        addr += k; n -= k
    return out
def val(addr, n=4, linked=True): return int.from_bytes(raw(addr, n, linked), 'little')
def state(): return val(0x8005E7B4)
def tap(b, slot=0, wait=.35):
    call('press_button', button=b, slot=slot, duration_frames=3); time.sleep(.1)
    call('release_button', button=b, slot=slot); time.sleep(wait)
def wait_state(want, limit):
    t = time.monotonic() + limit
    while state() not in want:
        if time.monotonic() > t:
            raise SystemExit(f'state {state()} not in {want}')
        time.sleep(.2)

log = dict(args=vars(a), build=str(BUILD), samples=[])
def sample(label):
    st = call('get_status')
    cop0 = call('get_cop0_state')
    ram = raw(S.STAGE_BASE, 0x801F0000 - S.STAGE_BASE, False)
    score = {row: sum(ram[i:i + 4] == p[i:i + 4] for i in range(0, min(len(p), 0x2000), 4)) for row, p in PACKAGES.items()}
    row = max(score, key=score.get)
    pkg = PACKAGES[row]
    diff = [S.STAGE_BASE + i for i in range(0, len(pkg) & ~3, 4) if ram[i:i + 4] != pkg[i:i + 4]]
    code = [x for x in diff if any(lo <= x < hi for lo, hi in CODE.get(row, ()))]
    end = S.STAGE_BASE + len(pkg)
    tail = ram[end - S.STAGE_BASE:]
    first = next((end + i for i in range(0, len(tail), 4) if tail[i:i + 4] != b'\0\0\0\0'), None)
    rec = dict(label=label, t=round(time.monotonic() - T0, 1), frame=st.get('frame_number'), state=state(),
               exception=cop0['cause']['Excode_name'], epc=cop0['EPC'], badvaddr=cop0['BadVaddr'],
               row=row, package_end=f'{end:08X}', words_differing=len(diff), code_words_differing=len(code),
               first_code_diff=[f'{x:08X}' for x in code[:6]],
               lowest_nonzero_past_package=f'{first:08X}' if first else None)
    print('SAMPLE', json.dumps(rec), flush=True); log['samples'].append(rec)
    try:
        call('take_screenshot', path=str(OUT / f'{len(log["samples"]):03d}.png'))
    except RuntimeError:
        pass
    return rec

def boot():
    if call('get_status')['state'] != 'shutdown':
        call('shutdown_system', save_resume_state=False)
    call('boot_game', path=str(BUILD / 'BAG2CE_USA.cue'), fast_boot=True); call('breakpoint', action='clear')
    call('set_speed', speed=a.speed)
    for _ in range(80):
        if state() == 7: break
        tap('Start', wait=.4)
    else:
        raise SystemExit('title timeout')
    time.sleep(1.5)

def set_cpu(level, sides=(0, 1)):
    """Options > DEBUG > CPU LEVEL rows 2/3 (0x800527FC + side); then back to the title."""
    tap('Up'); tap('Cross', wait=1.5); wait_state({21}, 20)
    for _ in range(12):
        if val(0x80191AD5, 1) == 4: break
        tap('Down')
    tap('Cross', wait=1.5)
    for side in sides:
        for _ in range(12):
            if val(0x80191AD5, 1) == 2 + side: break
            tap('Down')
        for _ in range(40):
            if val(0x800527FC + side, 1) == level: break
            tap('Right')
        if val(0x800527FC + side, 1) != level:
            raise SystemExit(('CPU level', side, val(0x800527FC + side, 1)))
    for _ in range(8):
        if state() == 7: break
        tap('Triangle', wait=1)
    wait_state({7}, 20)

grid = [[0, 2, 5, 1], [3, 10, 9, 8], [7, 4, 11, 6], [12, 13, 16, 14], [15, 17, 18, 19], [20, 21, 22, 23]]
pos = {v: (r, k) for r, row in enumerate(grid) for k, v in enumerate(row)}
def choose(want, side):
    for _ in range(24):
        cur = val(0x80096F16 + side * 32, 1, False)
        if cur == want: return
        r, k = pos[cur]; tr, tk = pos[want]
        tap('Down' if r < tr else 'Up' if r > tr else 'Right' if k < tk else 'Left', slot=side)
    raise SystemExit(('select failed', want))

T0 = time.monotonic()
boot()
if a.campaign:
    set_cpu(80, sides=(0,))
    tap('Cross', wait=1.5)                                   # 1P game (cursor on it at the title)
    for _ in range(6): tap('Cross', wait=1.2)                 # Heat, costume, ...
    while time.monotonic() - T0 < a.campaign * 60:
        time.sleep(a.every)
        st = state()
        if st == 27:
            break
        r = sample(f'campaign state {st}')
        if r['exception'] not in ('INT', 'Syscall'):
            break
        if st in (13, 7) and r['t'] > 120:
            tap('Cross', wait=1.2)
    rows = [s['row'] for s in log['samples'] if s['state'] in (15, 19)]   # 15: 1P match, 19: VS
    log['result'] = dict(states=sorted({s['state'] for s in log['samples']}), ended=state() == 27,
                         match_rows=sorted(set(rows)), faults=[s for s in log['samples'] if s['exception'] not in ('INT', 'Syscall')],
                         max_code_words_differing=max(s['code_words_differing'] for s in log['samples']))
    (OUT / 'probe.json').write_text(json.dumps(log, indent=1) + '\n')
    print('RESULT', json.dumps({k: v for k, v in log['result'].items() if k != 'faults'}), len(log['result']['faults']))
    sys.exit(0)
if a.cpu_vs is not None:
    set_cpu(a.cpu_vs)
tap('Down'); tap('Cross', wait=1); wait_state({13}, 25)
time.sleep(.6); choose(a.p1, 0); choose(a.p2, 1)
for side in (0, 1):
    tap('Cross', slot=side, wait=.5)
    for _ in range(a.costume): tap('Down', slot=side)
    tap('Cross', slot=side, wait=.6)
for _ in range(40):
    if val(0x80096F56, 1, False) == a.stage: break
    tap('Right')
log['stage_cursor'] = val(0x80096F56, 1, False)
tap('Cross', wait=1); wait_state({19}, 40)
start = time.monotonic()
while time.monotonic() - start < a.seconds:
    time.sleep(a.every)
    r = sample('VS')
    if r['state'] != 19:
        break
log['result'] = dict(left_match=log['samples'][-1]['state'] != 19,
                     max_code_words_differing=max(s['code_words_differing'] for s in log['samples']),
                     rows=sorted({s['row'] for s in log['samples']}))
(OUT / 'probe.json').write_text(json.dumps(log, indent=1) + '\n')
print('RESULT', json.dumps(log['result']))
