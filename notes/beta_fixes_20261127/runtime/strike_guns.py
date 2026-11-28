"""Beta report 2026-11-27: Strike (1G) keeps his guns out. VERSUS, P1 = Strike's cell + KEYS (the 1G variant),
both CPU 80, stage STAGE. Logs every event code his P1 overlay's Event entry receives (execute breakpoint, a1) for
N hits, with P1's character id and clip; then reports whether gun draws (0x44C / 0x44E) are followed by drops
(0x44D / 0x44F) at the next clip start.

usage: strike_guns.py KEYS STAGE TAG [--n 400]       KEYS e.g. R1 (comma list, may be '-')
"""
import os, sys, time, json, struct
HERE = os.path.dirname(os.path.abspath(__file__))
os.environ.setdefault('DUCKSTATION_MCP_URL', 'http://127.0.0.1:2741/mcp')
sys.path.insert(0, HERE)
sys.path.insert(0, r'C:\Bust a Groove 2 CE\notes\gaso_port\runtime')
import drv
from drv import call, read, raw
import jammer_crash_nav as nav

KEYS = [] if sys.argv[1] == '-' else sys.argv[1].split(',')
STAGE, TAG = int(sys.argv[2]), sys.argv[3]
N = int(sys.argv[sys.argv.index('--n') + 1]) if '--n' in sys.argv else 400
EVENT = 0x801CC510 + 0x1EA0          # Strike (1G)'s P1 overlay Event entry (strike1_overlay.c)

drv.boot()
nav.versus(STAGE, 1, 2, KEYS)
call('set_speed', speed=2); call('continue')
t0 = time.monotonic()
while not read(0x8005FC06, 1):
    time.sleep(.3)
    assert time.monotonic() - t0 < 120, 'match did not start'
p = struct.unpack('<I', raw(0x80060E30, 4))[0]
hdr = bytes.fromhex(call('read_memory', address=hex(p), size=8)['data'])
nav.log('P1 actor', hex(p), 'id', hdr[4], 'costume', hdr[6])
call('breakpoint', action='add', type='execute', address=hex(EVENT))
codes = []
for i in range(N):
    call('continue')
    end = time.monotonic() + 10
    while time.monotonic() < end:
        if call('wait_for_pause').get('status') == 'paused':
            break
        time.sleep(.01)
    r = call('read_registers')
    if int(r['pc'], 16) != EVENT:
        nav.log('stopped elsewhere', r['pc']); break
    codes.append((int(r['a1'], 16), read(0x8008A354), r['ra']))
call('breakpoint', action='clear'); call('continue')
held = {'L': False, 'R': False}
stuck, draws, drops = 0, 0, 0
for code, clock, ra in codes:
    if code in (0x44C, 0x44E):
        draws += 1; held['L' if code == 0x44C else 'R'] = True
    elif code in (0x44D, 0x44F):
        drops += 1; held['L' if code == 0x44D else 'R'] = False
rep = dict(tag=TAG, p1_id=hdr[4], events=len(codes), draws=draws, drops=drops, held_at_end=held,
           first=[(hex(c), k, ra) for c, k, ra in codes[:60]])
json.dump(rep, open(os.path.join(HERE, 'out', f'guns_{TAG}.json'), 'w'), indent=1)
nav.log(json.dumps({k: v for k, v in rep.items() if k != 'first'}))
nav.log('codes', sorted({hex(c) for c, _, _ in codes}))
