"""Create submission handoff metadata, source receipts, and checksums."""
import json,struct,sys,zipfile,hashlib,collections,shutil
from pathlib import Path
import bag2gltf as G
from model_resource_export import NAMES
root=Path(sys.argv[1]);out=Path(sys.argv[2]);manifest=json.loads((out/'export_manifest.json').read_text())
exe=(root/'extracted/USA/SLUS_011.59').read_bytes()
stage_entries=struct.unpack_from('<13H',exe,0x800+0x80056958-0x80010000)
stage_names=dict(zip(stage_entries,NAMES[:12]+['Ending TV Studio']));stage_names.update({239:'Pander Variant 2',240:'Pander Variant 3'})
evidence=out/'evidence';raw=evidence/'source_models';raw.mkdir(exist_ok=True)
raw_receipts=[]
for reg in ['USA','JPN']:
    rows=[];G.inv.walk((root/'extracted'/reg/'BUST2.BIN').read_bytes(),'',rows);R={p:b for p,k,s,b in rows}
    inv=json.loads((evidence/f'inventory_{reg}.json').read_text())
    for item in inv['models']:
        dest=raw/(item['sha256']+'.bin')
        if not dest.exists():dest.write_bytes(R[item['path']])
        raw_receipts.append({'region':reg,'model':item['path'],'sha256':item['sha256'],'file':str(dest.relative_to(out))})
(evidence/'source_model_receipts.json').write_text(json.dumps(raw_receipts,indent=2))
for r in manifest['models']:
    folder=out/'models'/r['folder'];gpath=folder/(r['file']+'.gltf');g=json.loads(gpath.read_text())
    for an in g.get('animations',[]):
        for s in an['samplers']:s['interpolation']='STEP'
    gpath.write_text(json.dumps(g,separators=(',',':')))
    r['animation_interpolation']='STEP';r['animation_fps']='30 assumed, not runtime verified'
    if r['region']=='JPN':r['regional_identity_note']='Retail regional binding tables supply actor identity; natural Japanese-exclusive appearance comparison remains open'
    if '/stages/' in r['folder']:
        e=int(r['folder'].rsplit('_',1)[-1]);r['title']=stage_names[e]+' Stage'
    if r['texture_binding']['role']=='host':r['title']=NAMES[r['texture_binding']['winner']]+' Ending Host'
    if r['texture_binding']['role']=='ending_actor':r['title']=NAMES[r['texture_binding']['character']]+f" (Ending Costume {r['texture_binding']['costume']+1})"
    (folder/'README.txt').write_text('REVIEW EXPORT. Not certified perfect or complete.\n'
        'DAE: skinned rest pose, original vertex colours, real-size palette textures.\n'
        'GLTF/BIN: decoded character clips, STEP keys, assumed 30 fps; timing and clip blending not verified.\n'
        'Secondary DAE: type-4 geometry. Secondary JSON: raw type-3 vertex sets and type-4 records.\n'
        'Preview GLB is a conventional shader approximation. See top-level HANDOFF.md for limits.\n'
        'Texture bindings come from retail tables. Untextured secondary-mesh warnings are expected.\n'
        'Captured VRAM alternatives and raw source records are review evidence outside this submission ZIP.\n')
    for records in folder.glob(r['file']+'_secondary_records.json'):
        dst=evidence/'source_export_records'/r['folder'];dst.mkdir(parents=True,exist_ok=True);shutil.copy(records,dst/records.name)
(out/'export_manifest.json').write_text(json.dumps(manifest,indent=2))
grouped=collections.defaultdict(list)
for r in manifest['models']:grouped[r['folder']].append(r)
index=[]
for folder,recs in grouped.items():
    dst=out/'submissions'/folder;meta=json.loads((dst/'submission.json').read_text());meta['models']=recs
    meta['name']=recs[0]['title']+(' (Japanese Differences)' if folder.startswith('JPN') else '')
    meta['review_blockers']=['Natural per-scene visual comparison remains incomplete; native loader/decoder tests are recorded separately','Online Model Checker and Preview Model Tester not run','PS1 lighting/decal/semitransparency differs from conventional interchange shaders','Tempo-dependent playback and stage/ending event effects not fully verified']
    if any(r['warnings'] for r in recs):meta['review_blockers'].append('Missing texture bindings: inspect per-model warnings')
    if any(r.get('uv_outside_texture',0)for r in recs):meta['review_blockers'].append('Original UV extends beyond a TIM image: runtime VRAM sampling must be compared without clamping source coordinates')
    if folder.startswith('JPN'):meta['review_blockers'].append('Japanese-exclusive appearances not yet individually compared in natural scenes')
    meta['tags']=[];meta['contributors']=[];meta['notes']='Direct retail extraction. Draft pending visual/runtime review. See per-model warnings. Do not claim a perfect rip. Select Bust A Groove 2.'
    (dst/'submission.json').write_text(json.dumps(meta,indent=2))
    with zipfile.ZipFile(dst/'asset.zip','w',zipfile.ZIP_DEFLATED) as z:
        for f in sorted((out/'models'/folder).rglob('*')):
            if f.is_file()and not f.name.endswith('_secondary_records.json')and '_runtime'not in f.name and f.name!='RUNTIME_TEXTURE_NOTE.json':z.write(f,f.relative_to(out/'models'/folder))
    index.append({'name':meta['name'],'section':meta['section'],'path':str(dst),'asset':str(dst/'asset.zip'),'icon':str(dst/'icon.png'),'preview_icon':str(dst/'preview.png'),'preview_model':str(dst/'preview.glb'),'status':meta['status'],'blockers':meta['review_blockers']})
(out/'SUBMISSION_INDEX.json').write_text(json.dumps(index,indent=2))
repro=out/'reproduction_tools';repro.mkdir(exist_ok=True)
for name in ['model_resource_audit.py','model_resource_export.py','model_resource_check.py','model_resource_render.py','model_resource_runtime.py','model_resource_capture.py','model_resource_jpn_runtime.py','model_resource_finalize.py']:
    shutil.copy(Path(__file__).parent/name,repro/name)
print('Finalized',len(index),'packages;',len(raw_receipts),'source occurrences;',len(list(raw.glob('*.bin'))),'unique source blocks')
