"""Runtime checks of a --gf-extension build on the PRIVATE DuckStation (MCP 2460; controller input only).

python gfx_check.py BUILD_DIR OUTDIR SCENARIO [args]
  vs STAGE P1 P2 [--costume N] [--rules classic|revised] [--retry] [--requeue] [--full]
  demo
  practice
  campaign [--cpu 80] [--minutes 25]      1P game with P1 played by the CPU (Options > DEBUG > CPU LEVEL)

Every sample reads the extension's diagnostics (gfx_diag, address from GFX_INSTALL.json) and compares the
extension's code and read-only data (GFX_BASE..__gfx_text_end) with the built image byte for byte.
"""
import argparse, json, struct, sys, time
from pathlib import Path
WT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(WT / 'tools'))
from duckstation_http import NativeMCP
import relayout as R
import native_tables as N
N.layout()

ap = argparse.ArgumentParser()
ap.add_argument('build'); ap.add_argument('out'); ap.add_argument('scenario'); ap.add_argument('rest', nargs='*')
ap.add_argument('--costume', type=int, default=0); ap.add_argument('--rules', choices=('classic', 'revised'))
ap.add_argument('--retry', action='store_true'); ap.add_argument('--requeue', action='store_true')
ap.add_argument('--full', action='store_true'); ap.add_argument('--cpu', type=int, default=80)
ap.add_argument('--minutes', type=float, default=25); ap.add_argument('--speed', type=float, default=3)
ap.add_argument('--cpu-vs', action='store_true', help='VS: both sides CPU at --cpu (attacks, Jammers, effects)')
ap.add_argument('--watch', help='campaign: stop at the first write to this address and record pc/ra/sp')
ap.add_argument('--no-random', action='store_true', help='campaign: TWEAKS RANDOM SELECT off in RAM (retail rival order)')
ap.add_argument('--skip', action='store_true', help='campaign: L2+Start (completed card) once each match is under way')
a = ap.parse_args()
BUILD = Path(a.build).resolve(); OUT = Path(a.out).resolve(); OUT.mkdir(parents=True, exist_ok=True)
CUE = BUILD / 'BAG2CE_USA.cue'
EXE = (BUILD / 'files/SLUS_011.59').read_bytes()
REC = json.loads((BUILD / 'GFX_INSTALL.json').read_text())
BASE = int(REC['extension']['base'], 16); DIAG = int(REC['extension']['diag'], 16)
CODE_END = BASE + (REC['extension']['code_and_rodata'] & ~3)     # whole words (first build: end not aligned)
ENTRY = (BUILD / 'GFX_ENTRY.bin').read_bytes()
IMAGE = ENTRY[12 + (0x8009F3E0 - 0x8008F6C0):][:REC['extension']['used']]
_SYMS = {k: int(v, 16) for k, v in REC['extension']['symbols'].items()}
INIT_LO = _SYMS['Gfx_Init']                                     # Gfx_Init .. the next symbol after it
INIT_HI = min(v for v in _SYMS.values() if v > INIT_LO)
FIELDS = ('magic frames band_high guard_hits guard_high stack_hits stack_low image_bad checksum arena_max '
          'arena_over last_buffer checks').split()

import os   # GFX_MCP_URL: another private instance (2026-11-25: ds_gfx_studio_20261125 on 2474)
c = NativeMCP(os.environ.get('GFX_MCP_URL', 'http://127.0.0.1:2460/mcp'), timeout=120).__enter__()
def call(n, **k):
    r = c.call(n, k)
    if r.get('isError'):
        raise RuntimeError((n, k, r))
    return json.loads(r['content'][0]['text'])
def raw(addr, n, linked=True):
    addr = R.linked(addr, EXE) if linked else addr
    return bytes.fromhex(call('read_memory', address=hex(addr), size=n)['data'])
def val(addr, n=4, linked=True): return int.from_bytes(raw(addr, n, linked), 'little')
def state(): return val(0x8005E7B4)
def tap(b, slot=0, wait=.35):
    call('press_button', button=b, slot=slot, duration_frames=3); time.sleep(.1)
    call('release_button', button=b, slot=slot); time.sleep(wait)

