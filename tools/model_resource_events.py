"""Reconcile all exported actor/Fever event codes against the recovered hand table."""
import collections,json,struct,sys
from pathlib import Path
import bag2gltf as G
from model_resource_bindings import resolve
root=Path(sys.argv[1]);out=Path(sys.argv[2]);rows=[];G.inv.walk((root/'extracted/USA/BUST2.BIN').read_bytes(),'',rows)
R={p:(k,b)for p,k,s,b in rows};exe=(root/'extracted/USA/SLUS_011.59').read_bytes();bs=resolve(root,'USA',R)
models=struct.unpack_from('<72H',exe,0x800+0x80056850-0x80010000);fever=struct.unpack_from('<36H',exe,0x800+0x80056704-0x80010000)
sys.path.insert(0,str(Path(__file__).parent/'derive'));import handemu as H
INIT,EVT=H.tables(exe[0x800:]);report=[];expanded={}
for entry,bd in bs.items():
    if bd['role']not in('character','ending_actor')or bd['side']!=0:continue
    canonical=str(models[bd['costume']*36+bd['character']]);ht=G.HT[canonical]
    fe=fever[bd['character']*2];paths=[f'/{entry}/1',f'/{fe}/0'];codes=collections.Counter();types=collections.Counter()
    for p in paths:
        clips,_=G.AN.clip_list(R[p][1])
        for c in clips:
            for t,f,v in(G.EV.clip_events(c)or{}).get('events',[]):
                types[t]+=1
                if t==1:codes[v]+=1
    overlay=bd['texture_entry'];dbi=next(b for p,(k,b)in R.items()if p.startswith(f'/{overlay}/')and k=='DBI_')
    setup,recovered,status=H.analyse(dbi[12:],INIT[bd['character']],EVT[bd['character']],sorted(set(codes)|set(ht['start_codes'])|set(range(1,7))),bd['costume'])
    missing={str(c):n for c,n in codes.items()if str(c)not in ht['codes']}
    gained={str(c):v for c,v in recovered.items()if str(c)not in ht['codes']}
    report.append({'entry':entry,'canonical':canonical,'role':bd['role'],'event_types':dict(types),'missing_codes':missing,'new_recovered_effects':gained,'setup_status':status})
    if canonical not in expanded:expanded[canonical]=json.loads(json.dumps(ht))
    for c,v in recovered.items():expanded[canonical]['codes'][str(c)]={'links':v['links'],'copies':{str(k):value for k,value in v['copies'].items()}}
out.mkdir(parents=True,exist_ok=True);(out/'event_audit.json').write_text(json.dumps(report,indent=2));(out/'expanded_handtable.json').write_text(json.dumps(expanded,indent=2))
print(json.dumps([{'entry':r['entry'],'missing_codes':r['missing_codes'],'new_effects':r['new_recovered_effects']}for r in report if r['missing_codes']],indent=1))
