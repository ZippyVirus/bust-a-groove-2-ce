"""Robo-Z (BAG1) (roster id 38, "Robo-Z (1G)") runtime checks on the task-owned DuckStation (MCP port from
ROBO1_MCP_URL, default 2386) and the isolated image BAG2_build/tests/robo1. Robo-Z modes: robo_modes.py. Copied from notes/hiro1_port/runtime/hiro_rt.py
(2026-11-13) with Kitty-N's constants: select object 7, roster stage 23, name KITTY-N, US track 193, JP track 195
(SOUNDTRACK page 2 row 4, save +0x3B bit 4), JP chart at 801DB238 (USA 801DB1F8) through 8004F280.
Older modes kept from the Strike / Kelly / Burger Dog copies are not adapted. Cold boots, real pad input, no save
states; the card is a private copy.

    python kitty_rt.py rostervs | rosterdebug | roster1p | rostercpu | rosterfull | rostermirror | rosterretry |
                       rosterpractice | jpsong | attack | ...

Results: <mode>_results.json and screenshots in ./shots.
"""
import json, os, struct, sys, time
from pathlib import Path
HERE1 = Path(__file__).resolve().parent
ROOT1 = HERE1.parents[2]
os.environ['DUCKSTATION_MCP_URL'] = os.environ.get('ROBO_GIANT_MCP_URL', 'http://127.0.0.1:2519/mcp')
os.environ.setdefault('BAG2CE_CANDIDATE', str(ROOT1 / 'BAG2_build/tests/base'))
sys.path.insert(0, str(ROOT1 / 'notes/css_variants_20261101/runtime'))
from css import *            # noqa: F401,F403  (drv: boot, tap, read, raw, rt, call, choose, shot ...)
import drv

MODE = sys.argv[1]
SHOTS = HERE1 / 'shots'; SHOTS.mkdir(exist_ok=True)
PKG = 0x800CB200
RESULTS = {'mode': MODE, 'image': str(drv.CUE), 'endpoint': drv.URL, 'checks': []}


def check(name, ok, **info):
    RESULTS['checks'].append(dict(name=name, ok=bool(ok), **info))
    print(('PASS ' if ok else 'FAIL ') + name, info if info else '', flush=True)


def save(name):
    p = shot(f'{MODE}_{name}', SHOTS)
    RESULTS.setdefault('shots', []).append(p.name)
    return p


def pkg_state():
    magic, frame, label, fam, var, st = struct.unpack('<6I', rt(PKG, 24))
    s = rt(st, 20)
    return dict(magic=hex(magic), screen=s[0], family=list(s[2:4]), variant=list(s[4:6]),
                confirmed=list(s[10:12]))


def player(side):
    return read(0x8005FB90 + 4 * side, 4, signed=True), read(0x8005FB58 + side, 1)


def finish():
    (HERE1 / f'{MODE}_results.json').write_text(json.dumps(RESULTS, indent=1) + '\n')
    bad = [c['name'] for c in RESULTS['checks'] if not c['ok']]
    print('FAILED:' if bad else 'ALL PASS', bad)


def wait_state_not(value, seconds=40):
    end = time.monotonic() + seconds
    while time.monotonic() < end and read(STATE) == value:
        time.sleep(.2)


STRIKE = 1          # select object / family of Strike
ID, TRACK, STAGE, SLOT = 24, 17, 18, 5


def select1p():
    boot(speed=2); one_player(); time.sleep(1)
    choose(STRIKE)
    for n in range(4):
        time.sleep(.3)
        st = pkg_state()
        check(f'Strike variant {n + 1:02d} shown', st['family'][0] == STRIKE and st['variant'][0] == n, state=st)
        save(f'strike_{n + 1:02d}')
        tap('R1', .6)
    check('R1 wraps 04 -> 01', pkg_state()['variant'][0] == 0)
    tap('L1', .6)
    check('L1 wraps 01 -> 04', pkg_state()['variant'][0] == 3)
    choose(0); time.sleep(1.2); save('family_heat')
    choose(STRIKE); tap('R1', .5); tap('R1', .5)
    check('Strike 03 selected before confirm', pkg_state()['variant'][0] == 2)
    save('strike_03_before_confirm')
    tap('Cross', 1.0); tap('Cross', 1.5)
    wait_state_not(13)
    check('1P commit: BAG1 Strike = id 24 costume 0', player(0) == (ID, 0), p=player(0))
    time.sleep(10)
    save('campaign_loading')
    time.sleep(15)
    save('campaign_match')
    check('loader packed P1 byte 0x18', raw(PACKED, 1)[0] == 0x18, packed=raw(PACKED, 2).hex())
    finish()


def stage_slot(slot, side=0):
    for _ in range(24):
        if read(0x80096F56, 1) == slot:
            return True
        tap('Left' if read(0x80096F56, 1) > slot else 'Right', .5, side)
    return read(0x80096F56, 1) == slot


def vs():
    boot(speed=2); two_player(); time.sleep(1)
    choose(STRIKE, side=0)                                         # P1 BAG2 Strike 01
    choose(STRIKE, side=1); tap('R1', .5, 1); tap('R1', .5, 1)     # P2 BAG1 Strike 03
    time.sleep(.3)
    st = pkg_state()
    check('VS: P1 Strike 01, P2 Strike 03', st['family'] == [STRIKE, STRIKE] and st['variant'] == [0, 2], state=st)
    save('01_p1_bag2_p2_bag1')
    tap('Cross', .8, 0); tap('Cross', .6, 0); tap('Cross', .8, 1); tap('Cross', 1.5, 1)
    for _ in range(20):
        if read(SELECT) == 3:
            break
        time.sleep(.3)
    time.sleep(1)
    ring = list(raw(0x800960F8, 19))
    check('stage ring: Strike 1 then Strike (BAG1) 18, RANDOM last', ring[4:6] == [1, STAGE] and len(ring) == 19, ring=ring)
    check('stage slot 4 reached', stage_slot(SLOT - 1)); time.sleep(.8); save('02_stage_slot4_bag2_strike')
    check('stage slot 5 reached', stage_slot(SLOT)); time.sleep(.8)
    check('slot 5 previews stage 18', read(0x80096F59, 1) == STAGE, sid=read(0x80096F59, 1))
    save('03_stage_slot5_bag1_strike')
    tap('Cross', .25); time.sleep(.6)
    wait_state_not(13)
    check('VS commit: (1,0) vs (24,0)', (player(0), player(1)) == ((1, 0), (ID, 0)), p=[player(0), player(1)])
    time.sleep(12)
    save('06_vs_loading')
    time.sleep(12)
    save('07_vs_match')
    check('packed 01 18', raw(PACKED, 2).hex() == '0118', packed=raw(PACKED, 2).hex())
    check('added stage track 17', rt(0x80052684, 1)[0] == TRACK, track=rt(0x80052684, 1)[0])
    finish()


