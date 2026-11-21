"""Dance View stall sampler (NEW CE test helper, 2026-11-18): pick obj in Dance View, then sample pc/ra and key
globals every second.   python dv_pc.py <obj>"""
import os, sys, time
from pathlib import Path
MINE = Path(__file__).resolve().parent; ROOT = MINE.parents[2]
os.environ.setdefault('DUCKSTATION_MCP_URL', 'http://127.0.0.1:2421/mcp')
os.environ['BAG2CE_CANDIDATE'] = str(ROOT / 'BAG2_build/tests' / os.environ.get('FIX_IMAGE', 'hamm-frida-ids-20261118'))
sys.path.insert(0, str(ROOT / 'notes/css_variants_20261101/runtime'))
from css import *  # noqa
import drv
boot(speed=2)
for _ in range(3):
    tap('Down', .4)
tap('Cross', 1.5); wait(STATE, 13); time.sleep(1.5)
choose(int(sys.argv[1])); tap('Cross', .3)
for k in range(25):
    time.sleep(1)
    call('pause'); r = call('read_registers'); call('continue')
    print(k, r['pc'], r.get('ra'), 'state', read(STATE), 'sub', read(0x8005E7B8), 'stage', read(0x8005FB56, 2),
          'packed', list(raw(0x8008A318, 2)), flush=True)
