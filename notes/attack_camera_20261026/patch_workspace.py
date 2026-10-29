"""Guarded import into the existing mapped Hamm stage program."""
import sys,json,time
from pathlib import Path
sys.path.insert(0,'tools')
from hamm_studio import Plan,request
from bag1_stage_presentation import compile_helpers,WRAPPER
p=Plan();code=compile_helpers()[WRAPPER]
p.put('Hamm - Stage',WRAPPER,code,'Yield to native BAG2 attacker camera while 8005E525 is nonzero')
Path('notes/attack_camera_20261026/workspace_plan.json').write_text(json.dumps(p.changes,indent=2)+'\n')
for name,changes in p.changes.items():
    component=next(c for c in p.m['components'] if c['name']==name)
    print(request('patch_bytes',project='BAG2CE_Studio',path=component['project_path'],
        changes=json.dumps([{k:v for k,v in c.items() if k!='reason'} for c in changes])))
    for attempt in range(6):
        try:
            print(request('save_program',project='BAG2CE_Studio',path=component['project_path']));break
        except RuntimeError as error:
            if 'PROGRAM_BUSY' not in str(error) or attempt==5:raise
            time.sleep(.5)
