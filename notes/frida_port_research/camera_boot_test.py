import sys,json,time
sys.path.insert(0,'tools')
from duckstation_http import NativeMCP
with NativeMCP() as c:
 def call(n,**a):
  r=c.call(n,a)
  if r.get('isError'):raise RuntimeError(r)
  return json.loads(r['content'][0]['text'])
 def read(a,n=4):return int.from_bytes(bytes.fromhex(call('read_memory',address=hex(a),size=n)['data']),'little')
 def tap(b,w=1):call('press_button',button=b,duration_frames=10);time.sleep(w)
 call('boot_game',path=r'C:\Bust a Groove 2 CE\BAG2_build\candidate\BAG2CE_USA.cue',fast_boot=True)
 time.sleep(15)
 for i in range(12):
  state=read(0x8005e7b4);print('boot',state,flush=True)
  if state==7:break
  tap('Start',2)
 else:raise RuntimeError('no title')
 tap('Cross',4)
 print('select',read(0x8005e7b4),read(0x80096f16,1),flush=True)
 call('write_memory',address='0x8002ed48',data='02')
 for i in range(6):
  cursor=read(0x80096f16,1);print('cursor',cursor,flush=True)
  if cursor==18:break
  tap('Down',.7)
 else:raise RuntimeError('no Frida')
 tap('Cross',1);tap('Cross',12)
 print('match',read(0x8008a318,2),read(0x80013e18),flush=True)
 call('take_screenshot',path=r'C:\Bust a Groove 2 CE\notes\frida_port_research\camera_loaded.png')
