import sys,json
from pathlib import Path
sys.path.insert(0,'tools')
import hamm_assets as h
from hamm_studio import Plan
from tim2png import tim_to_images
from bpe import decompress
source=h.f.kids(decompress((h.f.BAG1/'DFS1/SELECT_E.BPE').read_bytes()))[10]
tim_to_images(source)[0].save(h.ROOT/'tools/assets/hamm/select_art.png')
p=Plan();raw=h.reviewed_select_art()
assert len(raw)==0x90a0
assert p.get('CE Select Assets and Hooks',0x800ad800,0x90a0)==h.select_art()
p.put('CE Select Assets and Hooks',0x800ad800,raw,'Original BAG1 Hamm select portrait, fixed existing TIM layout',False)
Path('notes/port_cleanup_20261026/portrait_plan.json').write_text(json.dumps(p.changes,indent=2)+'\n')
