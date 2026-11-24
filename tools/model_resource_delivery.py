"""Seal finished review artifacts and check the four submission-form files."""
import json,hashlib,html,sys,zipfile,shutil
from pathlib import Path
from PIL import Image
root=Path(sys.argv[1]);out=Path(sys.argv[2]);items=json.loads((out/'SUBMISSION_INDEX.json').read_text())
renders=json.loads((out/'evidence/blender_render_checks.json').read_text())
assert len(renders)==len(items) and not any('error' in x for x in renders)
checks=[];rows=[]
for item in items:
    d=Path(item['path']);files={}
    for field in ['asset','icon','preview_icon','preview_model']:
        p=Path(item[field]);assert p.is_file();files[field]={'file':str(p.relative_to(out)),'bytes':p.stat().st_size,'sha256':hashlib.sha256(p.read_bytes()).hexdigest()}
    for field,size in [('icon',(148,125)),('preview_icon',(750,650))]:
        im=Image.open(item[field]);assert im.size==size;assert im.convert('RGBA').getchannel('A').getbbox() is not None
    assert files['asset']['bytes']<=250_000_000
    with zipfile.ZipFile(item['asset']) as z:
        assert z.testzip() is None;assert any(n.endswith('.dae')for n in z.namelist());assert not any(n.endswith('.glb')for n in z.namelist())
    checks.append({'package':item['name'],'status':item['status'],'files':files})
    rel=d.relative_to(out).as_posix();name=html.escape(item['name'])
    rows.append(f'<article><img src="{rel}/preview.png" alt="{name}"><h2>{name}</h2><p>HOLD: runtime and visual review required</p><a href="{rel}/asset.zip">Asset ZIP</a> · <a href="{rel}/preview.glb">Preview GLB</a> · <a href="{rel}/icon.png">Small icon</a> · <a href="{rel}/preview.png">Preview icon</a> · <a href="{rel}/submission.json">Metadata and warnings</a></article>')
(out/'evidence/delivery_checks.json').write_text(json.dumps(checks,indent=2))
(out/'REVIEW.html').write_text('<!doctype html><html><meta charset="utf-8"><title>BAG2 model review exports</title><style>body{font:16px system-ui;background:#17191d;color:#eef;margin:32px}a{color:#83c4ff}main{display:grid;grid-template-columns:repeat(auto-fill,minmax(320px,1fr));gap:24px}article{background:#242832;padding:16px;border-radius:12px}img{width:100%;height:260px;object-fit:contain;background:#333}h2{font-size:18px}p{color:#ffce8a}</style><h1>Bust A Groove 2 model review exports</h1><p>'+str(len(items))+' corrected review packages. Read the handoff for verified checks and remaining runtime limits.</p><p><a href="HANDOFF.md">Read the handoff</a> · <a href="SUBMISSION_INDEX.json">Submission index</a> · <a href="evidence/file_checks.json">File checks</a></p><main>'+''.join(rows)+'</main></html>',encoding='utf-8')
for p in Path(__file__).parent.glob('model_resource_*.py'):shutil.copy(p,out/'reproduction_tools'/p.name)
for name in ['model_resource_validate.cjs','model_resource_site_checker.cjs','bag2archive.py','bag2gltf.py','bag2_host_handtable.json']:shutil.copy(Path(__file__).parent/name,out/'reproduction_tools'/name)
handoff=root/'notes/model_resource_20261115/CORRECTED_HANDOFF.md'
shutil.copy(handoff if handoff.exists()else root/'notes/model_resource_20261115/HANDOFF.md',out/'HANDOFF.md')
with zipfile.ZipFile(out/'BAG2_models_review_bundle.zip','w',zipfile.ZIP_DEFLATED) as z:
    for sub in ['submissions','evidence','reproduction_tools']:
        for p in sorted((out/sub).rglob('*')):
            if p.is_file():z.write(p,p.relative_to(out))
    for name in ['HANDOFF.md','SUBMISSION_INDEX.json','export_manifest.json','REVIEW.html']:z.write(out/name,name)
print('Sealed',len(checks),'review packages. Bundle bytes:',(out/'BAG2_models_review_bundle.zip').stat().st_size)
