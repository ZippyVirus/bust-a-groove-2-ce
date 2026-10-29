import sys,json,time,runpy
from pathlib import Path
sys.path.insert(0,'tools')
from duckstation_http import NativeMCP
with NativeMCP() as c:
 def call(n,**a):
  r=c.call(n,a)
  if r.get('isError'):raise RuntimeError(r)
  return json.loads(r['content'][0]['text'])
 def val(a,n=4):return int.from_bytes(bytes.fromhex(call('read_memory',address=hex(a),size=n)['data']),'little')
 result={'at_native_loader':{'type':val(0x8005e6a4,2),'debug':val(0x8002ed48,1),'pc':call('read_registers',group='gpr')['pc']}}
 assert result['at_native_loader']['type']==2
 call('take_screenshot',path=str(Path('notes/debug_single_stage/vs_loading.png').resolve()))
 call('breakpoint',action='clear');call('breakpoint',action='add',type='execute',address='0x8009999c');call('continue')
 end=time.monotonic()+30
 while call('get_status')['state']!='paused':
  if time.monotonic()>end:raise RuntimeError('load timeout')
  time.sleep(.05)
 result['play_type']=val(0x8005e6a4,2);result['debug']=val(0x8002ed48,1)
 assert result['play_type']==1 and result['debug']==3,result
 Path('notes/debug_single_stage/vs_loading.json').write_text(json.dumps(result,indent=2))
 print(result,flush=True)
 call('breakpoint',action='clear');call('breakpoint',action='add',type='execute',address='0x8009a38c')
sys.argv=['input_validation.py','264','debug_single_stage_win']
runpy.run_path('notes/frida_port_research/input_validation.py',run_name='__main__')
