"""VS loading screen per pairing (NEW CE test driver, 2026-11-17; tools/vs_presentation.py).

Cold boot, VS mode by real pad input on both controllers, own DuckStation (port 2421). Each case picks P1 and P2
(select object + R1 variant presses), confirms a stage, and shoots the VS loading screen.

    set FIX_IMAGE=robo-z-pool-20261117; python vs_rt.py [case ...]
"""
import json, os, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent; ROOT = HERE.parents[2]
os.environ.setdefault('DUCKSTATION_MCP_URL', 'http://127.0.0.1:2421/mcp')
os.environ['BAG2CE_CANDIDATE'] = str(ROOT / 'BAG2_build/tests' / os.environ.get('FIX_IMAGE', 'robo-z-pool-20261117'))
sys.path.insert(0, str(ROOT / 'notes/css_variants_20261101/runtime'))
from css import *            # noqa: F401,F403
import drv
MINE = Path(__file__).resolve().parent   # css's star import replaces HERE
SH = MINE / 'shots'; SH.mkdir(exist_ok=True)
PACKED = 0x8008A318
CASES = {
    'heat1_v_comet': ((0, 2), (2, 0), 'US screen, BAG2 Heat portrait | Comet'),
    'robo1_v_kelly1': ((11, 2), (4, 2), 'US screen, Robo-Z Gold portrait | Kelly portrait (both roster slots)'),
    'bdog_v_hiro1': ((22, 0), (8, 2), 'name-only (Burger Dog stays JP-style)'),
    'gaso_v_strike1': ((21, 0), (1, 2), 'name-only (Gas-O)'),
    'strike1_v_shorty1': ((1, 2), (5, 2), 'US screen, Strike | Shorty portraits'),
}


def pick(side, obj, presses):
    choose(obj, side=side)
    for _ in range(presses):
        tap('R1', .5, side)
    tap('Cross', 1.0, side)
    tap('Cross', 1.0, side)                  # command mode (NORMAL)


def run(name):
    (p1, p2, want) = CASES[name]
    boot(speed=2)
    two_player()
    pick(0, *p1)
    pick(1, *p2)
    for _ in range(20):                      # stage select (P1), then the VS loading screen
        if read(SELECT) == 3:
            break
        time.sleep(.3)
    time.sleep(1.5)
    for _ in range(10):                      # confirm the stage until the select screen exits
        tap('Cross', .6)
        if read(SELECT) != 3 or read(STATE) != 13:
            break
    drv.call('set_speed', speed=1)
    shots = []
    for k in range(8):
        time.sleep(.5)
        shots.append(drv.shot(f'vs_{name}_{k}', SH).name)
    packed = list(raw(PACKED, 2))
    return dict(case=name, expect=want, packed=[hex(b) for b in packed], shots=shots)


out = [run(n) for n in (sys.argv[1:] or CASES)]
print(json.dumps(out, indent=1))
(MINE / 'vs_rt.json').write_text(json.dumps(out, indent=1))
