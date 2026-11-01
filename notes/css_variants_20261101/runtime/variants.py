"""Select-variant runtime checks on a cold-booted image (real pad input, no save states).

    python variants.py fixture1p    # fixture image: 1P switching, number timing, labels, counts, identity
    python variants.py fixture2p    # fixture image: VS, both players independent / same family
    python variants.py release1p    # candidate: 1P switching and a costume-2 campaign load
    python variants.py release2p    # candidate: VS both players, mirror, stage select, match load

Results: <mode>_results.json and screenshots next to this script.
"""
import json, os, struct, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
MODE = sys.argv[1]
if MODE.startswith('fixture'):
    os.environ['BAG2CE_CANDIDATE'] = str(ROOT / 'BAG2_build/tests/css_variants_fixture')
from css import *          # noqa  (drv: boot, tap, read, raw, rt, call, choose, shot ...)
import drv
import relayout as R

PKG = 0x800CB200
RESULTS = {'mode': MODE, 'image': str(drv.CUE), 'checks': []}


def check(name, ok, **info):
    RESULTS['checks'].append(dict(name=name, ok=bool(ok), **info))
    print(('PASS ' if ok else 'FAIL ') + name, info if info else '')


def pkg_state():
    hdr = rt(PKG, 24)
    magic, frame, label, fam, var, st = struct.unpack('<6I', hdr)
    s = rt(st, 20)
    return dict(magic=magic, screen=s[0], applied=s[1], family=list(s[2:4]), variant=list(s[4:6]),
                cursor=list(s[6:8]), shown=list(s[8:10]), confirmed=list(s[10:12]),
                switched=list(struct.unpack_from('<2I', s, 12)))


def counts():
    magic, frame, label, fam, var, st = struct.unpack('<6I', rt(PKG, 24))
    f = rt(fam, 48)
    return [f[2 * i + 1] for i in range(24)]


def player(side):
    return read(0x8005FB90 + 4 * side, 4, signed=True), read(0x8005FB58 + side, 1)


def save(name):
    p = snap(f'{MODE}_{name}')
    RESULTS.setdefault('shots', []).append(p.name)
    return p


def press(button, side=0, wait=.35):
    tap(button, wait, side)


def finish():
    (OUT / f'{MODE}_results.json').write_text(json.dumps(RESULTS, indent=1) + '\n')
    bad = [c['name'] for c in RESULTS['checks'] if not c['ok']]
    print('FAILED:' if bad else 'ALL PASS', bad)


def fixture1p():
    boot(speed=2); one_player()
    st = pkg_state()
    check('package loaded at select', st['magic'] == 0x53560000, state=st)
    c = counts()
    check('fixture counts Heat 5 / Strike 1 / Comet 3 / Kelly 4', (c[0], c[1], c[2], c[4]) == (5, 1, 3, 4), counts=c)
    time.sleep(1)
    save('01_heat_default')
    check('starts on variant 01', pkg_state()['variant'][0] == 0)
    call('set_speed', speed=1)
    press('R1', wait=.05)
    save('02_heat_02_number')
    s1 = pkg_state()
    check('R1 -> variant 02', s1['variant'][0] == 1, state=s1)
    time.sleep(.6)
    save('03_number_still_visible_0p7s')
    time.sleep(1.2)
    save('04_number_faded_1p9s')
    v1 = read(0x80058790)
    check('switch timestamp is a vblank count', 0 < v1 - s1['switched'][0] < 400, now=v1, switched=s1['switched'][0])
    call('set_speed', speed=2)
    press('R1')
    time.sleep(.2)
    save('05_heat_03_first_groove')
    check('R1 -> variant 03 (BAG1 identity)', pkg_state()['variant'][0] == 2)
    press('R1'); time.sleep(.2)
    save('06_heat_04_temp_art')
    check('R1 -> variant 04 (temp portrait)', pkg_state()['variant'][0] == 3, shown=pkg_state()['shown'])
    press('R1'); press('R1')
    check('R1 wraps 05 -> 01', pkg_state()['variant'][0] == 0)
    press('L1')
    check('L1 wraps 01 -> 05', pkg_state()['variant'][0] == 4)
    press('L1'); press('L1')
    check('L1 steps back 05 -> 03', pkg_state()['variant'][0] == 2)
    # single-variant family: no switching
    choose(1); press('R1'); press('L1')
    st = pkg_state()
    check('Strike (1 variant) ignores L1/R1', st['family'][0] == 1 and st['variant'][0] == 0, state=st)
    save('07_strike_single_variant_no_hint')
    choose(2)
    for _ in range(3):
        press('R1')
    check('Comet (3) wraps after three R1', pkg_state()['variant'][0] == 0)
    press('L1'); time.sleep(.2)
    save('08_comet_03_temp_art')
    check('Comet L1 -> 03', pkg_state()['variant'][0] == 2)
    choose(4)
    for k in range(4):
        press('R1')
    check('Kelly (4) wraps after four R1', pkg_state()['variant'][0] == 0)
    choose(18); time.sleep(.6)
    save('09_frida_first_groove')
    check('Frida family starts at 01', pkg_state()['variant'][0] == 0)
    # Back to Heat: the variant resets to 01 on a family change; pick 03 (Frida identity) and play.
    choose(0)
    check('family change resets to 01', pkg_state()['variant'][0] == 0)
    press('R1'); press('R1')
    press('Cross', wait=1.0)
    save('10_heat_03_command_mode')
    st = pkg_state()
    check('confirm stores the variant costume', raw(CURSOR, 0x20)[0x1C] == 2 and st['confirmed'][0] == 1, state=st)
    press('Cross', wait=.2)
    for _ in range(40):
        if pkg_state()['applied'] or read(STATE) != 13:
            break
        time.sleep(.1)
    pc = player(0)
    check('explicit identity committed: P1 id 0 costume 2 (Frida)', pc == (0, 2), p1=pc)
    for _ in range(60):
        if read(STATE) not in (13,):
            break
        time.sleep(.5)
    time.sleep(6)
    save('11_after_select_loading')
    packed = raw(PACKED, 2)
    check('loader sees packed 0x40 (Frida costume 2) for P1', packed[0] == 0x40, packed=packed.hex(),
          state=read(STATE))
    finish()