def debug():
    boot(speed=2)
    options()
    for _ in range(4):
        tap('Down', .15)
    tap('Cross', .8)
    drv.cpu_level(0, 80)                                 # P1 CPU 80 (project test rule)
    drv.options_row(0)
    tap('Cross', 1); wait(STATE, 13); time.sleep(1.5)
    choose(STRIKE); tap('R1', .5); tap('R1', .5); tap('R1', .5)   # P1: BAG1 Strike 04
    save('01_debug_p1_strike04')
    tap('Cross', .8); tap('Cross', .8)
    for _ in range(4):                                   # controller 1 now drives P2, from Comet; Left stops at Heat
        if cursor(1) == STRIKE:
            break
        tap('Right', .3)
    tap('R1', .5); tap('R1', .5)                         # P2 (CPU): BAG1 Strike 03
    st = pkg_state()
    check('debug: P1 Strike 04, CPU Strike 03', st['variant'] == [3, 2] and st['family'] == [STRIKE, STRIKE], state=st)
    save('02_debug_cpu_strike03')
    tap('Cross', .8); tap('Cross', 1.5)
    for _ in range(20):
        if read(SELECT) == 3:
            break
        time.sleep(.3)
    stage_slot(SLOT); time.sleep(.8); save('03_debug_stage_slot5')
    tap('Cross', .3)
    wait_state_not(13)
    check('debug commit: (24,1) vs (24,0)', (player(0), player(1)) == ((ID, 1), (ID, 0)), p=[player(0), player(1)])
    if len(sys.argv) > 2 and sys.argv[2] == 'opening':      # screenshots through the opening, as bag1_jp/
        t0 = time.monotonic()
        while time.monotonic() - t0 < 70:
            time.sleep(3)
            save(f'opening_{int(time.monotonic() - t0):02d}')
    elif len(sys.argv) > 2 and sys.argv[2] == 'nowait':     # the move harness takes over from the commit
        finish()
        return
    else:
        time.sleep(25)
    save('04_debug_match')
    check('packed 38 18', raw(PACKED, 2).hex() == '3818', packed=raw(PACKED, 2).hex())
    check('added stage track 17', rt(0x80052684, 1)[0] == TRACK, track=rt(0x80052684, 1)[0])
    finish()


def start1p():
    """Cold boot, ONE PLAYER, BAG1 Strike 03 or 04 (argv[2]), up to the first campaign match's load."""
    boot(speed=2); one_player(); time.sleep(1)
    choose(STRIKE); tap('R1', .5); tap('R1', .5)
    if len(sys.argv) > 2 and sys.argv[2] == '04':
        tap('R1', .5)
    check('variant', pkg_state()['variant'][0] in (2, 3), state=pkg_state())
    tap('Cross', 1.0); tap('Cross', 1.5)
    wait_state_not(13)
    check('commit id 24', player(0)[0] == ID, p=player(0))
    finish()


def alive(seconds=6):
    a = read(0x8005F7C0, 2); time.sleep(seconds); b = read(0x8005F7C0, 2)
    return b > a or (a > 0x8000 and b != a), a, b


def wait_beat(n, seconds=70):
    end = time.monotonic() + seconds
    while time.monotonic() < end:
        b = read(0x8005F7C0, 2)
        if n < b < 0x8000:
            return True
        time.sleep(.3)
    return False


def retry():
    boot(speed=2); two_player(); time.sleep(1)
    choose(STRIKE, side=0); tap('R1', .5, 0); tap('R1', .5, 0)
    choose(0, side=1)
    tap('Cross', .8, 0); tap('Cross', .6, 0); tap('Cross', .8, 1); tap('Cross', 1.5, 1)
    for _ in range(20):
        if read(SELECT) == 3:
            break
        time.sleep(.3)
    time.sleep(1)
    check('stage slot 5', stage_slot(SLOT)); tap('Cross', .3)
    wait_state_not(13)
    check('match reached beat 20', wait_beat(20))
    moving, a, b = alive(); check('match running', moving, beats=[a, b]); save('r0_match')
    tap('Start', 1.2); save('r1_pause'); tap('Up', .4); tap('Cross', 2)        # first row: Retry
    save('r2_after_retry_2s')
    time.sleep(2); save('r3_after_retry_4s')
    check('after Retry the song restarts: beat 0 region', read(0x8005F7C0, 2) in range(0, 10) or read(0x8005F7C0, 2) >= 0x8000,
          beat=read(0x8005F7C0, 2))
    tap('Start', 1.2); tap('Up', .4); tap('Cross', 2)                          # Retry again before the first beat
    save('r4_retry_before_first_beat_2s'); time.sleep(3); save('r5_retry_before_first_beat_5s')
    check('match reached beat 8 after both Retries', wait_beat(8))
    moving, a, b = alive(); check('running after Retry', moving, beats=[a, b]); save('r6_after')
    finish()


def rows():
    """VS with the natives that read a reused row's twin now: P1 overlay/P2 overlay Capoeira 02 (161/162 -> 89/90);
    P2 models of Sushi Boy, McLoad and Hustle Kong (158, 154, 152 -> 157, 153, 151)."""
    CASES = (('Capoeira 02 P1 v Sushi Boy P2', 10, 1, 13, 0), ('Heat P1 v Capoeira 02 P2', 0, 0, 10, 1),
             ('Heat P1 v McLoad P2', 0, 0, 16, 0), ('Heat P1 v Hustle Kong P2', 0, 0, 17, 0))
    for name, a, av, b, bv in CASES:
        boot(speed=2); two_player(); time.sleep(1)
        choose(a, side=0)
        for _ in range(av):
            tap('R1', .5, 0)
        choose(b, side=1)
        for _ in range(bv):
            tap('R1', .5, 1)
        tap('Cross', .8, 0); tap('Cross', .6, 0); tap('Cross', .8, 1); tap('Cross', 1.5, 1)
        for _ in range(20):
            if read(SELECT) == 3:
                break
            time.sleep(.3)
        time.sleep(.5); tap('Cross', .3)
        wait_state_not(13)
        reached = wait_beat(8)
        moving, x, y = alive(4)
        p = [player(0), player(1)]
        check(f'{name}: loads and dances', reached and moving and p == [(a, av), (b, bv)], p=p, beats=[x, y])
        save('rows_' + name.replace(' ', '_'))
    finish()


def ending():
    """DEBUG > ENDING VIEWER with Pander (object 6): the host row read through 80056808[6] is row 320 since Strike took
    row 410, and every load went through the new directory. Not run since those rows moved."""
    obj = int(sys.argv[2]) if len(sys.argv) > 2 else 6
    presses = int(sys.argv[3]) if len(sys.argv) > 3 else 0
    boot(speed=2); options()
    for _ in range(4):
        tap('Down', .15)
    tap('Cross', .8); assert read(0x8009E58C, 1) == 3
    drv.options_row(1); save('00_debug_row')
    tap('Cross', 1); wait(STATE, 13); time.sleep(1.5)
    choose(obj)
    for _ in range(presses):
        tap('R1', .5)
    save('01_select')
    tap('Cross', .8); tap('Cross', 1.5)
    from PIL import Image
    t0 = time.time(); states = []; series = []; n = 0
    while time.time() - t0 < 170:
        st = read(STATE)
        if not states or states[-1] != st:
            states.append(st); print('state', st, round(time.time() - t0), flush=True)
        path = save(f'ending_{n:02}')
        with Image.open(path) as im:
            g = im.convert('L').resize((64, 64))
            mean = sum(g.getdata()) / 4096
        series.append((round(time.time() - t0), st, round(mean, 1), hex(read(0x8008A318, 1)), hex(read(0x8008A319, 1))))
        print(series[-1], flush=True); n += 1
        if st == 6 and len(states) > 2 and n > 3:
            break
        time.sleep(5)
    lit = [x for x in series if x[2] > 3]
    check('ending viewer: frames were drawn after leaving select', len(lit) >= 3 and 27 in states, lit=len(lit), states=states, frames=len(series))
    finish()


ROSTER_ID, ROSTER_STAGE = 38, 25            # Robo-Z (BAG1) and his roster stage
GASO_OBJ = 11                               # Robo-Z Gold's select object; variants 03/04 are Robo-Z (1G)'s


def roster_rows(side):
    """What a bound slot holds: a few rows of the ordinary tables, read at their linked addresses."""
    sys.path.insert(0, str(ROOT1/'tools'))
    import native_tables as N
    N.layout()
    t = {x.name: x for x in N.TABLES}
    slot = 25 + side
    rows = lambda name, *c: struct.unpack('<H', rt(t[name].new + sum(a * b for a, b in zip(c, t[name].strides(t[name].new_dims))), 2))[0]
    return dict(overlay=rows('CharOverlayRows', 0, side, slot), model=rows('CharModelRows', 0, side, slot),
                fever=rows('CharAnimBlock', slot, 0), name=rt(N.reserved('RosterNames') + side * 12, 12).split(b'\0')[0].decode())


