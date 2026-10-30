"""Whole Gas-O match with the FIXED camera C in RAM: g_MatchTimer never decreases inside a match, so
the restart never fires during play, Fever Time or the result.

    python full_song.py [--stock]

Polls (emulator running) g_MatchTimer, the song clock, flow step, the camera's intro ticks and its
last-timer word until the game leaves the match (state != 15) or 6 minutes pass. Writes
runs/full_song[_stock].json.
"""
import json, struct, sys, time
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import emulate_fix as E
from retry_log import *          # noqa: F401,F403

stock = '--stock' in sys.argv
old = E.relinked((E.SCRATCH/'gaso_camera.bin').read_bytes(), E.UPDATE)
new = E.relinked((E.NEW/'gaso_camera.bin').read_bytes(), E.UPDATE)
new_angle = int(json.loads((E.NEW/'gaso_symbols.json').read_text())['FridaCamera_Angle'], 16)
extra = STAGES[15][3]
boot(); debug_stage(15, 21, p1_cpu=80)
call('breakpoint', action='add', type='execute', address=hex(E.UPDATE))
for _ in range(20):
    wait_paused(120)
    if state() == 15:
        break
    call('continue')
call('breakpoint', action='clear')
live = rt(E.UPDATE, len(old))
o, lv, nw = (list(struct.unpack('<%dI' % (len(b) // 4), b)) for b in (old, live, new))
pairs = {(o[i], o[i + 1]): (lv[i], lv[i + 1]) for i in range(len(o) - 1)
         if (o[i], o[i + 1]) != (lv[i], lv[i + 1]) and o[i] >> 26 == 0x0F}
for i in range(len(nw) - 1):
    if (nw[i], nw[i + 1]) in pairs:
        nw[i], nw[i + 1] = pairs[(nw[i], nw[i + 1])]
if not stock:
    call('write_memory', address=hex(E.UPDATE), data=struct.pack('<%dI' % len(nw), *nw).hex())
    call('write_memory', address=hex(E.ANGLE_JUMP),
         data=struct.pack('<I', 0x08000000 | (new_angle >> 2) & 0x3FFFFFF).hex())
call('continue')
rows, end = [], time.monotonic() + 360
while time.monotonic() < end and state() == 15:
    r = pose(extra)
    rows.append({k: r[k] for k in ('mtimer', 'last_timer', 'clock', 'first', 'flow', 'ticks', 'menu', 'eye')})
    time.sleep(.1)
drops = [(a['mtimer'], b['mtimer']) for a, b in zip(rows, rows[1:]) if b['mtimer'] < a['mtimer']]
started = [r for r in rows if r['first'] > 0 and r['clock'] >= r['first']]
restart_after_start = [r for r in rows[rows.index(started[0]):] if r['ticks'] < 330] if started else None
out = dict(stock=stock, samples=len(rows), timer_drops=drops, flows=sorted({r['flow'] for r in rows}),
           intro_ticks_below_full_after_first_beat=len(restart_after_start or []),
           last=rows[-1] if rows else None)
shot('full_song' + ('_stock' if stock else ''), OUT)
(OUT/('full_song' + ('_stock' if stock else '') + '.json')).write_text(json.dumps(dict(out, rows=rows), indent=0))
print(out)
