"""Runtime check of the arcade songs on a cold-booted build (own DuckStation, real pad input).

    set DUCKSTATION_MCP_URL=http://127.0.0.1:2491/mcp
    set BAG2CE_CANDIDATE=<build folder>
    python notes/arcade_songs_20261118/runtime/arcade_rt.py CASE...

Each case cold-boots, opens Debug Stage Select with both sides CPU (difficulty 80), forces one song of the stage's
SOUNDTRACK group by its weight byte (the wanted entry 0x80|100, every other 0x80|0, poked into Song_Ram's tail on the
character select, after the boot's card load) and records: the XA track that plays, the chart Chart_Load took
(g_ChartSections, first beat, beats), ChartBuf, a screenshot of the intro title, then the beat index near the end and
whether the match reached its result. Results append to arcade_rt.json beside this file.
Cases: neo_heat neo_comet neo_kelly neo_shorty neo_bio neo_roboz (the arcade song forced) and heat/comet_us/bio/roboz
(the stage's native song forced: the stage's own chart must stay).
"""
import json, os, sys, time
from pathlib import Path
ME = Path(__file__).resolve().parent
sys.path.insert(0, str(ME.parents[2] / 'notes/gaso_port/runtime'))
from drv import *          # noqa: F401,F403  (call, read, rt, tap, wait, boot, options, shot)
import drv

SONG_RAM = 0x80061DA0
CHART_BUF = SONG_RAM + 56
XA_PLAYING = 0x8008A350        # g_XaTrackPlaying (Studio; drv.read relinks it)
SECTIONS = 0x8005FBC0          # g_ChartSections (Studio)
FIRST_BEAT = 0x8005FB5A        # g_ChartFirstBeatFrame
BEATS = 0x8005FCA2             # g_ChartTotalBeats
BEAT_INDEX = 0x8005F7C0        # beat counter (docs: Exe_FrameUpdateA reads it)
FLOW_PHASE = 0x8005E7B8
STATE = 0x8005E7B4

# case: (ring slot, {registry slot: weight byte}, expected track)
GROUPS = {0: (16, 17), 2: (0, 1, 22), 3: (4, 5, 24), 14: (2, 3, 23), 16: (18, 19), 17: (20, 21)}
def force(ring, want):
    return {s: 0x80 | (100 if s == want else 0) for s in GROUPS[ring]}
CASES = {'neo_heat': (0, force(0, 17), 209), 'neo_comet': (2, force(2, 22), 214), 'neo_shorty': (3, force(3, 24), 219),
         'neo_kelly': (14, force(14, 23), 210), 'neo_bio': (16, force(16, 19), 202), 'neo_roboz': (17, force(17, 21), 205),
         'heat': (0, force(0, 16), 0), 'comet_us': (2, force(2, 0), 2), 'bio': (16, force(16, 18), 9),
         'roboz': (17, force(17, 20), 11)}


def poke(slot, value):
    call('write_memory', address=hex(SONG_RAM + 5 + slot), data=bytes((value,)).hex())


def start_match(slot, weights):
    options()
    for _ in range(4):
        tap('Down', .15)
    tap('Cross', .8)
    assert read(0x8009E58C, 1) == 3
    drv.cpu_level(0, 80)
    drv.cpu_level(1, 80)
    drv.options_row(1)
    tap('Cross', 1)
    wait(STATE, 13)
    time.sleep(1)
    for s, v in weights.items():
        poke(s, v)
    for _ in range(10):
        if read(0x80096CBC) == 3:
            break
        tap('Cross', .8)
    for _ in range(30):
        if read(0x80096F56, 1) == slot:
            break
        tap('Right', .35)
    assert read(0x80096F56, 1) == slot, read(0x80096F56, 1)
    tap('Cross', .3)


def song_started(seconds=90):
    end = time.monotonic() + seconds
    while time.monotonic() < end:
        t = read(XA_PLAYING, 2, signed=True)
        if t not in (-1, 12, 13, 14, 15):
            return t
        time.sleep(.3)
    raise RuntimeError('no stage song')


def run(name):
    slot, weights, want = CASES[name]
    boot(speed=3)
    start_match(slot, weights)
    track = song_started()
    r = dict(case=name, image=str(drv.CUE), track=track, want=want)
    r['chart_sections'] = hex(read(SECTIONS))
    r['first_beat'] = read(FIRST_BEAT, 2, signed=True)
    r['beats'] = read(BEATS, 2, signed=True)
    r['chart_buf'] = rt(CHART_BUF, 64).hex()
    r['song_ram'] = rt(SONG_RAM, 32).hex()
    time.sleep(2.5)                                   # the intro title fades in
    shot(f'{name}_intro', ME / 'shots')
    # play on: beat index and flow phase every 5 s until the result (or 200 s of wall time)
    trace, end = [], time.monotonic() + 200
    while time.monotonic() < end:
        b, phase, xa = read(BEAT_INDEX, 2, signed=True), read(FLOW_PHASE, 4), read(XA_PLAYING, 2, signed=True)
        trace.append((round(time.monotonic(), 1), b, phase, xa))
        if phase != 1 and len(trace) > 3:
            break
        time.sleep(5)
    r['trace'] = trace
    r['max_beat'] = max(t[1] for t in trace)
    shot(f'{name}_end', ME / 'shots')
    return r


if __name__ == '__main__':
    out = ME / 'arcade_rt.json'
    log = json.loads(out.read_text()) if out.exists() else []
    for name in sys.argv[1:]:
        r = run(name)
        print(json.dumps({k: v for k, v in r.items() if k != 'trace'}))
        log.append(r)
        out.write_text(json.dumps(log, indent=1) + '\n', newline='\n')
