"""Guarded shared height correction, explicit Studio8080 under ghidra lock."""
from studio_import import *
from bag2font import children
from hamm_studio import Plan
import bag1_stage_presentation as P
edits=ROOT/'patches/ghidra/edits.json';before=json.loads(edits.read_text())
print(script('BAG2CE_ExportEdits.java',[str(ROOT)]),flush=True)
assert json.loads(edits.read_text())==before,'Concurrent Studio byte changes preserved; stop'
old=children(children((ROOT/'BAG2_build/hud_names/prelink/BUST2.BIN').read_bytes())[49])[0][12:]
p=Plan();new=P.compile_helpers();camera,symbols=P.hamm_camera()
new[P.HAMM_CAMERA_C]=camera
sizes={P.FRAMING:0x1c0,P.READY:0x1c0,P.SCALE:0x1c0,P.WRAPPER:0x4c,P.ANGLE:0xb4,
       P.HAMM_CAMERA_C:P.HAMM_CAMERA_END-P.HAMM_CAMERA_C}
for at,code in new.items():
 size=sizes[at];expected=old[at-0x801DB1B8:at-0x801DB1B8+size]
 assert p.get('Hamm - Stage',at,size)==expected,hex(at)
 p.put('Hamm - Stage',at,code+bytes(size-len(code)),
       'Shared bind-scale model offsets and reuse mapped actor scale helper',True)
print(script('BAG2CE_CompileC.java',[str(ROOT),'sync']),flush=True)
apply_plan(p)
for name in ('Frida - Stage','Hamm - Stage'):
 save(next(c['project_path'] for c in p.m['components'] if c['name']==name))
print(script('BAG2CE_ExportEdits.java',[str(ROOT)]),flush=True)
(Path(__file__).parent/'camera_geometry_import.json').write_text(json.dumps(dict(
 endpoint='http://127.0.0.1:8080/',hamm_camera_bytes=len(camera),symbols=symbols,
 helpers={f'{a:08X}':len(b) for a,b in new.items()}),indent=2)+'\n')
