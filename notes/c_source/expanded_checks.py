"""Validate all 24 grid cells/profiles through native input after a cold boot."""
import json
from pathlib import Path
import struct
import sys
import time
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools'))
from native_retry import RetryingNativeMCP as NativeMCP

evidence={'no_ram_writes':True,'samples':[]}
with NativeMCP() as c:
    def call(n,**a):
        r=c.call(n,a)
        if r.get('isError'):raise RuntimeError(r)
        return json.loads(r['content'][0]['text'])
    def read(a,n):return bytes.fromhex(call('read_memory',address=hex(a),size=n)['data'])
    def strings():
        return [read(a,n).split(b'\0')[0].decode('ascii') for a,n in
                [(0x80096f8c,8),*( (0x80096f94+i*8,8) for i in range(6)),(0x80096fc4,2),(0x80096fc6,2)]]
    def expected_profile(index,values):
        sex,age,hgt,wgt,b,w,hip=values
        def dec(v):return 'ddd' if v==-2 else '???' if v==-1 else str(v)
        weight=dec(wgt)
        if wgt>0:weight=str(wgt//10) + ('.'+str(wgt%10) if wgt%10 else '')
        return [['MALE','FEMALE'][sex] if sex in (0,1) else ' ',dec(age),dec(hgt),weight,
                dec(b),dec(w),dec(hip),'m' if index==11 else 'a','t' if index==11 else '' if index==15 else 'b']
    try:
        if int.from_bytes(read(0x8005e7b4,4),'little')!=13:raise RuntimeError('Need paused cold-boot roster')
        baseline=json.loads((ROOT/'notes/c_source/function_final_abi.json').read_text())
        group=read(0x80097000,684)
        evidence['grid_matches_prior_six_function_build']=group.hex()==baseline['roster']['group']
        if not evidence['grid_matches_prior_six_function_build']:raise RuntimeError('Grid changed from original initializer')
        evidence['cursor_records_match_prior_build']=read(0x80096efc,64).hex()==baseline['roster']['cursor']
        if not evidence['cursor_records_match_prior_build']:raise RuntimeError('Cursor initialization changed')
        evidence['xa_track']=int.from_bytes(read(0x8008a350,2),'little',signed=True)
        if evidence['xa_track']!=13:raise RuntimeError('Select music did not start track 13')
        screen=read(0x80096cbc,40)
        flags=list(read(0x8004f667,8))
        first=(0xfc07ff & ~0x40) | flags[0]<<6 | flags[1]<<11
        mask=first
        for k in range(2,8):mask|=flags[k]<<(10+k)
        expected=[(first&0x7ff)|0x1000,mask,mask]
        actual=list(struct.unpack_from('<3I',screen,12))
        evidence['unlock_masks']={'expected':expected,'actual':actual}
        if actual!=expected:raise RuntimeError('Unlock/stage masks differ')
        grid=list(struct.unpack('<28h',read(0x800a2800,56)))
        profile=list(struct.iter_unpack('<bbhhhhh',read(0x800a3000,288)))
        route=[(row,col) for row in range(6) for col in (range(4) if row%2==0 else range(3,-1,-1))]
        previous=(0,0)
        for row,col in route:
            if (row,col)!=previous:
                button='Down' if row!=previous[0] else 'Right' if col>previous[1] else 'Left'
                call('continue');call('press_button',button=button,duration_frames=6)
                time.sleep(.22);call('pause')
            index=read(0x80096f16,1)[0]
            wanted=grid[row*4+col]-1
            actual=strings();expected=expected_profile(wanted,profile[wanted])
            evidence['samples'].append(dict(cell=[row,col],index=index,expected_index=wanted,
                                           strings=actual,expected_strings=expected))
            if index!=wanted or actual!=expected:raise RuntimeError('Profile/navigation mismatch: '+str(evidence['samples'][-1]))
            if wanted==18:evidence['frida_screenshot']=call('take_screenshot',path=str(ROOT/'notes/c_source/expanded_frida.png'))
            previous=(row,col)
        evidence['all_24_profiles_pass']=True
        for _ in range(5):
            call('continue');call('press_button',button='Up',duration_frames=6)
            time.sleep(.22);call('pause')
        evidence['final_index']=read(0x80096f16,1)[0]
        if evidence['final_index']!=0 or strings()!=expected_profile(0,profile[0]):
            raise RuntimeError('Could not restore Heat after the traversal')
        evidence['card']=call('get_memory_card_info')
        evidence['status']=call('get_status',detail='full')
        print('PASS: grid/cursors identical, unlocks/music correct, all 24 navigated profiles match')
    finally:
        (ROOT/'notes/c_source/expanded_checks.json').write_text(json.dumps(evidence,indent=2)+'\n')
