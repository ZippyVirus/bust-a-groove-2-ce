"""Compose a 'FRIDA' HUD name label (7 rows, 4-bit indices for HUD CLUT (976,64) row 5) from BAG2 label letters.
F is built from HEAT's E with the bottom bar removed. Output: hud_labels/FRIDA.npy (indices), FRIDA.png, FRIDA_x8.png."""
import numpy as np, struct
from PIL import Image
L=lambda n: np.load(f'hud_labels/{n}.npy')
heat=L('c0_00_HEAT'); pander=L('c0_06_PANDER'); hiro=L('c0_08_HIRO')
E=heat[:,16:32].copy()
F=E.copy()
F[5,:]=0; F[6,:]=0
F[5,0:9]=E[4,0:9]; F[5,0]=0          # stem continues: '.9adfffd9'
F[5,1]=9
F[6,1:9]=9                           # bottom outline under stem only
F[4,9:]=E[6,9:]                      # middle bar bottom outline (was '9999999') keep
R=pander[:,76:92]; I=hiro[:,15:23]; D=pander[:,46:62]; A=heat[:,31:47]
parts=[F,R,I,D,A]
out=parts[0]
for p in parts[1:]:
    # overlap one column: merge with max (fill > outline > transparent)
    ov=np.maximum(out[:,-1],p[:,0])
    out=np.concatenate([out[:,:-1],ov[:,None],p[:,1:]],axis=1)
# trim fully empty edge columns
while not out[:,-1].any(): out=out[:,:-1]
np.save('hud_labels/FRIDA.npy',out)
for r in out: print(''.join('%x'%v if v else '.' for v in r))
print('size',out.shape[::-1])
# render with HUD CLUT row 5 (BUST2 #8 child 2)
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from b2lib import children, entry, tim2png
c=children(entry(8))[2]; ln,cx,cy,cw,ch=struct.unpack_from('<I4H',c,8)
pal=np.frombuffer(c[20:20+cw*ch*2],'<u2').reshape(ch,cw)
im=Image.new('RGBA',out.shape[::-1]); im.putdata([tim2png.c16(int(pal[5][v])) for v in out.flatten()])
im.save('hud_labels/FRIDA.png'); im.resize((out.shape[1]*8,56),Image.NEAREST).save('hud_labels/FRIDA_x8.png')
# also 4bpp packed bytes (2 px per byte, low nibble first) for pasting into a TIM
w=out.shape[1]+(out.shape[1]&1)
pad=np.zeros((7,w),np.uint8); pad[:,:out.shape[1]]=out
open('hud_labels/FRIDA_4bpp.bin','wb').write(bytes((pad[:,0::2]|(pad[:,1::2]<<4)).flatten()))
