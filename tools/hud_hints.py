"""New CE action lettering composed from retail BAG2 seven-pixel HUD names.
Original archives are read-only. Only verified empty HUD-sheet texels are added.
"""
import hashlib,json,struct,sys
from functools import lru_cache
from pathlib import Path
import numpy as np
ROOT=Path(__file__).resolve().parents[1]
# Fixed placements, shared with the compiled packet writer; no resident font changes.
RECTS=((0,224,21),(28,224,27),(60,224,24),(90,224,30),
       (0,232,78),(84,232,71),(124,224,99),(156,232,75),(0,240,76))
LABELS=('L1','L2','R1','R2','CIRCLE','CROSS','JAMMER','DODGE','PARRY')

@lru_cache(maxsize=1)
def ingredients():
 from build_frida_model import kids
 from bag2font import read_tim
 raw=(ROOT/'extracted/USA/BUST2.BIN').read_bytes()
 exe=(ROOT/'extracted/USA/SLUS_011.59').read_bytes()
 archive=kids(raw);o4=archive[4][12:]
 def name(i):
  u,v,w,h,slot,_=struct.unpack_from('<6B',o4,0x8009EB20-0x8008F6C0+i*6)
  row=struct.unpack_from('<H',exe,0x800+0x80056778-0x80010000+i*2)[0]
  tims=[t for t in kids(archive[row]) if t[:4]==b'\x10\0\0\0' and struct.unpack_from('<2H',t,8+struct.unpack_from('<I',t,8)[0]+4)!=(960,200)]
  a=read_tim(tims[slot])[0];return a[v:v+h,u:u+w].copy()
 heat,strike,comet,tsutomu,kelly,kitty,pander=(name(i) for i in (0,1,2,3,4,7,6))
 def j_glyph(u):
  # New CE letter (2026-11-12, JAMMER): no retail name has a J. TSUTOMU's
  # standalone U keeps its right stem and bottom bowl; the left stem is cut
  # to a two-row hook capped by the U's own outline index.
  u=u.copy();u[:3,:6]=0;u[3,:6]=9;return u
 def trim(a):
  # A cut overlaps its neighbouring letter by one column. Outline texels in an
  # edge column with nothing beside them inside the cut belong to that neighbour
  # (T's column 0 rows 3..6 are HEAT's A leg: a stray line between ATTACK's two
  # T's, 2026-11-05; also L's left, E's and Y's right). Clear them in place and
  # keep the column, so every sheet rectangle and the compiled widths stay exact.
  col=np.flatnonzero(a.any(axis=0));a=a[:,col[0]:col[-1]+1].copy()
  for edge,inner in ((0,1),(-1,-2)):a[:,edge][a[:,inner]==0]=0
  return a
 g={k:trim(a) for k,a in dict(A=heat[:,31:47],T=heat[:,46:62],E=heat[:,16:32],
  R=pander[:,76:92],I=kitty[:,14:22],K=kitty[:,:15],C=comet[:,:15],
  O=comet[:,14:30],D=pander[:,46:62],L=kelly[:,30:43],S=strike[:,:14],
  P=pander[:,:16],Y=kitty[:,51:67],M=comet[:,30:50],J=j_glyph(tsutomu[:,94:110])).items()}
 from gaso_assets import G_GLYPH
 g['G']=G_GLYPH
 # Native HUD score digits have five rows. Preserve their fill and add the
 # same one-pixel index-9 outline as the names, producing seven-row digits.
 a=read_tim(kids(archive[8])[1])[0]
 for number,x in (('1',0),('2',16)):
  src=a[144:149,x:x+16];ink=src>=9
  dst=np.zeros((7,18),np.uint8)
  for dy in range(3):
   for dx in range(3):dst[dy:dy+5,dx:dx+16][ink]=9
  dst[1:6,1:17][ink]=np.maximum(src[ink],10)
  g[number]=trim(dst)
 return raw,g

def bitmaps():
 _,g=ingredients();out=[]
 for text in LABELS:
  a=g[text[0]].copy()
  for c in text[1:]:a=np.concatenate((a[:,:-1],np.maximum(a[:,-1:],g[c][:,:1]),g[c][:,1:]),axis=1)
  out.append(a)
 return out

def install(archive):
 from build_frida_model import kids
 parts=kids(archive);hud=kids(parts[8]);tim=bytearray(hud[1])
 from bag2font import read_tim
 sheet=read_tim(tim)[0]
 # Exact zero checks prevent overwriting native or independently authored art.
 rects=[]
 for (u,v,_),label,a in zip(RECTS,LABELS,bitmaps()):
  h,w=a.shape
  if not (u+w<=256 and v+h<=256):raise ValueError('HUD hint crosses texture page')
  if sheet[v:v+h,u:u+w].any():raise ValueError('HUD hint overlaps existing art: '+label)
  sheet[v:v+h,u:u+w]=a;rects.append([u,v,w])
 assert tuple(map(tuple,rects))==RECTS,rects
 offset=8+struct.unpack_from('<I',tim,8)[0]+12
 tim[offset:]=bytes((sheet[:,::2]|(sheet[:,1::2]<<4)).flatten())
 # Same-size replacement preserves every archive row, sector alignment and offset.
 out=bytearray(archive);row=struct.unpack_from('<I',archive,8+8*8)[0]
 child=struct.unpack_from('<I',parts[8],8+8)[0]
 assert len(tim)==len(hud[1])
 out[row+child:row+child+len(tim)]=tim
 return bytes(out),dict(labels=LABELS,rects=rects,height=7,palette_row=12,
   original_sha256=hashlib.sha256(ingredients()[0]).hexdigest(),
   sheet_sha256=hashlib.sha256(tim).hexdigest(),
   source_sha256=hashlib.sha256(Path(__file__).read_bytes()).hexdigest())

if __name__=='__main__':
 from PIL import Image
 from bag2font import read_tim,rgba
 from build_frida_model import kids
 original,_=ingredients();palette_tim=kids(kids(original)[8])[2]
 pal=struct.unpack_from('<16H',palette_tim,20+12*32)
 out=ROOT/'notes/gameplay_fixes_20261103/hint_assets';out.mkdir(exist_ok=True)
 for label,a in zip(LABELS,bitmaps()):
  print(label,a.shape[::-1]);rgba(a,pal).resize((a.shape[1]*5,35),Image.Resampling.NEAREST).save(out/(label+'.png'))
