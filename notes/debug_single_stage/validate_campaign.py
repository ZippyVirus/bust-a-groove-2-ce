import sys,json,time
from pathlib import Path
sys.path.insert(0,'tools')
from duckstation_http import NativeMCP
from select_icons import ROWS

def connect():return NativeMCP()
with connect() as c:
 def call(n,**a):
  r=c.call(n,a)
  if r.get('isError'):raise RuntimeError(r)
  return json.loads(r['content'][0]['text'])
 def val(a,n=4):return int.from_bytes(bytes.fromhex(call('read_memory',address=hex(a),size=n)['data']),'little')
 def tap(b,w=.5):call('press_button',button=b,duration_frames=5);time.sleep(w)
 def wait(s,limit=30):
  end=time.monotonic()+limit
  while val(0x8005e7b4)!=s:
   if time.monotonic()>end:raise RuntimeError(('state',s,val(0x8005e7b4)))
   time.sleep(.1)
 call('shutdown_system',save_resume_state=False)
 call('boot_game',path=str(Path('BAG2_build/candidate/BAG2CE_USA.cue').resolve()),fast_boot=True)
 call('set_speed',speed=2)
 for _ in range(15):
  if val(0x8005e7b4)==7:break
  tap('Start',1)
 wait(7);time.sleep(2);call('set_speed',speed=1)
 # Enter 1P from the default title row and choose Heat.
 tap('Cross',4);wait(13)
 positions={v-1:(r,c) for r,row in enumerate(ROWS[:-1]) for c,v in enumerate(row)}
 for _ in range(25):
  cur=val(0x80096f16,1)
  if cur==0:break
  r,x=positions[cur];y,z=positions[0]
  tap('Down' if r<y else 'Up' if r>y else 'Right' if x<z else 'Left')
 assert val(0x80096f16,1)==0
 tap('Cross')
 call('breakpoint',action='clear');call('breakpoint',action='add',type='execute',address='0x80033324')
 tap('Cross')
 end=time.monotonic()+25
 while call('get_status')['state']!='paused':
  if time.monotonic()>end:raise RuntimeError('native scene timeout')
  time.sleep(.05)
 result={'loader_type':val(0x8005e6a4,2),'debug':val(0x8002ed48,1)}
 assert result=={'loader_type':1,'debug':0},result
 call('breakpoint',action='clear');call('breakpoint',action='add',type='execute',address='0x8009999c');call('continue')
 while call('get_status')['state']!='paused':time.sleep(.05)
 call('breakpoint',action='clear');call('breakpoint',action='add',type='execute',address='0x80096a94');call('continue');time.sleep(3)
 assert val(0x801cc4d4,1)==1
 call('press_button',button='L2',duration_frames=40);time.sleep(.1);call('press_button',button='Start',duration_frames=6)
 end=time.monotonic()+10
 while call('get_status')['state']!='paused':
  if time.monotonic()>end:raise RuntimeError('unlocked stage skip timeout')
  time.sleep(.05)
 result['before_node']=val(0x8005fc7c,1);result['winner']=val(0x8005fb89,1)
 call('breakpoint',action='clear');call('breakpoint',action='add',type='execute',address='0x80033324');call('continue')
 end=time.monotonic()+15
 while call('get_status')['state']!='paused':
  if time.monotonic()>end:raise RuntimeError('next campaign scene timeout')
  time.sleep(.05)
 result['after_node']=val(0x8005fc7c,1);result['after_debug']=val(0x8002ed48,1);result['after_type']=val(0x8005e6a4,2)
 Path('notes/debug_single_stage/campaign_regression.json').write_text(json.dumps(result,indent=2))
 assert result['before_node']==0 and result['after_node']==1 and result['after_debug']==0 and result['after_type']==1,result
 print(result,flush=True)
