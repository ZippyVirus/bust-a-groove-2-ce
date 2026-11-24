"""Resolve model texture sources from retail scene tables and descriptor consumption."""
import struct,json,hashlib
from pathlib import Path
import bag2gltf as G

REGIONS={
 'USA':{'exe':'SLUS_011.59','model':0x80056850,'overlay':0x80056778,'host_overlay':0x80056808,'host_model':0x800568e0,'props':0x80056910,'stage':0x80056958,'descriptors':0x800548cc,'stage_descriptors':0x80055f64},
 'JPN':{'exe':'SLPM_862.19','model':0x80055258,'overlay':0x80055180,'host_overlay':0x80055210,'host_model':0x800552e8,'props':0x80055318,'stage':0x80055360,'descriptors':0x80053544,'stage_descriptors':0x80054bdc},
}

def resolve(root,region,R):
    cfg=REGIONS[region];exe=(Path(root)/'extracted'/region/cfg['exe']).read_bytes()
    def read(a,fmt):return struct.unpack_from('<'+fmt,exe,a-0x80010000+0x800)
    def string(a):
        off=a-0x80010000+0x800
        assert 0<=off<len(exe),hex(a)
        return exe[off:exe.index(b'\0',off)].decode('ascii')
    def records(a):
        out=[]
        for i in range(32):
            p=read(a+i*48,'I')[0];name=string(p)
            if not name:return out
            out.append({'descriptor':hex(a+i*48),'name':name})
        raise ValueError('unterminated descriptor table')
    models=read(cfg['model'],'72H');overlays=read(cfg['overlay'],'36H');props=read(cfg['props'],'36H')
    hostmodels=read(cfg['host_model'],'24H');hostoverlays=read(cfg['host_overlay'],'36H');stages=read(cfg['stage'],'13H')
    desc=read(cfg['descriptors'],'38I');sdesc=read(cfg['stage_descriptors'],'13I')
    mapping={}
    def binding(model_entry,tex_entry,cid,costume,side,role,descriptor=None,winner=None):
        paths=G.tex_sets(R,tex_entry)
        # UI portrait descriptor consumes the first TIM before the DBI; model textures follow the DBI.
        dbi=[int(p.rsplit('/',1)[1])for p,(k,b)in R.items() if p.startswith(f'/{tex_entry}/')and k=='DBI_']
        if dbi:paths=[(p,b)for p,b in paths if int(p.rsplit('/',1)[1])>max(dbi)]
        ds=records(descriptor if descriptor is not None else desc[side*19+cid])
        assert len(paths)>=len(ds),(region,tex_entry,len(paths),len(ds))
        paths=paths[:len(ds)]
        slotpaths=[p for p,b in paths]
        if role=='host' and winner==0:
            # 80030CB0..80030E40: Heat host constructs 6 descriptors from 0,1,2,0,1,2.
            assert len(slotpaths)==3
            slotpaths=slotpaths+slotpaths
        mapping[model_entry]={'model_entry':model_entry,'texture_entry':tex_entry,'slot_paths':slotpaths,'character':cid,'winner':winner,'costume':costume,'side':side,'role':role,'descriptors':ds,'basis':'retail lookup tables plus TimTable_LoadCore sequential child consumption'}
    for cost in range(2):
        for side in range(2):
            for cid in range(18):
                binding(models[cost*36+side*18+cid],overlays[side*18+cid]+72*cost,cid,cost,side,'character')
        for cid in range(18):binding(props[cost*18+cid],overlays[cid]+72*cost,cid,cost,0,'ending_actor')
        for cid in range(12):binding(hostmodels[cost*12+cid],hostoverlays[cost*18+cid],18,cost,1,'host',winner=cid)
    for sid,entry in enumerate(stages):
        if sid==6:
            variants=[entry,entry+1,entry+2]
        else:variants=[entry]
        for ent in variants:binding(ent,ent,sid,0,0,'stage',sdesc[sid])
    return mapping

def textures(R,binding):return [G.tim_parse(R[p][1])for p in binding['slot_paths']]

if __name__=='__main__':
    import sys
    root=Path(sys.argv[1]);out=Path(sys.argv[2]);out.mkdir(parents=True,exist_ok=True)
    for region in REGIONS:
        rows=[];G.inv.walk((root/'extracted'/region/'BUST2.BIN').read_bytes(),'',rows);R={p:(k,b)for p,k,s,b in rows}
        m=resolve(root,region,R);(out/f'bindings_{region}.json').write_text(json.dumps(m,indent=2))
        models=json.loads((out/f'inventory_{region}.json').read_text())['models'];bad=[]
        for it in models:
            e=int(it['path'].split('/')[1]);bd=m[e];ts=[(p,R[p][1])for p in bd['slot_paths']]
            if not G.fits(ts,G.slot_usage(R[it['path']][1])):bad.append((it['path'],bd['slot_paths'],G.slot_usage(R[it['path']][1])))
        print(region,'bindings',len(m),'missing fits',bad)
