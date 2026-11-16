"""Prove checker inputs are the actual DAE bytes in each submission ZIP."""
import hashlib,json,sys,zipfile
from pathlib import Path
root=Path(sys.argv[1]);items=[]
for zp in sorted((root/'submissions').rglob('asset.zip')):
    folder=zp.parent.relative_to(root/'submissions')
    with zipfile.ZipFile(zp)as z:
        for member in sorted(z.namelist()):
            if not member.lower().endswith('.dae'):continue
            data=z.read(member);f=root/'models'/folder/member
            assert f.read_bytes()==data,(zp,member)
            items.append({'zip':str(zp.relative_to(root)),'member':member,'file':str(f),'sha256':hashlib.sha256(data).hexdigest()})
for f in (root/'evidence/ending_runtime/render_alternative').glob('*.dae'):
    items.append({'zip':None,'member':f.name,'file':str(f),'sha256':hashlib.sha256(f.read_bytes()).hexdigest(),'review_only':True})
(root/'evidence/site_checker_inputs.json').write_text(json.dumps(items,indent=2))
print('ZIP-verified DAE files:',sum(not x.get('review_only')for x in items),'additional review-only DAE files:',sum(bool(x.get('review_only'))for x in items))
