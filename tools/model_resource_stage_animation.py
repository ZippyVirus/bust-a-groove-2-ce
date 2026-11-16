"""Export Comet/Strike stage skeletal clips using the retail slot-map routines.

Stage 80013430 uses local translation /4096, unlike actor roots' /128.
Thus the source root delta is half the decoded SVECTOR, added to the object's
stored placement. Source-frame/30 remains the standalone clip convention.
Procedural object motion and stage effects are not these skeletal clips.
"""
import argparse,hashlib,json,struct,time
from pathlib import Path
import numpy as np
import bag2gltf as G
from model_resource_native_loader import pack,li,jal,obj
from duckstation_http import NativeMCP

CONFIG={2:{'entry':233,'sub':8,'mapper':0x801e1e48,'mapper_size':48,'apply':0x801e1e78,'slots':{0:0,1:18,2:15,4:7,5:5,6:12}},
        1:{'entry':243,'sub':11,'mapper':0x801e35b4,'mapper_size':64,'apply':0x801e35f4,'slots':{0:0,1:2,2:3,3:12,4:4,5:5,6:6,7:7}}}
BASE=0x801db1b8

def find_slot_map(body,expected):
    words=struct.unpack_from('<'+'I'*(len(body)//4),body);hits=[]
    for i,w in enumerate(words):
        if w!=0xa0800000:continue # sb zero, 0(a0)
        begin=i
        while begin>0 and words[begin-2 if begin>1 else 0]!=0x03e00008:begin-=1
        end=i
        while end<len(words)and words[end]!=0x03e00008:end+=1
        if end+1>=len(words):continue
        regs={0:0,4:0x30000000};mapping={};valid=True
        for instruction in words[begin:end+2]:
            op=instruction>>26;rs=instruction>>21&31;rt=instruction>>16&31;imm=instruction&65535;simm=imm-65536 if imm&32768 else imm
            if op==9 and rs in regs:regs[rt]=(regs[rs]+simm)&0xffffffff
            elif op==0x28 and rs in regs and rt in regs:
                off=regs[rs]+simm-0x30000000
                if not 0<=off<30:valid=False;break
                mapping[off]=regs[rt]&255
            elif instruction in(0,0x03e00008):pass
            else:valid=False;break
        if valid and mapping==expected:hits.append((begin*4,body[begin*4:(end+2)*4]))
    assert len(hits)==1,('Cannot uniquely verify stage slot mapping',expected,len(hits))
    return hits[0]

def key_frames(d):
    frames=[];keys=[]
    for f in range(d['frames']):
        k=(d['frames']-2)//d['step']+1 if f==d['frames']-1 and d['step']>1 else f//d['step']
        if not keys or k!=keys[-1]:frames.append(f);keys.append(k)
    return frames,keys

def export(path,model,block,config):
    g=json.loads(path.read_text())
    if g.get('animations'):return len(g['animations'])
    bp=path.with_suffix('.bin');b=bytearray(bp.read_bytes());nodes,order,end=G.M.parse_model(model);clips,_=G.AN.clip_list(block);g['animations']=[]
    def add(values,typ):
        arr=np.array(values,dtype='<f4');b.extend(bytes(-len(b)%4));vi=len(g['bufferViews']);g['bufferViews'].append({'buffer':0,'byteOffset':len(b),'byteLength':arr.nbytes});b.extend(arr.tobytes());ai=len(g['accessors']);a={'bufferView':vi,'componentType':5126,'count':len(arr),'type':typ}
        if typ=='SCALAR':a.update(min=[float(arr.min())],max=[float(arr.max())])
        g['accessors'].append(a);return ai
    for ci,clip in enumerate(clips):
        d=G.AN.decode_clip(clip)
        if not d:continue
        frames,keys=key_frames(d);ti=add([f/30 for f in frames],'SCALAR');a={'name':f'stage_clip{ci:03d}','samplers':[],'channels':[],'extras':{'source_frames':d['frames'],'source_frame_step':d['step'],'event_record':G.EV.clip_events(clip),'timing':'source frames / 30, standalone convention'}}
        def channel(node,path,values,typ):
            ai=add(values,typ);si=len(a['samplers']);a['samplers'].append({'input':ti,'output':ai,'interpolation':'STEP'});a['channels'].append({'sampler':si,'target':{'node':node,'path':path}})
        root=order[0];placement=np.array(g['nodes'][root]['translation']);channel(root,'translation',[placement+np.array([v>>1 for v in d['tracks'][-1][k]])/25000 for k in keys],'VEC3')
        for slot,track in config['slots'].items():
            if track in d['tracks']:channel(order[slot],'rotation',[G.quat(G.rot_matrix(*d['tracks'][track][k]))for k in keys],'VEC4')
        g['animations'].append(a)
    g['buffers'][0]['byteLength']=len(b);path.write_text(json.dumps(g,separators=(',',':')));bp.write_bytes(b);return len(g['animations'])

def native(root,out,tables):
    dest=out/'evidence/stage_animation';dest.mkdir(parents=True,exist_ok=True);checks=[];start=0x80070000;request=0x80071000;raw=0x80090000;state=0x80140000;matrices=0x80150000;mapping=0x80073000
    # Function pointer and inputs are data; instruction stream stays fixed.
    words=li(8,request)+[(35<<26)|(8<<21)|(4<<16),(35<<26)|(8<<21)|(5<<16)|4,(35<<26)|(8<<21)|(6<<16)|8,(35<<26)|(8<<21)|(7<<16)|12,jal(0x800126b8),0]+li(4,state)+li(5,matrices)+li(6,mapping)+li(8,request)+[(35<<26)|(8<<21)|(25<<16)|16,0,(25<<21)|(31<<11)|9,0]
    stop=start+4*len(words);words +=[(2<<26)|((stop>>2)&0x3ffffff),0];header=bytearray(2048);header[:8]=b'PS-X EXE';struct.pack_into('<5I',header,0x10,start,0,start,2048,0);struct.pack_into('<I',header,0x30,0x801ff000);harness=dest/'stage_animation_harness.exe';harness.write_bytes(header+pack(words)+bytes(2048-4*len(words)))
    with NativeMCP('http://127.0.0.1:2391/mcp',timeout=30)as c:
        def call(n,a=None):return obj(c.call(n,a))
        st=c.call('get_status')
        if 'running'in str(st)and'not running'not in str(st)or'paused'in str(st):call('shutdown_system',{'save_resume_state':False})
        call('boot_game',{'path':str(root/'roms/Bust A Groove 2 (USA).cue'),'fast_boot':True,'start_paused':True,'force_software':True});call('breakpoint',{'action':'add','type':'execute','address':'0x80022290'});call('set_speed',{'speed':8.0});call('continue')
        for i in range(55):
            time.sleep(1)
            if call('get_status')['state']=='paused':break
        assert call('read_registers')['pc'].lower()=='0x80022290';call('breakpoint',{'action':'remove','type':'execute','address':'0x80022290'});call('breakpoint',{'action':'add','type':'execute','address':hex(stop)});call('write_register',{'name':'COP0_SR','value':'0x40000000'})
        for sid,cfg in CONFIG.items():
            body=tables['USA'][f"/{cfg['entry']}/0"][1][12:];call('write_memory',{'address':hex(BASE),'data':body.hex()});slots=bytearray([255]*30)
            for slot,tr in cfg['slots'].items():slots[slot]=tr
            call('write_memory',{'address':hex(mapping),'data':slots.hex()});seen=set()
            for region,R in tables.items():
                # Physical regional stage entry differs by 34 for this retail pair.
                entry=cfg['entry']if region=='USA'else cfg['entry']-34;block=R[f"/{entry}/{cfg['sub']+2}"][1];clips,_=G.AN.clip_list(block)
                for ci,clip in enumerate(clips):
                    h=hashlib.sha256(clip).hexdigest()
                    if h in seen:continue
                    seen.add(h);d=G.AN.decode_clip(clip)
                    for frame in sorted({0,d['frames']//2,d['frames']-1}):
                        call('write_memory',{'address':hex(raw),'data':clip.hex()});call('write_memory',{'address':hex(state),'data':bytes(0x500).hex()});call('write_memory',{'address':hex(matrices),'data':bytes(30*32).hex()});call('write_memory',{'address':hex(request),'data':pack([state,ci,raw,frame,cfg['apply']]).hex()});call('inject_executable',{'path':str(harness),'set_pc':True});call('continue')
                        for i in range(100):
                            if call('get_status')['state']=='paused':break
                            time.sleep(.01)
                        assert call('read_registers')['pc'].lower()==hex(stop);b=bytes.fromhex(call('read_memory',{'address':hex(matrices),'size':30*32})['data']);key=(d['frames']-2)//d['step']+1 if frame==d['frames']-1 and d['step']>1 else frame//d['step'];errors=[];worst=0
                        expected=[v>>1 for v in d['tracks'][-1][key]];assert list(struct.unpack_from('<3i',b,20))==expected
                        for slot,tr in cfg['slots'].items():
                            if tr not in d['tracks']:
                                assert b[slot*32:slot*32+18]==bytes(18),'Stage applier changed a matrix without a source track'
                                continue
                            actual=np.array(struct.unpack_from('<9h',b,slot*32),float).reshape(3,3)/4096;er=float(np.max(np.abs(actual-G.rot_matrix(*d['tracks'][tr][key]))));worst=max(worst,er)
                            if er>4/4096:errors.append({'slot':slot,'track':tr,'error':er})
                        checks.append({'stage':sid,'region':region,'clip':ci,'sha256':h,'frame':frame,'max_rotation_coefficient_error':worst,'root_translation_half_exact':True,'errors':errors})
                        print('stage',sid,region,'clip',ci,'frame',frame,'errors',len(errors),flush=True)
        call('breakpoint',{'action':'remove','type':'execute','address':hex(stop)});call('shutdown_system',{'save_resume_state':False})
    (dest/'native_checks.json').write_text(json.dumps({'method':'Untouched USA CPU decoder plus original stage-specific matrix appliers, both regional clip data; first/middle/final frames. Synthetic calls, not natural stage triggering.','checks':checks},indent=2));assert not any(x['errors']for x in checks)

def main():
    ap=argparse.ArgumentParser();ap.add_argument('root',type=Path);ap.add_argument('out',type=Path);ap.add_argument('--native',action='store_true');args=ap.parse_args();tables={}
    for region in ['USA','JPN']:
        rows=[];G.inv.walk((args.root/'extracted'/region/'BUST2.BIN').read_bytes(),'',rows);tables[region]={p:(k,b)for p,k,s,b in rows}
    # Both compilers write the same mapping, but instruction/register choices
    # differ by region. Decode the tiny constant-store leaf rather than
    # assuming byte identity.
    map_guards=[]
    for sid,cfg in CONFIG.items():
        for region in ['USA','JPN']:
            entry=cfg['entry']if region=='USA'else cfg['entry']-34;body=tables[region][f'/{entry}/0'][1][12:];offset,signature=find_slot_map(body,cfg['slots'])
            map_guards.append({'region':region,'stage':sid,'file':f'/{entry}/0','body_offset':offset,'sha256':hashlib.sha256(signature).hexdigest(),'bytes':signature.hex(),'slots':cfg['slots']})
    if args.native:native(args.root,args.out,tables)
    manifest=json.loads((args.out/'export_manifest.json').read_text());report=[]
    for rec in manifest['models']:
        bd=rec['texture_binding']
        if bd['role']!='stage'or bd['character']not in CONFIG:continue
        entry,sub=map(int,rec['source_model'].strip('/').split('/'));R=tables[rec['region']];path=args.out/'models'/rec['folder']/(rec['file']+'.gltf');count=export(path,R[rec['source_model']][1],R[f'/{entry}/{sub+2}'][1],CONFIG[bd['character']])
        if count:rec['animations']=count;rec['animation_note']='Retail stage skeletal mapping; object placement plus half-decoded root delta, source-frame/30 convention';report.append({'model':rec['source_model'],'region':rec['region'],'clips':count})
    (args.out/'export_manifest.json').write_text(json.dumps(manifest,indent=2));dest=args.out/'evidence/stage_animation';dest.mkdir(parents=True,exist_ok=True);(dest/'exports.json').write_text(json.dumps(report,indent=2));(dest/'slot_maps.json').write_text(json.dumps(map_guards,indent=2));print('Stage exports',report)

if __name__=='__main__':main()
