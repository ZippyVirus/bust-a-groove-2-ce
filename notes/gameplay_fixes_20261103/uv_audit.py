"""Read-only GPU packet audit for references to the new HUD lettering texels."""
import struct
from pathlib import Path
RECTS=((0,224,23),(28,224,29),(60,224,24),(90,224,30),
       (0,232,80),(84,232,71),(124,224,89),(156,232,75),(0,240,76))
def inspect(b,L):
 def word(a):return struct.unpack_from('<I',b,a&0x1FFFFF)[0]
 hits=[]
 for global_ in (0x8005E7D0,0x8005E7D4,0x8005E698,0x8005E69C):
  at=word(L(global_))&0xFFFFFF;seen=set();page=None
  while at not in seen and 0x10000<=at<0x1FFFE0 and len(seen)<8000:
   seen.add(at);tag=word(at);n=(tag>>24)*4;p=b[at+4:at+4+n];at=tag&0xFFFFFF
   if len(p)<4:continue
   op=p[3];kind=op&0xFC;rect=None;tp=page
   if op==0xE1:page=int.from_bytes(p[:4],'little')&0x7FF;continue
   if kind in (0x64,0x6C,0x74,0x7C) and len(p)>=12:
    u,v=p[8:10]
    if kind==0x64:
     if len(p)<16:continue
     w,h=struct.unpack_from('<HH',p,12)
    else:w=h={0x6C:1,0x74:8,0x7C:16}[kind]
    rect=(u,v,w,h)
   elif kind in (0x24,0x2C,0x34,0x3C):
    offsets={0x24:(8,16,24),0x2C:(8,16,24,32),0x34:(8,20,32),0x3C:(8,20,32,44)}[kind]
    if len(p)<offsets[-1]+4:continue
    tp=int.from_bytes(p[(18 if kind<0x30 else 22):(20 if kind<0x30 else 24)],'little')
    us=[p[x] for x in offsets];vs=[p[x+1] for x in offsets]
    rect=(min(us),min(vs),max(us)-min(us),max(vs)-min(vs))
   if tp is None or (tp&0x19F)!=0x18 or not rect:continue
   u,v,w,h=rect
   if (u,v,w) in RECTS and h==7:continue
   if any(u<x+width and x<u+w and v<y+7 and y<v+h for x,y,width in RECTS):
    hits.append(dict(op=op,uv=rect,page=tp,xy=struct.unpack_from('<hh',p,4),rgb=list(p[:3])))
 return hits
if __name__=='__main__':
 import sys,json
 sys.path.insert(0,str(Path(__file__).resolve().parents[2]/'tools'))
 import relayout as R
 root=Path(__file__).resolve().parents[2]
 exe=(root/'BAG2_build/hud_names/prelink/SLUS_011.59').read_bytes()[0x800:]
 for filename in sys.argv[1:]:
  p=Path(filename);hits=inspect(p.read_bytes(),lambda a:R.linked(a,exe))
  print(str(p),json.dumps(hits[:20]),'total',len(hits))
