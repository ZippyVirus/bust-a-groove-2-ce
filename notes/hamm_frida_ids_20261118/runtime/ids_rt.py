"""Frida id 19 / Hamm id 20 runtime checks (NEW CE test driver, 2026-11-18; tools/frida_hamm_ids.py).

Cold boots of the isolated test image, own DuckStation (MCP 2421, private card copy), real pad input for menus,
no save states, no RAM writes. Each case reads the packed bytes (8008A318, costume << 5 | id), both actors'
id/costume (+4/+6), Hamm's prop objects (80060E20, model loader prop class), the stage's per-frame call
(80052F44: Frida's stage 801DB214) and the XA track, and shoots the VS/loading screen and the match.

    set FIX_IMAGE=hamm-frida-ids-20261118; python ids_rt.py [case ...]
"""
import json, os, struct, sys, time
from pathlib import Path
MINE = Path(__file__).resolve().parent
ROOT = MINE.parents[2]
os.environ.setdefault('DUCKSTATION_MCP_URL', 'http://127.0.0.1:2421/mcp')
os.environ['BAG2CE_CANDIDATE'] = str(ROOT / 'BAG2_build/tests' / os.environ.get('FIX_IMAGE', 'hamm-frida-ids-20261118'))
sys.path.insert(0, str(ROOT / 'notes/css_variants_20261101/runtime'))
from css import *            # noqa: F401,F403   (replaces HERE)
import drv
import port_registry as P
SH = MINE / 'shots'; SH.mkdir(exist_ok=True)
OUT = MINE / 'ids_rt.json'
RESULTS = json.loads(OUT.read_text()) if OUT.exists() else {}
FRIDA, HAMM, HEAT, COMET = 18, 19, 0, 2           # select objects
RING = P.STAGE_RING


def actors():
    out = []
    for a in (0x80060E30, 0x80060E38):
        p = read(a, 4)
        if 0x80000000 <= p < 0x80200000:
            b = drv.rt(p, 8)
            out.append(dict(id=b[4], costume=b[6]))
        else:
            out.append(None)
    return out


def facts(tag):
    f = dict(packed=[hex(b) for b in raw(PACKED, 2)], actors=actors(),
             prop=[hex(read(0x80060E20, 4)), hex(read(0x80060E28, 4))],
             stage_call=hex(read(0x80052F44, 4)), state=read(STATE), game_type=read(GAMETYPE, 2))
    print(tag, f, flush=True)
    return f


def pick(side, obj, presses=0, cross2=True):
    choose(obj, side=side)
    for _ in range(presses):
        tap('R1', .5, side)
    tap('Cross', 1.0, side)
    if cross2:
        tap('Cross', 1.0, side)               # command mode (NORMAL)


def wait_match(seconds=90):
    end = time.monotonic() + seconds
    while not (read(STATE) in (15, 19) and read(0x8005E7B8) == 1):
        if time.monotonic() > end:
            raise RuntimeError('match did not start')
        time.sleep(.25)


def shots(name, n=3, gap=.6):
    out = []
    for k in range(n):
        time.sleep(gap)
        out.append(drv.shot(f'{name}_{k}', SH).name)
    return out


def vs(name, p1, p2, stage_slot=None):
    boot(speed=2)
    two_player()
    pick(0, *p1)
    pick(1, *p2)
    for _ in range(20):
        if read(SELECT) == 3:
            break
        time.sleep(.3)
    time.sleep(1.5)
    if stage_slot is not None:
        for _ in range(26):
            if read(0x80096F56, 1) == stage_slot:
                break
            tap('Right', .35)
    for _ in range(10):
        tap('Cross', .6)
        if read(SELECT) != 3 or read(STATE) != 13:
            break
    drv.call('set_speed', speed=1)
    loading = shots(f'{name}_vs', 3, .5)
    f0 = facts(name + ' loading')
    drv.call('set_speed', speed=2)
    wait_match()
    drv.call('set_speed', speed=1)
    time.sleep(4)
    f1 = facts(name + ' match')
    return dict(loading=f0, match=f1, shots=loading + shots(f'{name}_match', 2, 1.5))


def debug(name, stage, obj=HEAT):
    boot(speed=2)
    drv.debug_stage(RING.index(stage), obj=obj)
    drv.call('set_speed', speed=1)
    loading = shots(f'{name}_load', 2, .8)
    drv.call('set_speed', speed=2)
    wait_match()
    drv.call('set_speed', speed=1)
    time.sleep(4)
    return dict(match=facts(name), shots=loading + shots(f'{name}_match', 2, 1.5))


