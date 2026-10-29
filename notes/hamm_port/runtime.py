"""Cold-boot validation over the native DuckStation MCP transport."""
import sys,json,time,argparse
sys.stdout.reconfigure(encoding='utf-8')
from pathlib import Path
sys.path.insert(0,'tools')
from duckstation_http import NativeMCP

p=argparse.ArgumentParser();p.add_argument('--boot',action='store_true');p.add_argument('--published',action='store_true')
p.add_argument('--stage',action='store_true');p.add_argument('--debug-fix',action='store_true');p.add_argument('--init-break',action='store_true');p.add_argument('--fault-break',action='store_true');p.add_argument('--mirror',action='store_true');p.add_argument('--capture',default='candidate');args=p.parse_args()
log=[];out=Path('notes/hamm_port')
with NativeMCP() as c:
    def call(name,**kwargs):
        r=c.call(name,kwargs)
        if r.get('isError'):raise RuntimeError(r)
        result=json.loads(r['content'][0]['text']);log.append(dict(tool=name,args=kwargs,result=result));return result
    def read(addr,size=4):return int.from_bytes(bytes.fromhex(call('read_memory',address=hex(addr),size=size)['data']),'little')
    def tap(button,wait=.65,slot=0):call('press_button',button=button,duration_frames=6,slot=slot);time.sleep(wait)
    def shot(name):return call('take_screenshot',path=str((out/(args.capture+'_'+name+'.png')).resolve()))
    if args.boot:
        status=call('get_status')
        if status['state']!='shutdown':call('shutdown_system',save_resume_state=False)
        cue=Path('BAG2_build')/('' if args.published else 'candidate')/'BAG2CE_USA.cue'
        call('boot_game',path=str(cue.resolve()),fast_boot=True)
        call('breakpoint',action='clear')
        call('set_speed',speed=2)
        for i in range(10):
            time.sleep(2);state=read(0x8005E7B4);print('boot',i,state,flush=True)
            if state==7:break
            tap('Start',.2)
        shot('title')
        if args.stage:
            time.sleep(1);tap('Down')
        tap('Cross',1)
        for i in range(90):
            time.sleep(1)
            state=read(0x8005E7B4)
            if i%5==0:print('loading select',state,flush=True)
            if state==7 and i%5==0:tap('Cross',.2)
            if state==13:break
        else:raise RuntimeError('Select did not finish loading')
        call('set_speed',speed=1)
        time.sleep(3)
        print('select',read(0x8005E7B4),read(0x80096F16,1),flush=True)
        if args.stage:call('write_memory',address='0x8002ed48',data='02')
        rows=[[0,2,5,1],[3,10,9,8],[7,4,12,11],[6,13,16,14],[15,17,18,19],[20,21,22,23]]
        for i in range(15):
            index=read(0x80096F16,1)
            print('navigate',index,flush=True)
            if index==19:break
            rc=next(( (r,c) for r,row in enumerate(rows) for c,v in enumerate(row) if v==index),None)
            if rc is None:raise RuntimeError('Select cursor not initialized')
            r,col=rc;tap('Down' if r<4 else 'Up' if r>4 else 'Right' if col<3 else 'Left')
        print('cursor',read(0x80096F16,1),flush=True);shot('select_hamm')
        print('fix bytes',call('read_memory',address='0x800a211c',size=8),flush=True)
        if args.debug_fix:call('breakpoint',action='add',type='execute',address='0x8003fa1c')
        if args.mirror:call('breakpoint',action='add',type='execute',address='0x80033fb8')
        tap('Cross',2)
        tap('Cross',2)
        if args.stage:
            print('stagecursor',read(0x80096F56,1),read(0x80096F59,1),flush=True)
            for i in range(18):
                st=read(0x80096F59,1);print('stage',st,flush=True)
                if st==14:break
                tap('Right',.4)
            shot('stage_hamm')
            if args.init_break:call('breakpoint',action='add',type='execute',address='0x801db2c0')
            if args.fault_break:call('breakpoint',action='add',type='execute',address='0xbfc0d8e0')
            tap('Cross',12)
        else:time.sleep(12)
        if args.mirror:
            assert call('get_status')['state']=='paused'
            assert int(call('read_registers')['pc'],16)==0x80033fb8
            # After the CE debug route has selected its opponent, override the
            # packed CPU resource identity before either character is loaded.
            call('write_memory',address='0x8008a319',data='80')
            call('breakpoint',action='remove',type='execute',address='0x80033fb8')
            call('continue');time.sleep(12)
        if args.debug_fix:
            print(call('read_registers'),flush=True)
            print(call('read_memory',address='0x8005fb58',size=64),flush=True)
    shot('match')
    for a in [0x8005E7B4,0x8005E6A4,0x8008A308,0x8008A318,0x80052F44,0x80055F64,
              0x8008A2C8,0x80060E30,0x80060E38]:
        print(hex(a),hex(read(a)),flush=True)
    print(call('get_status',detail='full'),flush=True)
    print(call('get_memory_card_info',slot=0),flush=True)
    out.joinpath(args.capture+'_runtime.json').write_text(json.dumps(log,indent=2)+'\n')
