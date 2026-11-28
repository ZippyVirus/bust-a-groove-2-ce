"""Beta report 2026-11-27: camera at the end of a match against Robo-Z Gold ("feet cam", "horizontally squished",
"weird camera angle after beating robo z gold on flyin' to your soul"). VERSUS, both CPU 80, OBJ1 v OBJ2 on STAGE;
runs the whole song at speed 3, then screenshots every 0.7 s from the flow-step change for 25 s, logging the camera,
both actors' positions/scales and the giant state.

usage: end_shots.py OBJ1 OBJ2 STAGE TAG
"""
import os, sys, time, json, struct
HERE = os.path.dirname(os.path.abspath(__file__))
os.environ.setdefault('DUCKSTATION_MCP_URL', 'http://127.0.0.1:2741/mcp')
sys.path.insert(0, HERE)
sys.path.insert(0, r'C:\Bust a Groove 2 CE\notes\gaso_port\runtime')
import drv
from drv import call, read, raw
import jammer_crash_nav as nav

OBJ1, OBJ2, STAGE, TAG = int(sys.argv[1]), int(sys.argv[2]), int(sys.argv[3]), sys.argv[4]
OUT = os.path.join(HERE, 'out', TAG); os.makedirs(OUT, exist_ok=True)


def v3(a):
    return struct.unpack('<3i', raw(a, 12))


def actors():
    out = []
    for i in (0, 2):
        p = struct.unpack('<I', raw(0x80060E30 + 4 * i, 4))[0]
        if not 0x80000000 <= p < 0x80200000:
            out.append(None); continue
        m = lambda o, n: bytes.fromhex(call('read_memory', address=hex(p + o), size=n)['data'])
        out.append(dict(cur=struct.unpack('<3i', m(0x14B8, 12)), scale=struct.unpack('<3h', m(0x14E4, 6)),
                        clip=struct.unpack('<I', m(0x154C, 4))[0]))
    return out


drv.boot()
nav.versus(STAGE, OBJ1, OBJ2)
call('set_speed', speed=3); call('continue')
t0 = time.monotonic()
while not read(0x8005FC06, 1):
    time.sleep(.3)
    assert time.monotonic() - t0 < 120, 'match did not start'
nav.log('match started')
while read(0x8005E7BC) == 3 and time.monotonic() - t0 < 420:
    time.sleep(.5)
nav.log('flow step', read(0x8005E7BC))
call('set_speed', speed=1)
rows = []
t1 = time.monotonic()
i = 0
while time.monotonic() - t1 < 25:
    i += 1
    row = dict(t=round(time.monotonic() - t1, 1), step=read(0x8005E7BC), eye=v3(0x8005E538), target=v3(0x8005E4A8),
               actors=actors())
    rows.append(row)
    drv.shot(f'{TAG}_{i:02d}', OUT)
    nav.log(row)
    time.sleep(.4)
json.dump(rows, open(os.path.join(OUT, f'{TAG}.json'), 'w'), indent=1)
