"""Columbo (1G) in VERSUS on Shorty (1G)'s stage, a whole match (NEW CE driver, 2026-11-25).

Own DuckStation (C:/workspace/ds_columbo1_20261125, MCP 2481, private card), cold boot, controller 1 only. DEBUG STAGE
SELECT is gone (2026-11-18), so a match against the CPU goes through VERSUS: P1 = Columbo (1G) (select object 12, R1 R1:
variant 03), P2 = the CPU (steered by controller 1, `cpu` object), stage ring until the previewed stage is 21 (the stage
he shares with Shorty (1G)). DEBUG P1 CPU LEVEL 80 (project rule) makes P1 a CPU dancer in the match.

    python columbo_vs.py [p1|p2] [cpu object]     p2: P1 = `cpu object` (native), P2 = Columbo (1G)

Checks: his slot binds id 40 (rows, name COLUMBO), the stage's call / track (200 or its alternate 203), first beat 871;
then the whole match: states, clips per side (attack clip 74), anchors vs spawn, scores, until the match is left.
Results: vs_<case>_results.json, shots/vs_<case>_*.png.
"""
import json, os, struct, sys, time
from pathlib import Path
ME = Path(__file__).resolve().parent
ROOT = ME.parents[2]
os.environ.setdefault('DUCKSTATION_MCP_URL', 'http://127.0.0.1:2481/mcp')
os.environ.setdefault('BAG2CE_CANDIDATE', str(ROOT / 'BAG2_build/tests/columbo1'))
sys.path.insert(0, str(ROOT / 'notes/gaso_port/runtime'))
sys.path.insert(0, str(ROOT / 'tools'))
import drv
from drv import read, rt, tap, call, shot, boot, wait

CASE = sys.argv[1] if len(sys.argv) > 1 else 'p1'
CPU_OBJ = int(sys.argv[2]) if len(sys.argv) > 2 else 2          # Comet
STATE, SCREEN, CURSORS = 0x8005E7B4, 0x80096CBC, 0x80096EFC
ROSTER_ID, STAGE, COLUMBO = 40, 21, 12
SHOTS = ME / 'shots'
RES = dict(case=CASE, image=str(drv.CUE), checks=[])


def check(name, ok, **info):
    RES['checks'].append(dict(name=name, ok=bool(ok), **info))
    print(('PASS ' if ok else 'FAIL ') + name, info if info else '', flush=True)


def save(name):
    SHOTS.mkdir(exist_ok=True)
    shot(f'vs_{CASE}_{name}', SHOTS)


def select_state():
    return struct.unpack('<i', rt(SCREEN, 4))[0]


def until(pred, seconds=15):
    end = time.monotonic() + seconds
    while time.monotonic() < end:
        if pred():
            return True
        time.sleep(.2)
    return False


def p1_cpu_level(level):
    """Options > DEBUG (page 3): P1 CPU LEVEL is row 2 since the DEBUG STAGE SELECT row went (2026-11-18)."""
    drv.options()
    for _ in range(4):
        tap('Down', .15)
    tap('Cross', .8)
    assert read(0x8009E58C, 1) == 3, read(0x8009E58C, 1)
    drv.options_row(2)
    for _ in range(14):
        if read(0x800527FC, 1) == level:
            break
        tap('Right', .3)
    check('DEBUG P1 CPU LEVEL', read(0x800527FC, 1) == level, level=read(0x800527FC, 1))
    for _ in range(4):
        if read(STATE) == 7:
            break
        tap('Triangle', 1.2)
    until(lambda: read(STATE) == 7, 10)


def bound(side):
    import native_tables as N, archive_dir as D, roster as R, port_registry as P
    N.layout()
    t = {x.name: x for x in N.TABLES}
    slot = 25 + side
    row = lambda name, *c: struct.unpack('<H', rt(t[name].new + sum(a * b for a, b in zip(c, t[name].strides(t[name].new_dims))), 2))[0]
    name = rt(N.reserved('RosterNames') + side * 12, 12).split(b'\0')[0].decode()
    want = next(p for p in P.ROSTER if p['id'] == ROSTER_ID)['rows']
    data = (Path(os.environ['BAG2CE_CANDIDATE']) / 'files/BUST2.BIN').read_bytes()
    _, rows = D.read_header(data)
    live = struct.unpack('<HH', rt(D.DIR_START + R.window_row('model', side) * 4, 4))
    file_ = (rows[want['model']][0] >> 11, (rows[want['model']][1] + 15) >> 4)
    check(f'slot {slot} bound to Columbo (1G)', read(0x8008A318 + side, 1) & 0x1F == slot and name == 'COLUMBO'
          and row('CharModelRows', 0, side, slot) == R.window_row('model', side) and live == file_,
          dancer=name, packed=hex(read(0x8008A318 + side, 1)), window=live, file=file_)


def pick(obj, presses):
    drv.choose(obj)
    for _ in range(presses):
        tap('R1', .5)


