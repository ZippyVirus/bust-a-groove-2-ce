"""Heat (BAG1) port runtime checks on the task-owned DuckStation (port 2351) and the isolated image
BAG2_build/tests/heat1. Cold boots, real pad input, no save states; the card is a private copy.

    python heat1_rt.py select1p   # Heat 01..04 + subtitles, other BAG1 families, confirm 03, campaign load
    python heat1_rt.py vs         # VS: P1 BAG2 Heat 01 vs P2 BAG1 Heat 03, stage ring slots 0/1, match load
    python heat1_rt.py debug      # Debug Stage Select: P1 BAG1 Heat 04 vs CPU BAG1 Heat 03 on stage 17
    python heat1_rt.py start1p [04]  # ONE PLAYER with BAG1 Heat 03/04 up to the first match (then moves)

Results: <mode>_results.json and screenshots in ./shots.
"""
import json, os, struct, sys, time
from pathlib import Path
HERE1 = Path(__file__).resolve().parent
ROOT1 = HERE1.parents[2]
os.environ['DUCKSTATION_MCP_URL'] = 'http://127.0.0.1:2351/mcp'
os.environ.setdefault('BAG2CE_CANDIDATE', str(ROOT1 / 'BAG2_build/tests/heat1'))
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


def select1p():
    boot(speed=2); one_player(); time.sleep(1)
    choose(0)
    for n in range(4):
        time.sleep(.3)
        st = pkg_state()
        check(f'Heat variant {n + 1:02d} shown', st['family'][0] == 0 and st['variant'][0] == n, state=st)
        save(f'heat_{n + 1:02d}')
        tap('R1', .6)
    check('R1 wraps 04 -> 01', pkg_state()['variant'][0] == 0)
    tap('L1', .6)
    check('L1 wraps 01 -> 04', pkg_state()['variant'][0] == 3)
    save('heat_04_after_L1')
    for obj, name in ((18, 'frida'), (19, 'hamm'), (20, 'pinky'), (21, 'gaso'), (22, 'burger'), (8, 'hiro_bag2')):
        choose(obj); time.sleep(1.2); save(f'family_{name}')
    choose(0); tap('R1', .5); tap('R1', .5)
    check('Heat 03 selected before confirm', pkg_state()['variant'][0] == 2)
    save('heat_03_before_confirm')
    tap('Cross', 1.0); tap('Cross', 1.5)
    wait_state_not(13)
    check('1P commit: BAG1 Heat = id 23 costume 0', player(0) == (23, 0), p=player(0))
    time.sleep(10)
    save('campaign_loading')
    time.sleep(15)
    save('campaign_match')
    check('loader packed P1 byte 0x17', raw(PACKED, 1)[0] == 0x17, packed=raw(PACKED, 2).hex())
    finish()


def stage_slot(slot, side=0):
    for _ in range(20):
        if read(0x80096F56, 1) == slot:
            return True
        tap('Left' if slot == 0 else 'Right', .5, side)
    return read(0x80096F56, 1) == slot


def vs():
    boot(speed=2); two_player(); time.sleep(1)
    choose(0, side=0)                                    # P1 BAG2 Heat 01
    choose(0, side=1); tap('R1', .5, 1); tap('R1', .5, 1)  # P2 BAG1 Heat 03
    time.sleep(.3)
    st = pkg_state()
    check('VS: P1 Heat 01, P2 Heat 03', st['family'] == [0, 0] and st['variant'] == [0, 2], state=st)
    save('01_p1_bag2_p2_bag1')
    tap('Cross', .8, 0); tap('Cross', .6, 0); tap('Cross', .8, 1); tap('Cross', 1.5, 1)
    for _ in range(20):
        if read(SELECT) == 3:
            break
        time.sleep(.3)
    time.sleep(1)
    ring = list(raw(0x800960F8, 18))
    check('stage ring: Heat 0 then Heat (BAG1) 17, RANDOM last', ring[:3] == [0, 17, 2] and len(ring) == 18, ring=ring)
    check('stage slot 0 reached', stage_slot(0)); time.sleep(.8); save('02_stage_slot0_bag2_heat')
    check('stage slot 1 reached', stage_slot(1)); time.sleep(.8)
    check('slot 1 previews stage 17', read(0x80096F59, 1) == 17, sid=read(0x80096F59, 1))
    save('03_stage_slot1_bag1_heat')
    tap('Right', .8); save('04_stage_slot2'); tap('Left', .8)
    tap('Cross', .25); save('05_stage_decided_shake'); time.sleep(.6)
    wait_state_not(13)
    check('VS commit: (0,0) vs (23,0)', (player(0), player(1)) == ((0, 0), (23, 0)), p=[player(0), player(1)])
    time.sleep(12)
    save('06_vs_loading')
    time.sleep(12)
    save('07_vs_match')
    check('packed 00 17', raw(PACKED, 2).hex() == '0017', packed=raw(PACKED, 2).hex())
    check('added stage track 24', rt(0x80052684, 1)[0] == 24, track=rt(0x80052684, 1)[0])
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
    choose(0); tap('R1', .5); tap('R1', .5); tap('R1', .5)   # P1: BAG1 Heat 04
    save('01_debug_p1_heat04')
    tap('Cross', .8); tap('Cross', .8)
    for _ in range(30):                                  # controller 1 now drives P2
        if cursor(1) == 0:
            break
        tap('Left', .3)
    tap('R1', .5); tap('R1', .5)                         # P2 (CPU): BAG1 Heat 03
    st = pkg_state()
    check('debug: P1 Heat 04, CPU Heat 03', st['variant'] == [3, 2] and st['family'] == [0, 0], state=st)
    save('02_debug_cpu_heat03')
    tap('Cross', .8); tap('Cross', 1.5)
    for _ in range(20):
        if read(SELECT) == 3:
            break
        time.sleep(.3)
    stage_slot(1); time.sleep(.8); save('03_debug_stage_slot1')
    tap('Cross', .3)
    wait_state_not(13)
    check('debug commit: (23,1) vs (23,0)', (player(0), player(1)) == ((23, 1), (23, 0)), p=[player(0), player(1)])
    time.sleep(25)
    save('04_debug_match')
    check('packed 37 17', raw(PACKED, 2).hex() == '3717', packed=raw(PACKED, 2).hex())
    check('added stage track 24', rt(0x80052684, 1)[0] == 24, track=rt(0x80052684, 1)[0])
    finish()


def start1p():
    """Cold boot, ONE PLAYER, BAG1 Heat 03 or 04 (argv[2]), up to the first campaign match's load
    (moves/heat1_moves.py --cpu 80 takes over from there)."""
    boot(speed=2); one_player(); time.sleep(1)
    choose(0); tap('R1', .5); tap('R1', .5)
    if len(sys.argv) > 2 and sys.argv[2] == '04':
        tap('R1', .5)
    check('variant', pkg_state()['variant'][0] in (2, 3), state=pkg_state())
    tap('Cross', 1.0); tap('Cross', 1.5)
    wait_state_not(13)
    check('commit id 23', player(0)[0] == 23, p=player(0))
    finish()


def startdebug():
    """Cold boot, DEBUG P1 CPU 80, Debug Stage Select: P1 BAG1 Heat 04 vs CPU BAG1 Heat 03 on stage 17.
    moves/heat1_moves.py --observe takes over from there."""
    debug()


globals()[MODE]()
