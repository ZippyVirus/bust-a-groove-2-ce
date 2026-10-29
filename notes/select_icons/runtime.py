import sys,json,time
sys.path.insert(0,'tools')
from duckstation_http import NativeMCP

def call(n,**a):
 for attempt in range(3):
  try:
   with NativeMCP() as c:
    r=c.call(n,a)
    if r.get('isError'):raise RuntimeError(r)
    return json.loads(r['content'][0]['text'])
  except RuntimeError as e:
   if 'invalid MCP-Session-Id' not in str(e) or attempt==2:raise
   time.sleep(.2)
def read(a,n=4):return int.from_bytes(bytes.fromhex(call('read_memory',address=hex(a),size=n)['data']),'little')
def tap(b,w=.6):
 call('press_button',button=b,duration_frames=8)
 time.sleep(w)
