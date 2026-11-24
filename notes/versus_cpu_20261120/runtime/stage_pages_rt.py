"""SOUNDTRACK's stage page next to the VERSUS stage select (NEW CE driver, 2026-11-23, user: "ensure the soundtrack menu
inherents from the versus screen stage select"). Screenshots shots/sp_*: SOUNDTRACK settled, after Down / Cross; VERSUS
stage select (controller 1: P1 Heat, the CPU P2 steered to Heat), after Square (TRACKS). My own DuckStation (MCP 2517).

    set DUCKSTATION_MCP_URL=http://127.0.0.1:2517/mcp & set BAG2CE_CANDIDATE=<build> & python stage_pages_rt.py [st|vs]
"""
import sys, time
from pathlib import Path
ME = Path(__file__).resolve().parent
sys.path.insert(0, str(ME.parents[2] / 'notes/gaso_port/runtime'))
sys.path.insert(0, str(ME.parents[2] / 'notes/soundtrack_menu_20261118/runtime'))
import drv
from drv import boot, read, shot, call, tap, wait

STATE = 0x8005E7B4
SHOTS = (ME / 'shots').resolve()


def soundtrack():
    import st
    boot(speed=3)
    st.to_sound_options(0)
    st.open_soundtrack()
    call('set_speed', speed=1)
    time.sleep(3)
    shot('sp_st_0', SHOTS)
    for k, b in enumerate(('Down', 'Cross', 'Down', 'Square')):
        tap(b, 1.2)
        shot(f'sp_st_{k + 1}_{b}', SHOTS)


def versus():
    boot(speed=3)
    tap('Down'); tap('Cross', 1.5)
    wait(STATE, 13, 30)
    time.sleep(1.5)
    call('set_speed', speed=1)
    tap('Cross', 2.0)                              # P1 Heat: P2 the CPU
    tap('Cross', 2.0)                              # P1 command box: NORMAL
    tap('Cross', 2.0)                              # the CPU on Comet decided
    tap('Cross', 2.0)                              # its command box -> CPU LEVEL
    tap('Cross', 3.0)                              # level decided: the stage select
    shot('sp_vs_0', SHOTS)
    for k, b in enumerate(('Square', 'Down', 'Square')):
        tap(b, 1.2)
        shot(f'sp_vs_{k + 1}_{b}', SHOTS)


if __name__ == '__main__':
    for case in sys.argv[1:] or ['st', 'vs']:
        (soundtrack if case == 'st' else versus)()
