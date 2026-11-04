"""Full native-speed ported-stage movie, camera/anchor/UV observations, real CPU option fixture."""
import os,json,struct,time,hashlib
from vs_setup import *
import uv_audit
name=os.environ.get('WATCH_STAGE','pinky')
OUT=Path(__file__).parent/(name+'_full_watch');OUT.mkdir(exist_ok=True)
CARD=Path('C:/Bust a Groove 2 CE/BAG2_build/memorycards/BAG2CE.mcd')
before=hashlib.sha256(CARD.read_bytes()).hexdigest()
packed=prepare(p1=7 if name=='pinky' else 19,p2=20 if name=='pinky' else 7,
 mode2=0,stage=16 if name=='pinky' else 15,p1_cpu=100,p2_cpu=255,start_clock=600)
save_base=R.linked(0x8004F650,drv.EXE)
assert rt(save_base+0x91,1)[0]&128,'widescreen must be enabled for this check'
rows=[];hits={};shots=set();start=time.monotonic();last_phase=None
L=lambda a:R.linked(a,drv.EXE)&0x1fffff
call('capture',action='start',path=str(OUT/'full_match.mp4'))
call('continue')
try:
 while time.monotonic()-start<240:
  call('read_memory',address='0x80000000',size=2097152,path=str(OUT/'latest.ram'))
  b=(OUT/'latest.ram').read_bytes()
  def v(a,fmt='i',runtime=False):return struct.unpack_from('<'+fmt,b,a&0x1fffff if runtime else L(a))[0]
  def xyz(a,runtime=False):return list(struct.unpack_from('<3i',b,a&0x1fffff if runtime else L(a)))
  row=dict(index=len(rows),state=v(0x8005E7B4),phase=v(0x8005E7BC),clock=v(0x8008A354),
   turn=v(0x8005FB4A,'B'),beat=v(0x8005F7C0,'h'),ahead=v(0x8005FBDA,'h'),total=v(0x8005FCA2,'h'),
   score=[v(0x8005FBE8),v(0x8005FBEC)],eye=xyz(0x8005E538),target=xyz(0x8005E4A8),
   attack_camera=v(0x8005E525,'B'),match_timer=v(0x8006EE78),
   primitive_next=hex(v(0x80052E10,'I')),parity=v(0x8005E7C8),actors=[])
  for side in (0,1):
   a=v(0x80060E30+side*8,'I')
   row['actors'].append(dict(pointer=a,current=xyz(a+0x810,True),
    permanent=xyz(a+0x14B8,True),spawn=xyz(a+0x1524,True),
    clip=v(a+0x154C,runtime=True),frame=v(a+0x1554,runtime=True)))
  rows.append(row)
  if row['state']!=19:break
  for hit in uv_audit.inspect(b,L):
   key=(hit['op'],tuple(hit['uv']),hit['page'])
   if key not in hits:hits[key]=dict(hit,clock=row['clock'],score=row['score'])
  level=0 if row['score'][0]<5000 else 1 if row['score'][0]<15000 else 2
  key=(row['phase'],row['turn'],level)
  if key not in shots:
   shot(f'phase{key[0]}_turn{key[1]}_level{key[2]}',OUT);shots.add(key)
  if row['phase']!=last_phase:
   print('phase',row['phase'],'clock',row['clock'],'score',row['score'],flush=True);last_phase=row['phase']
  time.sleep(.15)
 else:raise RuntimeError('full match did not exit within240seconds')
finally:
 call('pause');call('capture',action='stop');call('set_speed',speed=1)
 (OUT/'trace.json').write_text(json.dumps(rows,separators=(',',':'))+'\n')
 (OUT/'uv_hits.json').write_text(json.dumps(list(hits.values()),indent=2)+'\n')
shot('end',OUT)
report=dict(endpoint=drv.URL,cue=str(drv.CUE),packed=packed.hex(),samples=len(rows),
 max_score=max(r['score'][0] for r in rows),phases=sorted({r['phase'] for r in rows}),
 final_state=rows[-1]['state'],uv_intersections=len(hits),
 disc_sha256=json.loads((drv.CUE.parent/'BUILD.json').read_text())['BAG2CE_USA.bin'],
 memory_card_unchanged=hashlib.sha256(CARD.read_bytes()).hexdigest()==before)
(OUT/'results.json').write_text(json.dumps(report,indent=2)+'\n');print(report,flush=True)
