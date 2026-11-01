"""FIRST GROOVE texture integrity in VS stage select with two BAG1 fighters (ring moved through all stages)."""
import json, struct, time
from pathlib import Path
from css import *
import drv
ROOT = Path(__file__).resolve().parents[3]
tim = (ROOT / 'tools/assets/select/first_groove.tim').read_bytes()[20:]
res = {}
def label_ok():
    p = call('read_vram_region', x=960, y=376, width=33, height=16, format='raw')['output_path']
    return open(p, 'rb').read() == tim
boot(speed=2); two_player(); time.sleep(1)
choose(18, side=0); choose(21, side=1)
res['select'] = label_ok()
tap('Cross', .8, 0); tap('Cross', .6, 0); tap('Cross', .8, 1); tap('Cross', 1.5, 1)
for _ in range(10):
    if read(SELECT) == 3: break
    time.sleep(.3)
ok = []
for k in range(17):
    tap('Right', .5)
    ok.append(label_ok())
snap('vram_label_stage_select')
res['stage_select_every_slot'] = ok
print(json.dumps(res))
(Path(__file__).parent / 'vram_label.json').write_text(json.dumps(res) + '\n')
