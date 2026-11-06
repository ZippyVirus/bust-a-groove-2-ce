"""Real Pinky R1 attack in the already cold-booted final Kitty/Pinky VS match."""
import os,json,hashlib,struct
os.environ['BAG2CE_CANDIDATE']='C:/Bust a Groove 2 CE/BAG2_build/candidate'
from vs_setup import *
OUT=Path(__file__).parent/os.environ.get('ATTACK_PROBE_NAME','final_candidate_attack');OUT.mkdir(exist_ok=True)
CARD=Path('C:/Bust a Groove 2 CE/BAG2_build/memorycards/BAG2CE.mcd')
before=hashlib.sha256(CARD.read_bytes()).hexdigest()
assert Path(call('get_disc_info')['media_path'])==drv.CUE
assert raw(0x8008A318,2)==bytes((7,21))
symbols=json.loads((ROOT/'decomp/timing_display/imported.json').read_text())['symbols']
hints=R.linked(symbols['CE_ActionHints'],drv.EXE)
launched=False;release=-1;parry=False;hit=False;dark=None;fade=None;rows=[]
def packet_capture(name):
 shot(name,OUT);p=OUT/(name+'.ram')
 call('read_memory',address='0x80000000',size=2097152,path=str(p));b=p.read_bytes()
 def word(a):return struct.unpack_from('<I',b,a&0x1fffff)[0]
 ot=word(R.linked(0x8006EE74,drv.EXE));at=word(ot+12)&0xffffff;seen=set();pieces=[]
 while at not in seen and 0x10000<=at<0x1fffff and len(seen)<8000:
  seen.add(at);tag=word(at);p=b[at+4:at+4+(tag>>24)*4];at=tag&0xffffff
  if len(p)<4:continue
  native=p[3]==0x66 and len(p)==16;quad=(p[3]&0xfc)==0x2c and len(p)==36
  if not(native or quad):continue
  x,y=struct.unpack_from('<hh',p,4);low,high=(86,214) if quad else (30,200)
  if y==113 and low<=x<=high:pieces.append(dict(x=x,y=y,rgb=list(p[:3]),op=p[3]))
 return pieces
for index in range(800):
 clock=read(0x8008A354);bar=read(0x8005FB74,2);centre=read(0x8005F7E0+(bar+3)*2,2)
 if not launched and centre-2<=clock<=centre:
  call('press_button',button='R1',slot=1);launched=True;release=index+3
 if index==release:call('release_button',button='R1',slot=1)
 step();m=raw(0x8005FC18,100);h=rt(hints,12);clock=read(0x8008A354)
 row=dict(clock=clock,beat=read(0x8005F7C0,2),alpha=h[3],word=h[4],
  command=int.from_bytes(m[2:4],'little'),recovery=int.from_bytes(m[34:36],'little',signed=True),hit=m[46],stock=m[27])
 rows.append(row)
 if not parry and row['word']==8 and clock>=centre+5 and clock<=centre+8:
  shot('parry_fourth_beat',OUT);parry=True
 if not hit and row['hit'] and row['recovery']>0 and row['command']==0:
  dark=packet_capture('knockdown_bar');assert len(dark)==7 and all(p['rgb']==[127]*3 for p in dark),dark
  hit=True
 if hit and row['alpha']==0:
  for _ in range(5):step()
  shot('knockdown_hint_hidden',OUT);fade=clock;break
else:raise AssertionError('native attack did not reach verified knockdown/fade')
call('release_button',button='R1',slot=1)
assert launched and parry and hit and fade
assert raw(0x8005FC18,100)[77]==1,'P2 must have spent one attack'
report=dict(cue=str(drv.CUE),endpoint=drv.URL,disc_sha256=json.loads((drv.CUE.parent/'BUILD.json').read_text())['BAG2CE_USA.bin'],
 real_attack=True,parry_fourth_beat_captured=parry,dark_pieces=dark,fade_clock=fade,
 memory_card_unchanged=hashlib.sha256(CARD.read_bytes()).hexdigest()==before,rows=rows)
assert report['memory_card_unchanged']
(OUT/'results.json').write_text(json.dumps(report,indent=2)+'\n');print('PASS real Pinky attack: Parry/Dodge, seven dark pieces, hidden hint',flush=True)
