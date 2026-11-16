import os, sys, time
os.environ['DUCKSTATION_MCP_URL'] = 'http://127.0.0.1:2412/mcp'
os.environ['BAG2CE_CANDIDATE'] = r'C:\workspace\robo-giant-20261114\BAG2_build\tests\robo_giant'
sys.path.insert(0, r'C:\workspace\robo-giant-20261114\notes\css_variants_20261101\runtime')
from css import *
import drv
from pathlib import Path
OUT = Path(__file__).resolve().parent / 'shots' / 'crop_probe'; OUT.mkdir(parents=True, exist_ok=True)
boot(speed=2); two_player(); time.sleep(1)
choose(11, side=0); tap('R1', .5, 0); tap('R1', .5, 0)
choose(11, side=1)
for h, w in ((25, 164), (24, 164), (23, 164), (22, 164)):
    drv.call('write_memory', address=hex(0x800CC9F0), data=bytes([h, w, h, w]).hex())
    time.sleep(.8)
    shot(f'crop_{h}_{w}', OUT)
print('done')
