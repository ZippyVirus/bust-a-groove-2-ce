import sys,json,time
from pathlib import Path
sys.path.insert(0,'tools')
from duckstation_http import NativeMCP
with NativeMCP() as c:
 def call(n,**a):
  r=c.call(n,a)
  if r.get('isError'):raise RuntimeError(r)
  return json.loads(r['content'][0]['text'])
 def val(a,n=4):return int.from_bytes(bytes.fromhex(call('read_memory',address=hex(a),size=n)['data']),'little')
 def snap():return {'state':val(0x8005e7b4),'phase':val(0x8005e7b8),'step':val(0x8005e7bc),'substep':val(0x8005e7c0),'debug':val(0x8002ed48,1),'stage_override':val(0x8002ed49,1),'route_node':val(0x8005fc7c,1),'winner':val(0x8005fb89,1),'score':[val(0x8005fbe8),val(0x8005fbec)],'total_score':val(0x8005fba4)}
 call('breakpoint',action='clear');call('breakpoint',action='add',type='execute',address='0x80096a94');call('continue')
 end=time.monotonic()+65;trace=[]
 while call('get_status')['state']!='paused':
  trace.append(snap())
  if time.monotonic()>end:raise RuntimeError(('finish timeout',trace[-1]))
  time.sleep(.5)
 before=snap();print('before finish',before,flush=True)
 assert before['debug']==3 and before['winner']==1 and before['route_node']==0,before
 call('take_screenshot',path=str(Path('notes/debug_single_stage/win_result.png').resolve()))
 call('breakpoint',action='clear');call('continue')
 end=time.monotonic()+20
 while val(0x8005e7b4)!=21:
  if time.monotonic()>end:raise RuntimeError(('options timeout',snap()))
  time.sleep(.1)
 time.sleep(3);call('pause');after=snap()
 call('take_screenshot',path=str(Path('notes/debug_single_stage/returned_options.png').resolve()))
 result={'before':before,'after':after,'trace':trace,'status':call('get_status',detail='full'),'card':call('get_memory_card_info',slot=0)}
 Path('notes/debug_single_stage/win_return.json').write_text(json.dumps(result,indent=2))
 assert after['state']==21 and after['debug']==0 and after['stage_override']==0 and after['route_node']==0,after
 assert after['total_score']==before['total_score'],result
 print('after finish',after,flush=True)
