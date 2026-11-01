"""Genuine controller timing cases on an already cold-booted candidate match.
No save states, timing/scoring writes, or fabricated judgement results.
"""
import json,struct,sys,time
from contextlib import nullcontext
from pathlib import Path
sys.path.insert(0,'tools')
from mcp_client import NativeMCP
from relayout import linked
import native_tables as N
N.layout()
OUT=Path(__file__).resolve().parent
IMPORT=json.loads(Path('decomp/timing_display/imported.json').read_text())
SYMS=IMPORT['symbols']
BUTTONS={0x10:'Triangle',0x20:'Circle',0x40:'Cross',0x80:'Square',0x1000:'Up',0x2000:'Right',0x4000:'Down',0x8000:'Left',8:'R1',4:'L1',2:'R2',1:'L2'}
BP=0x8009A38C

def run(prefix='campaign',side=0,cases=None,client=None,image=Path('BAG2_build/tests/four-beat-guidance')):
    cases=cases or [('early',-9),('late',8),('good',3),('just',0),('just_again',0),('miss',None),('rapid',0)]
    build=json.loads((Path(image)/'BUILD.json').read_text())
    if build.get('timing_display',{}).get('elf_sha256')!=IMPORT['elf_sha256']:
        raise RuntimeError('Runtime symbols do not match the candidate receipt')
    results=[]
    with (nullcontext(client) if client is not None else NativeMCP('http://127.0.0.1:2350/mcp')) as client:
        def call(n,**a):
            try:r=client.call(n,a)
            except RuntimeError as error:
                if 'missing or invalid MCP-Session-Id' not in str(error):raise
                client.session=None;client.__enter__();r=client.call(n,a)
            if r.get('isError'): raise RuntimeError(r)
            return json.loads(r['content'][0]['text'])
        def raw(a,n):return bytes.fromhex(call('read_memory',address=hex(a),size=n)['data'])
        def value(a,n=4,signed=False):return int.from_bytes(raw(a,n),'little',signed=signed)
        def v(a,n=4,signed=False):return value(linked(a),n,signed)
        def frames(n):
            for _ in range(n):call('frame_step')
        def press(mask,held=2):
            bs=[b for bit,b in BUTTONS.items() if bit&mask]
            for b in bs:call('press_button',slot=side,button=b)
            frames(held)
            for b in bs:call('release_button',slot=side,button=b)
            frames(2)
        def waitclock(target):
            for _ in range(250):
                if v(0x8008A354)>=target:return
                frames(1)
            raise RuntimeError('XA clock stalled')
        def command():
            cid=v(0x8005FC1A+side*50,2)
            char=v(0x8008A318+side,1)
            cfg=v(0x8005FBBC+side,1)
            table=next(t.new for t in N.TABLES if t.name==('CommandTableShort' if cid<50 else 'CommandTableLong'))
            row=value(table+char*32+cfg*8+side*4)
            ptr=value(row+(cid if cid<50 else cid-50)*4)
            words=struct.unpack('<16H',raw(ptr,32)); seq=[]
            for w in words:
                if not w:break
                seq.append(w)
            return cid,seq[::-1]
        def state():
            b=raw(SYMS['CE_TimingState']+side*20,20)
            return dict(input_x=int.from_bytes(b[0:2],'little',signed=True),input_age=b[2],input_kind=b[3],
                award_x=int.from_bytes(b[4:6],'little',signed=True),award_age=b[6],award_kind=b[7],
                judged_time=int.from_bytes(b[12:14],'little',signed=True),human=b[15],
                result=v(0x8005FC42+side*50,1),perfect=v(0x8005FC43+side*50,1),
                score=v(0x8005FBE8+side*4),clock=v(0x8008A354))
        call('breakpoint',action='add',type='execute',address=hex(BP))
        call('breakpoint',action='enable',type='execute',address=hex(BP))
        pending_cases=list(cases)
        while pending_cases:
            case=pending_cases[0];label,offset=case[:2]
            override=case[2] if len(case)>2 else None
            deadline=time.monotonic()+75
            while True:
                if call('get_status')['state']!='paused':
                    if time.monotonic()>deadline:raise RuntimeError('Beat breakpoint timeout')
                    time.sleep(.01);continue
                regs=call('read_registers')
                if int(regs['pc'],16)==BP and int(regs['v0'],16)%4==1 and v(0x8005FC06,1):break
                if int(regs['pc'],16)==BP:call('step_into')
                call('continue')
            call('breakpoint',action='disable',type='execute',address=hex(BP))
            call('step_into');frames(6)
            cid,seq=command()
            if not seq:
                call('breakpoint',action='enable',type='execute',address=hex(BP));call('continue')
                continue
            bar=v(0x8005FB74,2);target=v(0x8005F7E0+(bar+3)*2,2)
            for mask in seq[:-1]:press(mask)
            if offset is not None:
                waitclock(target+offset-3)
                press(seq[-1] if override is None else override,held=8 if label=='just_hold' else 2)
                if label=='rapid':
                    press(seq[-1] if override is None else override);press(seq[-1] if override is None else override)
            before=state()
            call('take_screenshot',path=str(OUT/f'{prefix}_{label}_input.png'))
            waitclock(target+3)
            trace=[]
            for frame in range(64):
                if label=='just_next_arrows' and frame in (8,12):
                    before_arrow=state()
                    assert before_arrow['award_kind']==3 and before_arrow['award_age']<15,before_arrow
                    press(0x2000)
                    after_arrow=state()
                    assert after_arrow['input_kind']==0,after_arrow
                    assert after_arrow['input_x']==before_arrow['input_x'],after_arrow
                    assert after_arrow['award_kind']==3,after_arrow
                    assert after_arrow['award_x']==before_arrow['award_x'],after_arrow
                record=state(); record.update(frame=frame,bar=v(0x8005FB74,2),command=v(0x8005FC1A+side*50,2),popup=raw(linked(0x8009EE70)+side*6,6).hex())
                trace.append(record)
                call('take_screenshot',path=str(OUT/f'{prefix}_{label}_frame{frame:02}.png'))
                frames(1)
            (OUT/f'{prefix}_{label}_trace.json').write_text(json.dumps(trace,indent=2)+'\n')
            after=state()
            call('take_screenshot',path=str(OUT/f'{prefix}_{label}_award.png'))
            row=dict(label=label,offset=offset,bin_sha256=build['BAG2CE_USA.bin'],game_type=v(0x8005E6A4,2),character=v(0x8008A318+side,1),
                side=side,cid=cid,sequence=seq,bar=bar,target=target,before=before,after=after)
            results.append(row);pending_cases.pop(0);print(row,flush=True)
            (OUT/f'{prefix}_results.json').write_text(json.dumps(results,indent=2)+'\n')
            call('breakpoint',action='enable',type='execute',address=hex(BP));call('continue')
        # Finish just after one fresh beat, paused and ready for another case.
        end=time.monotonic()+5
        while call('get_status')['state']!='paused' and time.monotonic()<end:time.sleep(.02)
        call('breakpoint',action='remove',type='execute',address=hex(BP))
    return results

if __name__=='__main__':run(sys.argv[1] if len(sys.argv)>1 else 'campaign')
