import sys,json,time
from pathlib import Path
sys.path.insert(0,'tools')
from duckstation_http import NativeMCP
with NativeMCP() as c:
 def call(n,**a):return json.loads(c.call(n,a)['content'][0]['text'])
 call('breakpoint',action='clear');call('continue')
 time.sleep(5)
 call('pause')
 for a,n in [(0x8005e4a8,0xc0),(0x801ddfa4,0x200),(0x8006ee84,4),(0x8008a354,4)]:print(hex(a),call('read_memory',address=hex(a),size=n))
 call('take_screenshot',path=str(Path('notes/frida_intro_fixes/before.png').resolve()))
