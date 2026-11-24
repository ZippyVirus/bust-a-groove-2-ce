"""Bake runtime hand attachments into a fixed glTF hierarchy.

The BAG2 renderer can relink a prop to any of several hand nodes. glTF cannot
animate node parenting. Keep the exported prop under their common forearm and
bake active-hand * copied-prop local transforms. Geometry and bind poses stay
unchanged. Events and raw clip keys are retained in the evidence report.
"""
import argparse,bisect,collections,hashlib,json,struct
from pathlib import Path
import numpy as np
import bag2gltf as G
from model_resource_pose import hand_place
G.hand_place=hand_place

SCALE=25000
FPS=30

def read_accessor(g,b,index):
    a=g['accessors'][index];v=g['bufferViews'][a['bufferView']]
    assert a['componentType']==5126 and not a.get('sparse')
    n={'SCALAR':1,'VEC3':3,'VEC4':4,'MAT4':16}[a['type']]
    assert v.get('byteStride',n*4)==n*4
    return np.frombuffer(b,dtype='<f4',count=a['count']*n,offset=v.get('byteOffset',0)+a.get('byteOffset',0)).reshape(-1,n).copy()

def qmatrix(q):
    x,y,z,w=np.array(q)/np.linalg.norm(q)
    return np.array([[1-2*(y*y+z*z),2*(x*y-z*w),2*(x*z+y*w)],
                     [2*(x*y+z*w),1-2*(x*x+z*z),2*(y*z-x*w)],
                     [2*(x*z-y*w),2*(y*z+x*w),1-2*(x*x+y*y)]])

def candidates(hands):
    out=collections.defaultdict(set)
    for code in hands['codes'].values():
        for p,c in code['links']:
            if c is not None:out[c].add(p)
    return {k:sorted(v)for k,v in out.items()if len(v)>1}

def reset_bake(g,b,hands):
    """Remove only this tool's appended attachment channels, allowing rebakes."""
    if 'runtime_attachments'not in g.get('asset',{}).get('extras',{}):return b
    props=set(candidates(hands));first=None
    for anim in g.get('animations',[]):
        remove={c['sampler']for c in anim['channels']if c['target']['node']in props and c['target']['path']in('rotation','translation')}
        if not remove:continue
        for i in remove:
            a=anim['samplers'][i];first=min(a['input'],a['output'],first if first is not None else len(g['accessors']))
        anim['channels']=[c for c in anim['channels']if c['sampler']not in remove]
        keep=[i for i in range(len(anim['samplers']))if i not in remove];remap={v:i for i,v in enumerate(keep)}
        anim['samplers']=[anim['samplers'][i]for i in keep]
        for c in anim['channels']:c['sampler']=remap[c['sampler']]
    assert first is not None
    first_view=g['accessors'][first]['bufferView'];offset=g['bufferViews'][first_view]['byteOffset']
    assert not any(s['input']>=first or s['output']>=first for a in g['animations']for s in a['samplers'])
    g['accessors']=g['accessors'][:first];g['bufferViews']=g['bufferViews'][:first_view]
    del g['asset']['extras']['runtime_attachments'];g['buffers'][0]['byteLength']=offset
    return bytearray(b[:offset])

def track_nodes(R,canonical,nodes,order,variant,overlay_base):
    dbi=next(b for p,(k,b)in R.items()if p.startswith(f'/{canonical-36}/')and k=='DBI_')
    mapping=G.OV.find_maps(dbi[12:],overlay_base)[variant]
    roots=[];i=0
    while i>=0:roots.append(i);i=nodes[i]['d']
    first=set()
    def tree(i):
        while i>=0:first.add(i);tree(nodes[i]['c']);i=nodes[i]['b']
    for i in roots[:2]:first.add(i);tree(nodes[i]['c'])
    slots=[i for i in order if i in first]
    return {node:tr for node,tr in zip(slots,mapping)if tr!=255}

