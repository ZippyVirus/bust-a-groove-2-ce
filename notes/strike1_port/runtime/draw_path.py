"""Which BAG2 routine draws the stage's nodes? Breakpoints on the three node-tree drawers' wrappers; a0 is compared with
the stage object's node array. Native breakpoints only."""
import os, struct, sys, time
from pathlib import Path
HERE1 = Path(__file__).resolve().parent
ROOT1 = HERE1.parents[2]
os.environ['DUCKSTATION_MCP_URL'] = 'http://127.0.0.1:2353/mcp'
os.environ.setdefault('BAG2CE_CANDIDATE', str(ROOT1 / 'BAG2_build/tests/strike1'))
sys.path.insert(0, str(ROOT1 / 'notes/css_variants_20261101/runtime'))
from css import *  # noqa
import drv
while not (read(STATE) == 15 and 0 < read(0x8005F7C0, 2) < 0x8000):
    time.sleep(.2)
stage = read(0x8008A2C8)
nodes = struct.unpack('<I', rt(stage + 0x20, 4))[0]
actors = [read(0x80060E30 + s * 8) for s in (0, 1)]
actor_nodes = [struct.unpack('<I', rt(a + 0x28, 4))[0] for a in actors]
print('stage nodes', hex(nodes), 'actor nodes', [hex(x) for x in actor_nodes], flush=True)
ENTRIES = {0x80029D4C: '80029D4C (-> 80029C6C)', 0x80029F04: '80029F04 (-> 80029DBC)', 0x8002A2AC: '8002A2AC (-> 8002A00C)'}
call('breakpoint', action='clear')
for a in ENTRIES:
    call('breakpoint', action='add', type='execute', address=hex(a))
seen = {}
end = time.monotonic() + 15
n = 0
while time.monotonic() < end and n < 60:
    s = call('get_status')
    if s['state'] != 'paused':
        time.sleep(.01); continue
    r = call('read_registers'); pc = int(r['pc'], 16); a0 = int(r['a0'], 16)
    who = 'stage' if a0 == nodes else ('actor0' if a0 == actor_nodes[0] else 'actor1' if a0 == actor_nodes[1] else hex(a0))
    seen.setdefault(ENTRIES.get(pc, hex(pc)), set()).add(who)
    n += 1
    call('continue')
call('breakpoint', action='clear'); call('continue')
print({k: sorted(v) for k, v in seen.items()})
