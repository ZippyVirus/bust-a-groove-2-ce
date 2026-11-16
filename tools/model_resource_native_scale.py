"""Execute retail mesh-matrix scaling for every distinct exported scale profile."""
import argparse,json,struct,time,hashlib
from pathlib import Path
import numpy as np
import bag2gltf as G
from model_resource_pose import hand_place
from model_resource_native_loader import pack,li,jal,obj
from duckstation_http import NativeMCP

def main():
    ap=argparse.ArgumentParser();ap.add_argument('root',type=Path);ap.add_argument('out',type=Path);args=ap.parse_args();G.hand_place=hand_place
    manifest=json.loads((args.out/'export_manifest.json').read_text());host=json.loads((Path(__file__).parent/'bag2_host_handtable.json').read_text());tables={};profiles={}
    for rec in manifest['models']:
        reg=rec['region'];bd=rec['texture_binding']
        if reg not in tables:
            rows=[];G.inv.walk((args.root/'extracted'/reg/'BUST2.BIN').read_bytes(),'',rows);tables[reg]={p:b for p,k,s,b in rows}
        hands=None
        if rec['source_model'].endswith('/0'):
            if bd['role']in('character','ending_actor'):hands=G.HT[rec['file'].split('_')[1]]
            elif bd['role']=='host':hands=host[str(bd['winner'])]
        nodes,world,local,tris,missing,parents=G.build(tables[reg][rec['source_model']],25000,hands)
        reference=1024 if bd['role']=='stage'else 128
        for i,nd in enumerate(nodes):
            if nd['type']!=1:continue
            scale=tuple(round(x*reference)for x in local[i][4]);profiles.setdefault(scale,{'scale':scale,'references':[]})['references'].append({'region':reg,'model':rec['source_model'],'node':i,'reference_global_scale':reference,'normalized_mesh_scale':local[i][4].tolist()})
    dest=args.out/'evidence/mesh_scale';dest.mkdir(parents=True,exist_ok=True);items=list(profiles.values());rotation=np.array([[4074,-298,301],[311,4082,-164],[-288,185,4081]],dtype=np.int16)
    # Fixed non-diagonal matrix makes row/column scaling errors observable.
    data=bytearray()
    for p in items:data.extend(struct.pack('<9hH3i4i',*rotation.flatten(),0,0,0,0,*p['scale'],0))
    start=0x80070000;request=0x80071000;array=0x80150000
    words=li(16,array)+li(8,request)+[(35<<26)|(8<<21)|(17<<16),0];loop=len(words)
    words +=[(16<<21)|(4<<11)|0x21,(9<<26)|(16<<21)|(5<<16)|32,jal(0x8001337c),0,(9<<26)|(16<<21)|(16<<16)|48,(9<<26)|(17<<21)|(17<<16)|0xffff];br=len(words);words +=[(5<<26)|(17<<21)|((loop-br-1)&65535),0];stop=start+4*len(words);words +=[(2<<26)|((stop>>2)&0x3ffffff),0]
    header=bytearray(2048);header[:8]=b'PS-X EXE';struct.pack_into('<5I',header,0x10,start,0,start,2048,0);struct.pack_into('<I',header,0x30,0x801ff000);harness=dest/'scale_harness.exe';harness.write_bytes(header+pack(words)+bytes(2048-4*len(words)))
    with NativeMCP('http://127.0.0.1:2391/mcp',timeout=30)as c:
        def call(n,a=None):return obj(c.call(n,a))
        st=c.call('get_status')
        if 'running'in str(st)and'not running'not in str(st)or'paused'in str(st):call('shutdown_system',{'save_resume_state':False})
        call('boot_game',{'path':str(args.root/'roms/Bust A Groove 2 (USA).cue'),'fast_boot':True,'start_paused':True,'force_software':True});call('breakpoint',{'action':'add','type':'execute','address':'0x80022290'});call('set_speed',{'speed':8.0});call('continue')
        for i in range(55):
            time.sleep(1)
            if call('get_status')['state']=='paused':break
        assert call('read_registers')['pc'].lower()=='0x80022290';exe=(args.root/'extracted/USA/SLUS_011.59').read_bytes();routine=bytes.fromhex(call('read_memory',{'address':'0x8001337c','size':180})['data']);assert routine==exe[0x800+0x337c:0x800+0x337c+180]
        call('breakpoint',{'action':'remove','type':'execute','address':'0x80022290'});call('breakpoint',{'action':'add','type':'execute','address':hex(stop)});call('write_register',{'name':'COP0_SR','value':'0x40000000'});call('write_memory',{'address':hex(array),'data':data.hex()});call('write_memory',{'address':hex(request),'data':pack([len(items)]).hex()});call('inject_executable',{'path':str(harness),'set_pc':True});call('continue')
        for i in range(100):
            if call('get_status')['state']=='paused':break
            time.sleep(.01)
        assert call('read_registers')['pc'].lower()==hex(stop);native=dest/'scaled_matrices.bin';call('read_memory',{'address':hex(array),'size':len(data),'path':str(native)});call('breakpoint',{'action':'remove','type':'execute','address':hex(stop)});call('shutdown_system',{'save_resume_state':False})
    actual=native.read_bytes();errors=[]
    for i,p in enumerate(items):
        expected=((rotation.astype(np.int64)*np.array(p['scale'],np.int64))>>12).astype(np.int16);got=np.array(struct.unpack_from('<9h',actual,i*48)).reshape(3,3);p['native_matrix']=got.tolist();p['exact_fixed_point_match']=bool(np.array_equal(got,expected))
        if not p['exact_fixed_point_match']:errors.append(i)
    report={'method':'Untouched USA 8001337C/GTE execution; all distinct scale profiles of exported type-1 meshes, using reference global scales 128 (actors/props) or 1024 (stages). Synthetic matrix operation, not natural effect-scale coverage.','routine_sha256':hashlib.sha256(routine).hexdigest(),'profiles':len(items),'mesh_references':sum(len(p['references'])for p in items),'errors':errors,'checks':items,'limitation':'Interchange geometry bakes normalized real-valued accumulated scales; native fixed-point rounding and contextual object scale remain renderer-dependent.'};(dest/'native_checks.json').write_text(json.dumps(report,indent=2));print('Scale profiles',len(items),'mesh references',report['mesh_references'],'errors',errors);assert not errors

if __name__=='__main__':main()