def fixture2p():
    boot(speed=2); two_player()
    time.sleep(1)
    press('R1', side=0); press('R1', side=0)                 # P1 Heat -> 03 (BAG1, FIRST GROOVE)
    press('R1', side=1)                                      # P2 Comet -> 02
    time.sleep(.1)
    save('01_vs_independent_variants')
    st = pkg_state()
    check('P1 and P2 variants independent', st['variant'] == [2, 1] and st['family'] == [0, 2], state=st)
    time.sleep(1.8)
    save('02_vs_numbers_faded_hints_remain')
    choose(0, side=1)                                         # P2 to Heat too
    press('L1', side=1)                                       # P2 Heat -> 05 (Hamm identity)
    time.sleep(.1)
    save('03_vs_same_family_different_variants')
    st = pkg_state()
    check('same family, different variants', st['family'] == [0, 0] and st['variant'] == [2, 4], state=st)
    finish()


def release1p():
    boot(speed=2); one_player()
    c = counts()
    check('release counts: 23 families with 2, reserved 0', c[:23] == [2] * 23 and c[23] == 0, counts=c)
    time.sleep(1)
    save('01_heat_default')
    call('set_speed', speed=1)
    press('R1', wait=.05)
    save('02_heat_02_number')
    time.sleep(1.9)
    save('03_heat_02_faded')
    call('set_speed', speed=2)
    st = pkg_state()
    check('R1 -> 02', st['variant'][0] == 1, state=st)
    for obj in (18, 19, 20, 21, 22):
        choose(obj); time.sleep(.5)
        save(f'04_bag1_{obj}_first_groove')
    choose(20); press('R1'); time.sleep(.3)
    save('05_pinky_02')
    choose(0); press('R1')
    press('Cross', wait=1.0); press('Cross', wait=.3)
    for _ in range(60):
        if read(STATE) != 13:
            break
        time.sleep(.2)
    check('Heat variant 02 committed as costume 1', player(0) == (0, 1), p1=player(0))
    time.sleep(8)
    save('06_campaign_loading')
    check('loader packed byte 0x20 (Heat costume 2)', raw(PACKED, 1)[0] == 0x20, packed=raw(PACKED, 2).hex())
    finish()


def release2p():
    boot(speed=2); two_player()
    time.sleep(1)
    choose(18, side=0); press('R1', side=0)                   # P1 Frida 02 (blue)
    choose(21, side=1)                                        # P2 Gas-O 01
    time.sleep(.1)
    save('01_vs_bag1_both_first_groove')
    st = pkg_state()
    check('VS: P1 Frida 02, P2 Gas-O 01', st['family'] == [18, 21] and st['variant'] == [1, 0], state=st)
    time.sleep(1.8)
    choose(4, side=0); choose(4, side=1); press('R1', side=1)
    time.sleep(.1)
    save('02_vs_same_family_kelly_01_02')
    st = pkg_state()
    check('VS: both Kelly, 01 and 02', st['family'] == [4, 4] and st['variant'] == [0, 1], state=st)
    press('Cross', side=0, wait=.8); press('Cross', side=0, wait=.5)
    press('Cross', side=1, wait=.8); press('Cross', side=1, wait=1.5)
    check('costumes from variants (P1 0, P2 1)', (raw(CURSOR, 0x20)[0x1C], raw(CURSOR + 0x20, 0x20)[0x1C]) == (0, 1))
    save('03_vs_stage_select')
    for _ in range(10):
        if read(SELECT) == 3:
            break
        time.sleep(.3)
    press('Cross', side=0, wait=.5)
    for _ in range(60):
        if read(STATE) != 13:
            break
        time.sleep(.2)
    check('VS commit: Kelly costume 0 vs Kelly costume 1', (player(0), player(1)) == ((4, 0), (4, 1)),
          p=[player(0), player(1)])
    time.sleep(8)
    save('04_vs_loading')
    check('loader packed bytes 04 24', raw(PACKED, 2).hex() == '0424', packed=raw(PACKED, 2).hex())
    finish()


globals()[MODE]()
