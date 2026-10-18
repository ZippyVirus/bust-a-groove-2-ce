"""Build candidate Frida images (PNG + ready-to-use TIM) for the VS screen, character select and HUD.
Sources: extracted/BAG1_USA (read only). Output: frida_out/.
  vs_portrait_*.png/.tim   256x240 8bpp (BUST2 #51-86 child 3 format; header img (512,256) clut (512,244))
  vs_name_*.png/.tim       4bpp name graphic (child 4 format; header img (640,256) clut (960,175), 3 CLUT rows)
  select_bigart.png/.tim   152x240 8bpp (BUST2 #13 children 11-28 format; header (0,0)/(0,0))
  hud_FRIDA_label.tim      not a TIM: see hud_labels/FRIDA.npy / FRIDA_4bpp.bin (indices for HUD CLUT (976,64) row 5)
"""
import os, struct, numpy as np
from PIL import Image
from b2lib import children, tim2png, unbpe
import b2lib as _b; R=os.path.join(_b._ROOT, 'extracted', 'BAG1_USA')
O='frida_out'; os.makedirs(O,exist_ok=True)
def bag1(path,k): return children(open(os.path.join(R,path),'rb').read())[k]
def rgb15(r,g,b,a):
    if a<128: return 0
    v=(r>>3)|((g>>3)<<5)|((b>>3)<<10)
    return v if v else 0x0421   # avoid accidental transparency for black
def to_tim(img, bpp, img_xy, clut_xy, clut_rows=1):
    img=img.convert('RGBA'); w,h=img.size; ncol=16 if bpp==0 else 256
    a=np.array(img); alpha=a[:,:,3]>=128
    rgb=Image.fromarray(a[:,:,:3]).quantize(colors=ncol-1, method=Image.MEDIANCUT, dither=Image.NONE)
    idx=np.array(rgb).astype(np.uint8)+1; idx[~alpha]=0
    pal=rgb.getpalette()[: (ncol-1)*3]
    clut=[0]+[rgb15(pal[3*i],pal[3*i+1],pal[3*i+2],255) for i in range(len(pal)//3)]
    clut+= [0]*(ncol-len(clut))
    clutd=struct.pack(f'<{ncol}H',*clut)*clut_rows
    if bpp==0:
        if w%4: idx=np.pad(idx,((0,0),(0,4-w%4))); w=idx.shape[1]
        pix=(idx[:,0::2]|(idx[:,1::2]<<4)).astype(np.uint8).tobytes(); hw=w//4
    else:
        if w%2: idx=np.pad(idx,((0,0),(0,1))); w=idx.shape[1]
        pix=idx.tobytes(); hw=w//2
    out=struct.pack('<II',0x10,8|bpp)
    out+=struct.pack('<I4H',12+len(clutd),clut_xy[0],clut_xy[1],ncol,clut_rows)+clutd
    out+=struct.pack('<I4H',12+len(pix),img_xy[0],img_xy[1],hw,h)+pix
    return out
def save(name, img, bpp, ixy, cxy, rows=1):
    img.save(f'{O}/{name}.png'); t=to_tim(img,bpp,ixy,cxy,rows); open(f'{O}/{name}.tim','wb').write(t)
    tim2png.tim_to_images(t)[0].save(f'{O}/{name}_roundtrip.png')
# --- sources
sel=tim2png.tim_to_images(bag1('DFS1/SELECT_E.BPE',8))[0]          # 88x185 full body, transparent bg
end=tim2png.tim_to_images(bag1('DFS1/ENDING.BPE',1))[0]            # 152x240 ending art (opaque scene)
face=tim2png.tim_to_images(bag1('PLAYER1E/P_FRIEA1.DFS',0))[0]     # 184x80 HUD face
lab=tim2png.tim_to_images(bag1('PLAYER1E/P_FRIEA1.DFS',1))[0]      # 96x18 'FRIDA' BAG1 label
for n,im in (('src_select_body',sel),('src_ending',end),('src_face',face),('src_bag1_label',lab)): im.save(f'{O}/{n}.png')
# VS portrait A: upper body from select render, scaled to 240 high, right-facing placement like BAG2 (body left/centre)
crop=sel.crop((0,0,88,110)); s=240/110; up=crop.resize((int(88*s),240),Image.LANCZOS)
can=Image.new('RGBA',(256,240),(0,0,0,0)); can.paste(up,(256-up.width-20,0),up)
save('vs_portrait_from_select', can, 1, (512,256), (512,244))
# VS portrait B: whole ending frame padded (opaque background)
can=Image.new('RGBA',(256,240),(0,0,0,0)); can.paste(end,(52,0)); save('vs_portrait_from_ending', can, 1, (512,256), (512,244))
# VS name graphic: BAG1 FRIDA label at 1.5x (BAG2 names are ~130-190 x 25-60)
nm=lab.resize((144,27),Image.NEAREST); save('vs_name_bag1label_x1_5', nm, 0, (640,256), (960,175), 3)
# Select big art: ending frame is already 152x240
save('select_bigart_from_ending', end, 1, (0,0), (0,0))
# Keep Frida's independent asset filename and loader. Comet is temporary art;
# replacing this TIM later must not require redirecting Frida to Comet's slot.
art=children(_b.entry(13))[13]   # child 11 + character id 2 = Comet
assert len(art)==0x90A0 and struct.unpack_from('<II',art)==(0x10,9)
open(f'{O}/select_bigart_from_select.tim','wb').write(art)
im=tim2png.tim_to_images(art)[0]
im.save(f'{O}/select_bigart_from_select.png')
im.save(f'{O}/select_bigart_from_select_roundtrip.png')
print(sorted(os.listdir(O)))