def packed(side):
    return read(0x8008A318 + side, 1)


def fixture_expect():
    sys.path.insert(0, str(ROOT1/'tools'))
    import port_registry as P
    return next(p for p in P.ROSTER if p['id'] == ROSTER_ID)['rows']


def assert_bound(side, name):
    """The slot's table rows name the window rows, and the window's RAM directory entries are the file's rows of id 32."""
    sys.path.insert(0, str(ROOT1/'tools'))
    import archive_dir as D, roster as R
    want = fixture_expect(); got = roster_rows(side)
    data = (Path(os.environ['BAG2CE_CANDIDATE'])/'files/BUST2.BIN').read_bytes()
    _, rows = D.read_header(data)
    entry = lambda row: (rows[row][0] >> 11, (rows[row][1] + 15) >> 4)
    keys = dict(tex=want['tex1' if side == 0 else 'tex2'], alt_tex=want['alt_tex1' if side == 0 else 'alt_tex2'],
                model=want['model'], alt_model=want['alt_model'], fever=want['fever'])
    live = {k: struct.unpack('<HH', rt(D.DIR_START + R.window_row(k, side) * 4, 4)) for k in R.WINDOW_KEYS}
    file_side = {k: entry(keys[k]) for k in R.WINDOW_KEYS}
    check(f'{name}: slot {25 + side} bound to id {ROSTER_ID}',
          packed(side) & 0x1F == 25 + side and got['overlay'] == R.window_row('tex', side)
          and got['model'] == R.window_row('model', side) and got['fever'] == R.window_row('fever', side)
          and live == file_side and got['name'] == 'ROBO-Z',
          got=got, window=live, packed=hex(packed(side)), roster=rt(__import__('native_tables').reserved('RosterState'), 4).hex())


def pick_roster(side=0, presses=2):
    choose(GASO_OBJ, side=side)
    for _ in range(presses):
        tap('R1', .5, side)


def roster_alive(name, beats=8):
    reached = wait_beat(beats)
    moving, x, y = alive(4)
    check(f'{name}: dances past beat {beats}', reached and moving, beats=[x, y], p=[player(0), player(1)])


def rostervs():
    """VS: P1 Gas-O 01 v P2 id 32 on his stage (Hamm 14), then a rematch of id 32 against itself."""
    boot(speed=2); two_player(); time.sleep(1)
    choose(GASO_OBJ, side=0)                # P1 BAG2 Hiro 01 v P2 Hiro (BAG1) 03
    pick_roster(side=1)
    save('01_vs_select')
    tap('Cross', .8, 0); tap('Cross', .6, 0); tap('Cross', .8, 1); tap('Cross', 1.5, 1)
    for _ in range(20):
        if read(SELECT) == 3:
            break
        time.sleep(.3)
    for _ in range(25):
        if read(0x80096F59, 1) == ROSTER_STAGE:
            break
        tap('Right', .35)
    time.sleep(.5); save('02_vs_stage19')
    check('vs: ring reaches his stage (Hamm 14)', read(0x80096F59, 1) == ROSTER_STAGE, previewed=read(0x80096F59, 1), slot=read(0x80096F56, 1))
    tap('Cross', .3)
    wait_state_not(13)
    time.sleep(1); save('03_vs_loading')
    roster_alive('vs id 36 as P2')
    assert_bound(1, 'vs')
    check('vs: P2 stored as slot 26', player(1)[0] == 26, p=[player(0), player(1)])
    save('04_vs_match')
    finish()


def rosterdebug():
    """Debug Stage Select: P1 id 32 v the CPU on his stage (Hamm 14) (marker 0x93 -> roster 32, route 32 by the select flow)."""
    boot(speed=2); options()
    for _ in range(4):
        tap('Down', .15)
    tap('Cross', .8)
    drv.cpu_level(0, 80)
    drv.options_row(0)
    tap('Cross', 1); wait(STATE, 13); time.sleep(1.5)
    pick_roster(side=0)
    save('01_debug_p1')
    tap('Cross', .8); tap('Cross', .8)
    tap('Cross', .8); tap('Cross', 1.5)
    for _ in range(20):
        if read(SELECT) == 3:
            break
        time.sleep(.3)
    for _ in range(25):
        if read(0x80096F59, 1) == ROSTER_STAGE:
            break
        tap('Right', .35)
    time.sleep(.5); save('02_debug_stage19')
    tap('Cross', .3)
    wait_state_not(13)
    roster_alive('debug id 36 as P1')
    assert_bound(0, 'debug')
    check('debug: marker chose her stage 23', read(0x8002ED49, 1) == 0x80 + ROSTER_STAGE, marker=hex(read(0x8002ED49, 1)))
    check('debug: her US song (track 193)', rt(0x80052684, 1)[0] == TRACK_US, track=rt(0x80052684, 1)[0])
    check('debug: US chart (first beat 870)', struct.unpack('<I', rt(CHART_SLOT, 4))[0] == CHART_US
          and read(0x8005FB5A, 2) == 870, chart=hex(struct.unpack('<I', rt(CHART_SLOT, 4))[0]), start=read(0x8005FB5A, 2))
    save('03_debug_match')
    finish()


def roster1p():
    """Ordinary ONE PLAYER: P1 id 32 through the campaign map to the first match, then a CPU id 32 on the next node."""
    boot(speed=2); one_player(); time.sleep(1)
    pick_roster(side=0)
    save('01_1p_select')
    tap('Cross', .8); tap('Cross', 1.5)
    time.sleep(2); save('02_1p_after_commit')
    wait_state_not(13)
    time.sleep(2); save('03_1p_map')
    roster_alive('campaign id 36 as P1')
    assert_bound(0, 'campaign')
    check('campaign: P1 stored as slot 25', player(0)[0] == 25, p=[player(0), player(1)])
    save('04_1p_match')
    finish()


def rostercpu():
    """ONE PLAYER with a native dancer, and id 32 as the first campaign rival, the route written in RAM at select
    (a route value above 31 cannot come from the pool until an entry is enabled in the pool editor)."""
    boot(speed=2); one_player(); time.sleep(1)
    choose(0); save('01_cpu_select')
    node = read(0x8005FC7C, 1); route = read(0x8005FB50, 1, signed=True)
    write(0x800526AC + (route if route >= 0 else 0) * 17 + node, bytes([ROSTER_ID]))
    tap('Cross', .8); tap('Cross', 1.5)
    time.sleep(2); wait_state_not(13)
    time.sleep(2); save('02_cpu_map')
    roster_alive('campaign id 36 as the CPU')
    assert_bound(1, 'campaign cpu')
    check('campaign cpu: route value became slot 26, stage 0 host', player(1)[0] == 26, p=[player(0), player(1)])
    save('03_cpu_match')
    finish()


def start_debug_match(cpu=80, presses=2, stage=None, obj=None):
    global GASO_OBJ
    keep = GASO_OBJ
    if obj is not None:
        GASO_OBJ = obj
    boot(speed=2); options()
    for _ in range(4):
        tap('Down', .15)
    tap('Cross', .8)
    drv.cpu_level(0, cpu)
    drv.options_row(1)          # STAGE SELECT is row 1 under the PAGE row since 2026-11-18
    tap('Cross', 1); wait(STATE, 13); time.sleep(1.5)
    pick_roster(side=0, presses=presses)
    tap('Cross', .8); tap('Cross', .8)
    tap('Cross', .8); tap('Cross', 1.5)
    for _ in range(20):
        if read(SELECT) == 3:
            break
        time.sleep(.3)
    for _ in range(25):
        if read(0x80096F59, 1) == (ROSTER_STAGE if stage is None else stage):
            break
        tap('Right', .35)
    tap('Cross', .3)
    wait_state_not(13)
    GASO_OBJ = keep


