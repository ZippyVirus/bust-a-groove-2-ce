"""Replicate animation channels for nodes sharing a copied runtime matrix pointer.

The setup copies 40 transform bytes AND the local-matrix pointer at +0x28.
Alternate hands therefore use the default hand's animated rotation. Their
translation is still computed from their own (copied) rest translation by
Pose_NodeTree. Preserve their independent visibility channels.
"""
import argparse,copy,json
from pathlib import Path
import bag2gltf as G
from model_resource_attachments import reset_bake

def channels(anims,hands):
    count=0
    for a in anims:
        if 'samplers'in a: # serialized glTF
            rotation={c['target']['node']:c for c in a['channels']if c['target']['path']=='rotation'}
            for dst,src in hands.get('copies',{}).items():
                dst=int(dst);src=src[0]
                if src not in rotation:continue
                c=copy.deepcopy(rotation[src]);c['target']['node']=dst
                a['channels']=[q for q in a['channels']if q['target']!={'node':dst,'path':'rotation'}]+[c];count+=1
        else: # bag2gltf intermediate channels, before serialization
            rotation={c[0]:c for c in a['channels']if c[1]=='rotation'}
            for dst,src in hands.get('copies',{}).items():
                dst=int(dst);src=src[0]
                if src not in rotation:continue
                c=rotation[src];a['channels']=[q for q in a['channels']if q[:2]!=(dst,'rotation')]+[(dst,*c[1:])];count+=1
    return count

def main():
    ap=argparse.ArgumentParser();ap.add_argument('out',type=Path);args=ap.parse_args();m=json.loads((args.out/'export_manifest.json').read_text());report=[]
    for r in m['models']:
        if r['texture_binding']['role']not in('character','ending_actor')or r['source_model'].split('/')[-1]!='0':continue
        # Exported virtual identity is in the file name, independent of physical region/ending entry.
        canonical=r['file'].split('_')[1];hands=G.HT.get(canonical)
        if not hands or not hands.get('copies'):continue
        path=args.out/'models'/r['folder']/(r['file']+'.gltf');g=json.loads(path.read_text());bp=path.with_suffix('.bin');b=reset_bake(g,bytearray(bp.read_bytes()),hands)
        count=channels(g.get('animations',[]),hands)
        if count:
            g.setdefault('asset',{}).setdefault('extras',{})['shared_runtime_matrices']='Copied +0x28 local-matrix pointers: rotation channels shared with setup source nodes'
            path.write_text(json.dumps(g,separators=(',',':')));bp.write_bytes(b);report.append({'model':r['source_model'],'region':r['region'],'file':str(path),'rotation_channels':count})
    dest=args.out/'evidence/attachments';dest.mkdir(parents=True,exist_ok=True);(dest/'shared_matrix_repair.json').write_text(json.dumps(report,indent=2));print('Repaired',len(report),'models,',sum(r['rotation_channels']for r in report),'shared rotation channels')

if __name__=='__main__':main()
