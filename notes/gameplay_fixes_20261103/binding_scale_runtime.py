"""Cold boots and real Pinky attacks: verify R1/L1 scale geometry on both HUDs."""
import os,json,struct,hashlib
os.environ['BAG2CE_CANDIDATE']='C:/Bust a Groove 2 CE/BAG2_build/candidate'
from vs_setup import *
import hud_hints as H
OUT=Path(__file__).parent/'binding_scale_native';OUT.mkdir(exist_ok=True)
CARD=Path('C:/Bust a Groove 2 CE/BAG2_build/memorycards/BAG2CE.mcd')
before=hashlib.sha256(CARD.read_bytes()).hexdigest();reports=[]
def capture_packets(folder):
 p=folder/'latest.ram';call('read_memory',address='0x80000000',size=2097152,path=str(p));b=p.read_bytes()
 def word(a):return struct.unpack_from('<I',b,a&0x1fffff)[0]
 def val(a,fmt='i'):return struct.unpack_from('<'+fmt,b,R.linked(a,drv.EXE)&0x1fffff)[0]
 sprites=R.linked(0x80055FCC,drv.EXE)&0x1fffff;bu,bv=b[sprites+14:sprites+16]
 at=word(word(R.linked(0x8006EE74,drv.EXE))+12)&0xffffff;seen=set();labels=[];boxes=[]
 while at not in seen and 0x10000<=at<0x1fffc0 and len(seen)<8000:
  seen.add(at);tag=word(at);p=b[at:at+4+(tag>>24)*4];at=tag&0xffffff
  if len(p)!=40 or (p[7]&0xfc)!=0x2c:continue
  u,v,w=(p[12]-bu)&255,(p[13]-bv)&255,(p[20]-p[12])&255
  xy=[struct.unpack_from('<hh',p,o) for o in (8,16,24,32)]
  box=[min(x for x,y in xy),min(y for x,y in xy),max(x for x,y in xy),max(y for x,y in xy)]
  r=dict(bounds=box,width=box[2]-box[0],height=box[3]-box[1],center_y=(box[1]+box[3])//2,rgb=list(p[4:7]),side=int((box[0]+box[2])//2>256))
  if (u,v,w) in H.RECTS:
   r['name']=H.LABELS[H.RECTS.index((u,v,w))];labels.append(r)
  elif (u,v,w)==(150,77,28):boxes.append(r)
 bar=val(0x8005FB74,'h')
 return dict(clock=val(0x8008A354),centre=val(0x8005F7E0+(bar+3)*2,'h'),labels=labels,boxes=boxes)
for side in (0,1):
 folder=OUT/f'p{side+1}';folder.mkdir(exist_ok=True)
 prepare(p1=7 if side==0 else 20,p2=20 if side==0 else 7,mode2=0,stage=16,start_clock=680)
 launched=False;release=-1;idle=False;peak_due=None;peak=False;rows=[]
 call('capture',action='start',path=str(folder/'pulse.mp4'))
 try:
  for index in range(360):
   clock=read(0x8008A354);bar=read(0x8005FB74,2);centre=read(0x8005F7E0+(bar+3)*2,2)
   if not launched and centre-2<=clock<=centre:
    call('press_button',button='R1',slot=side^1);launched=True;release=index+3
   if index==release:call('release_button',button='R1',slot=side^1)
   step();r=capture_packets(folder);r['labels']=[p for p in r['labels'] if p['side']==side];r['boxes']=[p for p in r['boxes'] if p['side']==side]
   names={p['name'] for p in r['labels']};rows.append(r)
   for p in r['labels']:
    if p['name'] in ('ATTACK','PARRY','DODGE'):
     assert p['height']==7 and p['bounds'][1]==(102 if p['name']=='DODGE' else 139),p
    else:assert p['center_y']==(105 if p['name']=='L1' else 142),p
   if {'PARRY','DODGE','L1','R1'}<=names:
    binds=[p for p in r['labels'] if p['name'] in ('L1','R1')]
    assert next(p for p in r['labels'] if p['name']=='L1')['rgb']==[128,0,0]
    if not idle and r['clock']<r['centre'] and all(p['height']==7 for p in binds):shot('idle',folder);idle=True
    if peak_due is None and all(p['height']==8 for p in binds):peak_due=r['clock']+4
   if peak_due is not None and r['clock']>=peak_due and not peak:shot('expanded',folder);peak=True
   if peak and r['clock']>=peak_due+12:break
 finally:
  call('release_button',button='R1',slot=side^1);call('capture',action='stop');call('pause')
 assert launched and idle and peak,(side,idle,peak)
 incoming=[r for r in rows if {'PARRY','DODGE'}<={p['name'] for p in r['labels']}]
 assert any(all(p['height']==8 for p in r['labels'] if p['name'] in ('L1','R1')) for r in incoming)
 box_peak=any(any(p['height']==21 for p in r['boxes']) for r in rows)
 report=dict(side=side,samples=len(rows),incoming_samples=len(incoming),fixed_centers=True,words_unscaled=True,both_bindings_expand=True,fourth_box_peak_in_packet_samples=box_peak)
 (folder/'trace.json').write_text(json.dumps(rows,separators=(',',':'))+'\n');reports.append(report)
 print('PASS native fixed-center R1/L1 expansion',report,flush=True)
report=dict(cue=str(drv.CUE),endpoint=drv.URL,disc_sha256=json.loads((drv.CUE.parent/'BUILD.json').read_text())['BAG2CE_USA.bin'],
 cases=reports,memory_card_unchanged=hashlib.sha256(CARD.read_bytes()).hexdigest()==before)
assert report['memory_card_unchanged']
(OUT/'results.json').write_text(json.dumps(report,indent=2)+'\n')
