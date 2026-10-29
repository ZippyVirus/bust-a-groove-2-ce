import sys,json,time
sys.path.insert(0,'tools')
from duckstation_http import NativeMCP
with NativeMCP() as c:
 def call(n,**a):return json.loads(c.call(n,a)['content'][0]['text'])
 def read(a,n=4):return int.from_bytes(bytes.fromhex(call('read_memory',address=hex(a),size=n)['data']),'little')
 def tap(b,w=.6,hold=.2):
  call('press_button',button=b);time.sleep(hold);call('release_button',button=b);time.sleep(w)
 tap('Start');tap('Down');tap('Cross',4)
 print('title',read(0x8005e7b4),flush=True)
 tap('Up');tap('Cross',3)
 print('options',read(0x8005e7b4),flush=True)
 assert read(0x8005e7b4)==21
 call('write_memory',address='0x80191ad5',data='04')
 tap('Cross');tap('Cross',6)
 print('roster',read(0x8005e7b4),read(0x8002ed48,1),flush=True)
 assert read(0x8005e7b4)==13
 tap('Down',hold=1)
 print('down',read(0x80096f16,1),flush=True)
 tap('Left');tap('Down')
 print('Frida',read(0x80096f16,1),flush=True)
 assert read(0x80096f16,1)==18
 tap('Cross');tap('Cross',12)
 print('match',read(0x8008a318,2),hex(read(0x80013e18)),read(0x8005fbda,2),flush=True)
 call('take_screenshot',path=r'C:\Bust a Groove 2 CE\notes\frida_port_research\camera_loaded_final.png')
