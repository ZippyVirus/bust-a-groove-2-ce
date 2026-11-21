"""Layout probe (2026-11-19, round 5): the stage select's sprite records and a VRAM dump on the SOUNDTRACK screen, for
the box-below-the-stage layout and the stray pixels under the Korean titles. NEW CE probe.

    set DUCKSTATION_MCP_URL=... & set BAG2CE_CANDIDATE=<build> & python layout_probe.py
"""
import json, struct, sys, time
from pathlib import Path
ME = Path(__file__).resolve().parent
ROOT = ME.parents[2]
sys.path.insert(0, str(ME))
sys.path.insert(0, str(ROOT / 'notes/soundtrack_menu_20261118/runtime'))
import arcade_rt as A
from arcade_rt import boot, call
import st


def sprite(a):
    b = A.drv.rt(a, 48)
    u, v, w, h, clut, tpage = struct.unpack_from('<BBhhHH', b, 0xE)
    return dict(u=u, v=v, w=w, h=h, clut=hex(clut), tpage=hex(tpage))


boot(speed=3)
st.to_sound_options(0)
st.open_soundtrack()
time.sleep(2.0)
out = dict(preview=sprite(0x800964F0), ui={k: sprite(0x80096820 + 48 * k) for k in range(11)},
           panels=[struct.unpack_from('<6h', A.drv.rt(0x80096F5C + 12 * k, 12)) for k in range(3)])
call('dump_vram', path=str(ME / 'vram_layout.bin'), format='bin')
(ME / 'layout_probe.json').write_text(json.dumps(out, indent=1) + '\n')
print(json.dumps(out))
