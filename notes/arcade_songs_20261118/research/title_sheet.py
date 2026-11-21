import sys, glob
from PIL import Image
import numpy as np
def best(prefix):
    out=None
    for f in sorted(glob.glob(f'notes/arcade_songs_20261118/runtime/shots/{prefix}_[0-9].png')):
        im=Image.open(f).convert('RGB'); w,h=im.size
        c=im.crop((int(w*0.45),int(h*0.15),w,int(h*0.27)))
        a=np.asarray(c).astype(int)
        score=((a[:,:,1]>140)&(a[:,:,2]>140)&(a[:,:,0]<100)).sum()
        if out is None or score>out[0]: out=(score,c,f)
    return out
rows=[]
for p in sys.argv[2:]:
    s,c,f=best(p); print(p,s,f); rows.append(c)
W=max(r.size[0] for r in rows); sh=Image.new('RGB',(W,sum(r.size[1] for r in rows))); y=0
for r in rows: sh.paste(r,(0,y)); y+=r.size[1]
sh.save(sys.argv[1])
