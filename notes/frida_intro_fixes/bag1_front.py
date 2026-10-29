import sys,json,time,struct
from pathlib import Path
sys.path.insert(0,'tools')
from duckstation_http import NativeMCP
with NativeMCP() as c:
 def call(n,**a):return json.loads(c.call(n,a)['content'][0]['text'])
 def raw(a,n):return bytes.fromhex(call('read_memory',address=hex(a),size=n)['data'])
 call('continue');time.sleep(5);call('pause')
 call('take_screenshot',path=str(Path('notes/frida_intro_fixes/bag1_front.png').resolve()))
 print('look',struct.unpack('<3i',raw(0x80061398,12)),'eye',struct.unpack('<3i',raw(0x80061418,12)))
 print('matrix',raw(0x800613b8,32).hex(),'projection',struct.unpack('<i',raw(0x800774e0,4)))
 for side in range(2):
  ch=int.from_bytes(raw(0x80069390+side*8,4),'little')
  print('actor',hex(ch),'position',struct.unpack('<3i',raw(ch+0x36f4,12)))
