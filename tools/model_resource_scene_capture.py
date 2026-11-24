"""Cold-boot retail ending-loader coverage for actor costumes and host variants.

These are forced viewer-style scene transitions, not completed campaigns.
No asset or executable code is changed. Capture original runtime node setup.
"""
import argparse,json,struct,time
from pathlib import Path
from duckstation_http import NativeMCP
from model_resource_native_loader import obj
import bag2gltf as G

def main():
    ap=argparse.ArgumentParser();ap.add_argument('root',type=Path);ap.add_argument('out',type=Path);ap.add_argument('--characters',default='1');ap.add_argument('--costumes',default='0');args=ap.parse_args()
    dest=args.out/'evidence/scene_setup';dest.mkdir(parents=True,exist_ok=True)
    exe=(args.root/'extracted/USA/SLUS_011.59').read_bytes();actors=struct.unpack_from('<36H',exe,0x800+0x80056910-0x80010000);hosts=struct.unpack_from('<24H',exe,0x800+0x800568e0-0x80010000)
    rows=[];G.inv.walk((args.root/'extracted/USA/BUST2.BIN').read_bytes(),'',rows);R={p:b for p,k,s,b in rows};records=[]
    with NativeMCP('http://127.0.0.1:2391/mcp',timeout=30)as c:
        def call(n,a=None):return obj(c.call(n,a))
        def word(a):return int.from_bytes(bytes.fromhex(call('read_memory',{'address':hex(a),'size':4})['data']),'little')
        def put(a,v,n):call('write_memory',{'address':hex(a),'data':v.to_bytes(n,'little').hex()})
        for costume in map(int,args.costumes.split(',')):
            for cid in map(int,args.characters.split(',')):
                st=c.call('get_status')
                if 'running'in str(st)and'not running'not in str(st)or'paused'in str(st):call('shutdown_system',{'save_resume_state':False})
                call('boot_game',{'path':str(args.root/'roms/Bust A Groove 2 (USA).cue'),'fast_boot':True});call('set_speed',{'speed':8.0})
                for i in range(120):
                    time.sleep(.5)
                    if word(0x8005e7b4)==3:break
                assert word(0x8005e7b4)==3
                call('pause')
                label=f'USA_c{cid:02d}_v{costume}';oldframe=call('get_status')['frame_number']
                for a,v,n in [(0x8005fb90,cid,4),(0x8005fb58,costume,1),(0x8005fbb8,0,1),(0x80060cc4,3,1),(0x80060cc0,26,4),(0x8005e7b4,33,4)]:put(a,v,n)
                call('continue');states=[]
                for i in range(180):
                    time.sleep(.2);state=word(0x8005e7b4)
                    if not states or states[-1]!=state:states.append(state)
                    if state==27 and call('get_status')['frame_number']>oldframe+25 and word(0x80060e30)!=0 and word(0x80060e38)!=0:break
                call('pause');assert word(0x8005e7b4)==27
                rp=dest/(label+'.ram');call('dump_ram',{'path':str(rp)});call('take_screenshot',{'path':str(dest/(label+'.png'))});ram=rp.read_bytes()
                def u32(a):return struct.unpack_from('<I',ram,a&0x1fffff)[0]
                rec={'character':cid,'costume':costume,'states':states,'frame_number':call('get_status')['frame_number'],'actors':[]}
                for side,entry in [(0,actors[costume*18+cid]),(1,hosts[costume*12+cid]if cid<12 else 411)]:
                    actor=u32(0x80060e30+side*8);base=u32(actor+0x28);raw=R[f'/{entry}/0'];nodes,order,end=G.M.parse_model(raw)
                    assert 0x80010000<=actor<0x80200000 and 0x80010000<=base<0x80200000
                    assert ram[(actor&0x1fffff)+4]==(cid if side==0 else 18)
                    records_nodes=[]
                    for i,nd in enumerate(nodes):
                        off=(base&0x1fffff)+i*176;mp=struct.unpack_from('<I',ram,off+40)[0]
                        records_nodes.append({'node':i,'source_transform':nd['xform'].hex(),'runtime_transform':ram[off:off+40].hex(),'matrix_pointer':hex(mp),
                                              'matrix':ram[mp&0x1fffff:(mp&0x1fffff)+32].hex()if 0x80010000<=mp<0x80200000 else None,
                                              'child':hex(struct.unpack_from('<I',ram,off+0x98)[0]),'type':struct.unpack_from('<I',ram,off+0xa0)[0]})
                    rec['actors'].append({'side':side,'source_model':f'/{entry}/0','actor':hex(actor),'node_base':hex(base),'nodes':records_nodes})
                (dest/(label+'.json')).write_text(json.dumps(rec,indent=2));records.append(rec)
                print(label,[(a['source_model'],a['actor'],a['node_base'])for a in rec['actors']],flush=True)
        call('shutdown_system',{'save_resume_state':False})
    (dest/'capture_index.json').write_text(json.dumps({'method':'Original USA ending loader after forced viewer-style transitions; no code or asset edits; not natural campaign completion','captures':[{'character':r['character'],'costume':r['costume'],'file':f"USA_c{r['character']:02d}_v{r['costume']}.json"}for r in records]},indent=2))

if __name__=='__main__':main()
