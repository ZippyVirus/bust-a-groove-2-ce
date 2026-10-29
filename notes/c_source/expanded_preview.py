"""Cold-boot Debug Practice; verify full C preview ABI and pixel/CLUT uploads."""
import hashlib
import json
from pathlib import Path
import struct
import sys
import time
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools'))
from native_retry import RetryingNativeMCP as NativeMCP

evidence={'cold_boot':True,'ram_or_code_injected':False,'previews':[]}
with NativeMCP() as c:
    def call(n,**a):
        r=c.call(n,a)
        if r.get('isError'):raise RuntimeError(r)
        return json.loads(r['content'][0]['text'])
    def read(a,n):return bytes.fromhex(call('read_memory',address=hex(a),size=n)['data'])
    def integer(a,n=4):return int.from_bytes(read(a,n),'little')
    def tap(b,wait=.4):
        call('press_button',button=b,duration_frames=6);time.sleep(wait)
    def wait_state(state):
        for _ in range(100):
            if integer(0x8005e7b4)==state:return
            time.sleep(.1)
        raise RuntimeError(('expected state',state,'actual',integer(0x8005e7b4)))
    def bp(action):call('breakpoint',action=action,type='execute',address='0x800A2200')
    def verify_preview():
        for _ in range(100):
            p=call('wait_for_pause')
            if p['status']=='paused':break
            time.sleep(.05)
        else:raise RuntimeError('Compiled preview entry not reached')
        regs=call('read_registers',group='gpr')
        if int(regs['pc'],16)!=0x800a2200:raise RuntimeError('Unexpected breakpoint')
        st=int(regs['a0'],16);stage=integer(st+29,1)
        pixel_rect=struct.unpack('<4h',read(0x80096518,8))
        clut_rect=struct.unpack('<4h',read(0x80096510,8))
        pixels=0x800a9220 if stage==13 else integer(0x800964f0+stage*48+28)
        clut=0x800a9014 if stage==13 else integer(0x800964f0+stage*48+24)
        sample={'stage':stage,'entry':regs,'pixel_source':hex(pixels),'clut_source':hex(clut),
                'pixel_rect':pixel_rect,'clut_rect':clut_rect}
        source=[read(pixels,pixel_rect[2]*pixel_rect[3]*2),read(clut,clut_rect[2]*clut_rect[3]*2)]
        bp('remove');call('step_out')
        for _ in range(100):
            p=call('wait_for_pause')
            if p['status']=='paused':break
            time.sleep(.05)
        else:raise RuntimeError('Preview did not reach return')
        call('step_into');call('step_into')
        returned=call('read_registers',group='gpr');sample['returned']=returned
        if int(returned['pc'],16)!=int(regs['ra'],16) or int(returned['v0'],16)!=1:
            raise RuntimeError('Preview return ABI failed')
        for r in ['sp','gp','fp',*['s'+str(i) for i in range(8)]]:
            if returned[r]!=regs[r]:raise RuntimeError('Callee-saved register changed: '+r)
        # Let queued GPU uploads complete, then compare actual VRAM word bytes.
        call('continue');time.sleep(.3);call('pause')
        for label,rect,expected in zip(['pixels','clut'],[pixel_rect,clut_rect],source):
            result=call('read_vram_region',x=rect[0],y=rect[1],width=rect[2],height=rect[3],format='raw')
            actual=Path(result['output_path']).read_bytes()
            sample[label]={'source_sha256':hashlib.sha256(expected).hexdigest(),
                           'vram_sha256':hashlib.sha256(actual).hexdigest(),'matches':actual==expected}
            if actual!=expected:raise RuntimeError('VRAM upload mismatch: '+label)
        evidence['previews'].append(sample)
        call('take_screenshot',path=str(ROOT/f'notes/c_source/expanded_stage_{stage}.png'))
        return stage
    try:
        if call('get_status')['state']!='shutdown':call('shutdown_system',save_resume_state=False)
        call('boot_game',path=str(ROOT/'BAG2_build/candidate/BAG2CE_USA.cue'),fast_boot=True)
        for _ in range(25):
            if integer(0x8005e7b4)==7:break
            tap('Start',.7)
        wait_state(7);time.sleep(1)
        tap('Up');tap('Cross',1.5);wait_state(21)
        for _ in range(4):tap('Down')
        tap('Cross');tap('Cross',3);wait_state(13)
        evidence['game_type']=integer(0x8005e6a4,2)
        if evidence['game_type']!=3:raise RuntimeError('Not Debug Practice')
        call('pause')
        build=json.loads((ROOT/'BAG2_build/candidate/BUILD.json').read_text())
        evidence['build']=build
        for n,region in build['c_source']['functions']['regions'].items():
            if region['component']=='Title and Options':continue  # Not loaded in character select.
            expected=bytes.fromhex(region['bytes'])
            if read(int(region['address'],16),len(expected))!=expected:raise RuntimeError('Disc code mismatch: '+n)
        # Intercept the preview called by StageSelect_Open after confirmation.
        bp('add');call('continue');tap('Cross');tap('Cross',1)
        stage=verify_preview()
        for _ in range(20):
            if stage==13:break
            bp('add');call('continue');tap('Left',.3)
            stage=verify_preview()
        if stage!=13:raise RuntimeError('Did not reach Frida preview')
        if not any(p['stage']!=13 for p in evidence['previews']):raise RuntimeError('Retail branch not covered')
        evidence['pass']=True
        evidence['card']=call('get_memory_card_info')
        evidence['status']=call('get_status',detail='full')
        print('PASS: Debug Practice retail and Frida preview ABI, VRAM pixels and CLUT:',[p['stage'] for p in evidence['previews']])
    finally:
        try:bp('remove')
        except Exception:pass
        (ROOT/'notes/c_source/expanded_preview.json').write_text(json.dumps(evidence,indent=2)+'\n')
