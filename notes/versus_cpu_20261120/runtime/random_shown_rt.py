"""Which dancers the RANDOM cell's portrait shows (NEW CE driver, 2026-11-22, user: "ensure the portraits correctly
reflect what characters are actually unlocked"). Cold boot, ONE PLAYER, cursor on RANDOM, then the select's masks and
the package's random_shown / panel colour sampled every frame. My own DuckStation (MCP 2517, [Pad2] None).

    set DUCKSTATION_MCP_URL=http://127.0.0.1:2517/mcp & set BAG2CE_CANDIDATE=<build> & python random_shown_rt.py [frames] [locked]

locked: the save's unlock flags (8004F667..8004F66E: Pander, Robo-Z, the six secret dancers) cleared in RAM at the title,
as on a new card, before the select reads them.
"""
import json, struct, sys, time
from pathlib import Path
ME = Path(__file__).resolve().parent
sys.path.insert(0, str(ME.parents[2] / 'notes/gaso_port/runtime'))
import drv
from drv import tap, call, boot, wait, cursor, rt, write

STATE = 0x8005E7B4
SCREEN, COLORS, PACKAGE = 0x80096CBC, 0x800A2E80, 0x800CB200

if __name__ == '__main__':
    n = int(sys.argv[1]) if len(sys.argv) > 1 else 300
    locked = 'locked' in sys.argv[2:]
    boot(speed=3)
    if locked:
        write(0x8004F667, bytes(8))
    tap('Cross', 1.5)
    wait(STATE, 13, 30)
    time.sleep(1.5)
    call('set_speed', speed=1)
    tap('Left', .5); tap('Up', .8)
    s = rt(SCREEN, 0x18)
    unlocked, selectable = struct.unpack('<II', s[0x10:0x18])
    st = struct.unpack('<I', rt(PACKAGE + 20, 4))[0]
    call('pause')
    seen, colours = {}, set()
    for i in range(n):
        call('frame_step')
        o = rt(st + 0x15, 1)[0]
        seen[o] = seen.get(o, 0) + 1
        colours.add(rt(COLORS + 4 * 23, 4).hex())
    out = dict(locked_card=locked, cursor=cursor(0), unlocked=hex(unlocked), selectable=hex(selectable), shown=dict(sorted(seen.items())),
               locked_shown=[o for o in seen if not selectable >> o & 1], panel_colours=len(colours))
    print(json.dumps(out))
