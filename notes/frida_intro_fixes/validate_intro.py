import sys,json,time,struct
from pathlib import Path
sys.path.insert(0,'tools')
from duckstation_http import NativeMCP
out=Path('notes/frida_intro_fixes')
log=[];sounds=[]
with NativeMCP() as c:
 def call(n,**a):
  r=c.call(n,a)
  if r.get('isError'):raise RuntimeError(r)
  return json.loads(r['content'][0]['text'])
 def raw(a,n):return bytes.fromhex(call('read_memory',address=hex(a),size=n)['data'])
 def val(a,n=4):return int.from_bytes(raw(a,n),'little',signed=True)
 call('breakpoint',action='clear')
 call('breakpoint',action='add',type='execute',address='0x8002d050')
 call('set_speed',speed=1)
 call('continue')
 targets=[180,540,610,650]
 armed=False
 end=time.monotonic()+50
 while targets and time.monotonic()<end:
  status=call('get_status');clock=val(0x8008a354)
  if status['state']=='paused':
   regs=call('read_registers',group='gpr')
   sounds.append({'clock':clock,'pc':regs['pc'],'id':regs['a1']})
   call('step_into');call('continue')
  if clock<100: armed=True
  if armed and clock>=targets[0]:
   call('pause')
   t=targets.pop(0)
   name=f'candidate_{t}.png';call('take_screenshot',path=str((out/name).resolve()))
   log.append({'target':t,'xa':val(0x8008a354),'beat':val(0x8005f7c0,2),'scores':list(struct.unpack('<2I',raw(0x8005fbe8,8))),'eye':list(struct.unpack('<3i',raw(0x8005e538,12))),'native_z_offset':val(0x8005e548),'matrix':raw(0x8005e4d0,32).hex(),'image':name,'spu':call('get_spu_state',detail='voices') if t==180 else None})
   log[-1]['actors'] = []
   for side in range(2):
    actor=val(0x80060e30+side*8) & 0xffffffff
    log[-1]['actors'].append({'scale':val(actor+0x14e4),'anchor':val(actor+0x1524)})
   print({k:v for k,v in log[-1].items() if k!='spu'},flush=True)
   call('continue')
  time.sleep(.015)
 call('pause');call('breakpoint',action='clear')
 (out/'candidate_runtime.json').write_text(json.dumps({'samples':log,'sounds':sounds},indent=2))
 assert not targets,targets
