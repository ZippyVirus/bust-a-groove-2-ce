import sys,json,struct,time
sys.path.insert(0,'tools')
from duckstation_http import NativeMCP
with NativeMCP() as c:
 def call(n,**a):return json.loads(c.call(n,a)['content'][0]['text'])
 def raw(a,n):return bytes.fromhex(call('read_memory',address=hex(a),size=n)['data'])
 call('breakpoint',action='clear');call('continue');time.sleep(13);call('pause')
 for side in range(2):
  ch=int.from_bytes(raw(0x80060e30+side*8,4),'little')
  print('actor',hex(ch),'root',struct.unpack('<3i',raw(ch+0x810,12)))
  for off in range(0x14c4,0x1564,0x20):print(hex(off),struct.unpack('<16h',raw(ch+off,32)))
