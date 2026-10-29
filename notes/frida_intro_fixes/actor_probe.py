import sys,json,struct
sys.path.insert(0,'tools')
from duckstation_http import NativeMCP
with NativeMCP() as c:
 def raw(a,n):return bytes.fromhex(json.loads(c.call('read_memory',dict(address=hex(a),size=n))['content'][0]['text'])['data'])
 ch=int.from_bytes(raw(0x80069398,4),'little')
 for off in range(0x4300,0x4400,0x20):print(hex(off),struct.unpack('<16h',raw(ch+off,32)))
