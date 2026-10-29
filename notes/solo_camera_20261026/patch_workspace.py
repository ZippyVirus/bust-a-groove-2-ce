"""Guarded import into Hamm's existing mapped stage; preserve the baseline."""
import sys,json,time
from pathlib import Path
sys.path.insert(0,'tools')
from hamm_studio import Plan,request
from bag1_stage_presentation import compile_helpers,ANGLE
p=Plan();code=compile_helpers()[ANGLE]
# Withdraw only this task's earlier allocation, which crossed live hype B8B8.
prior=json.loads(Path('notes/solo_camera_20261026/workspace_plan.json').read_text())
old=next(c for c in prior['Hamm - Stage'] if c['address']=='801DB840')
assert p.get('Hamm - Stage',0x801db840,len(bytes.fromhex(old['new'])))==bytes.fromhex(old['new'])
p.put('Hamm - Stage',0x801db840,bytes.fromhex(old['old']),'Restore task-owned misplaced helper and hype byte',False)
assert p.get('Hamm - Stage',ANGLE,len(code))==bytes(len(code)),'Reviewed padding changed'
p.put('Hamm - Stage',ANGLE,code,'Shared BAG1 rendered-camera floor clearance')
p.jump('Hamm - Stage',0x801df4bc,ANGLE,why='Use shared floor-safe camera pose output')
p.word('Hamm - Stage',0x801df4c0,0,'Angle trampoline delay slot')
Path('notes/solo_camera_20261026/workspace_plan_final.json').write_text(json.dumps(p.changes,indent=2)+'\n')
for name,changes in p.changes.items():
    component=next(c for c in p.m['components'] if c['name']==name)
    for change in changes:
        for attempt in range(8):
            try:
                print(request('patch_bytes',project='BAG2CE_Studio',path=component['project_path'],changes=json.dumps([{k:v for k,v in change.items() if k!='reason'}])));break
            except RuntimeError as error:
                if 'PROGRAM_BUSY' not in str(error) or attempt==7:raise
                time.sleep(.5)
    print(request('save_program',project='BAG2CE_Studio',path=component['project_path']))
