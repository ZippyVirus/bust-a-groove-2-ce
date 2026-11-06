"""Strike (BAG1) port runtime checks on the task-owned DuckStation (port 2353) and the isolated image
BAG2_build/tests/strike1 (adapted from notes/heat1_port/runtime/heat1_rt.py). Cold boots, real pad input, no save states; the card is a private copy.

    python strike1_rt.py select1p   # Strike 01..04 + 1st Groove label, confirm 03, campaign load
    python strike1_rt.py vs         # VS: P1 BAG2 Strike 01 vs P2 BAG1 Strike 03, stage ring slots 4/5, match load
    python strike1_rt.py debug [opening|nowait]  # Debug Stage Select: P1 BAG1 Strike 04 vs CPU BAG1 Strike 03 on stage 18
    python strike1_rt.py start1p [04]  # ONE PLAYER with BAG1 Strike 03/04 up to the first match
    python strike1_rt.py retry      # VS on his stage: pause, Retry mid-song, Retry before the first beat
    python strike1_rt.py rows       # natives whose archive rows moved to a twin (ROW_AUDIT.md): they still load

Results: <mode>_results.json and screenshots in ./shots.
"""
import json, os, struct, sys, time
from pathlib import Path
HERE1 = Path(__file__).resolve().parent
ROOT1 = HERE1.parents[2]
os.environ['DUCKSTATION_MCP_URL'] = os.environ.get('STRIKE1_MCP_URL', 'http://127.0.0.1:2353/mcp')
os.environ.setdefault('BAG2CE_CANDIDATE', str(ROOT1 / 'BAG2_build/tests/strike1'))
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


globals()[MODE]()