log = dict(scenario=a.scenario, args=vars(a), build=str(BUILD), receipt_image=REC['extension']['image_sha256'], samples=[])
def sample(label, shot=True):
    d = dict(zip(FIELDS, struct.unpack('<13I', raw(DIAG, 52, False))))
    code = raw(BASE, CODE_END - BASE, False)
    bad = [BASE + o for o in range(0, len(code), 4) if code[o:o + 4] != IMAGE[o:o + 4]]
    st = call('get_status')
    rec = dict(label=label, t=round(time.monotonic() - T0, 1), frame=st.get('frame_number'), state=state(),
               flow=[val(0x8005E7B8), val(0x8005E7BC)], installed=d['magic'] == 0x47414944,
               code_words_differing=len(bad), first_bad=[f'{x:08X}' for x in bad[:4]],
               diag={k: (f'{v:08X}' if k in ('band_high', 'guard_high', 'stack_low', 'checksum', 'arena_max', 'magic') else v)
                     for k, v in d.items()})
    print('SAMPLE', json.dumps(rec), flush=True); log['samples'].append(rec)
    if shot:
        try:
            call('take_screenshot', path=str(OUT / f'{len(log["samples"]):03d}.png'))
        except RuntimeError:
            pass
    return rec

def boot():
    if call('get_status')['state'] != 'shutdown':
        call('shutdown_system', save_resume_state=False)
    call('boot_game', path=str(CUE), fast_boot=True); call('breakpoint', action='clear')
    call('set_speed', speed=a.speed)
    for _ in range(80):
        if state() == 7: break
        tap('Start', wait=.4)
    else:
        raise SystemExit('title timeout')
    time.sleep(1.5)

def set_rules():
    if a.rules:
        call('write_memory', address=hex(0x800527FF), data='01' if a.rules == 'classic' else '00')

def wait_state(want, limit):
    t = time.monotonic() + limit
    while state() not in want:
        if time.monotonic() > t:
            raise SystemExit(f'state {state()} not in {want}')
        time.sleep(.2)

grid = [[0, 2, 5, 1], [3, 10, 9, 8], [7, 4, 11, 6], [12, 13, 16, 14], [15, 17, 18, 19], [20, 21, 22, 23]]
pos = {v: (r, k) for r, row in enumerate(grid) for k, v in enumerate(row)}
def choose(want, side):
    for _ in range(24):
        cur = val(0x80096F16 + side * 32, 1, False)
        if cur == want: return
        r, k = pos[cur]; tr, tk = pos[want]
        tap('Down' if r < tr else 'Up' if r > tr else 'Right' if k < tk else 'Left', slot=side)
    raise SystemExit(('select failed', want))

def set_cpu(levels):
    """Options > DEBUG > CPU LEVEL rows 2/3 (0x800527FC + side); then back to the title."""
    tap('Up'); tap('Cross', wait=1.5); wait_state({21}, 20)
    for _ in range(12):
        if val(0x80191AD5, 1) == 4: break
        tap('Down')
    tap('Cross', wait=1.5)
    for side, level in enumerate(levels):
        if level is None: continue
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

def vs_from_select(stage, p1, p2, command_box=False):
    time.sleep(.6); choose(p1, 0); choose(p2, 1)
    for side in (0, 1):
        tap('Cross', slot=side, wait=.5)
        for _ in range(a.costume): tap('Down', slot=side)
        tap('Cross', slot=side, wait=.6)
    if command_box:
        # 2026-11-25: on re-entry the VERSUS select keeps both picks and opens P2's COMMAND box (EASY/NORMAL/MIX,
        # NORMAL lit); one more Cross on pad 2 confirms it (screenshot runs/base_requeue_select.png).
        tap('Cross', slot=1, wait=.8)
    for _ in range(40):
        if val(0x80096F56, 1, False) == stage: break
        tap('Right')
    set_rules()
    tap('Cross', wait=1); wait_state({19}, 40)

