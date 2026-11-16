"""Instruction profile of one heavy match frame (DuckStation `trace`, debug interpreter).

    profile.py <stage> <tag> <ws 0|1> [patched 0|1] [threshold ticks]

Runs the match until the game's own timer shows a frame over the threshold (default 136,000 ticks of CPU-done time), stops
at Game_Main's frame start (8001EA3C), optionally applies the bounding-box cull patch (ab.py), traces exactly one frame and
writes the per-function instruction counts (self and inclusive, by a call stack rebuilt from jal/jalr/jr ra) to
profile_<tag>.json. Function starts: every jal/jalr target seen in the trace, plus the executable's known functions.
"""
import sys, json, re, os, collections
from ab import *

stage, tag, ws = int(sys.argv[1]), sys.argv[2], int(sys.argv[3])
patched = len(sys.argv) > 4 and sys.argv[4] == '1'
threshold = int(sys.argv[5]) if len(sys.argv) > 5 else 136000
LOG = Path(DS) / 'cpu_log.txt'      # the task emulator's own log (A or B)

start(stage, ws=bool(ws)); call('set_speed', speed=1)
call('breakpoint', action='add', type='execute', address='0x80010000')      # accurate timing while searching
t0 = time.monotonic(); hit = None
while time.monotonic() - t0 < 110:
    t = timers()
    if t[1] > threshold and time.monotonic() - t0 > 4:
        hit = t; break
call('breakpoint', action='remove', type='execute', address='0x80010000')
call('pause'); sync_pause()
print('frame', hit, flush=True)
call('save_state', slot=3)
if patched: patch()
if LOG.exists(): LOG.unlink()
call('trace', action='start')          # the log only survives frame steps: `continue` or a new breakpoint closes it
steps(4)                               # four vblanks from the frame start; analyze.py cuts at the next 8001EA3C
call('trace', action='stop')
after = timers()
print('traced frame timers', after, 'log bytes', LOG.stat().st_size, flush=True)
json.dump(dict(found=hit, traced=after, patched=patched), open(MY / f'profile_{tag}_meta.json', 'w'))
os.replace(LOG, MY / f'trace_{tag}.txt')
