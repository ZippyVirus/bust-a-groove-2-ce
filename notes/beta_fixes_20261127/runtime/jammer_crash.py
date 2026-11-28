"""Beta report 2026-11-27: Jammer crash on Robo-Z (1G)'s stage (stage 25).

VERSUS, both sides CPU 80, P1 = OBJ1, P2 = OBJ2, stage STAGE. Combat_CpuLaunch is patched in RAM (test only) so
the chosen SIDE launches on every bar it has stock and the other side never does. Logs every attack start, the
XA clock, and a screenshot every N frames while an attack is in flight; detects a hang (clock stops) and dumps
the CPU state.

usage: jammer_crash.py OBJ1 OBJ2 STAGE SIDE OUT_TAG [--seconds S]
Emulator: own portable copy C:/workspace/ds_beta_20261127, MCP 2741. Image: BAG2CE_CANDIDATE.
"""
import os, sys, time, json, struct
HERE = os.path.dirname(os.path.abspath(__file__))
os.environ.setdefault('DUCKSTATION_MCP_URL', 'http://127.0.0.1:2741/mcp')
sys.path.insert(0, r'C:\Bust a Groove 2 CE\notes\gaso_port\runtime')
sys.path.insert(0, r'C:\Bust a Groove 2 CE\tools')
import drv
from drv import call, read, rt, raw, tap, wait, boot, options, cpu_level, choose

a = sys.argv[1:]
OBJ1, OBJ2, STAGE, SIDE, TAG = int(a[0]), int(a[1]), int(a[2]), int(a[3]), a[4]
SECONDS = float(a[a.index('--seconds') + 1]) if '--seconds' in a else 150
POOL = json.loads(open(os.path.join(os.environ.get('BAG2CE_POOL_SYMBOLS', r'C:\workspace\beta-fixes-20261127\BAG2_build\generated\game_flow_extension\pool\default\symbols.json'))).read())
LAUNCH = POOL['Combat_CpuLaunch']
CLOCK, SIDEBASE = 0x8008A354, 0x8005FC18
OUT = os.path.join(HERE, 'out'); os.makedirs(OUT, exist_ok=True)
SHOTS = os.path.join(OUT, TAG); os.makedirs(SHOTS, exist_ok=True)


def log(*x):
    print(time.strftime('%H:%M:%S'), *x, flush=True)


def choose_p2(index):
    from collections import deque
    G = drv.GRID
    pos = {v: (r, c) for r, row in enumerate(G) for c, v in enumerate(row)}
    unlocked = read(0x80096CCC)
    for _ in range(24):
        cur = drv.cursor(1)
        if cur == index:
            time.sleep(.4); return
        q, seen, path = deque([(cur, [])]), {cur}, None
        while q:
            v, route = q.popleft()
            if v == index: path = route; break
            r, c = pos[v]
            for key, dr, dc in (('Up', -1, 0), ('Down', 1, 0), ('Left', 0, -1), ('Right', 0, 1)):
                nr, nc = r + dr, c + dc
                while 0 <= nr < 6 and 0 <= nc < 4:
                    t = G[nr][nc]
                    if unlocked >> t & 1:
                        if t not in seen: seen.add(t); q.append((t, route + [key]))
                        break
                    nr += dr; nc += dc
        if not path: raise RuntimeError(('no grid path', cur, index, hex(unlocked)))
        tap(path[0], .3, 0)
    raise RuntimeError(('p2 cursor failed', drv.cursor(1), index))


