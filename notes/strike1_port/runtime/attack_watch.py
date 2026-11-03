"""Strike (BAG1)'s attack frame by frame (CE). Debug Stage Select on stage 18, both CPU (demo control, level 80, as the
move harness). Breakpoints on his attack routine in both overlays (+0x2840); each hit is logged, then frames
are stepped and captured. Native breakpoints only; the demo-control writes are the harness's.

    python attack_watch.py NAME [FRAMES]
"""
import json, os, struct, subprocess, sys, time
from pathlib import Path
HERE1 = Path(__file__).resolve().parent
ROOT1 = HERE1.parents[2]
os.environ['DUCKSTATION_MCP_URL'] = 'http://127.0.0.1:2353/mcp'
os.environ.setdefault('BAG2CE_CANDIDATE', str(ROOT1 / 'BAG2_build/tests/strike1'))
sys.path.insert(0, str(ROOT1 / 'notes/css_variants_20261101/runtime'))
from css import *  # noqa
import drv
NAME = sys.argv[1]; FRAMES = int(sys.argv[2]) if len(sys.argv) > 2 else 48
OUT = HERE1/'attack'
ENTRY = (0x801CC510 + 0x2840, 0x801D3B64 + 0x2840)
L = lambda a: R.linked(a, drv.EXE)
start = time.monotonic()
while not (read(STATE) == 15 and read(0x8005E7B8) == 1 and 0 < read(0x8005F7C0, 2) < 0x8000):
    if time.monotonic() - start > 120:
        raise SystemExit('match did not start')
    time.sleep(.25)
write(0x8005E6A4, bytes(2))
write(0x8005FC48, bytes([80])); write(0x8005FC7A, bytes([80]))
call('breakpoint', action='clear')
for a in ENTRY:
    call('breakpoint', action='add', type='execute', address=hex(a))
call('set_speed', speed=1)
log = []
end = time.monotonic() + 150
while time.monotonic() < end:
    s = call('get_status')
    if s['state'] != 'paused':
        time.sleep(.05)
        continue
    pc = int(call('read_registers')['pc'], 16)
    if pc in ENTRY:
        side = ENTRY.index(pc)
        log.append(dict(side=side, pc=hex(pc), beat=read(0x8005F7C0, 2), frame=s.get('frame_number')))
        print(log[-1], flush=True)
        if len(log) >= 1 and FRAMES:
            call('breakpoint', action='clear')
            for i in range(FRAMES):
                call('frame_step')
                call('wait_for_pause')
                if i % 2 == 0:
                    shot(f'{NAME}_{i:03d}', OUT)
            acts = [read(0x80060E30 + s_ * 8) for s_ in (0, 1)]
            log.append(dict(clips=[int.from_bytes(rt(a + 0x154C, 4), 'little') for a in acts]))
            break
    call('continue')
(OUT/f'{NAME}.json').write_text(json.dumps(log, indent=1))
call('breakpoint', action='clear')
call('continue')
print(log[-1])
