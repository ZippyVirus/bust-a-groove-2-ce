"""How much joint blending (80012140) each match frame does, against that frame's CPU time (2026-11-16, read-only).

    blend_survey.py <stage> <tag> <ws 0|1> [frames]

A breakpoint on 80012140 counts its calls and joints (the count is its fifth argument, 0x10(sp) at entry) and one on
Game_Main's frame start (8001EA3C) closes each frame with the game's CPU-done time. Accurate CPU mode (the other
breakpoints already force DuckStation's interpreter). Output: blend_<tag>.json, rows (frame, cpu, calls, joints).
"""
import sys, json, struct
from boot import *
from ab import timers, SYNC


def wait_paused(t=30):
    """Like ab.wait_paused, polling every 100 ms (5 ms polls over thousands of stops ran Windows out of local ports:
    each MCP request is a new connection). Returns the stop address."""
    end = time.monotonic() + t
    while True:
        r = call('wait_for_pause')
        if r.get('status') == 'paused':
            return int(str(r.get('pc', '0')), 16)
        assert time.monotonic() < end, 'not paused'
        time.sleep(.1)

BLEND = 0x80012140
stage, tag, ws = int(sys.argv[1]), sys.argv[2], int(sys.argv[3])
frames = int(sys.argv[4]) if len(sys.argv) > 4 else 600
start(stage, ws=bool(ws)); call('set_speed', speed=1)
time.sleep(3)
call('pause'); wait_paused()
for a in (BLEND, SYNC):
    call('breakpoint', action='add', type='execute', address=hex(a))
rows, calls, joints = [], 0, 0
while len(rows) < frames:
    call('continue')
    pc = wait_paused()
    if pc == BLEND:
        sp = int(call('read_registers')['sp'], 16)
        calls += 1
        joints += struct.unpack('<i', rt(sp + 0x10, 4))[0]
    elif pc == SYNC:
        t = timers()
        rows.append((t[0], t[1], calls, joints))
        calls = joints = 0
        if len(rows) % 50 == 0:
            print(len(rows), rows[-1], flush=True)
            json.dump(rows, open(MY / f'blend_{tag}.json', 'w'))
for a in (BLEND, SYNC):
    call('breakpoint', action='remove', type='execute', address=hex(a))
json.dump(rows, open(MY / f'blend_{tag}.json', 'w'))
