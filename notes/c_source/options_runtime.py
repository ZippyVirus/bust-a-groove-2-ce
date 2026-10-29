"""Sequential native cold-boot checks of compiled Options code. No RAM writes."""
import hashlib
import json
from pathlib import Path
import sys
import time
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools'))
from native_retry import RetryingNativeMCP

evidence = {'save_states_loaded':False,'ram_writes':False,'checks':[]}
out = ROOT/'notes/c_source/options_runtime.json'
with RetryingNativeMCP() as client:
    def call(name,**args):
        response=client.call(name,args)
        if response.get('isError'): raise RuntimeError(response)
        return json.loads(response['content'][0]['text'])
    def read(address,size):
        return bytes.fromhex(call('read_memory',address=hex(address),size=size)['data'])
    def num(address,size=4): return int.from_bytes(read(address,size),'little')
    def tap(button,wait=.3):
        call('press_button',button=button,slot=0,duration_frames=6);time.sleep(wait)
    def state(expected):
        for _ in range(70):
            if num(0x8005E7B4)==expected:return
            time.sleep(.1)
        raise RuntimeError('State did not reach '+str(expected))
    def bp(action,address):call('breakpoint',action=action,address=hex(address),type='execute')
    def paused():
        for _ in range(100):
            result=call('wait_for_pause')
            if result['status']=='paused':return result
            time.sleep(.05)
        raise RuntimeError('Breakpoint timeout')
    def probe(address,expected_v0=None):
        result=paused()
        assert int(result['pc'],16)==address,result
        before=call('read_registers',group='gpr')
        bp('remove',address)
        call('step_out');paused();call('step_into');call('step_into')
        after=call('read_registers',group='gpr')
        assert int(after['pc'],16)==int(before['ra'],16),(before,after)
        for register in ['sp','gp','fp',*['s'+str(i) for i in range(8)]]:
            assert before[register]==after[register],register
        if expected_v0 is not None:assert int(after['v0'],16)==expected_v0
        evidence['checks'].append({'address':hex(address),'entry':before,'return':after,'abi_pass':True})
        return after
    try:
        card=ROOT/'BAG2_build/memorycards/BAG2CE.mcd'
        evidence['card_before']=hashlib.sha256(card.read_bytes()).hexdigest()
        if call('get_status')['state']!='shutdown':call('shutdown_system',save_resume_state=False)
        call('boot_game',path=str(ROOT/'BAG2_build/candidate/BAG2CE_USA.cue'),fast_boot=True)
        for _ in range(30):
            if num(0x8005E7B4)==7:break
            tap('Start',.7)
        state(7);time.sleep(1);tap('Up');tap('Cross',1.5);state(21);time.sleep(.6)
        call('pause')
        build=json.loads((ROOT/'BAG2_build/candidate/BUILD.json').read_text())
        evidence['build_bin']=build.get('artifacts',{})
        for name,region in build['c_source']['functions']['regions'].items():
            if region['component']!='Title and Options':continue
            assert read(int(region['address'],16),len(bytes.fromhex(region['bytes'])))==bytes.fromhex(region['bytes']),name
        evidence['all_four_options_code_regions_match_disc']=True
        vibration=num(0x8004F666,1);tweaks=num(0x8004F687,1)
        evidence['original_settings']={'vibration':vibration,'tweaks':tweaks}
        # Actual native VIBRATION popup reaches the compiled opening routine.
        bp('add',0x800951E8);call('continue');tap('Down');tap('Down');tap('Cross')
        probe(0x800951E8)
        call('continue');time.sleep(.6);call('pause')
        evidence['vibration_popup']={'state':num(0x80191AB9,1),'w':num(0x80191AC4),'h':num(0x80191AC8)}
        assert evidence['vibration_popup']=={'state':2,'w':42,'h':10}
        call('continue');tap('Cross');assert num(0x8004F666,1)==vibration
        # TWEAKS > SOUNDTRACK popup, cancel without changing saved preferences.
        tap('Down');tap('Cross');tap('Cross');tap('Cross')
        call('pause')
        sys.path.insert(0,str(ROOT/'tools'));import build_debug_menu
        assembler,_=build_debug_menu.generate();private=assembler.labels['state']
        evidence['soundtrack_popup']=read(private,4).hex()
        assert read(private,2)==bytes([2,1])
        call('take_screenshot',path=str(ROOT/'notes/c_source/options_soundtrack.png'))
        call('continue');tap('Triangle')
        evidence['back_steps']=[]
        for _ in range(5):
            evidence['back_steps'].append({'private':read(private,4).hex(),'row':num(0x80191AD5,1),'submenu':num(0x80191AB8,1)})
            if num(private,1)==0:break
            tap('Triangle',.5)
        assert num(private,1)==0 and num(0x80191AB8,1)==0,evidence['back_steps']
        assert num(0x8004F687,1)==tweaks
        # DEBUG Stage Select performs the native transition before loading select.
        for _ in range(6):
            if num(0x80191AD5,1)==4:break
            tap('Down',.5)
        assert num(0x80191AD5,1)==4
        tap('Cross',.5)
        assert num(private,1)==3 and num(0x80191AD5,1)==0
        bp('add',0x8009636C);tap('Cross');probe(0x8009636C)
        assert num(0x80191BE4)==1 and num(0x80191BE8)==1
        bp('add',0x80096254);call('continue');paused()
        old=num(0x80191BEC);probe(0x80096254,1)
        assert num(0x80191BEC)==old+5
        bp('add',0x8009638C);call('continue');probe(0x8009638C,0)
        # Frame-by-frame observe the peak and subsequent route; no injected state.
        peak=False
        for _ in range(45):
            call('frame_step')
            if num(0x8005E7B4)!=21:break
            if num(0x80191BE8) and num(0x80191BEC)>=252:peak=True
        evidence['transition_peak_observed']=peak
        call('continue');state(13);call('pause')
        evidence['debug_route_game_type']=num(0x8005E6A4,2)
        assert evidence['debug_route_game_type']==3
        evidence['card_after']=hashlib.sha256(card.read_bytes()).hexdigest()
        assert evidence['card_after']==evidence['card_before']
        evidence['status']=call('get_status',detail='full')
        evidence['pass']=True
        print('PASS: four C function ABIs, popup growth, soundtrack cancel, Debug transition, persistent card')
    except Exception as error:
        evidence['pass']=False;evidence['error']=repr(error)
        raise
    finally:
        for address in [0x800951E8,0x8009636C,0x80096254,0x8009638C]:
            try:bp('remove',address)
            except Exception:pass
        out.write_text(json.dumps(evidence,indent=2)+'\n')
