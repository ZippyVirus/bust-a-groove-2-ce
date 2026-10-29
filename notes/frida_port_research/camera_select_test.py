import sys,time,json
sys.path.insert(0,'tools')
from duckstation_http import NativeMCP
with NativeMCP() as c:
 def call(n,**a):return json.loads(c.call(n,a)['content'][0]['text'])
 def read(a,n=4):return int.from_bytes(bytes.fromhex(call('read_memory',address=hex(a),size=n)['data']),'little')
 def tap(b,w=1):call('press_button',button=b,duration_frames=16);time.sleep(w)
 for i in range(5):
  print('state',read(0x8005e7b4),flush=True)
  if read(0x8005e7b4)==13:break
  tap('Cross',3)
 else:raise RuntimeError('roster not reached')
 call('write_memory',address='0x8002ed48',data='02')
 for i in range(7):
  cur=read(0x80096f16,1);print('cursor',cur,flush=True)
  if cur==18:break
  tap('Down',1)
 call('take_screenshot',path=r'C:\Bust a Groove 2 CE\notes\frida_port_research\camera_roster.png')
