"""Cold-boot native candidate QA, actual menus, no saved states or injected clips."""
import os,sys,time,json,struct,hashlib
from pathlib import Path
OUT=Path(__file__).resolve().parent
ROOT=OUT.parents[1]
os.environ['DUCKSTATION_MCP_URL']='http://127.0.0.1:2346/mcp'
os.environ['BAG2CE_CANDIDATE']='C:/Bust a Groove 2 CE/BAG2_build/candidate'
sys.path.insert(0,'C:/workspace/gameplay-fixes-20261103/notes/gameplay_fixes_20261103')
import vs_setup as V
from vs_setup import call,read,raw,drv,R,shot

CARD=ROOT/'BAG2_build/memorycards/BAG2CE.mcd'
before=hashlib.sha256(CARD.read_bytes()).hexdigest()
receipt=json.loads((ROOT/'BAG2_build/candidate/BUILD.json').read_text(encoding='utf-8'))
def snapshot():
    file=OUT/'sample.ram';call('read_memory',address='0x80000000',size=2097152,path=str(file))
    b=file.read_bytes()
    def rt(a,n=4,signed=True):return int.from_bytes(b[a&0x1fffff:(a&0x1fffff)+n],'little',signed=signed)
    def get(a,n=4,signed=True):return rt(R.linked(a,drv.EXE),n,signed)
    sides=[]
    for s in (0,1):
        actor=get(0x80060E30+s*8,4,False);m=R.linked(0x8005FC18+s*50,drv.EXE)
        sides.append(dict(actor=hex(actor),clip=rt(actor+0x154C),frame=rt(actor+0x1554),
            permanent=[rt(actor+x)for x in(0x14B8,0x14BC,0x14C0)],
            spawn=[rt(actor+x)for x in(0x1524,0x1528,0x152C)],
            next_clip=get(0x8005E300+s*36,2),logical=get(0x8005E302+s*36,2),
            command=rt(m+2,2),big=rt(m+40,1),perfect=rt(m+43,1),result=rt(m+42,1),
            attack=rt(m+44,1),hit=rt(m+46,1)))
    return dict(clock=get(0x8008A354),beat=get(0x8005F7C0,2),bar=get(0x8005FB74,2),
                phase=get(0x8005E7BC),intro=get(0x8005FBCC,2),sides=sides)

mode=sys.argv[1]
if mode=='openings':
    reports=[]
    real=V.call
    def capture(name,**args):
        if name=='press_button' and args.get('button')=='Cross':shot('stage_preview_'+str(stage),OUT)
        return real(name,**args)
    V.call=capture
    for stage,name in ((14,'frida'),(15,'hamm'),(16,'pinky'),(17,'gaso'),(1,'heat1'),(5,'strike1')):
        V.prepare(p1=7,p2=4,mode2=1,stage=stage,p1_cpu=255,p2_cpu=255,start_clock=0)
        rows=[snapshot()]
        for _ in range(10):V.step();rows.append(snapshot())
        assert all(r['sides'][s]['clip']==0 for r in rows for s in(0,1)),(name,rows)
        assert all(rows[-1]['sides'][s]['frame']>rows[0]['sides'][s]['frame'] for s in(0,1)),rows
        shot('opening_'+name,OUT)
        reports.append(dict(stage=name,rows=rows));print('PASS opening Neutral both dancers:',name,flush=True)
    (OUT/'openings.json').write_text(json.dumps(reports,indent=1)+'\n')
elif mode=='anchors':
    V.prepare(p1=7,p2=4,mode2=1,stage=15,p1_cpu=90,p2_cpu=90,start_clock=0)
    rows=[snapshot()];seen=[set(),set()]
    call('set_speed',speed=8);call('continue');end=time.monotonic()+100
    while time.monotonic()<end:
        time.sleep(.12);call('pause');r=snapshot();rows.append(r)
        if r['phase']>3:break
        for side,s in enumerate(r['sides']):
            kinds=[]
            if s['clip']==0:kinds.append('neutral')
            if 1<=s['clip']<43:kinds.append('ordinary')
            if s['big'] and not s['command']:kinds.append('finisher')
            if s['attack'] or s['hit']:kinds.append('attack')
            if len(rows)>1 and rows[-2]['sides'][side]['clip']!=s['clip']:kinds.append('transition')
            for kind in kinds:
                if kind not in seen[side]:shot(kind+'_p'+str(side+1),OUT)
                seen[side].add(kind)
        if len(rows)%20==0:print('anchor coverage',r['clock'],[sorted(x)for x in seen],flush=True)
        call('continue')
    call('pause');call('set_speed',speed=1)
    result=dict(rows=rows,coverage=[sorted(x)for x in seen])
    (OUT/'anchors.json').write_text(json.dumps(result,indent=1)+'\n')
    print('anchor coverage',result['coverage'],flush=True)
