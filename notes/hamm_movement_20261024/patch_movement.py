"""Guarded import of the shared movement policy, preserving Studio baselines."""
import json,sys,time
from pathlib import Path
sys.path.insert(0,'tools')
from hamm_studio import Plan,request
import bag1_movement as m
p=Plan();name='Main Executable'
# The old icon-only map copy has no users after restoring the complete native
# table. Reuse only its 56 bytes, stopping before the select routine at 2DA6C.
assert p.get(name,0x80034704,8)==bytes.fromhex('0580023cfc695e24')
expected={m.CLAMP_HOOK:bytes.fromhex('c8ffbd273400bfaf'),
          m.CLAMP_GUARD:p.get(name,0x800569FC,44)}
for address,code in m.patches().items():
    current=p.get(name,address,len(code))
    assert current==code or current==expected.get(address),(hex(address),'unreviewed movement bytes')
    p.put(name,address,code,'Shared BAG1 anchor and distance-clamp policy')
out=Path('notes/hamm_movement_20261024/workspace_plan.json');out.write_text(json.dumps(p.changes,indent=2)+'\n')
if '--apply' in sys.argv:
    for changes in p.changes.values():
        print(request('patch_bytes',project='BAG2CE_Studio',path='/CE Workspace/Main Executable',
            changes=json.dumps([{k:v for k,v in x.items() if k!='reason'} for x in changes])))
    for attempt in range(5):
        try:
            print(request('save_program',project='BAG2CE_Studio',path='/CE Workspace/Main Executable'));break
        except RuntimeError as e:
            if 'PROGRAM_BUSY' not in str(e) or attempt==4:raise
            time.sleep(.5)
