import sys,json
from pathlib import Path
sys.path.insert(0,'tools')
from lettering_font import options_font,options_pixels
from bag2font import lettering_palettes,write_outputs,make_studio
base=json.loads(Path('BAG2_build/generated/typeface/font.json').read_text());font=options_font(base);pal=lettering_palettes()['options']
for name in ('tweaks','soundtrack','debug','rivals'):
 pix=options_pixels(name.upper(),font)
 write_outputs(Path('notes/options_vs_debug_20261025')/(name+'_retail'),pix,pal,(0,0))
 print(name,pix.shape)
make_studio(Path('BAG2_build/generated/typeface'),base)
