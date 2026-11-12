"""JAMMER hint: gone four beats before a solo (CE timing_display.c hint_word, 2026-11-12).

Cold boot of BAG2_build/tests/jammer-hint over DuckStation MCP, real pad input, Options > DEBUG
STAGE SELECT with both CPU levels 80, no save states, no RAM writes. Frame-steps the approach
to the first solo and records each side's Attack/Parry hint alpha (CE_ActionHints[s].fade[1])
against the chart timestamps BeatTimes[end-5] (four beats before) and BeatTimes[end-1] (solo).

    python solo_probe.py [stage_slot]
"""
import json, os, struct, sys, time
from pathlib import Path
PROBE = Path(__file__).resolve().parent
WT = PROBE.parents[1]
MAIN = Path('C:/Bust a Groove 2 CE')
os.environ.setdefault('BAG2CE_CANDIDATE', str(MAIN / 'BAG2_build/tests/jammer-hint'))
sys.path.insert(0, str(MAIN / 'notes/css_variants_20261101/runtime'))
from css import *  # noqa: F401,F403
import drv

SLOT = int(sys.argv[1]) if len(sys.argv) > 1 else 0
SHOTS = PROBE / 'shots'; SHOTS.mkdir(exist_ok=True)
sym = json.loads((WT / 'decomp/timing_display/imported.json').read_text())['symbols']
HINTS = sym['CE_ActionHints']
CLOCK, BEATS, AHEAD, LEFT, NEXT, TURN = 0x8008A354, 0x8005F7E0, 0x8005FBDA, 0x8005FB48, 0x8005FC0D, 0x8005FB4A
SIDE = 0x8005FC18


def s16(a): return struct.unpack('<h', raw(a, 2))[0]
def beat(i): return s16(BEATS + i * 2)


def step():
    call('frame_step'); end = time.monotonic() + 5
    while call('wait_for_pause').get('status') != 'paused':
        assert time.monotonic() < end, 'frame step timeout'
        time.sleep(.02)


boot(speed=2)
debug_stage(SLOT, p1_cpu=80, p2_cpu=80)
call('set_speed', speed=4)
end_t = time.monotonic() + 240
while True:
    assert time.monotonic() < end_t, 'no solo approach'
    if read(0x8005E7BC) == 3 and read(TURN, 1) == 3 and read(NEXT, 1) in (1, 2) and read(CLOCK) > 0:
        end = s16(AHEAD) + s16(LEFT)
        four, two, solo = beat(end - 5), beat(end - 3), beat(end - 1)
        if 0 < four and read(CLOCK) < four - 60:
            break
    time.sleep(.05)
while read(CLOCK) < four - 75:
    time.sleep(.01)
call('pause'); call('set_speed', speed=1)
# Re-derive the section end while paused: the two counters read separately on a running
# system can straddle a beat (2026-11-12 slot 1 run was one beat early).
end = s16(AHEAD) + s16(LEFT); four, two, solo = beat(end - 5), beat(end - 3), beat(end - 1)
rows = []; shots = []; last = None
while True:
    step()
    clock = read(CLOCK); h = raw(HINTS, 12); side = raw(SIDE, 100)
    row = dict(clock=clock, turn=read(TURN, 1), alpha=[h[5], h[11]], word=[h[3], h[9]],
               stock=[side[0x1B], side[0x32 + 0x1B]], attack_state=[side[0x2C], side[0x32 + 0x2C]])
    rows.append(row)
    key = tuple(row['alpha'])
    if key != last or clock in (four, two):
        shots.append(shot(f'clock_{clock}_alpha_{row["alpha"][0]}_{row["alpha"][1]}', SHOTS).name); last = key
    if row['turn'] != 3 and clock > solo + 4:
        break
    assert len(rows) < 600, 'solo never started'
shown_before = [r for r in rows if r['clock'] < four - 12 and any(a == 128 and w == 6 for a, w in zip(r['alpha'], r['word']))]
late = [r for r in rows if r['clock'] >= four and any(r['alpha'])]
report = dict(image=str(drv.CUE), stage_slot=SLOT, four_beats_before=four, two_beats_before=two, solo=solo,
              beat_ticks=(solo - four) / 4, jammer_full_before=len(shown_before), visible_after_four=len(late),
              first_zero=[next((r['clock'] for r in rows if r['clock'] >= four - 12 and r['alpha'][s] == 0), None) for s in (0, 1)],
              shots=shots, rows=rows,
              disc_sha256=json.loads((drv.CUE.parent / 'BUILD.json').read_text()).get('BAG2CE_USA.bin'))
(PROBE / f'solo_probe_slot{SLOT}.json').write_text(json.dumps(report, indent=2) + '\n')
print({k: v for k, v in report.items() if k not in ('rows', 'shots')})
turn_change = next(r['clock'] for r in rows if r['turn'] != 3)
print('turn change', turn_change)
print('PASS' if shown_before and not late and abs(turn_change - solo) <= 6 else 'FAIL')
