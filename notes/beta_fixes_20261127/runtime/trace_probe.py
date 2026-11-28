"""Load save state SLOT, run to clock C, then CPU-trace until the clock stops (crash) and report the trace file."""
import os, sys, time, json
os.environ.setdefault('DUCKSTATION_MCP_URL', 'http://127.0.0.1:2741/mcp')
sys.path.insert(0, r'C:\Bust a Groove 2 CE\notes\gaso_port\runtime')
sys.path.insert(0, r'C:\Bust a Groove 2 CE\tools')
import drv
from drv import call, read

a = sys.argv[1:]
SLOT, UNTIL = int(a[0]), int(a[1])
CLOCK = 0x8008A354
call('load_state', slot=SLOT)
call('continue')
while read(CLOCK) < UNTIL:
    time.sleep(.01)
call('pause')
print('clock', read(CLOCK), flush=True)
print(call('trace', action='start'), flush=True)
call('continue')
time.sleep(float(a[2]) if len(a) > 2 else 1.5)
call('pause')
print('clock now', read(CLOCK), flush=True)
print(call('trace', action='stop'), flush=True)
print(call('trace', action='status'), flush=True)
print(call('read_registers'), flush=True)
