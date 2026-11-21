"""Dance View VAB loads (NEW CE test helper, 2026-11-18): log every call of the bank loader 8002CBE0 (ra, args)
after the Dance View pick, and whether its error path 8002CDB4 runs.   python dv_vab.py <obj>"""
import json, os, sys, time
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
choose(int(sys.argv[1]))
call('breakpoint', action='clear')
for a in (0x8002CBE0, 0x8002CDB4, 0x8002CD4C):
    call('breakpoint', action='add', type='execute', address=hex(a))
tap('Cross', .3)
log = []
end = time.monotonic() + 90
while time.monotonic() < end and len(log) < 30:
    if call('get_status')['state'] != 'paused':
        time.sleep(.05); continue
    r = call('read_registers')
    sp = int(r['sp'], 16)
    stack = [hex(drv.read(sp + 4 * k, 4)) for k in range(24)] if int(r['pc'], 16) == 0x8002CBE0 else []
    log.append(dict(pc=r['pc'], ra=r['ra'], a0=r['a0'], a1=r['a1'], a2=r['a2'], a3=r['a3'], v0=r.get('v0'), stack=stack))
    print({k: v for k, v in log[-1].items() if k != 'stack'}, flush=True)
    if int(r['pc'], 16) == 0x8002CDB4:
        break
    call('continue')
call('breakpoint', action='clear'); call('continue')
(MINE / f'dv_vab_{sys.argv[1]}_{os.environ.get("FIX_IMAGE", "new")}.json').write_text(json.dumps(log, indent=1))
