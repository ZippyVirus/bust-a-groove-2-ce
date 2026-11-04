"""Native high-hype widescreen Pinky attack footage and HUD texture audit."""
import os,json,hashlib,struct
os.environ['BAG2CE_CANDIDATE']='C:/Bust a Groove 2 CE/BAG2_build/candidate'
from vs_setup import *
import uv_audit
OUT=Path(__file__).parent/'final_pinky_high_hype';OUT.mkdir(exist_ok=True)
CARD=Path('C:/Bust a Groove 2 CE/BAG2_build/memorycards/BAG2CE.mcd')
before=hashlib.sha256(CARD.read_bytes()).hexdigest()
if os.environ.get('HYPE_REUSE_MATCH')!='1':
 prepare(p1=7,p2=20,mode2=0,stage=16,p1_cpu=100,p2_cpu=255,start_clock=5000)
assert raw(0x8008A318,2)==bytes((7,21))
for _ in range(2400):
 if rt(0x801DB8B8,1)[0]==2:break
 step()
score=read(0x8005FBE8);hype=rt(0x801DB8B8,1)[0]
assert score>=15000 and hype==2,(score,hype)
rows=[];hits={};launch=None;release=-1;shots=0
call('capture',action='start',path=str(OUT/'full_match.mp4'))
try:
 for i in range(1400):
  clock=read(0x8008A354);bar=read(0x8005FB74,2);centre=read(0x8005F7E0+(bar+3)*2,2)
  if launch is None and read(0x8005FB4A,1)==3 and centre-2<=clock<=centre:
   call('press_button',button='R1',slot=1);launch=i;release=i+3
  if i==release:call('release_button',button='R1',slot=1)
  step();m=raw(0x8005FC18,100)
  row=dict(index=i,clock=read(0x8008A354),score=read(0x8005FBE8),hype=rt(0x801DB8B8,1)[0],stock=m[77],attack=m[94],hit=m[46])
  rows.append(row)
  if i%8==0:
   p=OUT/'latest.ram';call('read_memory',address='0x80000000',size=2097152,path=str(p))
   for hit in uv_audit.inspect(p.read_bytes(),lambda a:R.linked(a,drv.EXE)):
    hits.setdefault(str(hit),dict(hit,clock=row['clock']))
  if launch is not None and i-launch in (0,30,60,90,120,180,240,300,420,540):
   shot(f'attack_age_{i-launch:03d}',OUT);shots+=1
  if launch is not None and i-launch>=600:break
finally:
 call('release_button',button='R1',slot=1);call('capture',action='stop');call('pause')
assert launch is not None and any(r['stock']<2 for r in rows),'no real Pinky attack'
report=dict(cue=str(drv.CUE),endpoint=drv.URL,disc_sha256=json.loads((drv.CUE.parent/'BUILD.json').read_text())['BAG2CE_USA.bin'],
 start_score=score,start_hype=hype,samples=len(rows),launch_index=launch,shots=shots,
 uv_hits=list(hits.values()),memory_card_unchanged=hashlib.sha256(CARD.read_bytes()).hexdigest()==before)
(OUT/'trace.json').write_text(json.dumps(rows,separators=(',',':'))+'\n')
(OUT/'results.json').write_text(json.dumps(report,indent=2)+'\n');print(report,flush=True)
