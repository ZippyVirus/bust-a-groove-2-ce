"""Guarded menu source import and native-size lettering into existing slots."""
import json,sys,struct,time
from pathlib import Path
sys.path.insert(0,'tools')
from hamm_studio import Plan,request
import build_options_menus as m
p=Plan();name='CE Options Menus';base,current=p.data[name]
desired=m.extension('menus.c')
start=None
for i in range(0,0x3F00+4,4):
 changed=i<0x3F00 and current[i:i+4]!=desired[i:i+4]
 if changed and start is None:start=i
 if start is not None and not changed:
  p.put(name,base+start,desired[start:i],'Native Options heading 1:1 draw geometry');start=None
for page,label in m.NAMES.items():
 pointer=struct.unpack_from('<I',current,0x3F00+page*8)[0]
 # Capacity is the frozen original allocation, not a previous smaller TIM's
 # current header. Reviewed revisions may use more of the same allocation.
 oldsize=len((m.ROOT/f'tools/assets/options/{label}.tim').read_bytes())
 raw=bytearray((m.ROOT/f'tools/assets/options/retail/{label}.tim').read_bytes())
 assert len(raw)<=oldsize,(label,len(raw),oldsize)
 struct.pack_into('<2H',raw,12,960,511);struct.pack_into('<2H',raw,56,960,256)
 w,h=struct.unpack_from('<2H',raw,60)
 p.put(name,pointer,bytes(raw)+bytes(oldsize-len(raw)),'Native palette and calibrated outline/size: '+label,False)
 p.put(name,base+0x3F00+page*8+4,struct.pack('<2H',w*4,h),'Native-resolution title descriptor: '+label,False)
Path('notes/options_vs_debug_20261025/heading_plan.json').write_text(json.dumps(p.changes,indent=2)+'\n')
if '--apply' in sys.argv:
 for changes in p.changes.values():
  # Code and following data ranges are independent guarded transactions.
  chunks=[]
  for change in changes:
   for off in range(0,len(bytes.fromhex(change['new'])),2048):
    part=dict(change);part['address']=f"{int(change['address'],16)+off:08X}";part['old']=change['old'][off*2:(off+2048)*2];part['new']=change['new'][off*2:(off+2048)*2];chunks.append(part)
  for index,change in enumerate(chunks):
   for attempt in range(8):
    try:
     print(request('patch_bytes',project='BAG2CE_Studio',path=next(c['project_path'] for c in p.m['components'] if c['name']==name),changes=json.dumps([{k:v for k,v in change.items() if k!='reason'}])));break
    except RuntimeError as e:
     if 'PROGRAM_BUSY' not in str(e) or attempt==7:raise
     time.sleep(.5)
  for attempt in range(5):
   try:print(request('save_program',project='BAG2CE_Studio',path=next(c['project_path'] for c in p.m['components'] if c['name']==name)));break
   except RuntimeError as e:
    if 'PROGRAM_BUSY' not in str(e) or attempt==4:raise
    time.sleep(.5)
