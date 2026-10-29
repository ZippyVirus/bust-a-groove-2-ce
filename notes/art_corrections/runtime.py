"""Native MCP visual checks, ordinary inputs and cold boots only."""
import json,sys,time
from pathlib import Path
sys.stdout.reconfigure(encoding='utf-8')
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools'))
from duckstation_http import NativeMCP
HERE=Path(__file__).parent
log=[]
def call(tool,**args):
    for attempt in range(3):
        try:
            with NativeMCP() as client:
                result=client.call(tool,args)
            if result.get('isError'):raise RuntimeError(result)
            value=json.loads(result['content'][0]['text'])
            log.append(dict(tool=tool,args=args,result=value))
            return value
        except RuntimeError as error:
            if 'MCP-Session-Id' not in str(error) or attempt==2:raise
def read(a,n=4):return int.from_bytes(bytes.fromhex(call('read_memory',address=hex(a),size=n)['data']),'little')
def tap(button,wait=.5,slot=0):
    # Keep the session alive until the two-frame auto-release has run.
    with NativeMCP() as client:
        client.call('press_button',dict(button=button,slot=slot,duration_frames=2))
        time.sleep(.15)
        client.call('release_button',dict(button=button,slot=slot))
    time.sleep(wait)
def shot(name):call('take_screenshot',path=str(HERE/(name+'.png')))
def title():
    call('set_speed',speed=2)
    for i in range(50):
        if read(0x8005e7b4)==7:break
        tap('Start',.75)
    else:raise RuntimeError('title timeout')
    time.sleep(2)
    call('set_speed',speed=1)
step=sys.argv[1]
if step=='options':
    title();tap('Up');tap('Cross',1)
    for i in range(30):
        if read(0x8005e7b4)==21:break
        time.sleep(.5)
    else:raise RuntimeError('Options timeout')
    time.sleep(2);shot('options')
elif step in ('boot-select','select'):
    if step=='boot-select':
        if call('get_status')['state']!='shutdown':call('shutdown_system',save_resume_state=False)
        call('boot_game',path=str(ROOT/'BAG2_build/candidate/BAG2CE_USA.cue'),fast_boot=True)
        title();tap('Down');tap('Cross',1)
    for i in range(65):
        if read(0x8005e7b4)==13:break
        time.sleep(1)
    else:raise RuntimeError('select timeout')
    time.sleep(2)
    call('set_speed',speed=1)
    rows=[[0,2,5,1],[3,10,9,8],[7,4,11,6],[12,13,16,14],[15,17,18,19],[20,21,22,23]]
    for i in range(15):
        index=read(0x80096f16,1)
        if index==18:break
        row,col=next((r,c) for r,rr in enumerate(rows) for c,v in enumerate(rr) if v==index)
        tap('Down' if row<4 else 'Up' if row>4 else 'Right' if col<2 else 'Left')
    assert read(0x80096f16,1)==18
    shot('frida');tap('Right',1);assert read(0x80096f16,1)==19;shot('hamm')
elif step=='tap':
    for i in range(int(sys.argv[3]) if len(sys.argv)>3 else 1):tap(sys.argv[2])
elif step=='shot':shot(sys.argv[2])
elif step=='refresh':call('refresh_game_list',invalidate_cache=True)
log.append(dict(state=read(0x8005e7b4),submenu=read(0x80191ab8,1),page=read(0x8009e58c,1),row=read(0x80191ad5,1)))
path=HERE/'runtime.json'
data=json.loads(path.read_text()) if path.exists() else []
data.extend(log);path.write_text(json.dumps(data,indent=2)+'\n')
print(log[-1]);print(call('get_status',detail='full'))