elif mode=='hints':
    # Continue the last cold-booted Strike-stage opening; press real buttons
    # at the chart's fourth beat. No judgment/clip/effect memory writes.
    target=read(0x8005F7E0+6,2)
    while read(0x8008A354)<target-1:V.step()
    call('press_button',button='Circle',slot=0,duration_frames=1)
    call('press_button',button='R1',slot=1,duration_frames=1)
    rows=[]
    for index in range(18):
        V.step();r=snapshot();rows.append(r)
        if index in (2,5,9):shot('just_hints_'+str(index),OUT)
    assert any(r['sides'][0]['perfect']==1 for r in rows),rows
    assert any(r['sides'][1]['attack'] for r in rows),rows
    (OUT/'hints.json').write_text(json.dumps(rows,indent=1)+'\n')
    print('PASS native Just and opponent attack for hint screenshots',flush=True)
elif mode=='live':
    V.prepare(p1=7,p2=4,mode2=1,stage=5,p1_cpu=255,p2_cpu=255,start_clock=0)
    opening=snapshot();assert all(s['clip']==0 for s in opening['sides']),opening
    target=read(0x8005F7E0+6,2)
    while read(0x8008A354)<target-1:V.step()
    call('press_button',button='Circle',slot=0,duration_frames=1)
    call('press_button',button='R1',slot=1,duration_frames=1)
    # Continuous slow playback presents the actual GPU frame. Frame-stepped
    # screenshots above retained an older frontend presentation despite RAM
    # advancing; do not use those as visual evidence of the Just burst.
    call('set_speed',speed=.25);call('continue');time.sleep(.85)
    shot('live_just_and_response',OUT);call('pause');rows=[snapshot()]
    symbols=json.loads((ROOT/'decomp/timing_display/imported.json').read_text())['symbols']
    award=raw(symbols['CE_TimingState']+4,4)
    assert award[3]==3,('not native Just award',award.hex(),rows)
    assert rows[0]['sides'][0]['perfect']==1 and rows[0]['sides'][1]['attack'],rows[0]
    call('continue');time.sleep(.8);shot('live_larger_sparks',OUT);call('pause');rows.append(snapshot())
    launch=int.from_bytes(raw(symbols['CE_ActionHints'],2),'little',signed=True)
    captured=set()
    call('set_speed',speed=4);call('continue')
    for _ in range(24):
        time.sleep(.08);call('pause');r=snapshot();rows.append(r)
        delta=r['beat']-launch
        if delta in (1,2,3,4) and delta not in captured:
            call('set_speed',speed=.25);call('continue');time.sleep(.2)
            shot('response_beat_'+str(delta),OUT);call('pause')
            captured.add(delta);call('set_speed',speed=4)
        call('continue')
    call('pause');call('set_speed',speed=1);shot('after_attack',OUT)
    assert any(r['sides'][0]['hit'] for r in rows),'no native incoming attack hit recorded'
    (OUT/'live.json').write_text(json.dumps(dict(award=award.hex(),opening=opening,
        launch_beat=launch,response_screens=sorted(captured),rows=rows),indent=1)+'\n')
    print('PASS live Just, real outgoing/incoming attack and both anchor traces',flush=True)
elif mode=='leave':
    V.boot(speed=2);V.one_player();time.sleep(2);call('pause');shot('final_candidate_css',OUT)
    assert read(V.STATE)==13
    print('PASS final candidate left paused on ordinary character select',flush=True)
elif mode=='ported_dancers':
    V.prepare(p1=19,p2=18,mode2=1,stage=14,p1_cpu=255,p2_cpu=255,start_clock=0)
    rows=[snapshot()]
    for _ in range(10):V.step();rows.append(snapshot())
    assert all(s['clip']==0 for r in rows for s in r['sides']),rows
    assert all(rows[-1]['sides'][s]['frame']>rows[0]['sides'][s]['frame']for s in(0,1)),rows
    shot('opening_hamm_frida',OUT)
    (OUT/'ported_dancers.json').write_text(json.dumps(rows,indent=1)+'\n')
    print('PASS opening Neutral with ported Hamm and Frida dancers',flush=True)
