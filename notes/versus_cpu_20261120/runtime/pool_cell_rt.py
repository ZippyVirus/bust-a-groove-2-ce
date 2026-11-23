"""The RANDOM cell (object 23) in the Character Pool editor (NEW CE driver, 2026-11-22, user: "Ensure that random is not
a character that appears in the pool select menu, have its icon gone there"). Cold boot, Options > TWEAKS > RIVALS >
CHARACTER POOL (RANDOM SELECT must be ON on the card), screenshot, the masks and icon 23's position. My own DuckStation
(MCP 2517, [Pad2] None).

    set DUCKSTATION_MCP_URL=http://127.0.0.1:2517/mcp & set BAG2CE_CANDIDATE=<build> & python pool_cell_rt.py [name]
"""
import json, struct, sys
from pathlib import Path
ME = Path(__file__).resolve().parent
sys.path.insert(0, str(ME.parents[2] / 'notes/gaso_port/runtime'))
import drv
from drv import boot, options, read, rt, shot, call, tap

SCREEN, ICONS = 0x80096CBC, 0x80097000

if __name__ == '__main__':
    name = sys.argv[1] if len(sys.argv) > 1 else 'pool'
    boot(speed=3)
    options()
    for _ in range(3):                           # Options: TWEAKS is the 4th row
        tap('Down', .15)
    tap('Cross', .8)
    tap('Cross', .8)                             # TWEAKS: RIVALS, the first row (page 5)
    out = dict(page=read(0x8009E58C, 1), random_select=read(0x8004F687, 1) & 0x10)
    drv.pool()
    call('set_speed', speed=1)
    s = rt(SCREEN, 0x18)
    out.update(marker=read(0x8002ED48, 1), unlocked=hex(struct.unpack('<I', s[0x10:0x14])[0]),
               selectable=hex(struct.unpack('<I', s[0x14:0x18])[0]))
    shot('pool_' + name, (ME / 'shots').resolve())
    out['icon_y'] = {k: struct.unpack('<h', rt(ICONS + 0x0C + k * 0x1C + 2, 2))[0] for k in (6, 22, 23)}
    print(json.dumps(out))
