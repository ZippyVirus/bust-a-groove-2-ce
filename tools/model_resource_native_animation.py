"""Compare every unique actor/Fever clip's first, middle and last frames to retail CPU decoding."""
import json,struct,time,hashlib,sys
from pathlib import Path
from duckstation_http import NativeMCP
from model_resource_native_loader import pack,li,jal,obj
import bag2gltf as G
root=Path(sys.argv[1]);out=Path(sys.argv[2]);out.mkdir(parents=True,exist_ok=True)
families=[];seen=set()
for region in ['USA','JPN']:
    rows=[];G.inv.walk((root/'extracted'/region/'BUST2.BIN').read_bytes(),'',rows)
    for p,k,s,b in rows:
        if not k.startswith('raw:')or not p.endswith(('/0','/1')):continue
        try:
            clips,end=G.AN.clip_list(b)
            if end+4!=len(b):continue
            valid=[(i,c,G.AN.decode_clip(c))for i,c in enumerate(clips)if len(c)>=8]
            if not valid:continue
        except Exception:continue
        items=[]
        for i,c,d in valid:
            h=hashlib.sha256(c).hexdigest()
            if h not in seen:seen.add(h);items.append((i,c,d,h))
        if items:families.append((region,p,items))
start=0x80070000;table=0x80071000;raw=0x80090000;state=0x80140000;output=0x80150000
words=li(16,table)+[(35<<26)|(16<<21)|(17<<16)|0xfffc,0] # count is data, avoiding stale translated instruction blocks
loop=len(words);words +=li(4,state)+[(43<<26)|(4<<21),(35<<26)|(16<<21)|(6<<16),(35<<26)|(16<<21)|(7<<16)|4,(5<<11)|0x21,jal(0x800126b8),0,(35<<26)|(16<<21)|(8<<16)|8]+li(9,state+0x3ec)+[(9<<26)|(10<<16)|62]
cp=len(words);words +=[(35<<26)|(9<<21)|(11<<16),(9<<26)|(9<<21)|(9<<16)|4,(43<<26)|(8<<21)|(11<<16),(9<<26)|(8<<21)|(8<<16)|4,(9<<26)|(10<<21)|(10<<16)|0xffff]
br=len(words);words +=[(5<<26)|(10<<21)|((cp-br-1)&65535),0,(9<<26)|(16<<21)|(16<<16)|12,(9<<26)|(17<<21)|(17<<16)|0xffff]
br=len(words);words +=[(5<<26)|(17<<21)|((loop-br-1)&65535),0];stop=start+4*len(words);words +=[(2<<26)|((stop>>2)&0x3ffffff),0]
checks=[]
with NativeMCP('http://127.0.0.1:2391/mcp',timeout=30)as c:
    def call(n,a=None):return obj(c.call(n,a))
    st=c.call('get_status')
    if 'running' in str(st)and'not running'not in str(st)or'paused'in str(st):call('shutdown_system',{'save_resume_state':False})
    call('boot_game',{'path':str(root/'roms/Bust A Groove 2 (USA).cue'),'fast_boot':True,'start_paused':True,'force_software':True})
    call('breakpoint',{'action':'add','type':'execute','address':'0x80022290'});call('set_speed',{'speed':8.0});call('continue')
    for i in range(55):
        time.sleep(1)
        if call('get_status')['state']=='paused':break
    assert call('read_registers')['pc']=='0x80022290'
    call('breakpoint',{'action':'remove','type':'execute','address':'0x80022290'});call('breakpoint',{'action':'add','type':'execute','address':hex(stop)})
    call('write_register',{'name':'COP0_SR','value':'0x40000000'})
    for region,path,items in families:
        data=bytearray();requests=[];expected=[]
        for ci,b,d,h in items:
            while len(data)%4:data.append(0)
            addr=raw+len(data);data.extend(b)
            for frame in sorted({0,d['frames']//2,d['frames']-1}):
                requests.extend([addr,frame,output+len(expected)*248]);expected.append((ci,d,h,frame))
        assert len(data)<0x90000 and len(expected)*248<0xa0000
        code=list(words)
        header=bytearray(2048);header[:8]=b'PS-X EXE';struct.pack_into('<5I',header,0x10,start,0,start,2048,0);struct.pack_into('<I',header,0x30,0x801ff000)
        harness=out/'animation_harness.exe';harness.write_bytes(header+pack(code)+bytes(2048-4*len(code)))
        call('write_memory',{'address':hex(raw),'data':data.hex()});call('write_memory',{'address':hex(table-4),'data':pack([len(expected)]+requests).hex()});call('write_memory',{'address':hex(state),'data':bytes(0x500).hex()})
        call('inject_executable',{'path':str(harness),'set_pc':True});call('continue')
        for i in range(200):
            if call('get_status')['state']=='paused':break
            time.sleep(.01)
        assert call('read_registers')['pc'].lower()==hex(stop)
        f=out/'animation_output.tmp';call('read_memory',{'address':hex(output),'size':len(expected)*248,'path':str(f)});native=f.read_bytes();errors=[]
        for j,(ci,d,h,frame)in enumerate(expected):
            key=(d['frames']-2)//d['step']+1 if frame==d['frames']-1 and d['step']>1 else frame//d['step']
            for tr,vals in d['tracks'].items():
                got=list(struct.unpack_from('<3h',native,j*248+(tr+1)*8))
                if got!=vals[key]:errors.append({'clip':ci,'frame':frame,'track':tr,'expected':vals[key],'actual':got})
        checks.append({'region':region,'source':path,'unique_clips':len(items),'frame_samples':len(expected),'errors':errors})
        (out/'native_animation_checks.json').write_text(json.dumps({'method':'Synthetic untouched USA CPU decoder; both regions input data; first/middle/last source frames','checks':checks},indent=2));print(region,path,len(items),'clips',len(errors),'errors',flush=True)
    call('breakpoint',{'action':'remove','type':'execute','address':hex(stop)});call('shutdown_system',{'save_resume_state':False})
print('CLIPS',sum(x['unique_clips']for x in checks),'ERRORS',sum(len(x['errors'])for x in checks))
