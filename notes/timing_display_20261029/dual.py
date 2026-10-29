"""Simultaneous genuine controller test on a cold-booted native VS match."""
import json,struct,sys,time
from pathlib import Path
sys.path.insert(0,'tools')
from duckstation_http import NativeMCP
from relayout import linked
import native_tables as N
N.layout()
OUT=Path(__file__).resolve().parent
IMPORT=json.loads(Path('decomp/timing_display/imported.json').read_text());SYMS=IMPORT['symbols']
MASKS={0x10:'Triangle',0x20:'Circle',0x40:'Cross',0x80:'Square',0x1000:'Up',0x2000:'Right',0x4000:'Down',0x8000:'Left',8:'R1',2:'R2'}
BP=0x8009A38C

with NativeMCP() as c:
    def call(n,**a):
        r=c.call(n,a)
        if r.get('isError'):raise RuntimeError(r)
        return json.loads(r['content'][0]['text'])
    def read(a,n):return bytes.fromhex(call('read_memory',address=hex(a),size=n)['data'])
    def val(a,n=4):return int.from_bytes(read(linked(a),n),'little')
    def frames(n):
        for _ in range(n):call('frame_step')
    def waitpause():
        end=time.monotonic()+20
        while call('get_status')['state']!='paused':
            if time.monotonic()>end:raise RuntimeError('Beat timeout')
            time.sleep(.02)
    def press(masks):
        for side,mask in enumerate(masks):
            for bit,b in MASKS.items():
                if bit&mask:call('press_button',slot=side,button=b)
        frames(2)
        for side,mask in enumerate(masks):
            for bit,b in MASKS.items():
                if bit&mask:call('release_button',slot=side,button=b)
        frames(2)
    def command(side):
        cid=val(0x8005FC1A+side*50,2);ch=val(0x8008A318+side,1);cfg=val(0x8005FBBC+side,1)
        table=next(t.new for t in N.TABLES if t.name==('CommandTableShort' if cid<50 else 'CommandTableLong'))
        row=int.from_bytes(read(table+ch*32+cfg*8+side*4,4),'little')
        ptr=int.from_bytes(read(row+(cid if cid<50 else cid-50)*4,4),'little')
        words=struct.unpack('<16H',read(ptr,32));seq=[]
        for word in words:
            if not word:break
            seq.append(word)
        return seq[::-1]
    expected=bytes.fromhex(IMPORT['regions']['800946D8'])[:8]
    if read(0x800946D8,8)!=expected:
        call('press_button',button='Cross',duration_frames=6)
    call('continue')
    end=time.monotonic()+20
    while read(0x800946D8,8)!=expected:
        if time.monotonic()>end:raise RuntimeError('Gameplay overlay not loaded')
        time.sleep(.1)
    call('breakpoint',action='add',type='execute',address=hex(BP))
    call('breakpoint',action='enable',type='execute',address=hex(BP))
    while True:
        waitpause();r=call('read_registers')
        if int(r['pc'],16)==BP and int(r['v0'],16)%4==1 and val(0x8005FC06,1):break
        call('step_into');call('continue')
    call('breakpoint',action='disable',type='execute',address=hex(BP));call('step_into');frames(6)
    assert val(0x8005E6A4,2)==2
    seq=[command(0),command(1)];assert all(seq),seq
    for i in range(max(len(s)-1 for s in seq)):
        press([s[i] if i<len(s)-1 else 0 for s in seq])
    bar=val(0x8005FB74,2);target=val(0x8005F7E0+(bar+3)*2,2)
    while val(0x8008A354)<target-1:frames(1)
    press([s[-1] for s in seq])
    while val(0x8008A354)<target+7:frames(1)
    frames(4)
    states=[]
    for side in (0,1):
        b=read(SYMS['CE_TimingState']+side*20,20)
        states.append(dict(side=side,input_x=int.from_bytes(b[:2],'little',signed=True),input_age=b[2],
            input_kind=b[3],award_x=int.from_bytes(b[4:6],'little',signed=True),award_age=b[6],award_kind=b[7],
            human=b[15],judged_time=int.from_bytes(b[12:14],'little',signed=True),native_offset=int.from_bytes(read(linked(0x8005E2F4+side*36),2),'little',signed=True),score=val(0x8005FBE8+side*4),perfect=val(0x8005FC43+side*50,1)))
    result=dict(bin_sha256=json.loads(Path('BAG2_build/candidate/BUILD.json').read_text())['BAG2CE_USA.bin'],
        game_type=val(0x8005E6A4,2),bar=bar,target=target,sequences=seq,states=states)
    print(result,flush=True);(OUT/'dual_results.json').write_text(json.dumps(result,indent=2)+'\n')
    assert all(s['human']==1 and s['award_kind'] in (2,3) for s in states)
    # Native port sampling can differ by a tick. Preserve each actual position.
    gx=read(0x801CC4E8,7);gt=read(0x801CC4F0,7)
    for state in states:
        t=state['judged_time'];px=gx[6]
        for i in range(1,7):
            if t<gt[i]:
                span=gt[i]-gt[i-1];px=gx[i-1]+((t-gt[i-1])*(gx[i]-gx[i-1])+span//2)//span;break
        assert state['award_x']==px
    call('take_screenshot',path=str(OUT/'dual_awards.png'))
    call('breakpoint',action='remove',type='execute',address=hex(BP))
