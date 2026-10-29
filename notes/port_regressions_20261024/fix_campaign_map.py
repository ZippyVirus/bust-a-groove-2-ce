"""Restore the complete native route-map UV table through guarded Studio edits."""
import json,sys,time
from pathlib import Path
sys.path.insert(0,'tools')
from hamm_studio import Plan,request
p=Plan();name='Main Executable';address=0x80034704
# The original table already has Frida's spare-cell rectangle (216,21,35,21)
# AND the five route-connector rectangles following the fourteen icon entries.
# The earlier relocated copy preserved only the icon entries, so connector
# reads at +56 consumed the following character-select routine as UV records.
retail=(Path('extracted/USA/SLUS_011.59').read_bytes())[0x800:]
assert p.get(name,0x800569FC,76)==retail[0x469FC:0x46A48]
desired=retail[address-0x80010000:address-0x80010000+8]
assert p.get(name,address,8) in (bytes.fromhex('0380023c34da5e24'),desired)
p.put(name,address,desired,'Use complete native map UV table including connectors')
Path('notes/port_regressions_20261024/campaign_map_plan.json').write_text(json.dumps(p.changes,indent=2)+'\n')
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
