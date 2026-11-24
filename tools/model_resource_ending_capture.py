"""Capture retail ending VRAM via the original ending loader; synthetic state transition only."""
import json,time,sys
from pathlib import Path
from duckstation_http import NativeMCP
from model_resource_native_loader import obj
root=Path(sys.argv[1]);out=Path(sys.argv[2]);out.mkdir(parents=True,exist_ok=True)
with NativeMCP('http://127.0.0.1:2391/mcp',timeout=30)as c:
    def call(n,a=None):return obj(c.call(n,a))
    def word(a):return int.from_bytes(bytes.fromhex(call('read_memory',{'address':hex(a),'size':4})['data']),'little')
    def put(a,v,n):call('write_memory',{'address':hex(a),'data':v.to_bytes(n,'little').hex()})
    s=c.call('get_status')
    if 'running'in str(s)and'not running'not in str(s)or'paused'in str(s):call('shutdown_system',{'save_resume_state':False})
    call('boot_game',{'path':str(root/'roms/Bust A Groove 2 (USA).cue'),'fast_boot':True});call('set_speed',{'speed':8.0})
    for i in range(120):
        time.sleep(.5)
        if word(0x8005e7b4)==3:break
    assert word(0x8005e7b4)==3
    call('pause')
    for a,v,n in [(0x8005fb90,10,4),(0x8005fb58,0,1),(0x8005fbb8,0,1),(0x80060cc4,3,1),(0x80060cc0,26,4),(0x8005e7b4,33,4)]:put(a,v,n)
    call('continue')
    states=[]
    for i in range(150):
        time.sleep(.25);st=word(0x8005e7b4)
        if not states or states[-1]!=st:states.append(st)
        if st==27 and word(0x80060e38)!=0 and word(0x8005474c+0x10)!=0:break
    call('pause');status=call('get_status',{'detail':'full'})
    call('dump_vram',{'path':str(out/'capoeira_ending_vram.bin'),'format':'bin'});call('dump_ram',{'path':str(out/'capoeira_ending.ram')});call('take_screenshot',{'path':str(out/'capoeira_ending.png')})
    (out/'capoeira_ending.json').write_text(json.dumps({'method':'Cold-boot USA; synthetic ending-viewer state transition through retail loader; no disc or asset changes','states':states,'status':status},indent=2));print(json.dumps({'states':states,'state':word(0x8005e7b4)}),flush=True)
