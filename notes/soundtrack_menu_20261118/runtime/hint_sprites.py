"""Read the Options sprite records (8009BEF8, 0x30 each) on SOUND OPTION: the hint icons (record 1), OK (2), EXIT (10)."""
import json, struct, sys
sys.path.insert(0, __import__('os').path.dirname(__file__))
from st import *   # noqa
import st

boot()
to_sound_options(0)
out = {}
for k in range(0, 16):
    b = rt(0x8009BEF8 + 0x30 * k, 0x30)
    name, u04, cx, cy, px, py = struct.unpack_from('<I5h', b, 0)
    u, v, w, h, clut, tpage = struct.unpack_from('<BBhhHH', b, 14)
    rect_c = struct.unpack_from('<4h', b, 32); rect_p = struct.unpack_from('<4h', b, 40)
    out[k] = dict(clut_xy=(cx, cy), pix_xy=(px, py), uv=(u, v), wh=(w, h), clut=clut, tpage=tpage,
                  clut_rect=rect_c, pix_rect=rect_p)
    print(k, out[k])
snap('hint_sound_options')
(st.ME / 'hint_sprites.json').write_text(json.dumps(out, indent=1) + '\n', newline='\n')
