"""Capture a natural Japanese retail model load on the isolated emulator."""
import json,struct,time
from pathlib import Path
from duckstation_http import NativeMCP
import bag2gltf as G
root=Path('C:/Bust a Groove 2 CE');out=root/'BAG2_build/model_resource_20261115/evidence/runtime'
def obj(r):
    if r.get('isError'):raise RuntimeError(r)
    return json.loads(next(x['text'] for x in r['content'] if x['type']=='text'))
log=[]
with NativeMCP('http://127.0.0.1:2391/mcp',timeout=30) as c:
    def call(n,a=None):
        r=c.call(n,a);log.append({'tool':n,'arguments':a,'result':r});(out/'jpn_calls.json').write_text(json.dumps(log,indent=2));return obj(r)
    call('shutdown_system',{'save_resume_state':False})
    call('boot_game',{'path':str(root/'roms/Bust A Move 2 - Dance Tengoku Mix (Japan).cue'),'fast_boot':True,'force_software':True,'start_paused':True})
    call('breakpoint',{'action':'add','type':'execute','address':'0x80022290'})
    # Japanese executable uses different code addresses. Find the retail USA node-loader instruction signature.
    usa=(root/'extracted/USA/SLUS_011.59').read_bytes();jpn=(root/'extracted/JPN/SLPM_862.19').read_bytes()
    signature=usa[0x800+0x12290+24:0x800+0x12290+64];positions=[];i=jpn.find(signature)
    while i>=0:positions.append(i);i=jpn.find(signature,i+1)
    if len(positions)!=1:raise RuntimeError(('Japanese loader signature not unique',positions))
    entry_offset=positions[0]-24
    assert jpn[entry_offset:entry_offset+4]==usa[0x800+0x12290:0x800+0x12290+4]
    assert sorted(struct.unpack_from('<5I',jpn,entry_offset))==sorted(struct.unpack_from('<5I',usa,0x800+0x12290))
    address=0x80010000+entry_offset-0x800
    call('breakpoint',{'action':'remove','type':'execute','address':'0x80022290'})
    call('breakpoint',{'action':'add','type':'execute','address':hex(address)})
    call('set_speed',{'speed':5.0})
    call('continue')
    for i in range(55):
        time.sleep(1)
        status=call('get_status',{'detail':'basic'})
        if status.get('state')=='paused':break
    call('pause');regs=call('read_registers');call('dump_ram',{'path':str(out/'jpn_model_loader.ram')})
    ram=(out/'jpn_model_loader.ram').read_bytes();a1=int(regs['a1'],16)&0x1fffff
    rows=[];G.inv.walk((root/'extracted/JPN/BUST2.BIN').read_bytes(),'',rows);matches=[]
    for p,k,s,b in rows:
        if not k.startswith('raw:') or len(b)<20:continue
        n=struct.unpack_from('<i',b)[0]
        if not 0<n<2048:continue
        start=a1-(4+16*n)
        if start>=0 and ram[start:start+len(b)]==b:matches.append({'model':p,'bytes':len(b),'ram_address':hex(start|0x80000000)})
    result={'status':status,'pc':regs['pc'],'loader_address':hex(address),'signature_matches':len(positions),'matches':matches}
    (out/'jpn_loaded_model_comparison.json').write_text(json.dumps(result,indent=2));print(json.dumps(result),flush=True)
    call('breakpoint',{'action':'remove','type':'execute','address':hex(address)});call('set_speed',{'speed':1.0});call('continue')
