"""Cold-boot the current candidate and verify timing in ordinary 1P campaign.
Only genuine controller inputs, plus the centralized display setting for a
FULL-mode check. Does not set game mode, scores, beat state, or debug routing.
"""
import hashlib,json,runpy,sys,time
from pathlib import Path
sys.path.insert(0,'tools')
from mcp_client import NativeMCP
from bag2icons import child
import timing_display as T
OUT=Path(__file__).resolve().parent
I=json.loads(T.RECEIPT.read_text());S=I['symbols']
with NativeMCP('http://127.0.0.1:2349/mcp') as c:
    def call(n,**a):
        r=c.call(n,a)
        if r.get('isError'):raise RuntimeError(r)
        return json.loads(r['content'][0]['text'])
    def read(a,n=4):return bytes.fromhex(call('read_memory',address=hex(a),size=n)['data'])
    def val(a,n=4):return int.from_bytes(read(a,n),'little')
    def frames(n):
        for _ in range(n):call('frame_step')
    def press(b,rest=35):
        call('press_button',button=b);frames(6)
        call('release_button',button=b);frames(rest)
    def wait_state(state,timeout=30):
        end=time.monotonic()+timeout
        while val(0x8005FC54)!=state:
            if time.monotonic()>end:raise RuntimeError(('state timeout',state,val(0x8005FC54)))
            time.sleep(.1)
    for bp in (0x8009A38C,0x8009C5F4):
        r=c.call('breakpoint',dict(action='remove',type='execute',address=hex(bp)))
        if r.get('isError') and r['content'][0]['text']!='Breakpoint not found':raise RuntimeError(r)
    for button in ('Cross','Circle','Square','Triangle','Up','Down','Left','Right','Start','Select','L1','R1','L2','R2'):call('release_button',slot=0,button=button)
    if call('get_status')['state']!='shutdown':call('shutdown_system',save_resume_state=False)
    call('boot_game',path=str(Path('BAG2_build/timing_fade_test/BAG2CE_USA.cue').resolve()),fast_boot=True)
    end=time.monotonic()+30
    while val(0x8005FC54)!=6:
        if time.monotonic()>end:raise RuntimeError('Title timeout')
        call('press_button',button='Start',duration_frames=6);time.sleep(.5)
    end=time.monotonic()+30
    while val(0x8005FC54)!=7:
        if time.monotonic()>end:raise RuntimeError('Mode menu timeout')
        call('press_button',button='Start',duration_frames=6);time.sleep(.3)
    call('set_speed',speed=2)
    call('pause');frames(100)
    # The cold-boot title cursor is on 1 PLAYER GAME. Do not enter Practice.
    press('Cross');call('continue');wait_state(13);call('pause');frames(100)
    assert val(0x8005FB44,2)==1, 'Expected ordinary single-player selection'
    press('Cross');press('Cross');call('continue');wait_state(15)
    expected=bytes.fromhex(I['regions']['800946D8'])[:8]
    assert read(0x800946D8,8)==expected
    assert val(0x8005FB44,2)==1
    # Debug request marker stays zero throughout ordinary campaign loading.
    assert val(0x8002ED48,1)==0, 'A debug match was requested'
    call('pause')
    call('take_screenshot',path=str(OUT/'single_player_loading.png'))
    run=runpy.run_path(str(OUT/'trace_play.py'))['run']
    run('filtered',0,[('early',-9),('late',9),('yellow_early',0),('yellow_late',4),('just',2)],client=c)
    call('write_memory',address=hex(S['CE_TimingMode']),data='02')
    run('filtered_full',0,[('just_with_pink',2)],client=c)
    call('write_memory',address=hex(S['CE_TimingMode']),data='01')
    call('write_memory',address=hex(S['CE_PracticeTimingMode']),data='02')
    runpy.run_path(str(OUT/'cpu_watch.py'))['run'](c)
    frames(30)
    build=json.loads(Path('BAG2_build/timing_fade_test/BUILD.json').read_text())
    body=child(Path('BAG2_build/timing_fade_test/files/BUST2.BIN').read_bytes(),4)[12:]
    mutable=set(range(S['CE_TimingState'],S['CE_TimingState']+40))|{S['CE_TimingMode'],S['CE_PracticeTimingMode']}
    checked=0
    for a,h in I['regions'].items():
        a=int(a,16);n=len(bytes.fromhex(h));live=read(a,n);want=body[a-0x8008F6C0:a-0x8008F6C0+n]
        for j,(x,y) in enumerate(zip(live,want)):
            if a+j not in mutable:
                assert x==y,(hex(a+j),x,y);checked+=1
    digest=hashlib.sha256(Path('BAG2_build/timing_fade_test/BAG2CE_USA.bin').read_bytes()).hexdigest()
    assert digest==build['BAG2CE_USA.bin']
    assert build['timing_display']['elf_sha256']==I['elf_sha256']
    result=dict(bin_sha256=digest,elf_sha256=I['elf_sha256'],game_type=val(0x8005FB44,2),
        debug_request=val(0x8002ED48,1),verified_runtime_bytes=checked,
        settings=dict(normal=val(S['CE_TimingMode'],1),practice=val(S['CE_PracticeTimingMode'],1)),
        card=call('get_memory_card_info',slot=0),disc=call('get_disc_info'),receipt=T.verify_import())
    (OUT/'filtered_final.json').write_text(json.dumps(result,indent=2)+'\n')
    call('take_screenshot',path=str(OUT/'filtered_final.png'))
    call('set_speed',speed=1)
    print('FINAL',result,flush=True)
    call('continue')
