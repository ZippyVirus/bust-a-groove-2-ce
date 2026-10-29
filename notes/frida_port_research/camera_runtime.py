import sys,time,json
sys.path.insert(0,'tools')
from duckstation_http import NativeMCP

def call(n,**a):
 with NativeMCP() as c:
  r=c.call(n,a)
  if r.get('isError'):raise RuntimeError(r)
  return json.loads(r['content'][0]['text'])
def read(a,n=4):return int.from_bytes(bytes.fromhex(call('read_memory',address=hex(a),size=n)['data']),'little')
def tap(b,w=.6):call('press_button',button=b,duration_frames=6);time.sleep(w)
def snap(name):call('take_screenshot',path=rf'C:\Bust a Groove 2 CE\notes\frida_port_research\camera_{name}.png')
if __name__=='__main__':
 call('boot_game',path=r'C:\Bust a Groove 2 CE\BAG2_build\candidate\BAG2CE_USA.cue',fast_boot=True)
 time.sleep(15)
 for i in range(15):
  s=read(0x8005e7b4);print('boot',s,flush=True)
  if s==7:break
  tap('Start',2)
 time.sleep(3)
 tap('Up');snap('options_title');tap('Cross',4)
 print('options state',read(0x8005e7b4),flush=True);snap('options')
