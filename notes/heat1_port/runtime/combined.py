"""Combined regression of the Codex/arrow changes on the image with Heat (BAG1): task DuckStation 2351.

    python combined.py options     # TWEAKS: Widescreen popup order/closed row, remap arrows; Vibration popup
    python combined.py hamm_vs     # VS on Hamm's stage (package end 801EC09C, above the VS stack limit)
    python combined.py pause_vs    # VS on BAG1 Heat's stage: score readouts, pause, Retry mid-song

Cold boots, real pad input, private card (nothing saved). Results and shots in ./combined.
"""
import json, os, sys, time
from pathlib import Path
HERE1 = Path(__file__).resolve().parent
ROOT1 = HERE1.parents[2]
os.environ['DUCKSTATION_MCP_URL'] = 'http://127.0.0.1:2351/mcp'
os.environ['BAG2CE_CANDIDATE'] = str(ROOT1 / 'BAG2_build/tests/heat1')
sys.path.insert(0, str(ROOT1 / 'notes/css_variants_20261101/runtime'))
from css import *  # noqa
import drv

OUT = HERE1 / 'combined'; OUT.mkdir(exist_ok=True)
MODE = sys.argv[1]
RES = {'mode': MODE, 'image': str(drv.CUE), 'checks': []}
FLAG = 0x800548CC + 0x91


def check(name, ok, **info):
    RES['checks'].append(dict(name=name, ok=bool(ok), **info))
    print(('PASS ' if ok else 'FAIL ') + name, info if info else '', flush=True)


def save(name):
    return shot(f'{MODE}_{name}', OUT)


def finish():
    (OUT / f'{MODE}_results.json').write_text(json.dumps(RES, indent=1, default=str) + '\n')
    print('FAILED' if any(not c['ok'] for c in RES['checks']) else 'ALL PASS')


def options():
    boot(speed=2)
    start = rt(FLAG, 1)[0]
    drv.options()
    drv.options_row(2)
    tap('Cross', .8); save('vibration_popup')
    tap('Cross', .8)                         # confirm the value already chosen: RAM only, nothing saved
    drv.options_row(3); tap('Cross', 1)
    save('tweaks_closed')
    drv.options_row(3)                       # WIDESCREEN
    save('widescreen_row_closed')
    tap('Cross', .8); save('widescreen_popup')
    tap('Cross', .8)
    check('confirming the shown value keeps the widescreen bit', rt(FLAG, 1)[0] == start, flag=hex(rt(FLAG, 1)[0]))
    drv.options_row(2); tap('Cross', 1.2)    # Controller Remap
    save('remap_player_row')
    tap('Down', .4); save('remap_other_row')
    tap('Triangle', 1)
    finish()


def ring_slot(slot, side=0):
    for _ in range(22):
        if read(0x80096F56, 1) == slot:
            return True
        tap('Right', .45, side)
    return False


def vs_to_stage():
    boot(speed=2); two_player(); time.sleep(1)
    choose(0, side=0)
    choose(0, side=1); tap('R1', .5, 1); tap('R1', .5, 1)
    tap('Cross', .8, 0); tap('Cross', .6, 0); tap('Cross', .8, 1); tap('Cross', 1.5, 1)
    for _ in range(20):
        if read(SELECT) == 3:
            break
        time.sleep(.3)
    time.sleep(1)


def alive(seconds=12):
    """The beat index advances and no exception vector is reached."""
    a = read(0x8005F7C0, 2)
    time.sleep(seconds)
    b = read(0x8005F7C0, 2)
    r = call('read_registers')
    return b > a, a, b, r['pc']


def hamm_vs():
    vs_to_stage()
    check('ring slot 14', ring_slot(14))
    check('preview stage 14 (Hamm)', read(0x80096F59, 1) == 14, sid=read(0x80096F59, 1))
    save('stage_preview')
    tap('Cross', .3)
    end = time.monotonic() + 45
    while time.monotonic() < end and read(STATE) == 13:
        time.sleep(.2)
    for _ in range(50):
        b = read(0x8005F7C0, 2)
        if 0 < b < 0x8000:
            break
        time.sleep(1)
    moving, a, b, pc = alive()
    check('match running on Hamm stage in VS', moving, beats=[a, b], pc=pc)
    save('match')
    finish()


def pause_vs():
    vs_to_stage()
    check('ring slot 1', ring_slot(1))
    tap('Cross', .3)
    end = time.monotonic() + 45
    while time.monotonic() < end and read(STATE) == 13:
        time.sleep(.2)
    for _ in range(60):
        b = read(0x8005F7C0, 2)
        if 20 < b < 0x8000:
            break
        time.sleep(1)
    moving, a, b, pc = alive(6)
    check('match running', moving, beats=[a, b], pc=pc)
    save('match')
    tap('Start', 1.2); save('pause')
    tap('Up', .4); save('pause_row')
    tap('Cross', 3)                          # first row: Retry
    save('after_retry_3s')
    for _ in range(60):
        b = read(0x8005F7C0, 2)
        if 8 < b < 0x8000:
            break
        time.sleep(1)
    moving, a, b, pc = alive(8)
    check('match running after Retry', moving, beats=[a, b], pc=pc)
    save('after_retry')
    finish()


globals()[MODE]()