def bake(g,b,nodes,hands,clips,tracks,local,parent):
    cand=candidates(hands);report=[];native=[]
    child0,sib=G.hand_runtime(nodes)
    for code in hands['start_codes']:G.hand_apply(child0,hands,code)
    sources={int(k):v[0]for k,v in hands.get('copies',{}).items()}
    def append_array(values,typ):
        values=np.asarray(values,dtype='<f4');values=values.reshape(len(values),-1)
        b.extend(bytes(-len(b)%4));off=len(b);b.extend(values.tobytes())
        vi=len(g['bufferViews']);g['bufferViews'].append({'buffer':0,'byteOffset':off,'byteLength':values.nbytes})
        ai=len(g['accessors']);a={'bufferView':vi,'componentType':5126,'count':len(values),'type':typ}
        if typ=='SCALAR':a.update(min=[float(values.min())],max=[float(values.max())])
        g['accessors'].append(a);return ai
    for anim in g.get('animations',[]):
        clip=clips[anim['name']];d=G.AN.decode_clip(clip)
        # Events are applied in archive order, with the same-frame order preserved.
        events=sorted([e for e in(G.EV.clip_events(clip)or{}).get('events',[])if e[0]==1],key=lambda e:e[1])
        channels={(c['target']['node'],c['target']['path']):anim['samplers'][c['sampler']]for c in anim['channels']}
        sampled={}
        for k in set(p for v in cand.values()for p in v):
            for path in ['rotation','translation']:
                sampler=channels.get((k,path))
                if sampler:sampled[k,path]=(read_accessor(g,b,sampler['input'])[:,0],read_accessor(g,b,sampler['output']))
        def value(k,path,frame):
            if(k,path)in sampled:
                times,values=sampled[k,path];i=bisect.bisect_right(times,float(np.float32(frame/FPS)))-1
                return values[max(0,i)]
            return g['nodes'][k].get(path,[0,0,0,1]if path=='rotation'else[0,0,0])
        frames=sorted(set([0,d['frames']-1]+list(range(0,d['frames'],d['step']))+[e[1]for e in events if 0<=e[1]<d['frames']]))
        child=list(child0);ei=0;values={p:[]for p in cand};active_counts=collections.Counter();worst_old=0.0
        for frame in frames:
            while ei<len(events)and events[ei][1]<=frame:
                G.hand_apply(child,hands,events[ei][2]);ei+=1
            visible=G.hand_visible(child,sib)
            key=(d['frames']-2)//d['step']+1 if frame==d['frames']-1 and d['step']>1 else frame//d['step']
            for prop,ps in cand.items():
                assert len({parent[p]for p in ps})==1 and parent[prop]==parent[ps[0]]
                active=[p for p in ps if p in visible and child[p]==prop]
                assert len(active)<=1,(anim['name'],frame,prop,active)
                p=active[0]if active else ps[0]
                hp=np.eye(4);hp[:3,:3]=qmatrix(value(p,'rotation',frame));hp[:3,3]=value(p,'translation',frame)
                source=sources.get(prop,prop);prop_local=G.node_local(nodes[source]['xform'],SCALE,local[p][4])[0]
                result=hp@prop_local;values[prop].append(result)
                if active:
                    active_counts[p]+=1
                    old=np.eye(4);old[:3,:3]=qmatrix(g['nodes'][prop].get('rotation',[0,0,0,1]));old[:3,3]=g['nodes'][prop]['translation']
                    worst_old=max(worst_old,float(np.max(np.abs(old[:3,3]-result[:3,3]))*SCALE))
                    rotation_source=sources.get(p,p)
                    angles=d['tracks'][tracks[rotation_source]][key]if rotation_source in tracks else list(struct.unpack_from('<3h',nodes[rotation_source]['xform']))
                    native.append({'animation':anim['name'],'frame':frame,'prop':prop,'hand':p,'angles':angles,
                                   'hand_translation_game_units':(hp[:3,3]*SCALE).tolist(),
                                   'prop_angles':list(struct.unpack_from('<3h',nodes[source]['xform'])),
                                   'prop_translation_game_units':(prop_local[:3,3]*SCALE).tolist(),
                                   'export_matrix':result.tolist()})
        time_acc=append_array([f/FPS for f in frames],'SCALAR')
        for prop,matrices in values.items():
            for path,arr,typ in [('translation',[m[:3,3]for m in matrices],'VEC3'),('rotation',[G.quat(m[:3,:3])for m in matrices],'VEC4')]:
                assert(prop,path)not in channels,'Run attachment repair only once after a fresh export'
                ai=append_array(arr,typ);si=len(anim['samplers'])
                anim['samplers'].append({'input':time_acc,'output':ai,'interpolation':'STEP'})
                anim['channels'].append({'sampler':si,'target':{'node':prop,'path':path}})
        report.append({'animation':anim['name'],'frame_keys':len(frames),'active_hand_samples':dict(active_counts),'old_translation_error_game_units_max':worst_old})
    g.setdefault('asset',{}).setdefault('extras',{})['runtime_attachments']='Active-hand rotation and translation baked relative to common forearm; source-frame/30 convention'
    g['buffers'][0]['byteLength']=len(b)
    return report,native

