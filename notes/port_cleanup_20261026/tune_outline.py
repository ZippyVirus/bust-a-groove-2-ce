import sys
sys.path.insert(0,'tools')
sys.path.insert(0,'notes/port_cleanup_20261026')
import artwork as a
import numpy as np
from PIL import Image,ImageFilter
from lettering_font import options_quantize
from bag2font import read_tim
raw=Image.open('tools/assets/supplied_words/tweaks.png').convert('RGBA')
im=raw.crop(raw.getbbox());v=np.asarray(im,dtype=float);alpha=v[:,:,3]/255
f=v[:,:,1]-v[:,:,0];lo,hi=np.percentile(f[alpha>.99],[10,90]);f=np.clip((f-lo)/(hi-lo),0,1)*alpha
size=(round(im.width*20/im.height),20)
fill=Image.fromarray(np.rint(f*255).astype('uint8')).resize(size,Image.Resampling.LANCZOS)
border=Image.fromarray(np.rint(alpha*255).astype('uint8')).resize(size,Image.Resampling.LANCZOS)
def weight(p):
    b=np.argwhere(p==9);f=np.argwhere(p>=14)
    d=np.sqrt(((b[:,None,:]-f[None,:,:])**2).sum(axis=2).min(axis=1))
    return np.percentile(d,[25,50,75,90])
for grow in np.arange(0,1.001,.01):
    ink=Image.blend(fill,fill.filter(ImageFilter.MaxFilter(3)),float(grow))
    p=options_quantize(ink,border);w=weight(p)
    if np.allclose(w,[2**.5,2,5**.5,3],atol=.05):
        print('match',grow,w);break
else:print('no match')
