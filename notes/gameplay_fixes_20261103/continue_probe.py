"""Ordinary1P loss/CONTINUE transition, real initialization and native countdown."""
import os,sys,runpy,json,time,hashlib
from pathlib import Path
PROBE_DIR=Path(__file__).resolve().parent;ROOT=PROBE_DIR.parents[1]
os.environ.update(MAP_CPU_P1='0',MAP_CPU_P2='100',MAP_SPEED='1',MAP_PROBE_NAME='continue_map')
import runtime_http;runtime_http.install()
runpy.run_path(str(PROBE_DIR/'campaign_loading_probe.py'),run_name='__main__')
sys.path.insert(0,str(ROOT/'notes/gaso_port/runtime'))
from drv import *
OUT=PROBE_DIR/os.environ.get('CONTINUE_PROBE_NAME','continue_aligned');OUT.mkdir(exist_ok=True)
CARD=Path('C:/Bust a Groove 2 CE/BAG2_build/memorycards/BAG2CE.mcd')
before=hashlib.sha256(CARD.read_bytes()).hexdigest();rows=[];visited=False
call('set_speed',speed=8);call('continue');end=time.monotonic()+90
while time.monotonic()<end:
 if read(0x8005E7BC)==8:visited=True;break
 time.sleep(.04)
assert visited,'native loss did not reach CONTINUE'
call('pause');call('set_speed',speed=1)
call('capture',action='start',path=str(OUT/'continue.mp4'))
try:
 for index in range(1000):
  call('frame_step');limit=time.monotonic()+5
  while call('wait_for_pause').get('status')!='paused':
   assert time.monotonic()<limit,'frame-step timeout'
   time.sleep(.02)
  s=state();row=dict(index=index,state=s,phase=read(0x8005E7BC),clock=read(0x8008A354))
  rows.append(row)
  if index in (20,120,360):shot(f'continue_{index:04d}',OUT)
  if index%60==0:
   cop=call('get_cop0_state');assert cop['cause']['Excode'] not in (4,5,6,7,10,12,13),cop
   print(row,flush=True)
  if s in (6,7):break
 else:raise RuntimeError('CONTINUE countdown did not return to title')
finally:
 call('capture',action='stop');call('pause')
 (OUT/'trace.json').write_text(json.dumps(rows,separators=(',',':'))+'\n')
shot('title',OUT)
cop=call('get_cop0_state');assert cop['cause']['Excode'] not in (4,5,6,7,10,12,13),cop
report=dict(endpoint=URL,cue=str(CUE),visited_continue=visited,final_state=state(),frames=len(rows),
 new_pillar='800527DC',pillar_bytes=rt(0x800527DC,20).hex(),cop0=cop,
 disc_sha256=json.loads((CUE.parent/'BUILD.json').read_text())['BAG2CE_USA.bin'],
 memory_card_unchanged=hashlib.sha256(CARD.read_bytes()).hexdigest()==before)
(OUT/'results.json').write_text(json.dumps(report,indent=2)+'\n');print(report,flush=True)