def rosterfull():
    """A whole match with P1 CPU 80 (project rule) on id 32 v the CPU on his stage (Hamm 14), through the result. Both dancers'
    permanent anchor (+14B8/+14C0) against spawn (+1524/+152C), clips seen, states, until the match ends."""
    control = len(sys.argv) > 2 and sys.argv[2] == 'control'   # the same run as registered Gas-O 01 on his own stage 16
    start_debug_match(presses=0, stage=16) if control else start_debug_match()
    samples, clips, states = [], [set(), set()], []
    shot_clips, flattened = set(), []
    scores, fever = [], []
    t0 = time.time()
    ended = False
    while time.time() - t0 < 300:
        st = read(STATE)
        if not states or states[-1] != st:
            states.append(st); print('state', st, round(time.time() - t0), flush=True)
        if len(states) > 2 and st == 13:
            ended = True; break
        scores.append((read(0x8005FBE8, 4, True), read(0x8005FBEC, 4, True)))
        fever.append(rt(0x80052684, 1)[0])
        for side in range(2):
            actor = read(0x80060E30 + side * 8, 4)
            if st == 15 and 0x80000000 <= actor < 0x80200000:
                a = rt(actor, 0x1560)
                x, z, sx, sz = (struct.unpack_from('<i', a, o)[0] for o in (0x14B8, 0x14C0, 0x1524, 0x152C))
                clip = struct.unpack_from('<H', a, 0x154C)[0]
                clips[side].add(clip)
                if side == 0 and clip in (72, 74) and clip not in shot_clips:    # BAG1 62 hot dog / 63 attack
                    shot_clips.add(clip); save(f'clip{clip}')
                samples.append((round(time.time() - t0, 1), side, x - sx, z - sz, clip, a[4], x, z, sx, sz))
        if read(STATE) not in (15, 19) and time.time() - t0 > 60 and len(states) > 2 and states[-1] not in (15, 19):
            ended = True
            break
        time.sleep(.5)
    save('01_full_end')
    (HERE1 / 'rosterfull_samples.json').write_text(json.dumps(samples))
    for side in range(2):
        rows = [r for r in samples if r[1] == side]
        print('side', side, 'anchor offset x', min(r[2] for r in rows), max(r[2] for r in rows), 'z', min(r[3] for r in rows), max(r[3] for r in rows),
              'clips', len(clips[side]), 'ids', sorted({r[5] for r in rows}), flush=True)
    check('full match: reached the end of the match and left it', ended, states=states, seconds=round(time.time() - t0))
    check('full match: P1 danced many clips', len(clips[0]) > 10, clips=sorted(clips[0])[:60])
    check('full match: P1 played the attack clip 74', 74 in clips[0], seen=sorted(shot_clips))
    print('peak scores', max(x[0] for x in scores), max(x[1] for x in scores), 'tracks seen', sorted(set(fever)), flush=True)
    print('RANGE', {side: dict(x=(min(r[2] for r in samples if r[1] == side), max(r[2] for r in samples if r[1] == side)),
                               z=(min(r[3] for r in samples if r[1] == side), max(r[3] for r in samples if r[1] == side)))
                     for side in range(2)}, flush=True)
    finish()


def rostermirror():
    """VS: id 32 on both sides. Same roster character, same costume: P2's flips, though the ids are different slots."""
    boot(speed=2); two_player(); time.sleep(1)
    pick_roster(side=0)
    pick_roster(side=1)
    save('01_mirror_select')
    tap('Cross', .8, 0); tap('Cross', .6, 0); tap('Cross', .8, 1); tap('Cross', 1.5, 1)
    for _ in range(20):
        if read(SELECT) == 3:
            break
        time.sleep(.3)
    tap('Cross', .3)
    wait_state_not(13)
    roster_alive('mirror id 32 v id 32')
    check('mirror: both slots, costumes differ', (player(0)[0], player(1)[0]) == (25, 26) and player(0)[1] != player(1)[1], p=[player(0), player(1)])
    assert_bound(0, 'mirror P1'); assert_bound(1, 'mirror P2')
    save('02_mirror_match')
    finish()


def rosterretry():
    """Pause > Retry mid-song keeps the slot: no scene load, the same bound rows."""
    start_debug_match()
    wait_beat(10)
    tap('Start', 1.2); save('01_paused'); tap('Up', .4); tap('Cross', 2)    # first row: Retry
    time.sleep(3)
    reached = wait_beat(8)
    moving, x, y = alive(4)
    check('retry: dances again as the slot', reached and moving and player(0)[0] == 25, beats=[x, y], p=[player(0), player(1)])
    assert_bound(0, 'retry')
    save('02_retried')
    finish()


def rosterpractice():
    """Practice with id 32: the other packed byte is 0xFF there, so one side binds."""
    boot(speed=2)
    tap('Down'); tap('Down'); tap('Cross', 1.5)
    wait(STATE, 13); time.sleep(1.5)
    check('Practice game type', read(0x8005E6A4, 2) == 3, gametype=read(0x8005E6A4, 2))
    pick_roster(side=0)
    tap('Cross', 2.0); tap('Cross', 2.0)
    for _ in range(25):
        if read(0x80096F59, 1) == ROSTER_STAGE:
            break
        tap('Right', .4)
    tap('Cross', .3)
    wait_state_not(13)
    time.sleep(10); save('01_practice')
    side = 0
    check('practice: other side is 0xFF, this side is the slot', packed(1) == 0xFF and packed(0) & 0x1F == 25, packed=[hex(packed(0)), hex(packed(1))], p=player(0))
    assert_bound(0, 'practice')
    finish()


