"""Render the TIM children of BAG1 USA ST_HIRO.DFS to PNG (research; needs Pillow): python tims.py OUTDIR"""
import struct,sys
from PIL import Image
def kids(b):
    n=struct.unpack_from('<I',b,4)[0]; return [b[o:o+s] for o,s in (struct.unpack_from('<II',b,8+8*i) for i in range(n))]
K=kids(open('C:/Bust a Groove 2 CE/extracted/BAG1_USA/STAGEE/ST_HIRO.DFS','rb').read())
for i in range(2,7):
    t=K[i]; fl=struct.unpack_from('<I',t,4)[0]; off=8; cl=None; ncl=0
    if fl&8:
        n=struct.unpack_from('<I',t,off)[0]; cx,cy,cw,ch=struct.unpack_from('<4H',t,off+4); cl=[struct.unpack_from('<H',t,off+12+2*k)[0] for k in range(cw*ch)]; ncl=(cw,ch,cx,cy); off+=n
    n=struct.unpack_from("<I",t,off)[0] if off<len(t) else 0; x,y,w,h=struct.unpack_from("<4H",t,off+4) if n else (0,0,0,0); px=t[off+12:off+12+w*2*h]
    if not w: print(i,"clut only",ncl); continue
    _=struct.unpack_from('<4H',t,off+4); px=t[off+12:off+12+w*2*h]
    bpp=fl&7; W=w*4 if bpp==0 else w*2 if bpp==1 else w
    print(i,'flags',fl,'img',x,y,w,h,'clut',ncl,'W',W)
    im=Image.new('RGB',(W,h))
    for yy in range(h):
        for xx in range(W):
            v=(px[yy*w*2+xx//2]>>(4*(xx&1))&15) if bpp==0 else px[yy*w*2+xx]
            c=cl[v] if cl else v
            im.putpixel((xx,yy),((c&31)*8,(c>>5&31)*8,(c>>10&31)*8))
    im.save(f'{sys.argv[1]}/tim{i}.png')
