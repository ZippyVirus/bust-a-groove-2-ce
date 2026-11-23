"""SOUNDTRACK on the VERSUS stage select layout (NEW CE driver, 2026-11-23, user: "Soundtrack should take the stage select,
its layout, and how the track menu pops open and closes, moving the stage select up"). Cold boot, Options > SOUND OPTION
> SOUNDTRACK, then frame by frame: the stage select at rest, Select (the track menu opening, the stage pushed up), a few
frames open, Triangle (closing). Frames in shots/st_layout/NNN.png and the stage panel's y per frame; with `vs` the
same on the VERSUS stage select for comparison (shots/vs_layout/). My own DuckStation (MCP 2517, [Pad2] None).

    set DUCKSTATION_MCP_URL=http://127.0.0.1:2517/mcp & set BAG2CE_CANDIDATE=<build> & python st_layout_rt.py [st|vs]
"""
import json, struct, sys, time
from pathlib import Path
ME = Path(__file__).resolve().parent
sys.path.insert(0, str(ME.parents[2] / 'notes/gaso_port/runtime'))
sys.path.insert(0, str(ME.parents[2] / 'notes/soundtrack_menu_20261118/runtime'))
import drv
from drv import boot, read, rt, call, tap, wait

STATE, PANEL_Y = 0x8005E7B4, 0x80096F5C + 2 * 0xC + 2


def frames(folder, pad, n, ys, start):
    """n stepped frames, pad pressed on the first (held 3 frames by press_button)."""
    if pad:
        call('press_button', button=pad, slot=0, duration_frames=3)
    for i in range(n):
        call('frame_step')
        call('take_screenshot', path=str(folder / f'{start + i:03d}.png'))
        ys.append(struct.unpack('<h', rt(PANEL_Y, 2))[0])
    return start + n


def run(case):
    folder = (ME / 'shots' / f'{case}_layout').resolve()
    folder.mkdir(parents=True, exist_ok=True)
    for f in folder.glob('*.png'):
        f.unlink()
    boot(speed=3)
    if case == 'st':
        import st
        st.to_sound_options(0)
        st.open_soundtrack()
    else:
        tap('Down', .4); tap('Cross', 1.5)
        wait(STATE, 13, 20)
        time.sleep(1.5)
        tap('Cross', 1.5); tap('Cross', 2.0); tap('Cross', 1.5); tap('Cross', 1.5); tap('Cross', 3.0)   # to the stage select
    call('set_speed', speed=1)
    time.sleep(2.5)
    call('pause')
    ys = []
    k = frames(folder, None, 6, ys, 0)                      # at rest
    k = frames(folder, 'Select', 30, ys, k)                 # opening, then open
    k = frames(folder, 'Triangle', 24, ys, k)               # closing
    print(json.dumps(dict(case=case, panel_y=ys)))


if __name__ == '__main__':
    for case in sys.argv[1:] or ['st']:
        run(case)
