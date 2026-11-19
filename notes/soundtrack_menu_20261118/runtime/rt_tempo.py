"""Song tempos for the SOUNDTRACK note pulse, measured from the charts the game loads (cold boots, real pad input).

For every registry entry: Debug Stage Select match, both sides CPU, that entry's weight forced to 100 and its group's
others to 0 (Song_Ram), the stage picked by its id (80096F59), then, once the stage song plays, the loaded chart's header
as Chart_Load stored it: first beat (g_ChartFirstBeatFrame 8005FB5A, XA ticks), duration (g_ChartDuration 8005FB44)
and beat count (g_ChartTotalBeats 8005FCA2), plus g_BeatTimes[0..4] (8005F7E0) to check the formula. Studio addresses
(drv.read relinks). Results rt_tempo.json beside this file. argv: tracks to measure (default all).
"""
import json, sys, time
from pathlib import Path
sys.path.insert(0, __import__('os').path.dirname(__file__))
import st
from st import *   # noqa
import drv
import pick_rt

ME = Path(__file__).resolve().parent
OUT = ME / 'rt_tempo.json'
REG = json.loads((st.ROOT / 'tools/soundtrack_songs.json').read_text(encoding='utf-8'))
want = {int(a) for a in sys.argv[1:]}
R = json.loads(OUT.read_text()) if OUT.exists() else {}


def match(stage, weights):
    options()
    for _ in range(4):
        tap('Down', .15)
    tap('Cross', .8)
    assert read(0x8009E58C, 1) == 3
    drv.cpu_level(0, 80)
    drv.cpu_level(1, 80)
    drv.options_row(1)
    tap('Cross', 1)
    wait(0x8005E7B4, 13)
    time.sleep(1)
    for s, v in weights.items():
        pick_rt.poke(s, v)
    for _ in range(10):
        if read(0x80096CBC) == 3:
            break
        tap('Cross', .8)
    for _ in range(30):
        if read(0x80096F59, 1) == stage:
            break
        tap('Right', .35)
    assert read(0x80096F59, 1) == stage, read(0x80096F59, 1)
    tap('Cross', .3)
    end = time.monotonic() + 120
    while time.monotonic() < end:
        if read(XA, 2, signed=True) not in (-1, 13, 14, 15):
            break
        time.sleep(.5)
    time.sleep(2)
    first, dur, n = read(0x8005FB5A, 2, signed=True), read(0x8005FB44, 2, signed=True), read(0x8005FCA2, 2, signed=True)
    beats = [read(0x8005F7E0 + 2 * k, 2, signed=True) for k in range(5)]
    return dict(track=read(XA, 2, signed=True), first=first, duration=dur, beats=n, beat_times=beats,
                beat_ticks=dur / n if n else None, bpm=3600 * n / dur if dur else None, chart=hex(read(0x8004F280)))


for g in REG['groups']:
    for e in g['entries']:
        if want and e['track'] not in want:
            continue
        weights = {o['slot']: 0x80 | (100 if o is e else 0) for o in g['entries']}
        boot()
        r = match(g['stage'], weights)
        r.update(stage=g['stage'], group=g['name'], want=e['track'])
        R[str(e['track'])] = r
        print(json.dumps(r), flush=True)
        OUT.write_text(json.dumps(R, indent=1) + '\n', newline='\n')
call('shutdown_system', save_resume_state=False)
