"""Load save state SLOT, snapshot a RAM range, run until the attack resolves (or N seconds), then diff.

usage: diff_probe.py SLOT START SIZE [--seconds S] [--until-clock C]
"""
import os, sys, time, json
os.environ.setdefault('DUCKSTATION_MCP_URL', 'http://127.0.0.1:2741/mcp')
sys.path.insert(0, r'C:\Bust a Groove 2 CE\notes\gaso_port\runtime')
sys.path.insert(0, r'C:\Bust a Groove 2 CE\tools')
import drv
from drv import call, read

a = sys.argv[1:]
SLOT, START, SIZE = int(a[0]), int(a[1], 16), int(a[2], 16)
SECONDS = float(a[a.index('--seconds') + 1]) if '--seconds' in a else 8
UNTIL = int(a[a.index('--until-clock') + 1]) if '--until-clock' in a else None
CLOCK = 0x8008A354

call('load_state', slot=SLOT)
call('pause')
print('clock', read(CLOCK), flush=True)
print(str(call('snapshot_memory', address=hex(START), size=SIZE))[:300], flush=True)
call('continue')
t0 = time.monotonic()
while time.monotonic() - t0 < SECONDS:
    c = read(CLOCK)
    if UNTIL is not None and c >= UNTIL:
        break
    time.sleep(.02)
call('pause')
print('clock now', read(CLOCK), flush=True)
d = call('diff_memory')
s = json.dumps(d)
print(s[:6000], flush=True)
