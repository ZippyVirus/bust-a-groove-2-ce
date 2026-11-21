"""Input window per bar at two stage tempos (NEW CE 2026-11-21, user request "Correct Stage BPM Dependency").

Measures, in the running game, the time a command's preliminary inputs get: from the window opening
(SideAnim[0] +0x00, PadJudge_OpenWindow: the frame clock + g_InputWindowDelay after Command_SelectNext) to the
bar's 4th beat minus the Good window (Match_UpdateFrame's judgement frame jt; the preliminaries count only before it,
PadJudge_CountCommandSteps). Also the stage id, the chart's frames per beat and the bar length. Cold boot per stage;
CPU vs CPU in VERSUS (the window is opened for both sides the same way).

    python notes/combat_rebalance_20261117/runtime/window_probe.py [ring slot ...]   # default: 14 (stage 4), 19 (stage 6)
Writes runtime/window_probe.json.
"""
import json, os, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
os.environ['DUCKSTATION_MCP_URL'] = os.environ.get('COMBAT_MCP_URL', 'http://127.0.0.1:2433/mcp')
os.environ.setdefault('BAG2CE_CANDIDATE', str(ROOT / 'BAG2_build/tests/combat-rebalance-b'))
sys.path.insert(0, str(ROOT / 'notes/gaso_port/runtime'))
import drv  # noqa: E402

SA, BEATS, BARBEAT, GOOD, CLOCK = 0x8005E2E8, 0x8005F7E0, 0x8005FB74, 0x8005FBF1, 0x8008A354


def measure(slot, bars=24):
    drv.boot(speed=2)
    drv.debug_stage(slot, obj=4, p1_cpu=80, p2_cpu=80)
    drv.call('set_speed', speed=1)
    end = time.monotonic() + 150
    while time.monotonic() < end and drv.read(0x8005E7BC) != 3:
        time.sleep(.3)
    time.sleep(4)
    stage, good = drv.read(0x8005FB56, 2), drv.read(GOOD, 1, True)
    out, last = [], None
    end = time.monotonic() + 120
    while len(out) < bars and time.monotonic() < end:
        bb = drv.read(BARBEAT, 2, True)
        if bb != last and bb > 0:
            beats = [drv.read(BEATS + 2 * (bb + k), 2) for k in range(5)]
            time.sleep(.15)                          # the next command is chosen after the bar's judgement
            opened = drv.read(SA, 4, True)
            out.append(dict(bar_beat=bb, beat_frames=[beats[k + 1] - beats[k] for k in range(4)],
                            window_open=opened, judge=beats[3] - good, window=beats[3] - good - opened))
            last = bb
        time.sleep(.05)
    return dict(slot=slot, stage=stage, good_window=good, bars=out)


def main(argv):
    slots = [int(a) for a in argv] or [14, 19]
    res = [measure(s) for s in slots]
    (HERE / 'window_probe.json').write_text(json.dumps(res, indent=1))
    for r in res:
        w = [b['window'] for b in r['bars'] if 0 < b['window'] < 400]
        fpb = [f for b in r['bars'] for f in b['beat_frames']]
        print(f'stage {r["stage"]}: frames per beat {min(fpb)}..{max(fpb)}, window {min(w) if w else None}..'
              f'{max(w) if w else None} frames over {len(w)} bars (Good window {r["good_window"]})')


if __name__ == '__main__':
    main(sys.argv[1:])