T0 = time.monotonic()
try:
    if a.scenario == 'vs':
        stage, p1, p2 = (int(x) for x in a.rest[:3])
        boot(); sample('title')
        if a.cpu_vs:
            set_cpu((a.cpu, a.cpu))
        tap('Down'); tap('Cross', wait=1); wait_state({13}, 25)
        vs_from_select(stage, p1, p2)
        time.sleep(20); sample('VS 20s')
        if a.full:
            while state() == 19 and time.monotonic() - T0 < 600:
                time.sleep(15); sample('VS')
        else:
            time.sleep(20); sample('VS 40s')
        if a.retry:
            tap('Start', wait=1); sample('paused'); tap('Cross', wait=2)
            time.sleep(20); sample('after RETRY 20s')
        if a.requeue:
            tap('Start', wait=1); tap('Down', wait=.4); tap('Cross', wait=2)
            t = time.monotonic() + 60
            while time.monotonic() < t and state() not in (13, 7):
                tap('Cross', wait=1.0)
            sample('left the match')
            if state() == 7:
                tap('Down'); tap('Cross', wait=1)
            wait_state({13}, 30); vs_from_select(stage, p1, p2, command_box=True)
            time.sleep(20); sample('second VS after re-install 20s')
    elif a.scenario == 'demo':
        boot(); sample('title')
        t = time.monotonic() + 150
        while state() == 7 and time.monotonic() < t: time.sleep(1)
        for k in range(4):
            time.sleep(10); sample(f'demo {k}')
    elif a.scenario == 'practice':
        boot(); tap('Down'); tap('Down'); tap('Cross', wait=1.5)
        for _ in range(6): tap('Cross', wait=1.2)
        for k in range(4):
            time.sleep(15); sample(f'practice {k}')
    elif a.scenario == 'campaign':
        boot()
        tap('Up'); tap('Cross', wait=1.5); wait_state({21}, 20)            # Options
        for _ in range(12):
            if val(0x80191AD5, 1) == 4: break
            tap('Down')
        tap('Cross', wait=1.5)                                             # DEBUG page
        for _ in range(12):
            if val(0x80191AD5, 1) == 2: break
            tap('Down')
        for _ in range(40):
            if val(0x800527FC, 1) == a.cpu: break
            tap('Right')
        if val(0x800527FC, 1) != a.cpu:
            raise SystemExit(('P1 CPU level', val(0x800527FC, 1)))
        for _ in range(8):
            if state() == 7: break
            tap('Triangle', wait=1)
        wait_state({7}, 20)
        set_rules()
        if a.no_random:                                                    # TWEAKS RANDOM SELECT off, RAM only
            at = R.linked(0x8004F687, EXE); v = val(at, 1, False)
            call('write_memory', address=hex(at), data=f'{v & ~0x10 & 0xFF:02x}')
            log['random_select_byte'] = [f'{at:08X}', v, val(at, 1, False)]
        tap('Cross', wait=1.5)                                             # 1P game
        for _ in range(6): tap('Cross', wait=1.2)
        seen = []; hits = log.setdefault('watch_hits', []); matches = log.setdefault('matches', [])
        last_skip = 0
        if a.watch:
            call('breakpoint', action='add', type='write', address=a.watch)
        while time.monotonic() - T0 < a.minutes * 60:
            for _ in range(40):                                            # 20 s, watching for the write
                time.sleep(.5)
                if a.watch and call('get_status')['state'] == 'paused':
                    regs = call('read_registers', group='gpr')
                    if INIT_LO <= int(regs['pc'], 16) < INIT_HI:            # Gfx_Init planting the guard pattern
                        log.setdefault('own_fills', 0); log['own_fills'] += 1
                        call('continue'); continue
                    frames = [f'{val(int(regs["sp"], 16) + k, 4, False):08X}' for k in range(0, 0x40, 4)]
                    hit = dict(t=round(time.monotonic() - T0, 1), state=state(), flow=[val(0x8005E7B8), val(0x8005E7BC)],
                               pc=regs['pc'], ra=regs['ra'], sp=regs['sp'], stack_words=frames)
                    dump = OUT / f'ram_watch_{len(hits)}.bin'                # whole RAM, for an offline stack walk
                    call('read_memory', address='0x80000000', size=0x200000, path=str(dump))
                    hit['ram'] = dump.name; hit['regs'] = regs
                    print('WATCH', json.dumps(hit)[:600], flush=True); hits.append(hit)
                    call('breakpoint', action='clear'); call('continue')
            s = state(); seen.append(s)
            if s == 27:
                break
            if a.skip and s == 15 and val(0x8005E7B8) == 1 and time.monotonic() - last_skip > 25:
                arena = val(0x8008A2CC)
                matches.append(dict(t=round(time.monotonic() - T0, 1), stage=val(0x8008A308, 1),
                                    opponent=val(0x8005FB56, 2), arena_end=f'{arena:08X}'))
                print('MATCH', json.dumps(matches[-1]), flush=True)
                call('press_button', button='L2', slot=0, duration_frames=40); time.sleep(.15)
                call('press_button', button='Start', slot=0, duration_frames=4); time.sleep(.8)
                call('release_button', button='Start', slot=0); call('release_button', button='L2', slot=0)
                last_skip = time.monotonic()
            r = sample(f'campaign state {s}')
            if s in (13, 7) and r['t'] > 120:                              # select/title: continue or done
                tap('Cross', wait=1.2)
        log['states_seen'] = sorted(set(seen))
finally:
    (OUT / 'check.json').write_text(json.dumps(log, indent=1) + '\n')
