"""Compare host node-event links with real MIPS execution in captured retail RAM."""
import argparse,json,struct,time
from pathlib import Path
from duckstation_http import NativeMCP
from model_resource_native_loader import pack,li,jal,obj

def main():
    ap=argparse.ArgumentParser();ap.add_argument('root',type=Path);ap.add_argument('out',type=Path);args=ap.parse_args()
    setup=Path(__file__).parent/'bag2_host_handtable.json';table=json.loads(setup.read_text());dest=args.out/'evidence/host_events';dest.mkdir(parents=True,exist_ok=True);checks=[]
    start=0x80070000;request=0x80071000;words=li(8,request)+[(35<<26)|(8<<21)|(4<<16),(35<<26)|(8<<21)|(5<<16)|4,jal(0x80030600),0]
    stop=start+len(words)*4;words +=[(2<<26)|((stop>>2)&0x3ffffff),0];header=bytearray(2048);header[:8]=b'PS-X EXE';struct.pack_into('<5I',header,0x10,start,0,start,2048,0);struct.pack_into('<I',header,0x30,0x801ff000);harness=dest/'host_event_harness.exe';harness.write_bytes(header+pack(words)+bytes(2048-4*len(words)))
    with NativeMCP('http://127.0.0.1:2391/mcp',timeout=30)as c:
        def call(n,a=None):return obj(c.call(n,a))
        for cid in range(12):
            capture=args.out/'evidence/scene_setup'/f'USA_c{cid:02d}_v0.json';record=json.loads(capture.read_text());a=record['actors'][1];ram=capture.with_suffix('.ram').read_bytes();base=int(a['node_base'],16);actor=int(a['actor'],16);n=len(a['nodes']);original=ram[base&0x1fffff:(base&0x1fffff)+n*176]
            st=c.call('get_status')
            if 'running'in str(st)and'not running'not in str(st)or'paused'in str(st):call('shutdown_system',{'save_resume_state':False})
            call('boot_game',{'path':str(args.root/'roms/Bust A Groove 2 (USA).cue'),'fast_boot':True,'start_paused':True,'force_software':True})
            call('write_memory',{'address':'0x80000000','path':str(capture.with_suffix('.ram'))});call('write_register',{'name':'COP0_SR','value':'0x40000000'});call('breakpoint',{'action':'add','type':'execute','address':hex(stop)})
            native_codes={}
            for code in sorted(map(int,table[str(cid)]['codes'])):
                proposed=table[str(cid)]['codes'].get(str(code),{}).get('links',[])
                if any(p>=n or h is not None and h>=n for p,h in proposed):
                    checks.append({'winner':cid,'code':code,'skipped':'Handler selects a node absent from this host variant; not a valid event for this model','interpreter_proposed_links':proposed});continue
                call('write_memory',{'address':hex(base),'data':original.hex()});call('write_memory',{'address':hex(request),'data':pack([actor,code]).hex()});call('inject_executable',{'path':str(harness),'set_pc':True});call('continue')
                for i in range(50):
                    if call('get_status')['state']=='paused':break
                    time.sleep(.01)
                assert call('read_registers')['pc'].lower()==hex(stop),(cid,code,'did not return')
                actual=bytes.fromhex(call('read_memory',{'address':hex(base),'size':len(original)})['data']);links=[]
                for i in range(n):
                    before=struct.unpack_from('<I',original,i*176+0x98)[0];after=struct.unpack_from('<I',actual,i*176+0x98)[0]
                    # A store that leaves an already-active link unchanged is also
                    # checked using the interpreter's proposed link for that code.
                    expected=dict((p,h)for p,h in table[str(cid)]['codes'].get(str(code),{}).get('links',[])if p<n and(h is None or h<n))
                    if before!=after or i in expected:
                        assert after==0 or base<=after<base+n*176 and(after-base)%176==0,(cid,code,i,hex(after))
                        links.append([i,None if after==0 else(after-base)//176])
                native_codes[str(code)]={'links':links,'copies':{}}
                checks.append({'winner':cid,'code':code,'links':links,'interpreter_proposed_links':table[str(cid)]['codes'].get(str(code),{}).get('links',[])})
            table[str(cid)]['codes']={k:v for k,v in native_codes.items()if v['links']};table[str(cid)]['basis']='Native setup transform/matrix-pointer equality and native event-handler execution in captured original retail RAM'
            call('breakpoint',{'action':'remove','type':'execute','address':hex(stop)});print('Winner',cid,'native host events checked',flush=True)
        call('shutdown_system',{'save_resume_state':False})
    setup.write_text(json.dumps(table,indent=2)+'\n',newline='\n');(dest/'native_checks.json').write_text(json.dumps({'method':'Original host event handler in captured RAM from cold-boot ending scenes; synthetic single calls, not natural script reachability','checks':checks},indent=2))

if __name__=='__main__':main()
