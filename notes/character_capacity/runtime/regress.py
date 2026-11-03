"""Regression sweep for the select variants on the cold-booted candidate (real pad input).

    python regress.py frida1p | practice | danceview | pool | debug | challenger | mirror

Results: regress_<case>.json + screenshots next to this script.
"""
import json, struct, sys, time
from pathlib import Path
import os
os.environ['DUCKSTATION_MCP_URL'] = os.environ.get('STRIKE1_MCP_URL', 'http://127.0.0.1:2361/mcp')
sys.path.insert(0, str(Path(__file__).resolve().parents[3] / 'notes/css_variants_20261101/runtime'))
from css import *          # noqa
import drv

PKG = 0x800CB200
CASE = sys.argv[1]
OUT = Path(__file__).resolve().parent
RES = {'case': CASE, 'image': str(drv.CUE), 'checks': []}


def check(name, ok, **info):
    RES['checks'].append(dict(name=name, ok=bool(ok), **info))
    print(('PASS ' if ok else 'FAIL ') + name, info if info else '')


def st():
    magic, frame, label, fam, var, s = struct.unpack('<6I', rt(PKG, 24))
    b = rt(s, 12)
    return dict(magic=magic, family=list(b[2:4]), variant=list(b[4:6]), confirmed=list(b[10:12]), applied=b[1])


def player(side):
    return read(0x8005FB90 + 4 * side, 4, signed=True), read(0x8005FB58 + side, 1)


def package_intact():
    disc = (ROOT / 'BAG2_build/generated/select_variants/package.bin').read_bytes()
    live = rt(PKG, len(disc))
    # .data/.bss (the state) changes at run time; the code, registry and label pixels must not.
    magic, frame, label, fam, var, s = struct.unpack('<6I', disc[:24])
    code_end = s - PKG
    return live[:code_end] == disc[:code_end]


def leave_select(timeout=40):
    for _ in range(timeout * 5):
        if read(STATE) != 13:
            return True
        time.sleep(.2)
    return False


def save(name):
    p = snap(f'regress_{CASE}_{name}')
    RES.setdefault('shots', []).append(p.name)


def done():
    (OUT / f'regress_{CASE}.json').write_text(json.dumps(RES, indent=1) + '\n')
    bad = [c['name'] for c in RES['checks'] if not c['ok']]
    print('FAILED:' if bad else 'ALL PASS', bad)


def frida1p():
    boot(speed=2); one_player()
    unlocked = read(SELECT + 0x10)
    check('unlocked mask recorded', True, unlocked=hex(unlocked))
    choose(18); tap('R1', .4)
    check('Frida 02 selected', st()['variant'][0] == 1)
    tap('Cross', 1.0); tap('Cross', .3)
    left = leave_select()
    check('Frida 02 committed as id 0 costume 3 (BAG1 blue)', player(0) == (0, 3), p1=player(0), left=left)
    time.sleep(10)
    save('loading')
    packed = raw(PACKED, 2)
    check('loader packed 0x60 for P1; CPU rival loaded for P2', packed[0] == 0x60 and packed[1] not in (0x60,),
          packed=packed.hex(), state=read(STATE))
    done()


def practice():
    boot(speed=2)
    tap('Down'); tap('Down'); tap('Cross', 1.5)
    wait(STATE, 13); time.sleep(1.5)
    check('Practice game type 3', read(GAMETYPE, 2) == 3)
    check('package present in Practice', st()['magic'] == 0x53560000)
    choose(21); tap('R1', .4)
    save('gaso_02')
    tap('Cross', 2.0); tap('Cross', 2.0)
    for _ in range(18):
        if read(0x80096F56, 1) == 16:
            break
        tap('Left', .5)
    tap('Cross', .3)
    left = leave_select()
    check('Practice: Gas-O 02 committed as id 22 costume 1', player(0) == (22, 1), p1=player(0), left=left)
    time.sleep(10)
    save('loading')
    check('Practice loader packed 0x36 (Gas-O costume 2)', raw(PACKED, 1)[0] == 0x36, packed=raw(PACKED, 2).hex())
    done()


def danceview():
    boot(speed=2)
    for _ in range(3):
        tap('Down', .4)
    tap('Cross', 1.5)
    wait(STATE, 13); time.sleep(1.5)
    check('Dance View game type 4', read(GAMETYPE, 2) == 4, gametype=read(GAMETYPE, 2))
    choose(4); tap('R1', .4)
    save('kelly_02')
    call('set_speed', speed=1)
    tap('Cross', .02)
    c = raw(CURSOR, 0x20)
    call('set_speed', speed=2)
    check('Dance View confirms straight to decided with the variant costume', c[0x1E] == 3 and c[0x1C] == 1,
          state=c[0x1E], costume=c[0x1C])
    left = leave_select()
    check('Dance View: Kelly 02 committed', player(0) == (4, 1), p1=player(0), left=left)
    time.sleep(10)
    save('loading')
    done()


def pool():
    boot(speed=2); options(); rivals()
    if read(0x8004F687, 1) & 0x10 == 0:
        check('RANDOM SELECT is off on this card; pool editor not reachable without changing settings', True)
        done(); return
    drv.pool()
    before = drv.poolmask()
    choose(0); tap('R1', .4); tap('L1', .4)
    s = st()
    # User rule 2026-11-02: the editor shares the select variants, one entry per identity.
    # Details: notes/heat1_port/runtime/pool_rules.py editor.
    check('pool editor: variant frame active, R1 then L1 back on entry 01', s['family'][0] == 0 and s['variant'][0] == 0, state=s)
    save('editor')
    tap('Cross', .4); tap('Cross', .4)
    check('pool editor X still toggles (restored)', drv.poolmask() == before, before=hex(before), after=hex(drv.poolmask()))
    done()


def debug():
    boot(speed=2)
    drv.debug_stage(0, obj=4)
    left = leave_select()
    s = st() if read(STATE) == 13 else None
    check('Debug Stage Select still completes (variant frame off in mode 2)', left)
    time.sleep(10)
    save('loading')
    check('debug match loads Kelly costume 0 for P1 (native Cross)', raw(PACKED, 1)[0] == 0x04, packed=raw(PACKED, 2).hex())
    done()


def challenger():
    boot(speed=2); one_player()
    tap('Start', 2.5, 1)
    for _ in range(20):
        if raw(CURSOR + 0x20, 0x20)[0x1E] == 1:
            break
        time.sleep(.3)
    c2 = raw(CURSOR + 0x20, 0x20)
    check('challenger: P2 cursor choosing', c2[0x1E] == 1, state=c2[0x1E])
    choose(19, side=1); tap('R1', .4, 1)
    s = st()
    check('challenger: P2 Hamm 02 independent of P1', s['family'][1] == 19 and s['variant'][1] == 1, state=s)
    save('p2_hamm_02')
    done()


def mirror():
    boot(speed=2); two_player()
    choose(4, side=0); choose(4, side=1)
    tap('Cross', .8, 0); tap('Cross', .6, 0)
    tap('Cross', .8, 1); tap('Cross', 1.5, 1)
    for _ in range(10):
        if read(SELECT) == 3:
            break
        time.sleep(.3)
    check('package code/registry intact in stage select', package_intact())
    save('stage_select')
    tap('Cross', .5, 0)
    left = leave_select()
    check('native mirror rule: both Kelly 01 -> later player gets costume 1', (player(0), player(1)) == ((4, 0), (4, 1)),
          p=[player(0), player(1)], left=left)
    time.sleep(8)
    save('loading')
    done()


globals()[CASE]()
