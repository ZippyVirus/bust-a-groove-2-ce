"""Cold-boot candidate and let the title's idle timeout enter real demos.
Observe both native CPU results. No save states or gameplay/mode writes.
"""
import hashlib,json,sys,time
from pathlib import Path
sys.path.insert(0,'tools')
from mcp_client import NativeMCP
from relayout import linked
from bag2icons import child
import timing_display as T
OUT=Path(__file__).resolve().parent
I=json.loads(T.RECEIPT.read_text());S=I['symbols'];BP=0x8009C5F4

with NativeMCP('http://127.0.0.1:2349/mcp') as client:
    def call(n,**a):
        r=client.call(n,a)
        if r.get('isError'):raise RuntimeError(r)
        return json.loads(r['content'][0]['text'])
    def raw(a,n):return bytes.fromhex(call('read_memory',address=hex(a),size=n)['data'])
    def value(a,n=4,signed=False):return int.from_bytes(raw(a,n),'little',signed=signed)
    def v(a,n=4,signed=False):return value(linked(a),n,signed)
    def frames(n):
        for _ in range(n):call('frame_step')
    signature=bytes.fromhex(I['regions']['800946D8'])[:8]
    def in_demo():return v(0x8005E7B4)==11 and v(0x8005E6A4,2)==0 and raw(0x800946D8,8)==signature
    for bp in (0x8009A38C,0x8009C5F4):
        r=client.call('breakpoint',dict(action='remove',type='execute',address=hex(bp)))
        if r.get('isError') and r['content'][0]['text']!='Breakpoint not found':raise RuntimeError(r)
    for button in ('Cross','Circle','Square','Triangle','Up','Down','Left','Right','Start','Select','L1','R1','L2','R2'):call('release_button',slot=0,button=button)
    if call('get_status')['state']!='shutdown':call('shutdown_system',save_resume_state=False)
    call('boot_game',path=str(Path('BAG2_build/timing_fade_test/BAG2CE_USA.cue').resolve()),fast_boot=True)
    end=time.monotonic()+35
    while v(0x8005E7B4)!=6:
        if time.monotonic()>end:raise RuntimeError('Title timeout')
        call('press_button',button='Start',duration_frames=6);time.sleep(.5)
    call('set_speed',speed=2)
    print('TITLE idle, no further controller inputs',flush=True)
    seen=set();rows=[];transitions=[];last=None;deadline=time.monotonic()+240
    call('breakpoint',action='add',type='execute',address=hex(BP))
    call('breakpoint',action='disable',type='execute',address=hex(BP))
    try:
        while seen!={(0,2),(0,3),(1,2),(1,3)}:
            if time.monotonic()>deadline:raise RuntimeError(('Demo coverage timeout',seen))
            st=v(0x8005E7B4)
            if st!=last:
                transitions.append(st);last=st;print('STATE',st,flush=True)
            if not in_demo():
                call('breakpoint',action='disable',type='execute',address=hex(BP))
                if call('get_status')['state']=='paused':call('continue')
                time.sleep(.1);continue
            call('breakpoint',action='enable',type='execute',address=hex(BP))
            if call('get_status')['state']=='paused':call('continue')
            end=time.monotonic()+15
            while call('get_status')['state']!='paused':
                if not in_demo():break
                if time.monotonic()>end:raise RuntimeError('Demo judgment timeout')
                time.sleep(.05)
            if call('get_status')['state']!='paused':continue
            regs=call('read_registers')
            assert int(regs['pc'],16)==BP,regs
            call('breakpoint',action='disable',type='execute',address=hex(BP))
            if not in_demo():call('step_into');call('continue');continue
            times=list(raw(0x801CC4F0,7));xs=list(raw(0x801CC4E8,7));turn=v(0x8005FB4A,1)
            capture=[]
            for side in (0,1):
                f=raw(S['CE_TimingState']+side*20,20)
                result=v(0x8005FC42+side*50,1);perfect=v(0x8005FC43+side*50,1)
                assert f[15]==0,('Demo side routed as human',side)
                if not (turn&(side+1) and result):continue
                error=v(0x8005E2E8+side*36+12,2,True);phase=times[3]+error;expected=xs[6]
                for k in range(1,7):
                    if phase<times[k]:
                        span=times[k]-times[k-1]
                        expected=xs[k-1]+((phase-times[k-1])*(xs[k]-xs[k-1])+span//2)//span
                        break
                x=int.from_bytes(f[4:6],'little',signed=True)
                assert f[7]==2+bool(perfect) and f[6]==0 and x==expected,(side,f.hex(),expected)
                row=dict(side=side,game_type=0,state=11,turn=turn,clock=v(0x8008A354),
                    native_error=error,native_centre=times[3],marker_x=x,kind=f[7],
                    perfect=perfect,result=result,human=f[15],character=v(0x8008A318+side,1))
                rows.append(row);seen.add((side,f[7]));capture.append((side,f[7]));print('DEMO',row,flush=True)
            call('step_into');frames(6)
            for side,kind in capture:
                call('take_screenshot',path=str(OUT/f'demo_p{side+1}_kind{kind}.png'))
            (OUT/'demo_results.json').write_text(json.dumps(dict(transitions=transitions,rows=rows),indent=2)+'\n')
            call('continue')
    finally:
        call('breakpoint',action='remove',type='execute',address=hex(BP))
        call('pause');call('set_speed',speed=1)
    assert in_demo()
    assert value(S['CE_TimingMode'],1)==1 and value(S['CE_PracticeTimingMode'],1)==2
    body=child(Path('BAG2_build/timing_fade_test/files/BUST2.BIN').read_bytes(),4)[12:]
    mutable=set(range(S['CE_TimingState'],S['CE_TimingState']+40))|{S['CE_TimingMode'],S['CE_PracticeTimingMode']}
    checked=0
    for a,h in I['regions'].items():
        a=int(a,16);n=len(bytes.fromhex(h));live=raw(a,n);want=body[a-0x8008F6C0:a-0x8008F6C0+n]
        for j,(x,y) in enumerate(zip(live,want)):
            if a+j not in mutable:assert x==y,(hex(a+j),x,y);checked+=1
    build=json.loads(Path('BAG2_build/timing_fade_test/BUILD.json').read_text())
    digest=hashlib.sha256(Path('BAG2_build/timing_fade_test/BAG2CE_USA.bin').read_bytes()).hexdigest()
    assert digest==build['BAG2CE_USA.bin']
    result=dict(bin_sha256=digest,elf_sha256=I['elf_sha256'],verified_live_bytes=checked,
        seen=sorted(seen),defaults=dict(normal=1,practice=2),disc=call('get_disc_info'),
        card=call('get_memory_card_info',slot=0),source=T.verify_import())
    (OUT/'demo_final.json').write_text(json.dumps(result,indent=2)+'\n')
    print('FINAL',result,flush=True);call('continue')
