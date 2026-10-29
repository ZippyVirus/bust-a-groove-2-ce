"""Cold boots, ordinary pad input and observations over native DuckStation MCP."""
import json,sys,time,struct
from pathlib import Path
sys.stdout.reconfigure(encoding='utf-8')
ROOT=Path(__file__).resolve().parents[2];HERE=Path(__file__).parent
sys.path.insert(0,str(ROOT/'tools'))
from duckstation_http import NativeMCP
log=[]
def call(tool,**args):
    for attempt in range(3):
        try:
            with NativeMCP() as c:r=c.call(tool,args)
            if r.get('isError'):raise RuntimeError(r)
            value=json.loads(r['content'][0]['text'])
            logged=value
            if tool=='read_memory' and args.get('size',0)>512:
                logged={k:v for k,v in value.items() if k!='data'}
            log.append(dict(tool=tool,args=args,result=logged));return value
        except RuntimeError as e:
            if 'MCP-Session-Id' not in str(e) or attempt==2:raise
def raw(a,n):return bytes.fromhex(call('read_memory',address=hex(a),size=n)['data'])
def read(a,n=4,signed=False):return int.from_bytes(raw(a,n),'little',signed=signed)
def tap(button,wait=.5,slot=0):
    call('pause')
    with NativeMCP() as c:
        c.call('press_button',dict(button=button,slot=slot))
        for _ in range(4):c.call('frame_step')
        c.call('release_button',dict(button=button,slot=slot))
        for _ in range(4):c.call('frame_step')
        c.call('continue')
    time.sleep(wait)
def shot(name):call('take_screenshot',path=str(HERE/(name+'.png')))
def wait(a,value,seconds=30,n=4):
    end=time.monotonic()+seconds
    while time.monotonic()<end:
        if read(a,n)==value:return
        time.sleep(.2)
    raise RuntimeError(f'timeout {a:X} != {value}, actual {read(a,n)}')
def boot():
    if call('get_status')['state']!='shutdown':call('shutdown_system',save_resume_state=False)
    call('boot_game',path=str(ROOT/'BAG2_build/candidate/BAG2CE_USA.cue'),fast_boot=True)
    call('breakpoint',action='clear');call('set_speed',speed=2)
    # Let the executable initialize before trusting RAM retained from a prior boot.
    time.sleep(5)
    for i in range(50):
        if read(0x8005E7B4)==7:break
        tap('Start',.6)
    else:raise RuntimeError('title timeout')
    time.sleep(2)
    assert read(0x8005E7B4)==7,'Title did not settle before navigation'
def options():
    # This session has one controller: the title skips disabled 2 PLAYER.
    for _ in range(3):tap('Down')
    shot('title_options_selected')
    tap('Cross',1);wait(0x8005e7b4,21);time.sleep(1)
def choose(index,side=0):
    rows=[[0,2,5,1],[3,10,9,8],[7,4,11,6],[12,13,16,14],[15,17,18,19],[20,21,22,23]]
    goal=next((r,c) for r,row in enumerate(rows) for c,v in enumerate(row) if v==index)
    for i in range(20):
        cur=read(0x80096f16+side*32,1)
        if cur==index:return
        row,col=next((r,c) for r,rr in enumerate(rows) for c,v in enumerate(rr) if v==cur)
        # Align the column before descending into the partly reserved last row.
        key='Up' if row>goal[0] else 'Right' if col<goal[1] else 'Left' if col>goal[1] else 'Down'
        tap(key,slot=side)
    raise RuntimeError('cursor failed')
def stage(slot):
    for i in range(18):
        if read(0x80096f56,1)==slot:return
        tap('Right',.35)
    raise RuntimeError('stage cursor failed')
def sample():
    block=raw(0x8005e500,0x1800)
    def at(a,n=4,signed=False):return int.from_bytes(block[a-0x8005e500:a-0x8005e500+n],'little',signed=signed)
    phase=[at(0x8005e7b4+i*4) for i in range(4)]
    music=raw(0x8008a350,8)
    result=dict(state=phase[0],phase=phase[1],step=phase[2],sub=phase[3],elapsed=time.monotonic(),
        game_type=at(0x8005e6a4,2),clock=int.from_bytes(music[4:8],'little'),track=int.from_bytes(music[:2],'little',signed=True),
        beat=at(0x8005f7c0,2,signed=True),judge_beat=at(0x8005fbda,2,signed=True),
        total=at(0x8005fca2,2),winner=at(0x8005fb89,1),
        scores=[at(0x8005fbe8),at(0x8005fbec)])
    if phase[2] in (4,5) and phase[0] in (15,19):
        result['end_gate']=dict(controllers=raw(0x80060cc8,0x130).hex(),
            sound_slots=raw(0x8006ef58,40).hex(),camera=at(0x8005e520),
            result_clips=raw(0x801cc4f8,4).hex())
    return result


if __name__ == '__main__':
 boot();shot('title')
 tap('Cross',1);wait(0x8005e7b4,13);time.sleep(1)
 for name,index in [('hiro',8),('hamm',19),('frida',18),('burger_dog',22)]:
  choose(index);time.sleep(.4);shot(name)
 print('mask',hex(read(0x80096cd0)))
 (HERE/'select_tools.json').write_text(json.dumps(log,indent=2)+'\n')
