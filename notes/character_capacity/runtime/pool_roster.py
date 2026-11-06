"""Character Pool variants and Strike (BAG1) as a rival on the running game, task DuckStation 2353.

    python pool_rules.py editor    # L1/R1 entries, X toggling each identity, a costume-only family, exit
    python pool_rules.py rival     # pool = only BAG1 Strike: he is the campaign rival, on his stage
    python pool_rules.py repeat    # pool with BAG2 and BAG1 Strike, Repeat Rivals off: never on one path

Cold boots, real pad input. Stated RAM writes (never saved): RANDOM SELECT on, and the pool itself in
`rival` and `repeat`, written with the same codec as select_pool.c pool_store. Results in ./pool.
"""
import json, os, struct, sys, time
from pathlib import Path
HERE1 = Path(__file__).resolve().parent
ROOT1 = HERE1.parents[2]
os.environ['DUCKSTATION_MCP_URL'] = 'http://127.0.0.1:2361/mcp'
os.environ['BAG2CE_CANDIDATE'] = os.environ.get('BAG2CE_CANDIDATE') or str(ROOT1 / 'BAG2_build/tests/strike1')
sys.path.insert(0, str(ROOT1 / 'notes/css_variants_20261101/runtime'))
from css import *  # noqa
import drv

MODE = sys.argv[1]
OUT = HERE1 / 'pool'; OUT.mkdir(exist_ok=True)
RES = {'mode': MODE, 'image': str(drv.CUE), 'checks': []}
SAVE = 0x800548CC
PKG = 0x800CB200
DEFAULT = 0x7BF
PATHS = [[n for n in range(17) if p >> n & 1] for p in (0x000FF, 0x01C1F, 0x01F07, 0x1E307)]
BOSSES = {7, 12, 15, 16}


def check(name, ok, **info):
    RES['checks'].append(dict(name=name, ok=bool(ok), **info))
    print(('PASS ' if ok else 'FAIL ') + name, info if info else '', flush=True)


def finish():
    (OUT / f'{MODE}_results.json').write_text(json.dumps(RES, indent=1, default=str) + '\n')
    print('FAILED' if any(not c['ok'] for c in RES['checks']) else 'ALL PASS')


def package():
    magic, frame, label, fam, var, st = struct.unpack('<6I', rt(PKG, 24))
    s = rt(st, 20)
    return dict(family=s[2], variant=s[4], magic=hex(magic))


def save(n):
    return rt(SAVE + n, 1)[0]


def load_pool():
    """select_pool.c pool_load, from the live save block."""
    raw = save(0x45) | save(0x46) << 8 | (save(0x47) & 0xC0) << 10
    v = save(0x91)
    pool = (raw & ~(1 << 6)) | ((raw & (1 << 6)) << 12)
    if v & 3 == 3:
        pool |= (v & 0x20) << 20 | (v & 12) << 17 | (v & 16) << 18 | (v & 0x40) << 15
    else:
        pool &= ~(1 << 11)
    if v & 3 == 3:
        pool |= (save(0x3A) & 0x3F) << 26
    pool ^= DEFAULT
    return (pool & ~(1 << 6 | 1 << 11)) | (pool >> 11 & 1) << 24


def store_pool(pool):
    """select_pool.c pool_store, into the live save block (RAM only)."""
    raw = pool ^ DEFAULT
    v = save(0x91)
    raw = (raw & ~(1 << 6 | 1 << 11)) | (pool >> 12 & (1 << 6)) | (pool >> 24 & 1) << 11
    wr = lambda n, b: call('write_memory', address=hex(SAVE + n), data=bytes([b]).hex())
    wr(0x45, raw & 255)
    wr(0x46, raw >> 8 & 255)
    wr(0x47, (save(0x47) & 0x3F) | (raw >> 10 & 0xC0))
    wr(0x3A, pool >> 26 & 0x3F)      # entries 2..7, select_pool.c POOL_ENTRY_SAVE
    wr(0x91, (v & 0x80) | 3 | (pool >> 17 & 12) | (pool >> 18 & 16) | (pool >> 20 & 0x20) | (pool >> 15 & 0x40))


def tweak(on, off=0):
    b = save(0x47)
    call('write_memory', address=hex(SAVE + 0x47), data=bytes([(b | on) & ~off]).hex())


