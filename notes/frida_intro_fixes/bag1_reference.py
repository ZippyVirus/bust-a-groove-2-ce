import sys,json,time
from pathlib import Path
sys.path.insert(0,'tools')
from duckstation_http import NativeMCP
with NativeMCP() as c:
 def call(n,**a):
  r=c.call(n,a)
  if r.get('isError'):raise RuntimeError(r)
  return json.loads(r['content'][0]['text'])
 call('shutdown_system',save_resume_state=False)
 call('boot_game',path=str(Path('roms/Bust A Groove (USA)/Bust A Groove (USA).cue').resolve()),fast_boot=True)
 call('set_speed',speed=8)
 for i in range(18):
  time.sleep(2)
  call('take_screenshot',path=str(Path('notes/frida_intro_fixes/bag1_current.png').resolve()))
  b=call('read_memory',address='0x800979d4',size=4)['data']
  print(i,b,flush=True)
  ptr=int.from_bytes(bytes.fromhex(b),'little')
  if 0x80010000<=ptr<0x80200000:
   tag=call('read_memory',address=hex(ptr),size=1)['data'];print('stage',tag,flush=True)
   if tag=='02':
    call('set_speed',speed=1);call('pause');break
 call('pause')
