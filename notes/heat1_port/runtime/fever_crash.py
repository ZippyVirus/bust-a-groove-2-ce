"""Catch the exception during the Fever load: breakpoint on the exception vector once the match ends.

    python fever_crash.py RING_SLOT [SELECT_OBJECT]
"""
import json, os, sys, time
from pathlib import Path
HERE1 = Path(__file__).resolve().parent
ROOT1 = HERE1.parents[2]
os.environ['DUCKSTATION_MCP_URL'] = 'http://127.0.0.1:2351/mcp'
os.environ['BAG2CE_CANDIDATE'] = os.environ.get('BAG2CE_CANDIDATE') or str(ROOT1 / 'BAG2_build/tests/heat1')
sys.path.insert(0, str(ROOT1 / 'notes/css_variants_20261101/runtime'))
from css import *  # noqa
import drv

SLOT = int(sys.argv[1])
OBJECT = int(sys.argv[2]) if len(sys.argv) > 2 else 0
boot(speed=2)
drv.debug_stage(SLOT, OBJECT, p1_cpu=80)
for _ in range(120):
    if 0 < read(0x8005F7C0, 2, signed=True) < 0x4000:
        break
    time.sleep(1)
call('set_speed', speed=3)
beats = read(0x8005FCA2, 2)
while read(0x8005F7C0, 2, signed=True) < beats - 3:
    time.sleep(.4)
call('set_speed', speed=1)
drv.write(0x8005FBE8, (60000).to_bytes(4, 'little'))
while read(0x8005E7BC) < 5:
    time.sleep(.2)
call('breakpoint', action='clear')
call('breakpoint', action='add', type='execute', address='0x80000080')
call('breakpoint', action='add', type='execute', address='0x80')
t = time.monotonic()
r = None
hits = 0
while time.monotonic() - t < 200:
    st = call('get_status')
    if st.get('state') != 'paused':
        time.sleep(.02)
        continue
    r = call('read_registers')
    hits += 1
    if (int(r['COP0_CAUSE'], 16) >> 2) & 31:       # not a plain interrupt
        break
    call('continue')
print('vector hits', hits)
r = r or call('read_registers')
print({k: r[k] for k in ('pc', 'ra', 'sp', 'COP0_CAUSE', 'COP0_EPC', 'COP0_BadVAddr', 'v0', 'v1', 'a0', 'a1', 't9', 's0', 's1')})
print('step', read(0x8005E7BC), 'sub', read(0x8005E7C0), 'poses', read(0x8005FBCA, 1), 'mode', read(0x8005FBB0, 1))
ra = int(r['ra'], 16)
epc = int(r['COP0_EPC'], 16)
out = dict(regs=r)
for name, a in (('ra', ra), ('epc', epc)):
    if a & 0x80000000:
        out[name] = call('disassemble', address=hex(a - 0x20), count=16)
        print(name, json.dumps(out[name])[:1400])
sp = int(r['sp'], 16)
if sp & 0x80000000:
    stack = rt(sp, 0x60)
    print('stack', [hex(int.from_bytes(stack[i:i+4], 'little')) for i in range(0, 0x60, 4)])
(HERE1 / 'fever' / f'crash_{SLOT}.json').write_text(json.dumps(out, indent=1, default=str))
call('breakpoint', action='clear')
