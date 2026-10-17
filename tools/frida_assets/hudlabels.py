"""Export the in-game HUD name labels (o4 table 0x8009EB20) as PNG using the HUD CLUT (BUST2 #8 child 2, CLUT (976,64) rows)."""
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import bag
from b2lib import *
from PIL import Image
o4=bag.OVL[4]; ex=bag.exe
ovl_tbl=[ex.u16(0x80056778+2*i) for i in range(72)]   # [costume][side][18]
hudpal=tim_idx(children(entry(8))[2]) if False else None
c=children(entry(8))[2]
fl=struct.unpack_from('<I',c,4)[0]; ln,cx,cy,cw,ch=struct.unpack_from('<I4H',c,8)
pal=np.frombuffer(c[20:20+cw*ch*2],'<u2').reshape(ch,cw)
def rgba(v): r,g,b,a=tim2png.c16(int(v)); return (r,g,b,a)
names='HEAT STRIKE COMET TSUTOMU KELLY SHORTY PANDER KITTY-N HIRO BI-O CAPOEIRA ROBO-Z COLUMBO SUSHIBOY CHICHI MICHAEL McLOAD HUSTLE'.split()
os.makedirs('hud_labels',exist_ok=True)
rows=[]
for cos in range(2):
  for i in range(18):
    a=0x8009EB20+cos*108+i*6
    u,v,w,h=[o4.u8(a+k) for k in range(4)]; slot=o4.u16(a+4)
    e=ovl_tbl[cos*36+i]
    tims=[x for x in children(entry(e)) if kind(x)=='TIM' and timinfo(x)['img'][:2]!=(960,200)]
    idx,_=tim_idx(tims[slot])
    crop=idx[v:v+h,u:u+w]
    np.save(f'hud_labels/c{cos}_{i:02d}_{names[i]}.npy',crop)
    for prow in (5,):
        im=Image.new('RGBA',(w,h)); im.putdata([rgba(pal[prow][x]) for x in crop.flatten()])
        im.save(f'hud_labels/c{cos}_{i:02d}_{names[i]}.png')
        im.resize((w*4,h*4),Image.NEAREST).save(f'hud_labels/c{cos}_{i:02d}_{names[i]}_x4.png')
    rows.append((cos,i,names[i],e,slot,u,v,w,h))
    print(cos,i,names[i],'entry',e,'slot',slot,'uv',(u,v),'wh',(w,h))
# sheet
ims=[Image.open(f'hud_labels/c0_{i:02d}_{names[i]}_x4.png') for i in range(18)]
s=Image.new('RGBA',(max(x.width for x in ims),sum(x.height+8 for x in ims)),(40,40,40,255)); y=0
for x in ims: s.paste(x,(0,y),x); y+=x.height+8
s.save('hud_labels/sheet_costume0.png')
# palette rows preview
pv=Image.new('RGBA',(16*12,16*12))
for r in range(16):
  for k in range(16):
    for yy in range(12):
      for xx in range(12): pv.putpixel((k*12+xx,r*12+yy),rgba(pal[r][k]))
pv.save('hud_labels/hud_clut_976_64.png')
print('pal row5',[hex(x) for x in pal[5]])