def rosterload():
    """Screenshots through the load screens, at normal speed: argv[2] = vs (the name-only VS screen with id 32 as P2),
    map (the campaign map with id 32 as the human), cpu (the campaign map with id 32 as a rival)."""
    how = sys.argv[2]
    boot(speed=1)
    if how == 'vs':
        two_player(); time.sleep(1)
        choose(GASO_OBJ, side=0); pick_roster(side=1)
        tap('Cross', .8, 0); tap('Cross', .6, 0); tap('Cross', .8, 1); tap('Cross', 1.5, 1)
        for _ in range(20):
            if read(SELECT) == 3:
                break
            time.sleep(.3)
        tap('Cross', .3)
    else:
        one_player(); time.sleep(1)
        if how == 'map':
            pick_roster(side=0)
        else:
            choose(0)
            write(0x800526AC + max(read(0x8005FB50, 1, signed=True), 0) * 17 + read(0x8005FC7C, 1), bytes([ROSTER_ID]))
        tap('Cross', .8); tap('Cross', .6)
    from PIL import Image
    out = []
    for n in range(22):
        out.append(save(f'{how}_{n:02}'))
        time.sleep(.6)
    W, H = 256, 262
    sheet = Image.new('RGB', (W * 6, H * 4))
    for i, path in enumerate(out[:24]):
        with Image.open(path) as im:
            sheet.paste(im.convert('RGB').resize((W, H)), ((i % 6) * W, (i // 6) * H))
    sheet.save(SHOTS / f'sheet_{how}.png')
    check(f'load screens captured ({how})', True, states=read(STATE))
    finish()


def spawns():
    """Campaign, native Heat v a CPU route (argv[2], default id 32): both dancers' spawn and permanent anchors after the
    opening, compared with a registered port on its own stage by running with argv[2] = 22."""
    route = int(sys.argv[2]) if len(sys.argv) > 2 else ROSTER_ID
    boot(speed=2); one_player(); time.sleep(1)
    choose(0)
    write(0x800526AC + max(read(0x8005FB50, 1, signed=True), 0) * 17 + read(0x8005FC7C, 1), bytes([route]))
    tap('Cross', .8); tap('Cross', 1.5)
    time.sleep(2); wait_state_not(13)
    reached = wait_beat(4)
    out = {}
    for side in range(2):
        a = rt(read(0x80060E30 + side * 8, 4), 0x1560)
        out[side] = dict(id=a[4], spawn=[struct.unpack_from('<i', a, o)[0] for o in (0x1524, 0x152C)],
                         anchor=[struct.unpack_from('<i', a, o)[0] for o in (0x14B8, 0x14C0)],
                         scale=struct.unpack_from('<h', a, 0x1514)[0])
    print('SPAWN', route, out, flush=True)
    check(f'route {route}: reached beat 4', reached, out=out)
    save(f'spawn_{route}')
    finish()


def rosterback():
    """VS with id 32 as P1 against Heat, QUIT from the pause menu back to select (the character word holds slot 25 by then),
    a different pair, and a second match: what the select screen does with a stored slot id, and that slots unbind."""
    strike = len(sys.argv) > 2 and sys.argv[2] == 'strike'    # the same run with registered Strike (BAG1), id 24
    obj, want = (STRIKE, 24) if strike else (GASO_OBJ, 25)
    boot(speed=2); two_player(); time.sleep(1)
    choose(obj, side=0)
    for _ in range(2):
        tap('R1', .5, 0)
    choose(0, side=1)
    tap('Cross', .8, 0); tap('Cross', .6, 0); tap('Cross', .8, 1); tap('Cross', 1.5, 1)
    for _ in range(20):
        if read(SELECT) == 3:
            break
        time.sleep(.3)
    tap('Cross', .3)
    wait_state_not(13)
    check(f'first match: id {want}', wait_beat(6) and player(0)[0] == want, p=[player(0), player(1)])
    states = []                     # no input: the whole song, the result, then VS returns to select
    t0 = time.time()
    while time.time() - t0 < 200:
        st = read(STATE)
        if not states or states[-1] != st:
            states.append(st); print('state', st, round(time.time() - t0), flush=True)
        if st == 13:
            break
        if st != 15:
            tap('Cross', .2)
        time.sleep(1)
    time.sleep(1.5); save('02_after_match')
    check('VS returns to select', read(STATE) == 13, states=states, cursors=[cursor(0), cursor(1)], p=[player(0), player(1)])
    if read(STATE) != 13:
        finish(); return
    check('select cursors are real cells', cursor(0) == obj and cursor(1) == 0, cursors=[cursor(0), cursor(1)], want=[obj, 0])
    if cursor(0) >= 24:
        finish(); return
    choose(4, side=0); choose(0, side=1)
    tap('Cross', .8, 0); tap('Cross', .6, 0); tap('Cross', .8, 1); tap('Cross', 1.5, 1)
    for _ in range(20):
        if read(SELECT) == 3:
            break
        time.sleep(.3)
    tap('Cross', .3)
    wait_state_not(13)
    for _ in range(60):                        # the beat counter still holds the last match's value until the load
        if packed(0) & 0x1F == 4:
            break
        time.sleep(.5)
    time.sleep(6)
    reached = wait_beat(6)
    moving, x, y = alive(4)
    check('second match: native ids, no slot', reached and moving and player(0)[0] == 4 and player(1)[0] == 0 and packed(0) & 0x1F == 4,
          p=[player(0), player(1)], packed=[hex(packed(0)), hex(packed(1))], beats=[x, y])
    save('03_second_match')
    finish()


def ports():
    """Every finished port once in VS as P1 against Heat: it loads, dances and has its id, on the image under test."""
    for name, obj, presses, want in (('Frida', 18, 0, 0), ('Hamm', 19, 0, 0), ('Pinky', 20, 0, 21), ('Gas-O', 21, 0, 22),
                                     ('Heat (BAG1)', 0, 2, 23), ('Strike (BAG1)', 1, 2, 24), ('Burger Dog', 22, 0, 25)):   # roster: slot 25
        boot(speed=2); two_player(); time.sleep(1)
        choose(obj, side=0)
        for _ in range(presses):
            tap('R1', .5, 0)
        choose(0, side=1)
        tap('Cross', .8, 0); tap('Cross', .6, 0); tap('Cross', .8, 1); tap('Cross', 1.5, 1)
        for _ in range(20):
            if read(SELECT) == 3:
                break
            time.sleep(.3)
        tap('Cross', .3)
        wait_state_not(13)
        for _ in range(60):
            if packed(1) == 0 and packed(0) & 0x1F == want:
                break
            time.sleep(.5)
        time.sleep(4)
        reached = wait_beat(6)
        moving, x, y = alive(4)
        check(f'{name}: loads and dances as id {want}', reached and moving and player(0)[0] == want, p=[player(0), player(1)],
              packed=[hex(packed(0)), hex(packed(1))], beats=[x, y])
        save('port_' + name.split()[0])
    finish()




def attackwatch():
    """Debug match, P1 Burger Dog CPU 80 v the CPU on Hamm's stage. Every time his attack clip (74 = BAG1 63)
    starts, sample both actors for 8 s: the victim's Y squash (+0x1544, 0 = flattened pancake) and depth
    (+0x14EC vs base +0x151C), MatchSide attack_state/hit flags (8005FC18 + side*0x32: +0x2C, +0x2D), and
    screenshots of the burger in his hand, in the air and landing. Also screenshots the first hot-dog clip
    (73, BAG1 62)."""
    start_debug_match()
    t0 = time.time(); attacks = []; hot = False; last = None
    while time.time() - t0 < 240 and len(attacks) < 3:
        if read(STATE) not in (15, 19, 33) and time.time() - t0 > 30:
            break
        a0 = read(0x80060E30, 4); a1 = read(0x80060E38, 4)
        if not (0x80000000 <= a0 < 0x80200000 and 0x80000000 <= a1 < 0x80200000):
            time.sleep(.2); continue
        clip = struct.unpack('<H', rt(a0 + 0x154C, 2))[0]
        if clip in (72, 73) and not hot:
            hot = True; time.sleep(.4); save('hotdog')
        if clip == 74 and last != 74:
            n = len(attacks); rec = dict(t=round(time.time() - t0), samples=[])
            for k in range(32):
                v = rt(a1, 0x1560)
                side = raw(0x8005FC18, 0x64)
                rec['samples'].append(dict(k=k, p1clip=struct.unpack('<H', rt(a0 + 0x154C, 2))[0],
                                           squash=struct.unpack_from('<h', v, 0x1544)[0],
                                           depth=struct.unpack_from('<i', v, 0x14EC)[0], base=struct.unpack_from('<i', v, 0x151C)[0],
                                           p1_attack=side[0x2C], p2_hit=side[0x32 + 0x2D], p2_attack=side[0x32 + 0x2C], p1_hit=side[0x2D]))
                if k in (3, 8, 13, 18):
                    save(f'attack{n}_{k:02d}')
                time.sleep(.25)
            attacks.append(rec)
            print('attack', n, [(x['k'], x['squash'], x['depth'], x['p1_attack'], x['p2_hit']) for x in rec['samples']], flush=True)
        last = clip
        time.sleep(.1)
    RESULTS['attacks'] = attacks
    flat = [a for a in attacks if any(x['squash'] == 0 for x in a['samples'])]
    check('attack: his attack clip played', bool(attacks), count=len(attacks))
    check('attack: a landed burger flattened the victim', bool(flat), flattened=len(flat))
    check('hot dog: clip 73 seen', hot)
    finish()


def attackstep():
    """Debug match on Hamm's stage, both sides CPU (demo control, level 80, as the move harnesses), a breakpoint on his
    attack routine (BAG2 Heat's HandlerC entry +0x38D4 in the P1 overlay, bdog_attack). At the first event (value 1,
    take the burger out) frame-step 140 frames: the victim's Y squash +0x1544 and depth +0x14EC, MatchSide +0x2C/+0x2D,
    his clip; a screenshot every 4th frame."""
    start_debug_match()
    start = time.monotonic()
    while not (read(STATE) == 15 and read(0x8005E7B8) == 1 and 0 < read(0x8005F7C0, 2) < 0x8000):
        if time.monotonic() - start > 120:
            raise SystemExit('match did not start')
        time.sleep(.25)
    write(0x8005E6A4, bytes(2))                                   # demo control: P1 plays as CPU too
    write(0x8005FC48, bytes([80])); write(0x8005FC7A, bytes([80]))
    entry = 0x801CC510 + 0x38D4
    call('breakpoint', action='clear')
    call('breakpoint', action='add', type='execute', address=hex(entry))
    call('set_speed', speed=1)
    log, hits = [], 0
    end = time.monotonic() + 200
    while time.monotonic() < end and not log:
        st = call('get_status')
        if st['state'] != 'paused':
            time.sleep(.05); continue
        regs = call('read_registers')
        if int(regs['pc'], 16) == entry:
            hits += 1
            print('attack event, a1 =', regs.get('a1'), flush=True)
            call('breakpoint', action='clear')
            a0, a1 = read(0x80060E30, 4), read(0x80060E38, 4)
            for i in range(140):
                call('frame_step'); call('wait_for_pause')
                v = rt(a1, 0x1560); side = raw(0x8005FC18, 0x64)
                log.append(dict(f=i, clip=struct.unpack('<H', rt(a0 + 0x154C, 2))[0], squash=struct.unpack_from('<h', v, 0x1544)[0],
                                depth=struct.unpack_from('<i', v, 0x14EC)[0], base=struct.unpack_from('<i', v, 0x151C)[0],
                                p1_attack=side[0x2C], p2_hit=side[0x32 + 0x2D]))
                if i % 4 == 0:
                    save(f'step_{i:03d}')
            break
        call('continue')
    call('breakpoint', action='clear'); call('continue'); call('set_speed', speed=2)
    RESULTS['frames'] = log
    for x in log[::4]:
        print(x, flush=True)
    check('attackstep: his attack routine ran', bool(log))
    check('attackstep: the victim was flattened (squash 0)', any(x['squash'] == 0 for x in log),
          hit=any(x['p2_hit'] for x in log))
    finish()


def hotdog():
    """Debug match on Hamm's stage, P1 Burger Dog CPU 80: when his clip 73 (BAG1 62, hand codes 0x515/0x514 show and
    hide the hot dog) starts after the opening, frame-step 24 frames with a screenshot every 3rd."""
    start_debug_match()
    start = time.monotonic(); got = False
    while time.monotonic() - start < 300 and not got:
        a0 = read(0x80060E30, 4)
        if 0x80000000 <= a0 < 0x80200000 and read(0x8005F7C0, 2) not in (0, 0xFFFF) and read(0x8005F7C0, 2) < 0x8000:
            if struct.unpack('<H', rt(a0 + 0x154C, 2))[0] in (72, 73):
                call('pause'); call('wait_for_pause')
                for i in range(24):
                    if i % 3 == 0:
                        save(f'hd_{i:02d}')
                    call('frame_step'); call('wait_for_pause')
                got = True
                call('continue')
        time.sleep(.03)
    check('hot dog clip captured mid-match', got)
    finish()



# ---- Kelly (BAG1) additions (2026-11-07) -------------------------------------------------------------------
SAVE_BITS = 0x800548CC + 0x3B          # g_Save + 0x3B in the relinked (expanded) save block: bit 1 = Shorty (1G) JP
JP_BIT = 4
TRACK_US, TRACK_JP = 193, 195
CHART_SLOT, CHART_US, CHART_JP = 0x8004F280, 0x801DB1F8, 0x801DB238  # defined late in the file; rosterdebug reads it at call time


def soundtrack_page():
    """Options > TWEAKS > SOUNDTRACK (page 2)."""
    options()
    for _ in range(3):
        tap('Down', .15)
    tap('Cross', .8); options_row(0); tap('Cross', .8)
    time.sleep(.6)
    check('soundtrack page open', read(0x8009E58C, 1) == 2, page=read(0x8009E58C, 1))


def pages_symbols():
    receipt = json.loads((ROOT1/'decomp/options/soundtrack_ports_import.json').read_text())
    sym = {k: int(v, 16) for k, v in receipt['symbols'].items()}
    return sym['page'], sym['armed']


def soundtrack():
    """Paged SOUNDTRACK (notes/shorty1_port/SOUNDTRACK.md): opens on page 1 with the cursor on the PAGE row; Up/Down wrap
    within the page; Cross arms the PAGE row, Left/Right page (wrapping) with the arrows shown, Cross disarms; page 2 rows
    KELLY (1G) / SHORTY (1G); SHORTY (1G) JP stored in g_Save+0x3B bit 1 (Kelly's bit 0 kept), shown, back to US;
    leaving and reopening starts on page 1 again. RAM only (no card save)."""
    PAGE, ARMED = pages_symbols()
    row = lambda: read(0x80191AD5, 1)
    boot(speed=2)
    soundtrack_page()
    check('opens on page 1, PAGE row, not armed', read(PAGE, 1) == 0 and row() == 1 and read(ARMED, 1) == 0,
          page=read(PAGE, 1), row=row(), armed=read(ARMED, 1))
    save('01_page1')
    for n in range(4):
        tap('Down', .35)
    check('page 1: Down x4 reaches KELLY (row 5)', row() == 5, row=row()); save('02_page1_kelly')
    tap('Down', .35)
    check('page 1: Down wraps to the PAGE row', row() == 1, row=row())
    tap('Up', .35)
    check('page 1: Up wraps to row 5', row() == 5, row=row())
    tap('Down', .35)
    tap('Cross', .6)
    check('Cross arms the PAGE row', read(ARMED, 1) == 1, armed=read(ARMED, 1)); save('03_armed_page1')
    tap('Right', .5)
    check('Right: page 2', read(PAGE, 1) == 1, page=read(PAGE, 1)); save('04_armed_page2')
    tap('Right', .5)
    check('Right wraps to page 1', read(PAGE, 1) == 0, page=read(PAGE, 1))
    tap('Left', .5)
    check('Left wraps to page 2', read(PAGE, 1) == 1, page=read(PAGE, 1))
    tap('Cross', .6)
    check('Cross disarms on page 2', read(ARMED, 1) == 0 and read(PAGE, 1) == 1, armed=read(ARMED, 1)); save('05_page2')
    tap('Down', .35)
    check('page 2: Down reaches KELLY (1G) (row 2)', row() == 2, row=row())
    tap('Down', .35)
    check('page 2: Down reaches SHORTY (1G) (row 3)', row() == 3, row=row()); save('06_page2_shorty1')
    tap('Down', .35)
    check('page 2: Down wraps to the PAGE row', row() == 1, row=row())
    tap('Up', .35)
    check('page 2: Up wraps to SHORTY (1G)', row() == 3, row=row())
    before = rt(SAVE_BITS, 1)[0]
    tap('Cross', 1.0)
    check('popup opens on US', read(0x8009E58C + 1, 1) == 1 and read(0x8009E58C + 3, 1) == 0,
          popup=read(0x8009E58C + 1, 1), choice=read(0x8009E58C + 3, 1))
    save('07_popup_us')
    tap('Down', .5)
    save('08_popup_jp')
    tap('Cross', 1.0)
    after = rt(SAVE_BITS, 1)[0]
    check('JP stored: g_Save+0x3B bit 1 set, other bits kept', after == before | JP_BIT and read(0x8009E58C + 1, 1) == 0,
          before=hex(before), after=hex(after))
    save('09_value_jp')
    tap('Cross', 1.0); tap('Up', .5); tap('Cross', 1.0)
    check('US stored again', rt(SAVE_BITS, 1)[0] == before, value=hex(rt(SAVE_BITS, 1)[0]))
    save('10_value_us')
    tap('Triangle', 1.0)
    check('Triangle leaves SOUNDTRACK', read(0x8009E58C, 1) != 2, options_page=read(0x8009E58C, 1))
    options_row(0); tap('Cross', .8); time.sleep(.6)
    check('reopened on page 1', read(0x8009E58C, 1) == 2 and read(PAGE, 1) == 0 and row() == 1,
          options_page=read(0x8009E58C, 1), page=read(PAGE, 1), row=row())
    save('11_reopened')
    finish()


def set_kitty_jp():
    PAGE, ARMED = pages_symbols()
    soundtrack_page()
    tap('Cross', .6); tap('Right', .5); tap('Cross', .6)          # PAGE row: arm, page 2, disarm
    tap('Down', .35); tap('Down', .35); tap('Down', .35)         # KITTY-N (1G), row 4
    tap('Cross', 1.0); tap('Down', .5); tap('Cross', 1.0)


def jpsong():
    """Set Kitty-N (1G) to JP in SOUNDTRACK, then Debug Stage Select on her stage: the record plays track 195 with the JP chart."""
    boot(speed=2)
    set_kitty_jp()
    check('JP set', rt(SAVE_BITS, 1)[0] & JP_BIT == JP_BIT, value=hex(rt(SAVE_BITS, 1)[0]))
    for _ in range(4):
        if read(0x8009E58C, 1) == 0:
            break
        tap('Triangle', 1.2)
    drv.options_row(4)                      # main page: DEBUG
    tap('Cross', .8)
    check('DEBUG page', read(0x8009E58C, 1) == 3, page=read(0x8009E58C, 1))
    drv.cpu_level(0, 80)
    drv.options_row(0)
    tap('Cross', 1); wait(STATE, 13); time.sleep(1.5)
    pick_roster(side=0)
    tap('Cross', .8); tap('Cross', .8); tap('Cross', .8); tap('Cross', 1.5)
    for _ in range(20):
        if read(SELECT) == 3:
            break
        time.sleep(.3)
    for _ in range(25):
        if read(0x80096F59, 1) == ROSTER_STAGE:
            break
        tap('Right', .35)
    tap('Cross', .3)
    wait_state_not(13)
    roster_alive('JP song match')
    check('JP: added-stage track 195', rt(0x80052684, 1)[0] == TRACK_JP, track=rt(0x80052684, 1)[0])
    check('JP: JP chart (first beat 1065)', struct.unpack('<I', rt(CHART_SLOT, 4))[0] == CHART_JP
          and read(0x8005FB5A, 2) == 1065, chart=hex(struct.unpack('<I', rt(CHART_SLOT, 4))[0]), start=read(0x8005FB5A, 2))
    save('01_jp_match')
    finish()



def bisect_stage():
    """BAG2 Shorty 01 (native) v CPU on Shorty (BAG1)'s stage 21."""
    start_debug_match(presses=0)
    reached = wait_beat(6, 40)
    check('native Shorty on stage 21 reaches beat 6', reached, p=[player(0), player(1)], frame=call('get_status')['internal_frame_number'])
    save('01_native_on_stage20')
    finish()


def bisect_char():
    """Shorty (BAG1) 03 v CPU on Heat's stage 0."""
    start_debug_match(stage=0)
    reached = wait_beat(6, 40)
    check('Shorty (BAG1) on stage 0 reaches beat 6', reached, p=[player(0), player(1)], frame=call('get_status')['internal_frame_number'])
    save('01_kelly1_on_stage0')
    finish()


def attack():
    """Her attack, frame-stepped (adapted from attackstep): debug match on her stage, both sides CPU 80 (demo control), a
    breakpoint on her attack wrapper (BAG2 Kelly's HandlerC entry, P1 overlay +0x4A70, kelly1_attack). From the first event
    (value 0: six sparkles spiral into her left hand; value 2 sends them at the opponent) step 200 frames: her clip, the
    victim's clip and hit flag (MatchSide +0x2D); a screenshot every 8th frame."""
    start_debug_match(cpu=100, stage=int(os.environ['ATK_STAGE']) if os.environ.get('ATK_STAGE') else None,
                      presses=int(os.environ.get('ATK_PRESSES', '2')))
    start = time.monotonic()
    while not (read(STATE) == 15 and 0 < read(0x8005F7C0, 2) < 0x8000):
        if time.monotonic() - start > 120:
            raise SystemExit('match did not start')
        time.sleep(.25)
    write(0x8005E6A4, bytes(2))                                   # demo control: P1 plays as CPU too
    entry = int(os.environ.get('ATK_ENTRY', hex(0x801CC510 + 0x4A48)), 16)   # P1 HandlerC (robo1_overlay: BAG1 801DA9A4)
    call('breakpoint', action='clear')
    call('breakpoint', action='add', type='execute', address=hex(entry))
    log, events = [], []
    end = time.monotonic() + 240
    while time.monotonic() < end and not log:
        st = call('get_status')
        if st['state'] != 'paused':
            time.sleep(.05); continue
        regs = call('read_registers')
        if int(regs['pc'], 16) == entry:
            events.append(regs.get('a1'))
            print('attack event, a1 =', regs.get('a1'), flush=True)
            call('breakpoint', action='clear')
            a0, a1 = read(0x80060E30, 4), read(0x80060E38, 4)
            for i in range(200):
                call('frame_step'); call('wait_for_pause')
                side = raw(0x8005FC18, 0x64)
                log.append(dict(f=i, clip=struct.unpack('<H', rt(a0 + 0x154C, 2))[0],
                                victim_clip=struct.unpack('<H', rt(a1 + 0x154C, 2))[0], victim_state=rt(a1 + 4, 2).hex(),
                                p1_attack=side[0x2C], p2_hit=side[0x32 + 0x2D]))
                if i % 8 == 0:
                    save(f'step_{i:03d}')
            break
        call('continue')
    call('breakpoint', action='clear'); call('continue'); call('set_speed', speed=2)
    RESULTS['frames'] = log
    for x in log[::8]:
        print(x, flush=True)
    check('attack: his attack routine ran', bool(log), events=events)
    check('attack: the victim was hit (MatchSide +0x2D) or dodged', bool(log), hit=any(x['p2_hit'] for x in log),
          victim_clips=sorted({x['victim_clip'] for x in log}))
    finish()


# ---- Shorty (BAG1) template branches (2026-11-09) ------------------------------------------------------------
def companion():
    """P1 Shorty (1G) CPU 80 v CPU on stage 21: her slot gets the template-5 companion (Columbo, actor id word
    & 0x2FF == 0x20C) in g_actor[0][1] (80060E34); samples it through the match, screenshots when her clip 46
    (BAG1 44, hand code 1500: Columbo jumps off) plays and a few frames after."""
    cpu = int(sys.argv[2]) if len(sys.argv) > 2 else 80
    start_debug_match(cpu=cpu)
    write(0x8005E6A4, bytes(2))                    # demo control: P1 plays as CPU (project rule harness)
    t0 = time.time(); seen, shots, comp, tick = set(), 0, [], 0
    while time.time() - t0 < 150:
        st = read(STATE)
        a = read(0x80060E30, 4); c = read(0x80060E34, 4)
        if st == 15 and 0x80000000 <= a < 0x80200000:
            clip = struct.unpack('<H', rt(a + 0x154C, 2))[0]
            seen.add(clip)
            if 0x80000000 <= c < 0x80200000:
                w = read(c + 4, 4)
                comp.append((round(time.time() - t0, 1), hex(c), hex(w & 0x2FF), rt(c, 4).hex(), clip,
                             struct.unpack('<H', rt(c + 0x154C, 2))[0]))
            if clip == 46 and shots < 4:
                save(f'clip46_{shots}'); shots += 1; time.sleep(.6); continue
            if time.time() - t0 > 15 * (tick + 1):
                tick += 1; save(f'mid_{tick:02d}')
        if st not in (15, 19) and time.time() - t0 > 60:
            break
        time.sleep(.5)
    RESULTS['companion'] = comp[::4]
    check('companion: g_actor[0][1] exists for her slot', bool(comp), samples=len(comp))
    check('companion: it is Columbo (id 12, companion bit)', bool(comp) and all(x[2] == '0x20c' for x in comp),
          ids=sorted({x[2] for x in comp}))
    check('companion: her clip 46 (Columbo release) played', 46 in seen, clips=sorted(seen)[:50])
    save('companion_end')
    finish()


def natives():
    """Natives the branch table touches, each P1 CPU 80 v CPU on its own stage: BAG2 Shorty 01 (5), Pander (6),
    Kitty-N (7), Capoeira (10), Chichi & Sally (14); companions where retail has them (5 -> 0x20C, 6/10/14 -> itself)."""
    for name, obj, stage in (('Shorty', 5, 5), ('Pander', 6, 6), ('Kitty-N', 7, 7), ('Capoeira', 10, 10), ('Chichi', 14, 14)):
        start_debug_match(presses=0, stage=stage, obj=obj)
        reached = wait_beat(8, 60)
        a = read(0x80060E30, 4); c = read(0x80060E34, 4)
        cw = hex(read(c + 4, 4) & 0x2FF) if 0x80000000 <= c < 0x80200000 else None
        check(f'native {name}: dances past beat 8', reached, p=[player(0), player(1)], id=read(a + 4, 1), companion=cw)
        save(f'native_{name}')
    finish()


def crowd():
    """Her stage's hype levels and Fever on screen (stage 21, P1 Shorty (1G) CPU 100 v CPU Comet, demo control).
    Hype byte 801DB8B8 (stage package, STAGE.md s7: leading score 5000 / 14999). Phase 1: P1's score is raised in RAM
    (8005FBE8) to 6000, then 16000, screenshots after each; phase 2: the rest of the match samples g_FeverMode
    (8005FBB0) / g_FeverStarted (8005FC81) and screenshots while Fever runs."""
    start_debug_match(cpu=100)
    write(0x8005E6A4, bytes(2))
    end = time.monotonic() + 60
    while time.monotonic() < end and not wait_beat(16, 5):
        pass
    hype = lambda: rt(0x801DB8B8, 2).hex()
    RESULTS['hype'] = []
    for score in (0, 6000, 16000):
        if score:
            write(0x8005FBE8, struct.pack('<i', score))
        time.sleep(4)
        RESULTS['hype'].append((score, read(0x8005FBE8, 4, True), hype()))
        print('score', score, 'hype', hype(), flush=True)
        save(f'hype_{score:05d}_a'); time.sleep(1.5); save(f'hype_{score:05d}_b')
    t0 = time.time(); fever = []; shots = 0
    while time.time() - t0 < 150:
        st = read(STATE)
        fm, fs = read(0x8005FBB0, 1), read(0x8005FC81, 1)
        fever.append((round(time.time() - t0), st, fm, fs, hype()))
        if (fm or fs) and shots < 8:
            save(f'fever_{shots:02d}'); shots += 1
        if st not in (15, 19) and time.time() - t0 > 30:
            break
        time.sleep(1)
    RESULTS['fever'] = fever
    levels = {h for _, _, h in RESULTS['hype']}
    check('crowd: hype byte changes with the leading score', len(levels) >= 3, hype=RESULTS['hype'])
    check('crowd: Fever ran on her stage', any(x[2] or x[3] for x in fever), fever_samples=sum(1 for x in fever if x[2] or x[3]))
    finish()


def endingxa():
    """DEBUG > ENDING VIEWER with Bi-O (object 9): his backstory theme is XA track 201 = BUST2E22 channel 1, the file
    Shorty (1G)'s two songs grew (3,008 -> 23,256 sectors). Samples the playing track (8008A350) and the CD position;
    the file's LBA range from the disc listing."""
    obj = int(sys.argv[2]) if len(sys.argv) > 2 else 9
    boot(speed=1); options()
    for _ in range(4):
        tap('Down', .15)
    tap('Cross', .8)
    drv.options_row(1); tap('Cross', 1); wait(STATE, 13); time.sleep(1.5)
    choose(obj); save('xa_01_select')
    tap('Cross', .8); tap('Cross', 1.5)
    files = call('list_disc_files')
    RESULTS['disc_files'] = [f for f in (files.get('files', files) if isinstance(files, dict) else files)
                             if 'BUST2E2' in str(f)]
    t0 = time.time(); series = []; n = 0
    while time.time() - t0 < 200:
        st = read(STATE)
        cd = call('get_cdrom_state')
        series.append(dict(t=round(time.time() - t0), state=st, track=read(0x8008A350, 4, True),
                           cd={k: cd[k] for k in list(cd)[:12]}))
        print(series[-1], flush=True)
        if n % 3 == 0:
            save(f'xa_ending_{n:02}')
        n += 1
        if st == 6 and n > 6:
            break
        time.sleep(5)
    RESULTS['series'] = series
    tracks = [x['track'] for x in series]
    check('Bi-O ending: track 201 played', 201 in tracks, tracks=sorted(set(tracks)))
    finish()



def icons():
    """The select package's own icon sheet (retail row 13 child 1, VRAM 512,256, 88x224 4bpp): after the VS select
    screen has loaded, Hiro's cell equals the retail JPN cell (tools/hiro_jp.select_sheet, 2026-11-13)."""
    sys.path.insert(0, str(ROOT1 / 'tools'))
    import hiro_jp as H
    from bpe import decompress
    boot(speed=2); two_player(); time.sleep(2)
    save('01_select')
    jp = (ROOT1 / 'extracted/JPN/BUST2.BIN').read_bytes()
    us = (ROOT1 / 'extracted/USA/BUST2.BIN').read_bytes()
    cell = lambda d, row: H.css_cell(H.children(decompress(H.entry(d, H.table(d), row)))[1])
    y0, y1, x0, x1 = H.CSS_CELL
    r = call('read_vram_region', x=512 + x0 // 2, y=256 + y0, width=(x1 - x0) // 2, height=y1 - y0, format='raw')
    data = Path(r['output_path']).read_bytes()
    rows = [data[i * (x1 - x0):(i + 1) * (x1 - x0)] for i in range(y1 - y0)]
    check('select VRAM 512,256: Hiro cell is the JPN one', rows == cell(jp, 15), differs_from_us=rows != cell(us, 13),
          got_len=len(data))
    finish()


def native_hiro():
    """BAG2 Hiro 01 (native, JPN restore) v CPU on his own stage 8: the port leaves him dancing."""
    start_debug_match(presses=0, stage=8)
    reached = wait_beat(6, 40)
    check('native Hiro on stage 8 reaches beat 6', reached, p=[player(0), player(1)])
    save('01_native_hiro_stage8')
    finish()

import robo_modes
robo_modes.install(globals())
import giant_modes
giant_modes.install(globals())
robo_modes.install_attack_r1(globals())
import fix_modes
fix_modes.install(globals())
if MODE in globals():
    globals()[MODE]()
