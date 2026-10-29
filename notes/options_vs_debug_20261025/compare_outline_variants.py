import sys,json
from pathlib import Path
sys.path.insert(0,'tools')
from lettering_font import studio_font,options_pixels
from bag2font_vectors import layout
import numpy as np
base=json.loads(Path('BAG2_build/generated/typeface/font.json').read_text())
for radius in (3,4,5):
 font=studio_font({**base,'outline':radius});_,_,_,w,h=layout('OPTION MODE',font)
 font['options_metrics']={'scale_x':208/w,'scale_y':20/h}
 pix=options_pixels('TWEAKS',font)
 fill=np.argwhere(pix>=14);outline=np.argwhere(pix==9)
 d=np.sqrt(((outline[:,None,:]-fill[None,:,:])**2).sum(axis=2).min(axis=1))
 print(radius,pix.shape,len(outline),np.percentile(d,[25,50,75,90,100]))
