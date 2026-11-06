"""Real Kitty/Pinky claw, including both held/released actor anchor samples."""
import os,json,struct,hashlib
from vs_setup import *
costume=int(os.environ.get('KITTY_COSTUME','0'))
side=int(os.environ.get('KITTY_SIDE','1'));assert side in (0,1)
stage=int(os.environ.get('CLAW_STAGE_SLOT','16'))
OUT=Path(__file__).parent/(f'claw_p{side+1}_costume_{costume}'+(f'_slot_{stage}' if stage!=16 else ''));OUT.mkdir(exist_ok=True)
CARD=Path('C:/Bust a Groove 2 CE/BAG2_build/memorycards/BAG2CE.mcd')
before=hashlib.sha256(CARD.read_bytes()).hexdigest()
packed=prepare(p1=20 if side else 7,p2=7 if side else 20,mode2=0,
 costume2=costume if side else 0,costume1=costume if not side else 0,start_clock=650,stage=stage)
assert packed==bytes((21,7|(costume<<5)) if side else (7|(costume<<5),21)),packed.hex()
actors=[read(0x80060E30+i*8) for i in (0,1)]
rows=[];launched=False;release_at=-1;held_frames=0;shots=0
call('capture',action='start',path=str(OUT/'claw.mp4'))
try:
 for index in range(600):
  clock=read(0x8008A354);bar=read(0x8005FB74,2);centre=read(0x8005F7E0+(bar+3)*2,2)
  if not launched and centre-2<=clock<=centre:
   call('press_button',button='R1',slot=side);release_at=index+3;launched=True
  if index==release_at:call('release_button',button='R1',slot=side)
  step();claw=rt(0x801D7BC8 if side else 0x801D2974,0x48)
  row=dict(index=index,clock=read(0x8008A354),
   y=struct.unpack_from('<h',claw,10)[0],phase=struct.unpack_from('<h',claw,0x40)[0],active=claw[0x44])
  held_frames=held_frames+1 if row['active'] and row['phase']==6 and row['y']==7000 else 0
  if index%4==0:
   row['actors']=[]
   for actor in actors:
    b=rt(actor+0x810,0xD4C)
    row['actors'].append(dict(current=list(struct.unpack_from('<3i',b)),
     permanent=list(struct.unpack_from('<3i',b,0x14B8-0x810)),
     spawn=list(struct.unpack_from('<3i',b,0x1524-0x810)),
     clip=struct.unpack_from('<i',b,0x154C-0x810)[0],frame=struct.unpack_from('<i',b,0x1554-0x810)[0]))
  rows.append(row)
  if held_frames==36:shot(f'held_{shots:02d}',OUT);shots+=1
  if index%200==0:print(index,row['clock'],row['phase'],row['y'],flush=True)
finally:
 call('release_button',button='R1',slot=side);call('capture',action='stop');call('pause')
 (OUT/'trace.json').write_text(json.dumps(rows,separators=(',',':'))+'\n')
shot('released',OUT)
assert launched and shots and max(r['y'] for r in rows)==7000,'no native high hold'
last=next(r for r in reversed(rows) if 'actors' in r)
for actor in last['actors']:assert actor['permanent'][1]==actor['spawn'][1],actor
match=raw(0x8005FC18,100);assert match[27+50*side]==1,('exactly one real attack required',match[27+50*side])
report=dict(endpoint=drv.URL,cue=str(drv.CUE),side=side,costume=costume,packed=packed.hex(),stage_picker_slot=stage,
 stage_id=__import__('port_registry').STAGE_RING[stage],
 high_hold_frames=sum(r['active'] and r['phase']==6 and r['y']==7000 for r in rows),
 final_actors=last['actors'],hold_screenshots=shots,
 disc_sha256=json.loads((drv.CUE.parent/'BUILD.json').read_text())['BAG2CE_USA.bin'],
 memory_card_unchanged=hashlib.sha256(CARD.read_bytes()).hexdigest()==before)
(OUT/'results.json').write_text(json.dumps(report,indent=2)+'\n');print(report,flush=True)
