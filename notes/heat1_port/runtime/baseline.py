"""Baseline on the current candidate (before the Heat port): which select cells show FIRST GROOVE."""
import os, sys, time, json
from pathlib import Path
os.environ['DUCKSTATION_MCP_URL'] = 'http://127.0.0.1:2351/mcp'
HERE1 = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE1.parents[1]/'css_variants_20261101/runtime'))
from css import *  # noqa
out = HERE1/'baseline'; out.mkdir(exist_ok=True)
boot(); one_player(); time.sleep(2)
for obj in (0, 18, 19, 20, 21, 22, 8):
    choose(obj); time.sleep(1.0); shot(f'1p_obj{obj}', out)
choose(0); tap('R1', 1.0); shot('1p_obj0_r1', out)
print(json.dumps(call('get_status', detail='full'))[:400])
