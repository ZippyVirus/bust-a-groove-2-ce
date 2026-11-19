"""Probe (2026-11-19): what the WIDESCREEN ending shows while the ending timer stalls (CG bank loads at scene changes).
NEW CE driver. Heat's ending (DEBUG > ENDING VIEWER), WIDESCREEN set in RAM only; fast-forward to timer 3150, then
speed 1; at each frame where the timer has not moved for 0.25 s: pause, screenshot, read the frame flags, the picture
flag byte 80092704, 801C9E94 (the display pass's skip gate), the active display slots and the CPU pc.

    set DUCKSTATION_MCP_URL=... & set BAG2CE_CANDIDATE=<build> & python ending_stall_probe.py LABEL
"""
import json, struct, sys, time
from pathlib import Path
ME = Path(__file__).resolve().parent
sys.path.insert(0, str(ME))
import arcade_rt as A
from arcade_rt import read, tap, call, shot, boot, wait
import ending_ws_rt as E

label = sys.argv[1] if len(sys.argv) > 1 else 'probe'
boot(speed=3)
ws = A.drv.rt(E.WS_FLAGS, 1)[0]
call('write_memory', address=hex(E.WS_FLAGS), data=bytes([ws | 0x80]).hex())
A.options()
for _ in range(4):
    tap('Down', .15)
tap('Cross', .8)
A.drv.options_row(2)
tap('Cross', 1); wait(E.STATE, 13); time.sleep(1.5)
A.drv.choose(0)
time.sleep(.4); tap('Cross', 1.0)
call('set_speed', fast_forward=True)
while read(E.TIMER, 4, signed=True) < 3150:
    time.sleep(.1)
call('set_speed', fast_forward=False)
out, last, since, t0 = [], None, time.time(), time.time()
while time.time() - t0 < 40 and len(out) < 6:
    t = read(E.TIMER, 4, signed=True)
    if t != last:
        last, since = t, time.time()
    elif time.time() - since > .25:
        call('pause')
        regs = call('read_registers')
        slots = A.drv.rt(E.SLOTS, 16 * 12)
        active = [(struct.unpack_from('<i', slots, 12 * i)[0], slots[12 * i + 8]) for i in range(16)
                  if struct.unpack_from('<i', slots, 12 * i)[0] >= 0]
        rec = dict(timer=t, flags=E.flags(), picture_flag=A.drv.rt(0x80092704, 1)[0],
                   gate=hex(A.drv.rt(0x801C9E94, 4) and struct.unpack('<i', A.drv.rt(0x801C9E94, 4))[0]),
                   mark=struct.unpack('<H', A.drv.rt(0x8005F982, 2))[0], active=active,
                   pc=regs.get('pc') if isinstance(regs, dict) else str(regs)[:200],
                   shot=shot(f'stall_{label}_t{t}_{len(out)}', E.SHOTS).name)
        out.append(rec)
        print(json.dumps(rec), flush=True)
        call('continue')
        while read(E.TIMER, 4, signed=True) == t and time.time() - t0 < 40:
            time.sleep(.05)
        last, since = None, time.time()
    time.sleep(.03)
(ME / f'ending_stall_probe_{label}.json').write_text(json.dumps(out, indent=1) + '\n', newline='\n')