def versus(stage, p1, p2):
    options()
    for _ in range(4): tap('Down', .15)
    tap('Cross', .8)
    cpu_level(0, 80); cpu_level(1, 80)
    for _ in range(6):
        if read(0x8005E7B4) == 7: break
        tap('Triangle', 1.2)
    assert read(0x8005E7B4) == 7, read(0x8005E7B4)
    time.sleep(1)
    tap('Down', .4); tap('Cross', 1.5)
    wait(0x8005E7B4, 13, 20); time.sleep(1.5)
    choose(p1)
    tap('Cross', 1.0); tap('Cross', 1.2)
    choose_p2(p2)
    log('cursors', drv.cursor(0), drv.cursor(1))
    for _ in range(10):
        if read(0x80096CBC) == 3: break
        tap('Cross', .8)
    else: raise RuntimeError('VS picker did not reach the stage choice')
    time.sleep(1)
    for _ in range(60):
        if read(0x80096F59, 1) == stage: break
        tap('Right', .35)
    assert read(0x80096F59, 1) == stage, read(0x80096F59, 1)
    tap('Cross', .3)


def side_state(s):
    b = raw(SIDEBASE + s * 0x32, 0x32)
    return dict(stock=b[0x1B], state=b[0x2C], power=b[0x2D] if len(b) > 0x2D else None)


def main():
    log('boot', drv.CUE)
    boot()
    versus(STAGE, OBJ1, OBJ2)
    call('set_speed', speed=2); call('continue')
    t0 = time.monotonic()
    while not read(0x8005FC06, 1):
        time.sleep(.3)
        assert time.monotonic() - t0 < 120, 'match did not start'
    cur = rt(LAUNCH, 12).hex()
    log('launch bytes', hex(LAUNCH), cur)
    assert cur.startswith('32000224'), 'Combat_CpuLaunch bytes differ: ' + cur
    # sltiu v0,a0,1 ; jr ra ; sll v0,v0,5  (side 0 -> 32) or xori first for side 1
    # side 0 only: sltiu v0,a0,1 ; jr ra ; sll v0,v0,5.  side 1 only: sltu v0,zero,a0 ; jr ra ; sll v0,v0,5.  2: both (li v0,32)
    words = {0: [0x2C820001, 0x03E00008, 0x00021140], 1: [0x0004102B, 0x03E00008, 0x00021140], 2: [0x03E00008, 0x24020020], 3: [0x03E00008, 0x24020000]}[SIDE]
    call('write_memory', address=hex(LAUNCH), data=b''.join(struct.pack('<I', w) for w in words).hex())
    log('patched launch for side', SIDE)
    if '--bp' in a:
        bp = a[a.index('--bp') + 1]
        call('breakpoint', action='add', type='execute', address=bp)
        log('breakpoint', bp)
    events, last_clock, still, last_state, n = [], read(CLOCK), 0, None, 0
    t1 = time.monotonic()
    while time.monotonic() - t1 < SECONDS:
        time.sleep(.25)
        clock = read(CLOCK)
        st = [side_state(0), side_state(1)]
        key = (st[0]['state'], st[1]['state'])
        if key != last_state:
            events.append(dict(t=round(time.monotonic() - t1, 2), clock=clock, sides=st))
            log('clock', clock, 'sides', st)
            last_state = key
            if any(key) and '--save' in a and not events[:-1]:
                pass
            if any(key) and '--save' in a:
                call('pause'); call('save_state', slot=int(a[a.index('--save') + 1])); log('saved state'); break
            if any(key):
                for i in range(4):
                    drv.shot(f'{TAG}_{clock}_{i}', SHOTS); time.sleep(.35)
        if clock == last_clock:
            still += 1
            if still >= 12:
                log('CLOCK STOPPED at', clock)
                call('pause')
                st_full = call('get_status', detail='full')
                try: regs = call('read_registers')
                except Exception as e: regs = repr(e)
                drv.shot(f'{TAG}_hang', SHOTS)
                events.append(dict(hang=True, clock=clock, status=st_full, regs=regs))
                break
        else:
            still = 0
        last_clock = clock
    json.dump(dict(image=str(drv.CUE), obj=[OBJ1, OBJ2], stage=STAGE, side=SIDE, events=events),
              open(os.path.join(OUT, f'{TAG}.json'), 'w'), indent=1, default=str)
    log('done', len(events), 'events')


main()
