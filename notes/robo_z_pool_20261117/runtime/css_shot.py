"""Select-screen shots of Robo-Z (1G) beside Robo-Z Gold (NEW CE test driver, 2026-11-17).

    set FIX_IMAGE=<BAG2_build/tests folder>; python css_shot.py 1p|vs <tag>
"""
import os, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent; ROOT = HERE.parents[2]
os.environ.setdefault('DUCKSTATION_MCP_URL', 'http://127.0.0.1:2421/mcp')
os.environ['BAG2CE_CANDIDATE'] = str(ROOT / 'BAG2_build/tests' / os.environ.get('FIX_IMAGE', 'base-robopool-20261117'))
sys.path.insert(0, str(ROOT / 'notes/css_variants_20261101/runtime'))
sys.path.insert(0, str(ROOT / 'notes/gaso_port/runtime'))
from css import *
import drv
MINE = Path(__file__).resolve().parent   # css's star import replaces HERE
SH = MINE / 'shots'; SH.mkdir(exist_ok=True)
mode, tag = sys.argv[1], sys.argv[2]
boot(speed=2)
if mode == 'vs':
    two_player(); time.sleep(1)
    choose(11, side=0); tap('R1', .5, 0); tap('R1', .5, 0); choose(11, side=1)
else:
    one_player(); time.sleep(1); choose(11, side=0); tap('R1', .5, 0); tap('R1', .5, 0)
time.sleep(.8)
drv.call('set_speed', speed=1)
time.sleep(.5)
print(drv.shot(f'css_{mode}_{tag}', SH))
