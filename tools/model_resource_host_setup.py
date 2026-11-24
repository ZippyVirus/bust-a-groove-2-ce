"""Recover host setup copies from captured original retail RAM and event links.

Native captures are the authority for setup. The existing small interpreter
only recovers the handler's node links, and its incomplete setup is not used.
"""
import argparse,hashlib,json,struct,sys
from pathlib import Path
import bag2gltf as G
sys.path.insert(0,str(Path(__file__).parent/'derive'))
import handemu as H

def main():
    ap=argparse.ArgumentParser();ap.add_argument('root',type=Path);ap.add_argument('out',type=Path);args=ap.parse_args()
    rows=[];G.inv.walk((args.root/'extracted/USA/BUST2.BIN').read_bytes(),'',rows);R={p:(k,b)for p,k,s,b in rows}
    exe=(args.root/'extracted/USA/SLUS_011.59').read_bytes();evt=struct.unpack_from('<38I',exe,0x800+0x800565dc-0x80010000)[37]
    tex=struct.unpack_from('<36H',exe,0x800+0x80056808-0x80010000);H.BASE=0x801D3B64;table={};checks=[]
    for cid in range(12):
        capture=args.out/'evidence/scene_setup'/f'USA_c{cid:02d}_v0.json';a=json.loads(capture.read_text())['actors'][1];nodes=a['nodes'];copies={}
        for n in nodes:
            if n['source_transform']==n['runtime_transform']:continue
            matches=[s['node']for s in nodes if s['source_transform']==n['runtime_transform']and s['matrix_pointer']==n['matrix_pointer']and s['node']!=n['node']]
            assert matches,(cid,n['node'],'runtime transform has no exact source match')
            copies[str(n['node'])]=[min(matches)]
        dbi=next(b for p,(k,b)in R.items()if p.startswith(f'/{tex[cid]}/')and k=='DBI_')
        emu=H.Emu(dbi[12:],0);codes={}
        for code in list(range(1,7))+list(range(1800,1811)):
            e=H.Emu(dbi[12:],0);status=e.call(evt,H.CHAR,code)
            if e.links:codes[str(code)]={'links':e.links,'copies':{str(d):sorted(s)for d,s in e.copies.items()}}
        ht={'variant':0,'char_id':18,'start_codes':[1,4,301],'copies':copies,'codes':codes,
            'basis':'Runtime setup transform and matrix-pointer equality; handler links from original overlay',
            'source_model':a['source_model'],'model_sha256':hashlib.sha256(R[a['source_model']][1]).hexdigest(),'capture':str(capture.relative_to(args.out))}
        table[str(cid)]=ht;checks.append({'winner':cid,'source_model':a['source_model'],'copied_transforms':len(copies),'codes':len(codes)})
    path=Path(__file__).parent/'bag2_host_handtable.json';path.write_text(json.dumps(table,indent=2)+'\n',newline='\n');print(json.dumps(checks,indent=2))

if __name__=='__main__':main()
