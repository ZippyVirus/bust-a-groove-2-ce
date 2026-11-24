"""Compare exported joints with captured retail ending poses, relative to root.

Compare local rotations and rest offsets, including folded prop attachments.
Actor/world placement, scale, distance clamps and permanent/spawn anchors are
excluded. It does not establish whole-scene equivalence.
"""
import argparse,bisect,json,struct
from pathlib import Path
import numpy as np
from model_resource_attachments import qmatrix,read_accessor,SCALE,FPS

def matrix(b,offset):
    m=np.eye(4);m[:3,:3]=np.array(struct.unpack_from('<9h',b,offset),float).reshape(3,3)/4096;m[:3,3]=np.array(struct.unpack_from('<3i',b,offset+20),float);return m

def main():
    ap=argparse.ArgumentParser();ap.add_argument('out',type=Path);args=ap.parse_args();manifest=json.loads((args.out/'export_manifest.json').read_text());cache={};report=[]
    for path in sorted((args.out/'evidence/scene_setup').glob('USA*.json')):
        capture=json.loads(path.read_text());ram=path.with_suffix('.ram').read_bytes()
        for actor in capture['actors']:
            rec=next(r for r in manifest['models']if r['region']=='USA'and r['source_model']==actor['source_model']);gp=args.out/'models'/rec['folder']/(rec['file']+'.gltf')
            if gp not in cache:cache[gp]=(json.loads(gp.read_text()),gp.with_suffix('.bin').read_bytes())
            g,b=cache[gp];ao=int(actor['actor'],16)&0x1fffff;clip=struct.unpack_from('<I',ram,ao+0x154c)[0];frame=struct.unpack_from('<I',ram,ao+0x1554)[0]
            animation=next((a for a in g.get('animations',[])if a['name']==f'clip{clip:03d}'),None)
            if animation is None:report.append({'capture':path.name,'side':actor['side'],'error':'Missing clip','clip':clip});continue
            parents={c:i for i,n in enumerate(g['nodes'])for c in n.get('children',[])};transforms={}
            for c in animation['channels']:
                s=animation['samplers'][c['sampler']];times=read_accessor(g,b,s['input'])[:,0];values=read_accessor(g,b,s['output']);i=bisect.bisect_right(times,float(np.float32(frame/FPS)))-1
                transforms[c['target']['node'],c['target']['path']]=values[max(0,i)]
            worlds={}
            def W(i):
                if i in worlds:return worlds[i]
                n=g['nodes'][i];m=np.eye(4);r=qmatrix(transforms.get((i,'rotation'),n.get('rotation',[0,0,0,1])));scale=transforms.get((i,'scale'),n.get('scale',[1,1,1]));m[:3,:3]=r@np.diag(scale);m[:3,3]=np.array(transforms.get((i,'translation'),n.get('translation',[0,0,0])))*SCALE
                worlds[i]=(W(parents[i])if i in parents else np.eye(4))@m;return worlds[i]
            base=int(actor['node_base'],16);ns=actor['nodes'];stack=[(0,-1,np.ones(3))];visible=set();native_parents={};accumulated={}
            while stack:
                i,p,acc=stack.pop()
                if i in visible:continue
                visible.add(i);native_parents[i]=p;accumulated[i]=acc
                for off in [0x94,0x98]:
                    link=struct.unpack_from('<I',ram,(base&0x1fffff)+i*176+off)[0]
                    if link:
                        assert base<=link<base+len(ns)*176 and(link-base)%176==0
                        is_child=off==0x98;node_scale=np.array(struct.unpack_from('<3i',ram,(base&0x1fffff)+i*176+8),float)/4096
                        stack.append(((link-base)//176,i if is_child else p,acc*node_scale if is_child else acc))
            results=[]
            for i in sorted(visible):
                pointer=int(ns[i]['matrix_pointer'],16)
                if not 0x80010000<=pointer<0x80200000:continue
                actual=matrix(ram,pointer&0x1fffff);actual[:3,3]=np.array(struct.unpack_from('<3i',ram,(base&0x1fffff)+i*176+24))*accumulated[i]
                # Non-initialized/inactive matrices have no current pose evidence.
                if np.linalg.norm(actual[:3,:3])<.5:continue
                ep=parents.get(i,-1);np_=native_parents[i];folded=False
                if i!=0 and ep!=np_:
                    assert native_parents[np_]==ep,('unexplained export parent',i,np_,ep)
                    hp=matrix(ram,int(ns[np_]['matrix_pointer'],16)&0x1fffff);hp[:3,3]=np.array(struct.unpack_from('<3i',ram,(base&0x1fffff)+np_*176+24))*accumulated[np_]
                    actual=hp@actual;folded=True
                er=qmatrix(transforms.get((i,'rotation'),g['nodes'][i].get('rotation',[0,0,0,1])));et=np.array(transforms.get((i,'translation'),g['nodes'][i].get('translation',[0,0,0])))*SCALE
                results.append({'node':i,'folded_attachment':folded,'rotation_coefficient_error_max':float(np.max(np.abs(actual[:3,:3]-er))),'translation_game_units_error_max':float(np.max(np.abs(actual[:3,3]-et)))if i!=0 else 0.0})
            report.append({'capture':path.name,'side':actor['side'],'model':actor['source_model'],'clip':clip,'source_frame':frame,'visible_nodes':len(visible),
                           'max_rotation_coefficient_error':max(x['rotation_coefficient_error_max']for x in results),'max_translation_game_units_error':max(x['translation_game_units_error_max']for x in results),'nodes':results})
    dest=args.out/'evidence/scene_setup/pose_comparison.json';dest.write_text(json.dumps({'method':__doc__,'captures':report},indent=2));print(json.dumps([{k:v for k,v in r.items()if k!='nodes'}for r in report],indent=2))

if __name__=='__main__':main()
