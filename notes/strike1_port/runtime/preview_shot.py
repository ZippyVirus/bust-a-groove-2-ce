"""Source shots for Strike (BAG1)'s stage preview (no BAG1 2D art: the stage itself, running in CE). Debug match on stage 18;
during the fly-in the game is paused and both dancers hidden through their draw scale for the capture (RAM writes,
this script only; nothing is saved)."""
import os, struct, sys, time
from pathlib import Path
HERE1 = Path(__file__).resolve().parent
ROOT1 = HERE1.parents[2]
os.environ['DUCKSTATION_MCP_URL'] = 'http://127.0.0.1:2353/mcp'
os.environ.setdefault('BAG2CE_CANDIDATE', str(ROOT1 / 'BAG2_build/tests/strike1'))
sys.path.insert(0, str(ROOT1 / 'notes/css_variants_20261101/runtime'))
from css import *  # noqa
import drv
OUT = HERE1/'preview'
while read(STATE) != 15:
    time.sleep(.1)
t0 = time.monotonic()
for n, t in enumerate((1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0)):
    while time.monotonic() - t0 < t:
        time.sleep(.02)
    call('pause'); call('wait_for_pause')
    acts = [read(0x80060E30 + s * 8) for s in (0, 1)]
    keep = [(rt(a + 0x14E4, 12)) for a in acts]
    for a in acts:
        call('write_memory', address=hex(a + 0x14E4), data=struct.pack('<3i', 1, 1, 1).hex())
    call('frame_step'); call('wait_for_pause'); call('frame_step'); call('wait_for_pause')
    shot(f'p{n}', OUT)
    for a, k in zip(acts, keep):
        call('write_memory', address=hex(a + 0x14E4), data=k.hex())
    call('continue')