def main():
    ap=argparse.ArgumentParser();ap.add_argument('root',type=Path);ap.add_argument('out',type=Path);args=ap.parse_args()
    manifest=json.loads((args.out/'export_manifest.json').read_text());exe=(args.root/'extracted/USA/SLUS_011.59').read_bytes()
    fever=struct.unpack_from('<36H',exe,0x800+0x80056704-0x80010000);tables={};report=[];native=[]
    for rec in manifest['models']:
        bd=rec['texture_binding']
        if bd['role']not in('character','ending_actor')or rec['source_model'].split('/')[-1]!='0':continue
        canonical=str(struct.unpack_from('<72H',exe,0x800+0x80056850-0x80010000)[bd['costume']*36+bd['character']]);hands=G.HT[canonical]
        if not candidates(hands):continue
        region=rec['region']
        if region not in tables:
            rows=[];G.inv.walk((args.root/'extracted'/region/'BUST2.BIN').read_bytes(),'',rows);tables[region]={p:(k,b)for p,k,s,b in rows}
        R=tables[region];model=R[rec['source_model']][1];nodes,order,end=G.M.parse_model(model)
        _,world,local,_,_,parent=G.build(model,SCALE,hands)
        # Keep the source overlay at its physical entry for the slot map.
        virtual={f'/{int(canonical)-36}/'+p.split('/',2)[2]:v for p,v in R.items()if p.startswith(f"/{bd['texture_entry']}/")}
        tracks=track_nodes(virtual,int(canonical),nodes,order,bd['costume'],0x801CC510 if region=='USA'else 0x801CC090)
        entry=rec['source_model'].split('/')[1];base,_=G.AN.clip_list(R[f'/{entry}/1'][1]);extra,_=G.AN.clip_list(R[f'/{fever[bd["character"]*2]}/0'][1])
        clips={f'clip{i:03d}':c for i,c in enumerate(base)};clips.update({f'fever_clip{i:03d}':c for i,c in enumerate(extra)})
        path=args.out/'models'/rec['folder']/(rec['file']+'.gltf');g=json.loads(path.read_text());bp=path.with_suffix('.bin');b=bytearray(bp.read_bytes())
        b=reset_bake(g,b,hands)
        before=hashlib.sha256(b).hexdigest();rows,samples=bake(g,b,nodes,hands,clips,tracks,local,parent)
        bp.write_bytes(b);path.write_text(json.dumps(g,separators=(',',':')))
        rec['runtime_attachment_correction']='Active-hand transform baked for multiparent props'
        report.append({'model':rec['source_model'],'folder':rec['folder'],'file':rec['file'],'original_bin_sha256':before,'clips':rows})
        native.extend([dict(s,model=rec['source_model'],file=str(path))for s in samples])
        print(rec['source_model'],len(rows),'clips',len(samples),'visible prop keys',flush=True)
    (args.out/'export_manifest.json').write_text(json.dumps(manifest,indent=2));dest=args.out/'evidence/attachments';dest.mkdir(parents=True,exist_ok=True)
    if report:(dest/'repair.json').write_text(json.dumps(report,indent=2));(dest/'native_requests.json').write_text(json.dumps(native,separators=(',',':')))

if __name__=='__main__':main()