elif mode=='pool':
    def poolmask():
        save=drv.rt(0x800548CC,148);version=save[0x91]
        rawmask=save[0x45]|save[0x46]<<8|(save[0x47]&0xC0)<<10
        pool=(rawmask&~64)|((rawmask&64)<<12)
        if version&3==3:
            pool|=(version&0x20)<<20|(version&12)<<17|(version&16)<<18|(version&0x40)<<15|(save[0x3A]&63)<<26
        else:pool&=~(1<<11)
        pool^=0x7BF
        return (pool&~((1<<6)|(1<<11)))|((pool>>11&1)<<24)
    def appearance(object,variant,on):
        st=struct.unpack('<6I',drv.rt(0x800CB200,24))[5]
        v=drv.rt(st+4,1)[0];shade=drv.rt(0x80097000+12+object*28+24,1)[0]
        assert v==variant,(object,v,variant)
        assert shade==(128 if on else 48),(object,variant,on,shade)
        assert bool(read(0x80096CD0)&(1<<object))==on
        return dict(object=object,variant=variant,on=on,shade=shade,pool=hex(poolmask()))
    V.boot(speed=2);V.options();V.rivals()
    if not read(0x8004F687,1)&16:
        V.options_row(1);V.tap('Cross',.6);V.tap('Up',.2);V.tap('Cross',.6)
    assert read(0x8004F687,1)&16
    drv.pool();reports=[]
    for object in (0,1):
        V.choose(object);initial=poolmask();base=1<<object;port=1<<(24+object)
        if not poolmask()&base:V.tap('Cross',.3)
        reports.append(appearance(object,0,True))
        V.tap('R1',.4)
        if poolmask()&port:V.tap('Cross',.3)
        reports.append(appearance(object,2,False));shot('pool_'+str(object)+'_port_off',OUT)
        V.tap('L1',.4);reports.append(appearance(object,0,True))
        V.tap('R1',.4);reports.append(appearance(object,2,False))
        old=poolmask();V.tap('Cross',.4);assert poolmask()==old^port
        reports.append(appearance(object,2,True));shot('pool_'+str(object)+'_port_on',OUT)
        V.tap('L1',.4);old=poolmask();V.tap('Cross',.4);assert poolmask()==old^base
        reports.append(appearance(object,0,False))
        V.tap('R1',.4);reports.append(appearance(object,2,True))
        # Restore original RAM preferences by the same native controls.
        if not initial&port:V.tap('Cross',.3)
        V.tap('L1',.3)
        if initial&base:V.tap('Cross',.3)
        assert poolmask()==initial,(poolmask(),initial)
        print('PASS native pool variant shade and independent toggles:',object,flush=True)
    call('pause');(OUT/'pool.json').write_text(json.dumps(reports,indent=1)+'\n')
elif mode=='routes':
    V.boot(speed=2);V.one_player();time.sleep(2);shot('css_final',OUT)
    V.choose(7);V.tap('Cross',.5);V.tap('Cross',1.5);V.wait(V.STATE,15,60)
    end=time.monotonic()+60
    while time.monotonic()<end:
        if read(0x8005E7BC)==3 and read(0x8005FC06,1):break
        time.sleep(.1)
    else:raise AssertionError('campaign did not start')
    call('pause');campaign=snapshot();shot('ordinary_campaign',OUT)
    V.boot(speed=2);V.debug_stage(14,obj=7,p1_cpu=90,p2_cpu=90)
    V.wait(V.STATE,15,60);call('set_speed',speed=8)
    end=time.monotonic()+60
    while time.monotonic()<end:
        if read(0x8005E7BC)==3:break
        time.sleep(.02)
    else:raise AssertionError('Debug stage did not start')
    call('pause');call('set_speed',speed=1);debug=snapshot();shot('debug_frida',OUT)
    assert all(s['clip']==0 for s in debug['sides']),debug
    (OUT/'routes.json').write_text(json.dumps(dict(campaign=campaign,debug=debug),indent=1)+'\n')
    print('PASS ordinary campaign and Debug Frida loading',flush=True)
else:raise ValueError(mode)
assert hashlib.sha256(CARD.read_bytes()).hexdigest()==before,'card changed'
assert Path(call('get_disc_info')['media_path'])==drv.CUE
(OUT/(mode+'_receipt.json')).write_text(json.dumps(dict(disc_sha256=receipt['BAG2CE_USA.bin'],
    cue=str(drv.CUE),endpoint=drv.URL,memory_card_unchanged=True),indent=2)+'\n')
