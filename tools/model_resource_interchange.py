"""Repair schema errors without changing any vertex, texture or animation bytes."""
import json,struct,sys,collections
from pathlib import Path
root=Path(sys.argv[1]);manifest=json.loads((root/'export_manifest.json').read_text());seen=set();renames=[]
for r in manifest['models']:
    old=r['file'];folder=root/'models'/r['folder']
    if(r['folder'],old)in seen:
        new='bag2_'+r['source_model'].strip('/').replace('/','_')
        for f in list(folder.rglob(old+'*')):
            if not f.is_file():continue
            dest=f.with_name(f.name.replace(old,new))
            if f.suffix in('.gltf','.dae','.json'):dest.write_text(f.read_text().replace(old,new))
            else:dest.write_bytes(f.read_bytes())
        r['file']=new;renames.append({'source':r['source_model'],'old':old,'new':new})
    seen.add((r['folder'],r['file']))
(root/'export_manifest.json').write_text(json.dumps(manifest,indent=2))

def fix(g):
    parents={c:i for i,n in enumerate(g['nodes'])for c in n.get('children',[])}
    roots=[i for i,n in enumerate(g['nodes'])if i not in parents and i in set(j for s in g.get('skins',[])for j in s['joints'])]
    if g.get('skins')and not any(n.get('name')=='BAG2_Root'for n in g['nodes']):
        idx=len(g['nodes']);g['nodes'].append({'name':'BAG2_Root','children':roots})
        for scene in g['scenes']:
            scene['nodes']=[n for n in scene['nodes']if n not in roots]+[idx]
        for skin in g['skins']:skin['skeleton']=idx
    for m in g.get('materials',[]):
        if m.get('alphaMode')!='MASK':m.pop('alphaCutoff',None)
    return g

files=list((root/'models').rglob('*.gltf'))+list((root/'submissions').rglob('*.glb'))
for f in files:
    if f.suffix=='.gltf':f.write_text(json.dumps(fix(json.loads(f.read_text())),separators=(',',':')))
    else:
        b=f.read_bytes();n,t=struct.unpack_from('<2I',b,12);g=json.loads(b[20:20+n]);tail=b[20+n:]
        j=json.dumps(fix(g),separators=(',',':')).encode();j+=b' '*(-len(j)%4)
        f.write_bytes(struct.pack('<3I',0x46546c67,2,20+len(j)+len(tail))+struct.pack('<2I',len(j),0x4e4f534a)+j+tail)
(root/'evidence/interchange_repairs.json').write_text(json.dumps({'files':len(files),'duplicate_name_repairs':renames,'changes':'Identity common root added; invalid alphaCutoff removed; binary accessors/images unchanged'},indent=2))
print('Repaired',len(files),'interchange files;',len(renames),'name collisions')
