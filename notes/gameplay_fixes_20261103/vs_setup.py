"""Shared real VS selection for task QA; no state/score/route writes."""
import os,sys,time
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
os.environ['DUCKSTATION_MCP_URL']='http://127.0.0.1:2346/mcp'
os.environ.setdefault('BAG2CE_CANDIDATE','C:/Bust a Groove 2 CE/BAG2_build/tests/gameplay-fixes-20261103/hud_names')
import runtime_http;runtime_http.install()
sys.path.insert(0,str(ROOT/'notes/css_variants_20261101/runtime'))
from css import *
import drv

def prepare(p1=18,p2=7,mode2=1,costume2=0,start_clock=600):
 boot(speed=1);two_player();choose(p1,0);choose(p2,1)
 tap('Cross',.5,0);tap('Cross',.5,0)
 tap('Circle' if costume2 else 'Cross',.5,1)
 assert cursor_state(1)['state']==2,cursor_state(1)
 if mode2:tap('Down',.4,1)
 tap('Cross',.8,1)
 for _ in range(19):
  if read(0x80096F56,1)==16:break
  tap('Right',.25)
 assert read(0x80096F56,1)==16
 call('press_button',button='Cross',slot=0,duration_frames=3)
 time.sleep(.05);call('release_button',button='Cross',slot=0)
 wait(STATE,19,60);call('set_speed',speed=8)
 end=time.monotonic()+60
 while time.monotonic()<end:
  if read(0x8005E7BC)==3 and read(0x8008A354)>=start_clock:break
  time.sleep(.03)
 else:raise RuntimeError('match did not reach requested clock')
 call('pause');call('set_speed',speed=1)
 return raw(0x8008A318,2)

def step():
 call('frame_step');end=time.monotonic()+5
 while call('wait_for_pause').get('status')!='paused':
  assert time.monotonic()<end,'frame step timeout'
  time.sleep(.02)
