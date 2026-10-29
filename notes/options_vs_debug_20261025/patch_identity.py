"""Guarded campaign visual-identity helper, alongside the shared debug init."""
import sys,json,time
from pathlib import Path
sys.path.insert(0,'tools')
from hamm_studio import Plan,request
from frida_extasm import ExtAssembler
p=Plan();a=ExtAssembler(0x8002DB10)
a.add('''lw a1, 0(v0)
 lui t0, 0x8006
 addu t0, t0, a0
 lbu t0, -0x4a8(t0)
 bne a1, zero, done
 sltiu t0, t0, 2
 bne t0, zero, done
 nop
 li a1, -1
done:
 jr ra
 nop
''')
code=a.finish();assert len(code)<=56
# This tail of the original dead library function remains untouched. Existing
# Frida helpers occupy the preceding ranges; new C debug-init ends at DB10.
c=next(c for c in p.m['components'] if c['name']=='Main Executable')
base=int(c['base'],16);baseline=Path(c['baseline']).read_bytes();old=baseline[0x8002DB10-base:0x8002DB10-base+len(code)]
assert p.get('Main Executable',0x8002DB10,len(code)) in (old,code)
p.put('Main Executable',0x8002DB10,code,'Visual identity: Heat host costumes >=2 are not native Heat mirrors')
p.jump('Game Flow',0x800963E4,0x8002DB10,True,'Resolve physical character identity before campaign mirror check')
Path('notes/options_vs_debug_20261025/identity_plan.json').write_text(json.dumps(p.changes,indent=2)+'\n')
if '--apply' in sys.argv:
 for name,changes in p.changes.items():
  path=next(c['project_path'] for c in p.m['components'] if c['name']==name)
  print(request('patch_bytes',project='BAG2CE_Studio',path=path,changes=json.dumps([{k:v for k,v in x.items() if k!='reason'} for x in changes])))
  for attempt in range(5):
   try:print(request('save_program',project='BAG2CE_Studio',path=path));break
   except RuntimeError as e:
    if 'PROGRAM_BUSY' not in str(e) or attempt==4:raise
    time.sleep(.5)
