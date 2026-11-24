import json,struct,sys
from pathlib import Path
from duckstation_http import NativeMCP
import bag2gltf as G
root=Path('C:/Bust a Groove 2 CE');out=root/'BAG2_build/model_resource_20261115/evidence/runtime'
def obj(r):return json.loads(next(x['text'] for x in r['content'] if x['type']=='text'))
log=[]
with NativeMCP('http://127.0.0.1:2391/mcp',timeout=30) as c:
    def call(n,a=None):
        r=c.call(n,a);log.append({'tool':n,'arguments':a,'result':r});return obj(r)
    status=call('get_status',{'detail':'full'});regs=call('read_registers')
    call('dump_ram',{'path':str(out/'model_loader.ram')})
    ram=(out/'model_loader.ram').read_bytes();a1=int(regs['a1'],16)&0x1fffff
    rows=[];G.inv.walk((root/'extracted/USA/BUST2.BIN').read_bytes(),'',rows)
    matches=[]
    for p,k,s,b in rows:
        if not k.startswith('raw:') or len(b)<20:continue
        n=struct.unpack_from('<i',b)[0]
        if not 0<n<2048:continue
        off=4+16*n;start=a1-off
        if start>=0 and ram[start:start+len(b)]==b:matches.append({'model':p,'bytes':len(b),'ram_address':hex(start|0x80000000)})
    print(json.dumps({'status':status,'pc':regs['pc'],'matches':matches}))
    (out/'loaded_model_comparison.json').write_text(json.dumps({'status':status,'pc':regs['pc'],'matches':matches,'comparison':'entire original model block, byte for byte before first Mesh_Fixup'},indent=2))
    call('breakpoint',{'action':'remove','type':'execute','address':'0x80022290'})
    call('continue')
    (out/'capture_calls.json').write_text(json.dumps(log,indent=2))