def editor():
    boot(speed=2); drv.options(); call('set_speed', speed=1)
    tweak(0x10)
    drv.rivals(); drv.pool()
    start = load_pool()
    check('editor open, package present', package()['magic'] == '0x53560000')
    choose(1); time.sleep(.5)
    check('Strike: entry 1 is his BAG2 self', package()['variant'] == 0, st=package())
    shot('editor_strike_bag2', OUT)
    before = load_pool()
    tap('Cross', .5)
    check('X on the BAG2 entry toggles only object 1', load_pool() ^ before == 2, pool=hex(load_pool()))
    tap('Cross', .5)
    check('toggled back', load_pool() == before)
    call('press_button', button='R1', slot=0, duration_frames=3); time.sleep(.05)
    timer = rt(0x80096EFC + 0x18, 1)[0]
    time.sleep(.2); call('release_button', button='R1', slot=0); time.sleep(.4)
    check('R1 restarts the panel transition', timer < 9 or rt(0x80096EFC + 0x18, 1)[0] > timer, timer=timer)
    check('R1 goes to the 1st Groove entry, skipping the alt costume', package()['variant'] == 2, st=package())
    shot('editor_strike_bag1', OUT)
    tap('Cross', .5)
    check('X on the 1st Groove entry toggles only bit 25', load_pool() ^ before == 1 << 25, pool=hex(load_pool()))
    shot('editor_strike_bag1_toggled', OUT)
    tap('R1', .5)
    check('R1 wraps to the BAG2 entry', package()['variant'] == 0, st=package())
    tap('L1', .5)
    check('L1 wraps back to the 1st Groove entry', package()['variant'] == 2, st=package())
    choose(18); time.sleep(.3)
    tap('R1', .5)
    check('Frida has one entry: L1/R1 do nothing', package()['variant'] == 0, st=package())
    shot('editor_frida', OUT)
    choose(4); tap('R1', .5)
    check('Kelly has one entry', package()['variant'] == 0, st=package())
    choose(1); tap('L1', .5); tap('Cross', .5)
    check('entry removed again', load_pool() == before, pool=hex(load_pool()), start=hex(start))
    tap('Triangle', 1)
    for _ in range(30):
        if read(STATE) != 13:
            break
        time.sleep(.3)
    check('Triangle leaves the editor', read(STATE) != 13, state=read(STATE))
    finish()


def row():
    index = read(0x8005FB50, 1)
    return list(raw(0x800526AC + index * 17, 17)), index


def to_campaign(pool, repeat, obj):
    boot(speed=2)
    tweak(0x10 | (0x20 if repeat else 0), 0 if repeat else 0x20)
    store_pool(pool)
    check('pool written', load_pool() == pool, pool=hex(load_pool()))
    one_player(); time.sleep(1)


def rosterrival():
    """Pool = only the throwaway entry 2 (bit 26, tools/capacity_fixture.json): id 32 is the campaign rival, chosen by the
    ordinary pool path, on the stage in his record."""
    to_campaign(1 << 26, False, 8)
    r, index = row()
    others = [v for n, v in enumerate(r) if n not in BOSSES]
    check('route rewritten to value 32', set(others) == {32}, row=r, route=index)
    choose(8); tap('Cross', 1.0); tap('Cross', 1.5)
    for _ in range(100):
        if read(STATE) != 13:
            break
        time.sleep(.3)
    time.sleep(7)
    for _ in range(60):
        if read(STATE) == 15 and read(0x8005F7C0, 2, signed=True) > 8:
            break
        time.sleep(1)
    check('rival is the slot', read(0x8005FB90 + 4, 4, signed=True) == 26, p=read(0x8005FB94, 4, signed=True))
    check('his stage: added-stage track 25', rt(0x80052684, 1)[0] == 25, track=rt(0x80052684, 1)[0])
    check('loader packed P2 byte', raw(PACKED, 2)[1] & 0x1F == 26, packed=raw(PACKED, 2).hex())
    a = read(0x8005F7C0, 2, signed=True); time.sleep(8)
    b = read(0x8005F7C0, 2, signed=True)
    check('match running', b > a, beats=[a, b])
    shot('rosterrival_match', OUT)
    finish()


def rival():
    to_campaign(1 << 25, False, 8)
    r, index = row()
    others = [v for n, v in enumerate(r) if n not in BOSSES]
    check('route rewritten to value 24', set(others) == {24}, row=r, route=index)
    choose(8); tap('Cross', 1.0); tap('Cross', 1.5)
    for _ in range(100):
        if read(STATE) != 13:
            break
        time.sleep(.3)
    shot('rival_map', OUT)
    time.sleep(7)
    shot('rival_loading', OUT)
    for _ in range(60):
        if read(STATE) == 15 and read(0x8005F7C0, 2, signed=True) > 8:
            break
        time.sleep(1)
    check('rival is BAG1 Strike', read(0x8005FB90 + 4, 4, signed=True) == 24, p=read(0x8005FB94, 4, signed=True))
    check('his stage: added-stage track 17', rt(0x80052684, 1)[0] == 17, track=rt(0x80052684, 1)[0])
    check('loader packed P2 byte', raw(PACKED, 2)[1] & 0x1F == 0x18, packed=raw(PACKED, 2).hex())
    a = read(0x8005F7C0, 2, signed=True); time.sleep(8)
    b = read(0x8005F7C0, 2, signed=True)
    check('match running', b > a, beats=[a, b])
    shot('rival_match', OUT)
    finish()


def repeat():
    pool = 1 | 1 << 25 | 1 << 1 | 1 << 2 | 1 << 3 | 1 << 8 | 1 << 9
    clash = 0; both = 0
    for run in range(3):
        to_campaign(pool, False, 8)
        r, index = row()
        for nodes in PATHS:
            picks = {r[n] for n in nodes if n not in BOSSES}
            clash += 1 in picks and 24 in picks
        both += 24 in r
        print(r, flush=True)
    check('Repeat Rivals off: BAG2 and BAG1 Strike never share a path', clash == 0, clash=clash, runs_with_bag1=both)
    finish()


globals()[MODE]()
