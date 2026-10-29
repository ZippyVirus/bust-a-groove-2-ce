import sys,json,time
sys.path.insert(0,'tools')
from duckstation_http import NativeMCP
from hamm_studio import CAVES
with NativeMCP() as c:
    def call(n,**kw):
        r=c.call(n,kw)
        if r.get('isError'):raise RuntimeError(r)
        return json.loads(r['content'][0]['text'])
    call('shutdown_system',save_resume_state=False)
    call('boot_game',path=r'C:\Bust a Groove 2 CE\BAG2_build\BAG2CE_USA.cue',fast_boot=True,start_paused=True)
    call('breakpoint',action='clear')
    for a,n in CAVES:
        for pc in range(a,a+n,4):call('breakpoint',action='add',type='execute',address=hex(pc))
    call('continue')
    for i in range(30):
        time.sleep(1);status=call('get_status')
        if status['state']=='paused':
            regs=call('read_registers');print('HIT',regs['pc'],regs['ra'],flush=True)
            open('notes/hamm_port/cave_hit.json','w').write(json.dumps(regs,indent=2))
            break
        if i%2==0:call('press_button',button='Start',duration_frames=10)
        if i>18:call('press_button',button='Cross',duration_frames=10)
    else:print('no hits')
