"""Guarded Studio import. Frozen generator baselines and all art stay intact."""
import json,sys,struct,time
from pathlib import Path
sys.path.insert(0,'tools')
from hamm_studio import Plan,request
import build_options_menus as menus
import build_debug_menu as pages
HERE=Path(__file__).parent
p=Plan()
name='CE Options Menus';base,current=p.data[name]
before=(HERE/'code_before.bin').read_bytes()
assert bytes(current[:0x3f00])==before, 'Independent Studio code edits need reconciliation'
desired=menus.extension('menus.c')
symbols=json.loads((menus.WORK/'symbols.json').read_text())
for offset in range(0,0x3f00,2048):
 p.put(name,base+offset,desired[offset:min(offset+2048,0x3f00)],
       'Native popup animation and top-aligned Soundtrack rows')
name='CE Options Pages'
# CHARACTER POOL previously relocated the popup hook to resident Main code.
# Replace the caller, preserving the old resident allocation and its neighbors.
assert p.get('Title and Options',0x80092864,4)==struct.pack('<I',0x0c00bba1)
p.jump('Title and Options',0x80092864,symbols['CE_MenuPopupHook'],True,
       'Share native popup growth at the original pre-panel draw phase')
# The normal text entry has an adjacent shade-aware entry used by CHARACTER
# POOL. Redirect its callers so the shade-aware entry remains byte-identical.
base,current=p.data[name]
text=0x8009e544
sites=[]
for i in range(0,0x68c,4):
 w=struct.unpack_from('<I',current,i)[0]
 if w>>26 in (2,3) and (w&0x3ffffff)<<2|0x80000000==text:
  sites.append(base+i)
  p.jump(name,base+i,symbols['CE_MenuText'],w>>26==3,
         'Apply Soundtrack visual row offset')
assert sites==[0x8009e3e0,0x8009e408,0x8009e500],sites
# Only the final popup-text guard, immediately before its popup_bit call.
start=0x8009e364;end=0x8009e418
needle=struct.pack('<3I',0x92080001,0,0x11000000)[:8]
current=p.get(name,start,end-start)
sites=[start+i for i in range(0,len(current)-8,4) if current[i:i+8]==needle]
assert len(sites)==1,sites
site=sites[0]
p.jump(name,site,symbols['CE_MenuPopupReady'],True,'Reveal choices after native growth completes')
p.word(name,site+4,0,'Call delay slot')
w=int.from_bytes(p.get(name,site+8,4),'little')
assert w>>21&31==8
p.word(name,site+8,(w&~(31<<21))|(2<<21),'Test ready return v0 after the call')
(HERE/'import_plan.json').write_text(json.dumps(p.changes,indent=2)+'\n')
for name,changes in p.changes.items():
 path=next(c['project_path'] for c in p.m['components'] if c['name']==name)
 print(request('patch_bytes',project='BAG2CE_Studio',path=path,
  changes=json.dumps([{k:v for k,v in c.items() if k!='reason'} for c in changes])))
 for attempt in range(8):
  try:
   print(request('save_program',project='BAG2CE_Studio',path=path));break
  except RuntimeError as error:
   if 'PROGRAM_BUSY' not in str(error) or attempt==7:raise
   time.sleep(.5)