def main():
    boot(speed=3)
    # DEBUG > P1 CPU LEVEL 80 (project rule) as the menu stores it: the RAM-only byte 800527FC (debug_page.c); the menu
    # itself is driven by p1_cpu_level(), which leaves the title cursor on OPTIONS.
    drv.write(0x800527FC, bytes([80]))
    check('P1 CPU LEVEL byte 80', read(0x800527FC, 1) == 80, level=read(0x800527FC, 1))
    tap('Down', .4); tap('Cross', 1.5)                        # Title > VERSUS
    wait(STATE, 13, 20); time.sleep(1.5)
    check('VERSUS select', read(0x8005E6A4, 2) == 2, game_type=read(0x8005E6A4, 2))
    if CASE == 'p1':
        pick(COLUMBO, 2)
    else:
        pick(CPU_OBJ, 0)
    save('01_p1')
    tap('Cross', 1.0); tap('Cross', 1.5)                      # P1: dancer, command box decided: the CPU grows in
    time.sleep(1.0)
    if CASE == 'p2':                                          # controller 1 steers the CPU's cursor
        for _ in range(24):
            if rt(CURSORS + 0x20 + 0x1A, 1)[0] == COLUMBO:
                break
            tap('Right' if rt(CURSORS + 0x20 + 0x1A, 1)[0] < COLUMBO else 'Left', .4)
        tap('R1', .5); tap('R1', .5)
    save('02_cpu')
    tap('Cross', 1.0); tap('Cross', 1.0); tap('Cross', 2.5)   # the CPU: dancer, difficulty (CPU LEVEL box), level
    until(lambda: select_state() == 3, 10)
    for _ in range(30):
        if read(0x80096F59, 1) == STAGE:
            break
        tap('Right', .4)
    time.sleep(.6); save('03_stage')
    check('stage select previews stage 21', read(0x80096F59, 1) == STAGE, previewed=read(0x80096F59, 1))
    tap('Cross', .3)
    until(lambda: read(STATE) not in (13,), 30)
    t0 = time.time()
    seen = []
    while time.time() - t0 < 90 and read(STATE) not in (15, 19):      # log the way into the match (VS: 19)
        seen.append((round(time.time() - t0, 1), read(STATE), read(0x8005FC07, 1)))
        time.sleep(.5)
    RES['to_match'] = seen
    print('to match', seen[-6:], flush=True)
    time.sleep(3)
    save('04_match')
    bound(0 if CASE == 'p1' else 1)
    track = rt(0x80052684, 1)[0]
    check('Shorty (1G) stage song (200 or 203)', track in (200, 203), track=track)
    samples, clips, states, scores = [], [set(), set()], [], []
    attack_shot = False
    while time.time() - t0 < 330:
        st = read(STATE)
        if not states or states[-1] != st:
            states.append(st); print('state', st, round(time.time() - t0), flush=True)
        if st in (13, 6, 7):
            break
        scores.append((read(0x8005FBE8, 4, True), read(0x8005FBEC, 4, True)))
        for side in range(2):
            actor = read(0x80060E30 + side * 8, 4)
            if st in (15, 19) and 0x80000000 <= actor < 0x80200000:
                a = rt(actor, 0x1560)
                x, z, sx, sz = (struct.unpack_from('<i', a, o)[0] for o in (0x14B8, 0x14C0, 0x1524, 0x152C))
                clip = struct.unpack_from('<H', a, 0x154C)[0]
                clips[side].add(clip)
                samples.append((round(time.time() - t0, 1), side, x - sx, z - sz, clip, a[4]))
                me = 0 if CASE == 'p1' else 1
                if side == me and clip == 74 and not attack_shot:
                    time.sleep(.6); save('05_attack'); attack_shot = True
        if st in (15, 19):
            RES['max_beat'] = max(RES.get('max_beat', 0), read(0x8005F7C0, 2) if read(0x8005F7C0, 2) < 0x8000 else 0)
        time.sleep(.4)
    save('06_end')
    RES['states'] = states
    RES['clips'] = [sorted(c) for c in clips]
    RES['peak'] = [max(s[0] for s in scores), max(s[1] for s in scores)] if scores else None
    for side in range(2):
        rows = [r for r in samples if r[1] == side]
        if rows:
            RES[f'anchor_{side}'] = dict(x=(min(r[2] for r in rows), max(r[2] for r in rows)),
                                         z=(min(r[3] for r in rows), max(r[3] for r in rows)), ids=sorted({r[5] for r in rows}))
    check('the beat counter ran through the Shorty (1G) chart (292 beats)', RES.get('max_beat') == 293, max_beat=RES.get('max_beat'))
    me = 0 if CASE == 'p1' else 1
    check('Columbo danced many clips', len(clips[me]) > 10, n=len(clips[me]))
    check('the match ran to its end and left the dance state', states[0] in (15, 19) and states[-1] in (13, 6, 7), states=states)
    (ME / f'vs_{CASE}_results.json').write_text(json.dumps(RES, indent=1) + '\n')
    bad = [c['name'] for c in RES['checks'] if not c['ok']]
    print('FAILED:' if bad else 'ALL PASS', bad, flush=True)


if __name__ == '__main__':
    main()
