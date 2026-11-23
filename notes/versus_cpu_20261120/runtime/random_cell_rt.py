"""The RANDOM cell (object 23) on every select (NEW CE driver, 2026-11-23, user: "Yes, hide it everywhere": no tile where
RANDOM is not offered). Cold boot per case, then the masks, icon 23's y (400 = hidden) and a screenshot shots/cell_<case>.
My own DuckStation (MCP 2517, [Pad2] None).

    set DUCKSTATION_MCP_URL=http://127.0.0.1:2517/mcp & set BAG2CE_CANDIDATE=<build> & python random_cell_rt.py case..

soundtrack  Options > SOUND OPTION > SOUNDTRACK (marker 5): hidden
practice    Title > PRACTICE (game type 3): hidden
pool        Options > TWEAKS > RIVALS > CHARACTER POOL (marker 4): hidden
onep        ONE PLAYER: RANDOM's tile shown (y 140)
versus      VERSUS: RANDOM's tile shown
"""
import json, struct, sys, time
from pathlib import Path
ME = Path(__file__).resolve().parent
sys.path.insert(0, str(ME.parents[2] / 'notes/gaso_port/runtime'))
sys.path.insert(0, str(ME.parents[2] / 'notes/soundtrack_menu_20261118/runtime'))
import drv
from drv import boot, options, read, rt, shot, call, tap, wait

STATE, SCREEN, ICONS = 0x8005E7B4, 0x80096CBC, 0x80097000


def look(case):
    time.sleep(1.5)
    s = rt(SCREEN, 0x18)
    shot('cell_' + case, (ME / 'shots').resolve())
    return dict(case=case, marker=read(0x8002ED48, 1), game_type=read(0x8005E6A4, 2),
                unlocked=hex(struct.unpack('<I', s[0x10:0x14])[0]),
                icon23_y=struct.unpack('<h', rt(ICONS + 0x0C + 23 * 0x1C + 2, 2))[0])


def soundtrack():
    import st
    st.to_sound_options(0)
    st.open_soundtrack()


def practice():
    tap('Down'); tap('Down'); tap('Cross', 1.5)
    wait(STATE, 13, 30)


def pool():
    options()
    for _ in range(3):
        tap('Down', .15)
    tap('Cross', .8)
    tap('Cross', .8)                                 # TWEAKS: RIVALS, the first row
    drv.pool()


def onep():
    tap('Cross', 1.5)
    wait(STATE, 13, 30)


def versus():
    tap('Down'); tap('Cross', 1.5)
    wait(STATE, 13, 30)


if __name__ == '__main__':
    out = []
    for case in sys.argv[1:] or ['soundtrack', 'practice', 'pool', 'onep', 'versus']:
        boot(speed=3)
        globals()[case]()
        call('set_speed', speed=1)
        r = look(case)
        print(json.dumps(r))
        out.append(r)
