"""Dance View probe (NEW CE test driver, 2026-11-18): who writes the stage byte (Studio 8008A308) and the packed bytes after the pick.

Write breakpoints on the linked g_StageId (Studio 8005FB56) and packed bytes (8008A318); logs pc, ra and the
written values for the first hits after Cross.   set FIX_IMAGE=...; python dv_probe.py <obj>
"""
import json, os, sys, time
from pathlib import Path
MINE = Path(__file__).resolve().parent
ROOT = MINE.parents[2]
os.environ.setdefault('DUCKSTATION_MCP_URL', 'http://127.0.0.1:2421/mcp')
os.environ['BAG2CE_CANDIDATE'] = str(ROOT / 'BAG2_build/tests' / os.environ.get('FIX_IMAGE', 'hamm-frida-ids-20261118'))
sys.path.insert(0, str(ROOT / 'notes/css_variants_20261101/runtime'))
from css import *            # noqa
import drv
import relayout as R

obj = int(sys.argv[1])
STAGE, PK = R.linked(0x8008A308), R.linked(0x8008A318)
boot(speed=2)
for _ in range(3):
    tap('Down', .4)
tap('Cross', 1.5)
wait(STATE, 13); time.sleep(1.5)
choose(obj)
call('breakpoint', action='clear')
for a in (STAGE, PK, PK + 1):
    call('breakpoint', action='add', type='write', address=hex(a))
tap('Cross', .3)
log = []
end = time.monotonic() + 60
while time.monotonic() < end and len(log) < 40:
    st = call('get_status')
    if st['state'] != 'paused':
        time.sleep(.05); continue
    regs = call('read_registers')
    log.append(dict(pc=regs['pc'], ra=regs.get('ra'), stage=read(0x8008A308, 1), packed=list(raw(0x8008A318, 2)),
                    ch=[read(0x8005FB90, 4, True), read(0x8005FB94, 4, True)], state=read(STATE)))
    print(log[-1], flush=True)
    call('continue')
call('breakpoint', action='clear'); call('continue')
(MINE / f'dv_stage_{obj}_{os.environ.get("FIX_IMAGE", "new")}.json').write_text(json.dumps(log, indent=1))
