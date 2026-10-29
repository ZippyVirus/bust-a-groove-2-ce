"""Guarded Studio hook and Options geometry updates for supplied select assets."""
import sys, json, time
from pathlib import Path
sys.path.insert(0,'tools')
from hamm_studio import Plan, request
import burger_select as burger
import build_options_menus as menus

p=Plan()
assert p.get('Main Executable',0x8002D9D4,4).hex() in ('40a00208','00e80208')
p.jump('Main Executable',0x8002D9D4,burger.SETUP,why='Upload Burger Dog select assets before Hamm setup')
p.jump('Select Extension',0x800A211C,burger.IDENTITY,why='Burger Dog uses Hamm gameplay and costume choice')
desired=menus.extension('menus.c')
base,current=p.data['CE Options Menus']
# Code only. Preserve the independently edited title palettes and all assets.
start=None
for off in range(0,0x3F04,4):
    changed=off<0x3F00 and current[off:off+4]!=desired[off:off+4]
    if changed and start is None:start=off
    if start is not None and not changed:
        p.put('CE Options Menus',base+start,desired[start:off],
              'Raise title eight pixels and widen horizontal draw scale');start=None
Path('notes/select_updates_20261025/studio_plan.json').write_text(json.dumps(p.changes,indent=2)+'\n')
if '--apply' in sys.argv:
    for name,changes in p.changes.items():
        path=next(c['project_path'] for c in p.m['components'] if c['name']==name)
        print(request('patch_bytes',project='BAG2CE_Studio',path=path,
                      changes=json.dumps([{k:v for k,v in c.items() if k!='reason'} for c in changes])))
        for attempt in range(5):
            try:
                print(request('save_program',project='BAG2CE_Studio',path=path));break
            except RuntimeError as error:
                if 'PROGRAM_BUSY' not in str(error) or attempt==4:raise
                time.sleep(.5)

