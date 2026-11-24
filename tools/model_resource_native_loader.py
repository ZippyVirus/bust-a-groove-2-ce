"""Run every unique retail model through the real MIPS loader in task-owned DuckStation.

Synthetic native CPU checks, separately labelled from natural scene coverage.
"""
import argparse,json,struct,time,hashlib
from pathlib import Path
from duckstation_http import NativeMCP
import bag2gltf as G

def pack(words):return struct.pack('<'+'I'*len(words),*words)
def li(reg,value):return [(15<<26)|(reg<<16)|(value>>16),(13<<26)|(reg<<21)|(reg<<16)|(value&65535)]
def jal(a):return (3<<26)|((a>>2)&0x3ffffff)
def obj(result):
    if result.get('isError'):raise RuntimeError(result)
    return json.loads(next(c['text']for c in result['content']if c['type']=='text'))

def main():
    ap=argparse.ArgumentParser();ap.add_argument('--root',type=Path,required=True);ap.add_argument('--out',type=Path,required=True);ap.add_argument('--region',default='USA');ap.add_argument('--limit',type=int,default=9999);args=ap.parse_args()
    args.out.mkdir(exist_ok=True,parents=True)
    region=args.region;exename='SLUS_011.59'if region=='USA'else'SLPM_862.19';disc='Bust A Groove 2 (USA).cue'if region=='USA'else'Bust A Move 2 - Dance Tengoku Mix (Japan).cue'
    exe=(args.root/'extracted'/region/exename).read_bytes();rows=[];G.inv.walk((args.root/'extracted'/region/'BUST2.BIN').read_bytes(),'',rows)
    inv=json.loads((args.out.parent/f'inventory_{region}.json').read_text());R={p:b for p,k,s,b in rows};unique={}
    for item in inv['models']:unique.setdefault(item['sha256'],item)
    loader=0x80022290 if region=='USA'else 0x80022518
    # Resolve linked-node initializer by a unique instruction body signature, excluding relocated branches.
    usa=(args.root/'extracted/USA/SLUS_011.59').read_bytes();sig=usa[0x800+0x12170+36:0x800+0x12170+56];pos=exe.find(sig);assert pos>=0 and exe.find(sig,pos+1)<0
    pos-=36 if region=='USA'else 20
    link=0x80010000+pos-0x800
    start=0x80070000;rawbase=0x80090000;nodesbase=0x80150000;resultbase=0x80070400
    words=li(4,rawbase)+li(5,nodesbase)+[jal(link),0]+li(16,nodesbase)
    loop=len(words)
    words += [(16<<21)|(4<<11)|0x21,(2<<21)|(5<<11)|0x21,(6<<11)|0x21,jal(loader),0,(35<<26)|(16<<21)|(16<<16)|0x9c,0]
    branch=len(words);words +=[(5<<26)|(16<<21)|((loop-branch-1)&65535),0]
    words+=li(8,resultbase)+[(43<<26)|(8<<21)|(2<<16)]
    stop=start+len(words)*4;words +=[(2<<26)|((stop>>2)&0x3ffffff),0]
    header=bytearray(2048);header[:8]=b'PS-X EXE';struct.pack_into('<5I',header,0x10,start,0,start,2048,0);struct.pack_into('<I',header,0x30,0x801ff000)
    trampoline=args.out/'loader_harness.exe';trampoline.write_bytes(header+pack(words)+bytes(2048-len(words)*4))
    checks=[]
    with NativeMCP('http://127.0.0.1:2391/mcp',timeout=30)as c:
        def call(n,a=None):return obj(c.call(n,a))
        status=c.call('get_status')
        if 'running' in str(status) and 'not running' not in str(status) or 'paused' in str(status):call('shutdown_system',{'save_resume_state':False})
        call('boot_game',{'path':str(args.root/'roms'/disc),'fast_boot':True,'start_paused':True,'force_software':True})
        call('breakpoint',{'action':'add','type':'execute','address':hex(loader)});call('set_speed',{'speed':8.0});call('continue')
        for i in range(55):
            time.sleep(1);s=call('get_status')
            if s.get('state')=='paused':break
        assert call('read_registers')['pc'].lower()==hex(loader)
        code=call('read_memory',{'address':hex(loader),'size':64})
        (args.out/f'{region}_cold_boot.json').write_text(json.dumps({'status':s,'loader':hex(loader),'links':hex(link),'code':code},indent=2))
        call('breakpoint',{'action':'remove','type':'execute','address':hex(loader)});call('breakpoint',{'action':'add','type':'execute','address':hex(stop)})
        call('write_memory',{'address':hex(start),'data':pack(words).hex()})
        # No interrupt handlers run during the synthetic function calls. This is discarded by cold boot afterwards.
        call('write_register',{'name':'COP0_SR','value':'0x40000000'})
        for it in list(unique.values())[:args.limit]:
            b=R[it['path']];ns,order,end=G.M.parse_model(b)
            wr=call('write_memory',{'address':hex(rawbase),'data':b.hex()});call('write_memory',{'address':hex(nodesbase),'data':bytes(len(ns)*176).hex()})
            assert call('read_memory',{'address':hex(rawbase),'size':16})['data']==b[:16].hex(),wr
            call('inject_executable',{'path':str(trampoline),'set_pc':True})
            call('continue')
            for wait in range(100):
                s=call('get_status')
                if s['state']=='paused':break
                time.sleep(.01)
            regs=call('read_registers');assert regs['pc'].lower()==hex(stop),(it['path'],regs['pc'])
            f=args.out/'native_nodes.tmp';call('read_memory',{'address':hex(nodesbase),'size':len(ns)*176,'path':str(f)});native=f.read_bytes()
            errors=[]
            if int(regs['v0'],16)!=rawbase+len(b):errors.append('final consumed offset')
            for i,nd in enumerate(ns):
                n=native[i*176:(i+1)*176]
                if n[:40]!=nd['xform']:errors.append(f'node{i} transform')
                if struct.unpack_from('<I',n,0xa0)[0]!=nd['type']:errors.append(f'node{i} type')
                for key,offset in zip('abcd',[0x90,0x94,0x98,0x9c]):
                    expect=0 if nd[key]<0 else nodesbase+nd[key]*176
                    if struct.unpack_from('<I',n,offset)[0]!=expect:errors.append(f'node{i} link {key}')
                if nd['mesh'] and struct.unpack_from('<I',n,0x8c)[0]!=rawbase+nd['mesh']['off']:errors.append(f'node{i} mesh pointer')
            checks.append({'model':it['path'],'sha256':it['sha256'],'nodes':len(ns),'bytes_consumed':int(regs['v0'],16)-rawbase,'errors':errors,'registers':regs,'write_result':wr})
            (args.out/f'{region}_native_loader_checks.json').write_text(json.dumps({'method':'Synthetic native CPU execution of untouched retail model loader; not natural scene rendering','checks':checks},indent=2))
            print(region,it['path'],'nodes',len(ns),'errors',errors,flush=True)
        call('breakpoint',{'action':'remove','type':'execute','address':hex(stop)});call('shutdown_system',{'save_resume_state':False})
    print('CHECKED',len(checks),'FAILED',sum(bool(x['errors'])for x in checks),flush=True)

if __name__=='__main__':main()

