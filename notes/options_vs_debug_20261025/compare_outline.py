import sys,json
from pathlib import Path
sys.path.insert(0,'tools')
from bag2font import children,read_tim
import numpy as np
native=read_tim(children(children(Path('extracted/USA/BUST2.BIN').read_bytes())[11])[1])[0][:25,:220]
new=read_tim(Path('tools/assets/options/retail/tweaks.tim').read_bytes())[0]
results={}
for name,pix in [('native',native),('tweaks',new)]:
 fill=np.argwhere(pix>=14);outline=np.argwhere(pix==9)
 distances=np.sqrt(((outline[:,None,:]-fill[None,:,:])**2).sum(axis=2).min(axis=1))
 results[name]=dict(outline_pixels=len(outline),distance_to_fill_percentiles=np.percentile(distances,[0,25,50,75,90,100]).tolist())
print(results)
Path('notes/options_vs_debug_20261025/outline_comparison.json').write_text(json.dumps(results,indent=2)+'\n')
