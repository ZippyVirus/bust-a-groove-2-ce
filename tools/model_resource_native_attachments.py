"""Check baked prop matrices against untouched retail rotation/CompMatrix calls."""
import argparse,bisect,hashlib,json,struct,time
from pathlib import Path
import numpy as np
from duckstation_http import NativeMCP
from model_resource_native_loader import pack,li,jal,obj
from model_resource_attachments import read_accessor,qmatrix,SCALE,FPS

def main():
    ap=argparse.ArgumentParser();ap.add_argument('root',type=Path);ap.add_argument('out',type=Path);args=ap.parse_args()
    dest=args.out/'evidence/attachments';requests=json.loads((dest/'native_requests.json').read_text())
    start=0x80070000;table=0x80071000;raw=0x80090000;output=0x80150000
    words=li(16,raw)+li(17,output)+li(8,table)+[(35<<26)|(8<<21)|(18<<16),0]
    loop=len(words)
    words +=[(16<<21)|(4<<11)|0x21,(9<<26)|(16<<21)|(5<<16)|16,jal(0x8001eef8),0,
             (9<<26)|(16<<21)|(4<<16)|8,(9<<26)|(16<<21)|(5<<16)|48,jal(0x8001eef8),0,
             (9<<26)|(16<<21)|(4<<16)|16,(9<<26)|(16<<21)|(5<<16)|48,(17<<21)|(6<<11)|0x21,jal(0x8004572c),0,
             (9<<26)|(16<<21)|(16<<16)|80,(9<<26)|(17<<21)|(17<<16)|32,(9<<26)|(18<<21)|(18<<16)|0xffff]
    br=len(words);words +=[(5<<26)|(18<<21)|((loop-br-1)&65535),0];stop=start+len(words)*4;words +=[(2<<26)|((stop>>2)&0x3ffffff),0]
    header=bytearray(2048);header[:8]=b'PS-X EXE';struct.pack_into('<5I',header,0x10,start,0,start,2048,0);struct.pack_into('<I',header,0x30,0x801ff000)
    harness=dest/'attachment_harness.exe';harness.write_bytes(header+pack(words)+bytes(2048-4*len(words)))
    data=bytearray()
    for r in requests:
        data.extend(struct.pack('<4h4h',*r['angles'],0,*r['prop_angles'],0))
        for field in ['hand_translation_game_units','prop_translation_game_units']:
            data.extend(bytes(20)+struct.pack('<3i',*(round(x)for x in r[field])))
    assert len(data)<0x90000 and len(requests)*32<0x90000
    with NativeMCP('http://127.0.0.1:2391/mcp',timeout=30)as c:
        def call(n,a=None):return obj(c.call(n,a))
        st=c.call('get_status')
        if 'running'in str(st)and'not running'not in str(st)or'paused'in str(st):call('shutdown_system',{'save_resume_state':False})
        call('boot_game',{'path':str(args.root/'roms/Bust A Groove 2 (USA).cue'),'fast_boot':True,'start_paused':True,'force_software':True})
        call('breakpoint',{'action':'add','type':'execute','address':'0x80022290'});call('set_speed',{'speed':8.0});call('continue')
        for i in range(55):
            time.sleep(1)
            if call('get_status')['state']=='paused':break
        assert call('read_registers')['pc'].lower()=='0x80022290'
        exe=(args.root/'extracted/USA/SLUS_011.59').read_bytes();routines=[]
        for a,size in [(0x8001eef8,300),(0x8004572c,240)]:
            b=bytes.fromhex(call('read_memory',{'address':hex(a),'size':size})['data']);assert b==exe[a-0x80010000+2048:a-0x80010000+2048+size]
            routines.append({'address':hex(a),'size':size,'sha256':hashlib.sha256(b).hexdigest(),'retail_byte_match':True})
        call('breakpoint',{'action':'remove','type':'execute','address':'0x80022290'});call('breakpoint',{'action':'add','type':'execute','address':hex(stop)})
        call('write_register',{'name':'COP0_SR','value':'0x40000000'});call('write_memory',{'address':hex(raw),'data':data.hex()});call('write_memory',{'address':hex(table),'data':pack([len(requests)]).hex()})
        call('inject_executable',{'path':str(harness),'set_pc':True});call('continue')
        for i in range(100):
            if call('get_status')['state']=='paused':break
            time.sleep(.05)
        assert call('read_registers')['pc'].lower()==hex(stop)
        native=dest/'native_matrices.bin';call('read_memory',{'address':hex(output),'size':len(requests)*32,'path':str(native)})
        call('breakpoint',{'action':'remove','type':'execute','address':hex(stop)});call('shutdown_system',{'save_resume_state':False})
    b=native.read_bytes();files={};errors=[];results=[]
    for i,r in enumerate(requests):
        if r['file']not in files:
            p=Path(r['file']);g=json.loads(p.read_text());files[r['file']]=(g,p.with_suffix('.bin').read_bytes())
        g,gb=files[r['file']];a=next(a for a in g['animations']if a['name']==r['animation']);m=np.eye(4)
        for path in ['translation','rotation']:
            ch=next(ch for ch in a['channels']if ch['target']=={'node':r['prop'],'path':path});s=a['samplers'][ch['sampler']]
            times=read_accessor(g,gb,s['input'])[:,0];values=read_accessor(g,gb,s['output']);j=bisect.bisect_right(times,float(np.float32(r['frame']/FPS)))-1
            if path=='translation':m[:3,3]=values[j]
            else:m[:3,:3]=qmatrix(values[j])
        nr=np.array(struct.unpack_from('<9h',b,i*32),float).reshape(3,3)/4096;nt=np.array(struct.unpack_from('<3i',b,i*32+20),float)
        re=float(np.max(np.abs(m[:3,:3]-nr)));te=float(np.max(np.abs(m[:3,3]*SCALE-nt)))
        row={k:r[k]for k in ['model','animation','frame','prop','hand']};row.update(rotation_coefficient_error_max=re,translation_game_units_error_max=te)
        results.append(row)
        if re>4/4096 or te>5:errors.append(row)
    report={'method':'Synthetic native calls to unchanged retail angle-to-matrix and PsyQ CompMatrix; actual exported glTF channels sampled at every visible ordinary/Fever prop key',
            'routines':routines,'samples':len(results),'rotation_tolerance':4/4096,'translation_tolerance_game_units':5,'errors':errors,
            'max_rotation_coefficient_error':max(r['rotation_coefficient_error_max']for r in results),
            'max_translation_game_units_error':max(r['translation_game_units_error_max']for r in results),
            'limitation':'Floating-point glTF rotations approximate the integer GTE matrices; this does not verify natural event reachability or whole-world anchor motion','results':results}
    (dest/'native_checks.json').write_text(json.dumps(report,indent=2));print(json.dumps({k:v for k,v in report.items()if k!='results'},indent=2));assert not errors

if __name__=='__main__':main()
