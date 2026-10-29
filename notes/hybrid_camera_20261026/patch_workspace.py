"""Guarded camera policy edit in both existing Studio stage programs."""
import sys,json,time
from pathlib import Path
sys.path.insert(0,'tools')
from hamm_studio import Plan,request
from bag1_camera_policy import score_limit_patches
p=Plan()
for name in ('Frida - Stage','Hamm - Stage'):
    for address,old,new in score_limit_patches(name):
        assert p.get(name,address,4)==old,(name,hex(address),'Reconcile existing edit')
        p.put(name,address,new,'Bound score camera before winner close-up; preserve BAG1 solos and BAG2 events')
Path('notes/hybrid_camera_20261026/workspace_plan.json').write_text(json.dumps(p.changes,indent=2)+'\n')
for name,changes in p.changes.items():
    component=next(c for c in p.m['components'] if c['name']==name)
    for change in changes:
        for attempt in range(8):
            try:
                print(request('patch_bytes',project='BAG2CE_Studio',path=component['project_path'],changes=json.dumps([{k:v for k,v in change.items() if k!='reason'}])));break
            except RuntimeError as error:
                if 'PROGRAM_BUSY' not in str(error) or attempt==7:raise
                time.sleep(.4)
    print(request('save_program',project='BAG2CE_Studio',path=component['project_path']))
