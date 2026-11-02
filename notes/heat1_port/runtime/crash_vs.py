"""Catch the VS load crash (P1 BAG2 Heat vs P2 BAG1 Heat, stage ring slot given): execution
breakpoints on the low-memory addresses a null jump reaches, then registers and a stack dump.

    python crash_vs.py SLOT [P1VARIANT P2VARIANT]
"""
import os, sys, time, json
from pathlib import Path
HERE1 = Path(__file__).resolve().parent
sys.argv += [] if len(sys.argv) > 2 else ['0', '2']
SLOT, V1, V2 = int(sys.argv[1]), int(sys.argv[2]), int(sys.argv[3])
os.environ['DUCKSTATION_MCP_URL'] = 'http://127.0.0.1:2351/mcp'
os.environ['BAG2CE_CANDIDATE'] = str(HERE1.parents[2] / 'BAG2_build/tests/heat1')
sys.path.insert(0, str(HERE1.parents[1] / 'css_variants_20261101/runtime'))
from css import *  # noqa
import drv

boot(speed=2)
ws = rt(0x800548CC + 0x91, 1)[0]
print('widescreen bit', ws >> 7)
if os.environ.get('WS') == '0' and ws & 0x80:          # diagnostic only: RAM, not the card
    call('write_memory', address=hex(0x800548CC + 0x91), data=bytes([ws & 0x7F]).hex())
    print('widescreen cleared in RAM')
two_player(); time.sleep(1)
choose(0, side=0)
for _ in range(V1):
    tap('R1', .5, 0)
choose(0, side=1)
for _ in range(V2):
    tap('R1', .5, 1)
tap('Cross', .8, 0); tap('Cross', .6, 0); tap('Cross', .8, 1); tap('Cross', 1.5, 1)
for _ in range(20):
    if read(SELECT) == 3:
        break
    time.sleep(.3)
time.sleep(1)
for _ in range(20):
    if read(0x80096F56, 1) == SLOT:
        break
    tap('Right', .5)
print('slot', read(0x80096F56, 1), 'stage', read(0x80096F59, 1))
if os.environ.get('WATCH'):
    call('breakpoint', action='add', type='write', address=os.environ['WATCH'])
else:
    for a in (0x0, 0x40, 0x60):
        call('breakpoint', action='add', type='execute', address=hex(a))
tap('Cross', .3)
t = time.time()
hit = None
while time.time() - t < 60:
    st = call('get_status')
    if st.get('state') == 'paused':
        hit = call('read_registers')
        pc = int(hit['pc'], 16)
        out_pc = call('disassemble', address=hex(pc - 0x40), count=24)
        print(json.dumps(out_pc, indent=0)[:4000])
        break
    time.sleep(.5)
out = dict(slot=SLOT, variants=[V1, V2], players=[[read(0x8005FB90 + 4 * s, 4, signed=True), read(0x8005FB58 + s, 1)] for s in range(2)],
           gamestate=read(STATE), packed=raw(PACKED, 2).hex(), regs=hit)
if hit:
    sp = int(hit['sp'], 16)
    if sp & 0x80000000:
        out['stack'] = rt(sp, 0x80).hex()
    ra = int(hit['ra'], 16)
    if ra & 0x80000000:
        out['ra_code'] = call('disassemble', address=hex(ra - 0x20), count=16)
print(json.dumps(out, indent=1)[:3000])
(HERE1 / f'crash_vs_slot{SLOT}_{V1}{V2}_ws{os.environ.get("WS", "card")}.json').write_text(json.dumps(out, indent=1, default=str))
call('breakpoint', action='clear')
