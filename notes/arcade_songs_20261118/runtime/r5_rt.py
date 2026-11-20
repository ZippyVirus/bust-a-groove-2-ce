"""Round 5 runtime checks (2026-11-19, user's list). NEW CE driver: cold boots, real pad input, own DuckStation.

    set DUCKSTATION_MCP_URL=http://127.0.0.1:2491/mcp & set BAG2CE_CANDIDATE=<build> & python r5_rt.py CASE...

  menus       Circle on the title menu and in Options backs out (as Triangle), never confirms
  soundtrack  the stage select moved up, the box under it (Heat: 3 songs, Comet: 4 with the bar open: no arrows),
              the slider's speed while held, the marquee scrolling back (Kitty-N's long title), Circle closing
  versus      Title > VS: the moved stage select, Select opens the box under it
Results append to r5_rt.json; screenshots in shots/ (r5_*).
"""
import json, struct, sys, time
from pathlib import Path
ME = Path(__file__).resolve().parent
ROOT = ME.parents[2]
sys.path.insert(0, str(ME))
sys.path.insert(0, str(ROOT / 'notes/soundtrack_menu_20261118/runtime'))
sys.path.insert(0, str(ROOT / 'tools'))
import arcade_rt as A
from arcade_rt import read, tap, call, shot, boot, wait
import st
import stage_soundtrack_rt as R
import vs_songs_rt as V

SHOTS = ME / 'shots'
STATE = 0x8005E7B4


def pkg():
    """The package's st struct (round 5 layout: marquee_back after marquee_wait)."""
    v = struct.unpack('<17i', A.drv.rt(st.ST, 68))
    names = ['ui', 't', 'list', 'inited', 'saved', 'bar_t', 'start_t', 'repeat', 'hold', 'focus', 'preview', 'pos',
             'marquee', 'marquee_wait', 'marquee_back', 'value']
    return dict(zip(names, v))


def hold(button, frames):
    call('press_button', button=button, slot=0, duration_frames=frames)
    time.sleep(frames / 60 + .3)
    call('release_button', button=button, slot=0)


def case_menus():
    out = dict(case='menus', image=str(A.drv.CUE))
    boot(speed=2)
    out['title'] = read(STATE)
    tap('Circle', 1.5)
    out['title_after_circle'] = read(STATE)
    shot('r5_title_after_circle', SHOTS)
    boot(speed=2)
    A.options()
    out['options'] = read(STATE)
    tap('Circle', 2.0)
    out['options_after_circle'] = read(STATE)
    shot('r5_options_after_circle', SHOTS)
    return out


def case_soundtrack():
    out = dict(case='soundtrack', image=str(A.drv.CUE))
    boot(speed=3)
    st.to_sound_options(0)
    st.open_soundtrack()
    time.sleep(2.0)
    call('set_speed', speed=1)
    out['panel'] = struct.unpack('<6h', A.drv.rt(0x80096F5C + 24, 12))
    shot('r5_st_stage', SHOTS)
    assert R.to_stage(0, out)
    tap('Cross', 1.5)
    shot('r5_st_heat', SHOTS)
    tap('Circle', 1.5)                                    # closes Heat's box
    assert R.to_stage(2, out)
    tap('Cross', 1.5)
    shot('r5_st_comet', SHOTS)
    for _ in range(3):
        tap('Down', .5)
    tap('Cross', 1.2)                                     # the bar under the fourth title
    shot('r5_st_comet_bar', SHOTS)
    out['bar_open'] = pkg()
    v0 = pkg()['value']
    hold('Right', 20)
    v1 = pkg()['value']
    hold('Left', 20)
    v2 = pkg()['value']
    out['slider'] = dict(start=v0 >> 8, after_right_20=v1 >> 8, after_left_20=v2 >> 8)
    tap('Circle', 1.0)
    out['after_circle_bar'] = pkg()['ui']
    tap('Circle', 1.2)
    out['after_circle_list'] = pkg()['ui']
    # the marquee: stage 5's first title (HAPPY HEART IN THE SUNSHINE, 185 texels) is wider than a row (141)
    assert R.to_stage(5, out)
    tap('Cross', 1.2)
    trace = []
    # follow the focused row's marquee for 14 s: rest, out, rest, back (no jump), rest
    t0 = time.time()
    while time.time() - t0 < 14:
        s = pkg()
        trace.append((round(time.time() - t0, 2), s['focus'], s['marquee'], s['marquee_back']))
        time.sleep(.2)
    out['marquee_trace'] = trace
    jumps = [(a, b) for a, b in zip(trace, trace[1:]) if a[2] - b[2] > 3]
    out['marquee_jumps'] = jumps
    shot('r5_st_marquee', SHOTS)
    tap('Circle', 1.2)
    tap('Circle', 3.5)
    out['after_exit'] = dict(state=read(STATE), submenu=read(0x80191AB8, 1))
    return out


def case_versus():
    out = dict(case='versus', image=str(A.drv.CUE))
    out['entry'] = V.to_stage_select()
    call('set_speed', speed=1)
    assert V.to_stage(2)
    out['panel'] = struct.unpack('<6h', A.drv.rt(0x80096F5C + 24, 12))
    shot('r5_vs_stage', SHOTS)
    tap('Select', 1.5)
    out['open'] = V.package()
    shot('r5_vs_list', SHOTS)
    tap('Circle', 1.2)
    out['after_circle'] = V.package()
    return out


if __name__ == '__main__':
    path = ME / 'r5_rt.json'
    log = json.loads(path.read_text()) if path.exists() else []
    for name in sys.argv[1:]:
        r = {'menus': case_menus, 'soundtrack': case_soundtrack, 'versus': case_versus}[name]()
        print(json.dumps({k: v for k, v in r.items() if k != 'marquee_trace'}))
        log.append(r)
        path.write_text(json.dumps(log, indent=1) + '\n', newline='\n')
