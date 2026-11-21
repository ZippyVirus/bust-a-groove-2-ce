"""Side check (not this feature): where TWEAKS > SOUNDTRACK stores COMET's JP bit in the expanded save. NEW CE driver."""
import json
from debug_rt import *       # noqa: F401,F403

boot(speed=2)
before = save_bytes()
drv.options()
for _ in range(3):
    tap('Down', .15)
tap('Cross', 1.0)                         # TWEAKS
assert read(PAGE_STATE, 1) == 1, page()
drv.options_row(0); tap('Cross', 1.0)     # SOUNDTRACK
assert read(PAGE_STATE, 1) == 2, page()
drv.options_row(2)                        # COMET
tap('Cross', 1.0); tap('Down', .4); tap('Cross', .8)
ptr = 0x800548CC
b = drv.rt(ptr, 0x94)
out = dict(before=before, plus37=hex(b[0x37]), plus47=hex(b[0x47]), shot=shot('soundtrack_comet_jp', SH).name)
print(out)
RESULTS['soundtrack_probe'] = out
OUT.write_text(json.dumps(RESULTS, indent=1) + '\n', newline='\n')