def debug_rival(name, rival, stage, obj=HEAT):
    """Options > DEBUG > STAGE SELECT with a chosen CPU rival cell (the rival's route value is its commit id)."""
    boot(speed=2)
    drv.options()
    for _ in range(4):
        tap('Down', .15)
    tap('Cross', .8)
    drv.options_row(0)
    tap('Cross', 1); wait(STATE, 13); time.sleep(1)
    choose(obj); tap('Cross', 1.2); tap('Cross', 1.2)       # P1 decided, NORMAL
    time.sleep(1)
    # the debug picker's rival is the 2P cursor; try controller 1, then controller 2
    for slot in (0, 1):
        real_cursor = drv.cursor
        drv.cursor = lambda side=0: real_cursor(1)
        real_tap = drv.tap
        try:
            globals()['tap'] = drv.tap = lambda b, w=.5, s=0: real_tap(b, w, slot)
            drv.choose.__globals__['tap'] = drv.tap
            drv.choose.__globals__['cursor'] = drv.cursor
            try:
                drv.choose(rival)
                break
            except RuntimeError:
                continue
        finally:
            drv.cursor = real_cursor; drv.tap = real_tap
            drv.choose.__globals__['tap'] = real_tap; drv.choose.__globals__['cursor'] = real_cursor
            globals()['tap'] = real_tap
    print('rival cursor', drv.cursor(1), 'slot', slot, flush=True)
    for _ in range(10):
        if read(SELECT) == 3:
            break
        tap('Cross', .8, slot)
    for _ in range(26):
        if read(0x80096F56, 1) == RING.index(stage):
            break
        tap('Right', .35)
    tap('Cross', .3)
    drv.call('set_speed', speed=2)
    wait_match()
    drv.call('set_speed', speed=1)
    time.sleep(4)
    return dict(match=facts(name), route0=list(raw(0x800526AC, 1)), shots=shots(f'{name}_match', 2, 1.5))


def dance_view(name, obj, presses=0):
    """Title > DANCE VIEW (4th row), pick obj; the Dance View loads the character's stage and song."""
    boot(speed=2)
    for _ in range(3):
        tap('Down', .4)
    tap('Cross', 1.5)
    wait(STATE, 13); time.sleep(1.5)
    choose(obj)
    for _ in range(presses):
        tap('R1', .4)
    tap('Cross', 1.0)
    end = time.monotonic() + 90
    while read(STATE) == 13 and time.monotonic() < end:
        time.sleep(.5)
    time.sleep(20)
    drv.call('set_speed', speed=1)
    f = facts(name)
    f['xa_track_route'] = read(0x80052684, 1)            # g_AddedStageTrack
    return dict(view=f, shots=shots(f'{name}_view', 3, 2))


def one_player_case(name, obj):
    boot(speed=2)
    one_player()
    pick(0, obj)
    drv.call('set_speed', speed=2)
    wait_match(150)
    drv.call('set_speed', speed=1)
    time.sleep(4)
    return dict(match=facts(name), route_row=list(raw(0x800526AC + read(0x8005FB50, 1) * 17, 17)),
                shots=shots(f'{name}_match', 2, 1.5))


CASES = {
    'vs_frida_hamm': lambda: vs('vs_frida_hamm', (FRIDA,), (HAMM,)),
    'vs_hamm_frida_alt': lambda: vs('vs_hamm_frida_alt', (HAMM, 1), (FRIDA, 1)),
    'vs_heat_frida': lambda: vs('vs_heat_frida', (HEAT,), (FRIDA,)),
    'vs_heat_hamm': lambda: vs('vs_heat_hamm', (HEAT,), (HAMM,)),
    'vs_frida_frida': lambda: vs('vs_frida_frida', (FRIDA,), (FRIDA,)),
    'vs_hamm_hamm': lambda: vs('vs_hamm_hamm', (HAMM,), (HAMM,)),
    'debug_frida_stage': lambda: debug('debug_frida_stage', 13),
    'debug_hamm_stage': lambda: debug('debug_hamm_stage', 14),
    'debug_frida_p1_v_hamm': lambda: debug('debug_frida_p1_v_hamm', 14, FRIDA),
    'cpu_frida': lambda: debug_rival('cpu_frida', FRIDA, 13),
    'cpu_hamm': lambda: debug_rival('cpu_hamm', HAMM, 14),
    'cpu_hamm_v_hamm': lambda: debug_rival('cpu_hamm_v_hamm', HAMM, 14, HAMM),
    'dance_view_frida': lambda: dance_view('dance_view_frida', FRIDA),
    'dance_view_hamm': lambda: dance_view('dance_view_hamm', HAMM),
    'one_player_frida': lambda: one_player_case('one_player_frida', FRIDA),
    'one_player_hamm': lambda: one_player_case('one_player_hamm', HAMM),
}

for n in sys.argv[1:] or CASES:
    try:
        RESULTS[n] = CASES[n]()
    except Exception as e:                    # keep the other cases' results
        RESULTS[n] = dict(error=repr(e), facts=facts(n + ' error'))
        drv.shot(f'{n}_error', SH)
    OUT.write_text(json.dumps(RESULTS, indent=1))
print(json.dumps({k: RESULTS[k] for k in (sys.argv[1:] or CASES)}, indent=1))
