"""Observe natural CPU judgments in the ordinary cold-boot campaign.
No native state, RNG, scores, timing, controller routing or input writes.
"""
import json,sys,time
from pathlib import Path
sys.path.insert(0,'tools')
from relayout import linked
OUT=Path(__file__).resolve().parent
S=json.loads(Path('decomp/timing_display/imported.json').read_text())['symbols']
BP=0x8009C5F4

def run(client):
    def call(n,**a):
        r=client.call(n,a)
        if r.get('isError'):raise RuntimeError(r)
        return json.loads(r['content'][0]['text'])
    def raw(a,n):return bytes.fromhex(call('read_memory',address=hex(a),size=n)['data'])
    def v(a,n=4,signed=False):return int.from_bytes(raw(linked(a),n),'little',signed=signed)
    def frames(n):
        for _ in range(n):call('frame_step')
    seen=set();rows=[]
    call('breakpoint',action='add',type='execute',address=hex(BP))
    try:
        for attempt in range(40):
            call('breakpoint',action='enable',type='execute',address=hex(BP))
            call('continue');deadline=time.monotonic()+25
            while call('get_status')['state']!='paused':
                if time.monotonic()>deadline:raise RuntimeError('CPU judgment breakpoint timeout')
                time.sleep(.05)
            regs=call('read_registers')
            assert int(regs['pc'],16)==BP,regs
            call('breakpoint',action='disable',type='execute',address=hex(BP))
            f=raw(S['CE_TimingState']+20,20)
            result=v(0x8005FC42+50,1);perfect=v(0x8005FC43+50,1)
            turn=v(0x8005FB4A,1)
            if turn&2 and result:
                times=list(raw(0x801CC4F0,7));xs=list(raw(0x801CC4E8,7))
                error=v(0x8005E2E8+36+12,2,True);phase=times[3]+error
                expected=xs[6]
                for i in range(1,7):
                    if phase<times[i]:
                        span=times[i]-times[i-1]
                        expected=xs[i-1]+((phase-times[i-1])*(xs[i]-xs[i-1])+span//2)//span
                        break
                actual=int.from_bytes(f[4:6],'little',signed=True)
                assert f[15]==0 and f[7]==2+bool(perfect) and f[6]==0,(f.hex(),perfect)
                assert actual==expected,(actual,expected,error,phase,times,xs)
                row=dict(attempt=attempt,game_type=v(0x8005E6A4,2),side=1,
                    clock=v(0x8008A354),turn=turn,result=result,perfect=perfect,
                    native_error=error,native_centre=times[3],phase=phase,
                    marker_x=actual,marker_kind=f[7],human=f[15],score=v(0x8005FBEC))
                assert row['game_type']==1
                rows.append(row);seen.add(f[7]);print('CPU',row,flush=True)
                call('step_into');frames(6)
                call('take_screenshot',path=str(OUT/f'cpu_kind{f[7]}_frame06.png'))
                (OUT/'cpu_results.json').write_text(json.dumps(rows,indent=2)+'\n')
                if seen=={2,3}:break
            else:call('step_into')
        assert seen=={2,3},seen
    finally:
        call('breakpoint',action='remove',type='execute',address=hex(BP))
        call('pause')
