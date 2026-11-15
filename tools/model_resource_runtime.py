"""Task-owned retail runtime capture, never uses shared emulator port."""
import json, time, argparse
from pathlib import Path
from duckstation_http import NativeMCP

ap=argparse.ArgumentParser(); ap.add_argument('--root',type=Path,required=True); ap.add_argument('--out',type=Path,required=True)
args=ap.parse_args(); args.out.mkdir(parents=True,exist_ok=True)
log=[]
with NativeMCP('http://127.0.0.1:2391/mcp',timeout=30) as c:
    def call(n,a=None):
        r=c.call(n,a);log.append({'tool':n,'args':a,'result':r});print(n,str(r)[:450],flush=True)
        (args.out/'runtime.json').write_text(json.dumps(log,indent=2));return r
    call('get_status',{'detail':'full'})
    call('boot_game',{'path':str(args.root/'roms/Bust A Groove 2 (USA).cue'),'fast_boot':True,'force_software':True,'start_paused':True})
    call('breakpoint',{'action':'add','type':'execute','address':'0x80022290'})
    call('continue')
    for i in range(35):
        time.sleep(1)
        r=call('get_status',{'detail':'basic'})
        if 'paused' in str(r): break
    call('pause');call('read_registers')
    call('dump_ram',{'path':str(args.out/'loader.ram')})
    call('dump_vram',{'path':str(args.out/'loader_vram.bin'),'format':'bin'})
    call('take_screenshot',{'path':str(args.out/'loader.png')})
