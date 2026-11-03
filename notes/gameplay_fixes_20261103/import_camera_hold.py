"""Guarded shared camera update, under multi_llm ghidra lock, endpoint 8080."""
import json,shutil,subprocess
from pathlib import Path
from studio_import import ROOT,request,script,save,apply_plan
import sys
sys.path.insert(0,str(ROOT/'tools'))
import bag1_stage_presentation as P,frida_camera,hamm_stage
from hamm_studio import Plan

edits=ROOT/'patches/ghidra/edits.json';before=json.loads(edits.read_text())
backup=Path(__file__).parent/'studio_reads/before_camera_hold_export.json'
backup.write_bytes(edits.read_bytes())
print(script('BAG2CE_ExportEdits.java',[str(ROOT)]),flush=True)
assert json.loads(edits.read_text())==before,'Concurrent Studio bytes changed; reviewed export preserved'

# Compile the previous committed C in a separate generated source tree, so its
# exact code is the expected-old guard. Never replace a frozen baseline.
oldroot=P.WORK/'previous_source'
relative=Path('decomp/frida_stage/readable/camera.c')
(oldroot/relative).parent.mkdir(parents=True,exist_ok=True)
(oldroot/relative).write_bytes(subprocess.check_output(['git','show','HEAD:'+relative.as_posix()],cwd=ROOT))
for name in ('bag1_presentation.h','bag1_camera_pose.h'):
    shutil.copyfile(ROOT/relative.parent/name,oldroot/relative.parent/name)
_,timing=hamm_stage.chart()
report=frida_camera.build(P.HAMM_CAMERA_BASE,timing)[2]
source_root=P.ROOT
try:
    P.ROOT=oldroot
    old,_=P.compile_camera(P.HAMM_CAMERA_C,P.HAMM_CAMERA_BASE,report,P.WORK/'previous_code')
finally:P.ROOT=source_root
new,symbols=P.hamm_camera();size=P.HAMM_CAMERA_END-P.HAMM_CAMERA_C
p=Plan();current=p.get('Hamm - Stage',P.HAMM_CAMERA_C,size)
assert current==old+bytes(size-len(old)),'Hamm camera changed outside the committed source'
p.put('Hamm - Stage',P.HAMM_CAMERA_C,new+bytes(size-len(new)),
      'Hold last BAG1 camera during native song-end wait',True)

# Frida's corresponding code uses the existing C import receipts and guards.
print(script('BAG2CE_CompileC.java',[str(ROOT),'sync']),flush=True)
apply_plan(p)
print(script('BAG2CE_ApplyAnnotations.java',[str(ROOT/'decomp/frida_stage/annotations.json'),'studio']),flush=True)
for name in ('Frida - Stage','Hamm - Stage'):
    save(next(c['project_path'] for c in p.m['components'] if c['name']==name))
print(script('BAG2CE_ExportEdits.java',[str(ROOT)]),flush=True)
(Path(__file__).parent/'camera_hold_import.json').write_text(json.dumps(dict(
    endpoint='http://127.0.0.1:8080/',old_bytes=len(old),new_bytes=len(new),
    address=f'{P.HAMM_CAMERA_C:08X}',symbols=symbols),indent=2)+'\n')
