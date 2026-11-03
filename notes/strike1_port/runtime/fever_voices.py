"""Which sounds fire during Strike (BAG1)'s Fever, task DuckStation 2353: Debug Stage Select, P1 BAG1 Strike
03, CPU 80, P1's score written two beats from the end. Breakpoint on Sfx_Play 8002D230, reading its id.
"""
import collections, json, os, sys, time
from pathlib import Path
HERE1 = Path(__file__).resolve().parent
ROOT1 = HERE1.parents[2]
os.environ['DUCKSTATION_MCP_URL'] = 'http://127.0.0.1:2353/mcp'
os.environ['BAG2CE_CANDIDATE'] = os.environ.get('BAG2CE_CANDIDATE') or str(ROOT1 / 'BAG2_build/tests/strike1')
sys.path.insert(0, str(ROOT1 / 'notes/css_variants_20261101/runtime'))
from css import *  # noqa
import drv

boot(speed=2)
drv.options()
for _ in range(4):
    tap('Down', .15)
tap('Cross', .8)
drv.cpu_level(0, 80)
drv.options_row(0)
tap('Cross', 1); wait(STATE, 13); time.sleep(1.5)
choose(1); tap('R1', .5); tap('R1', .5)
tap('Cross', .8); tap('Cross', .8)
for _ in range(30):
    if read(0x80096CBC) == 3:
        break
    tap('Cross', .6)
for _ in range(18):
    if read(0x80096F56, 1) == 5:
        break
    tap('Right', .35)
tap('Cross', .3)
for _ in range(120):
    if read(STATE) == 15 and 0 < read(0x8005F7C0, 2, signed=True) < 0x4000:
        break
    time.sleep(1)
print('P1', read(0x8005FB90, 4, signed=True), read(0x8005FB58, 1), flush=True)
call('set_speed', speed=3)
beats = read(0x8005FCA2, 2)
while read(0x8005F7C0, 2, signed=True) < beats - 3:
    time.sleep(.4)
call('set_speed', speed=1)
drv.write(0x8005FBE8, (60000).to_bytes(4, 'little'))
while not read(0x8005FC81, 1):
    time.sleep(.2)
print('Fever started, dancer id', read(0x8005FB90, 4, signed=True), 'track', read(0x8008A350, 2, signed=True), flush=True)
call('breakpoint', action='clear')
call('breakpoint', action='add', type='execute', address='0x8002D230')
ids = collections.Counter()
t = time.monotonic()
while time.monotonic() - t < 22:
    if call('get_status').get('state') == 'paused':
        r = call('read_registers')
        ids[hex(int(r['a0'], 16) & 0xFFFF)] += 1
        call('continue')
    else:
        time.sleep(.02)
call('breakpoint', action='clear')
result = dict(ids=dict(ids), own=sorted(k for k in ids if int(k, 16) >> 8 == 0x25),
              bag2_heat=sorted(k for k in ids if int(k, 16) >> 8 == 0x10))
out = HERE1 / 'fever' / 'voices.json'
out.write_text(json.dumps(result, indent=1))
print(result)
