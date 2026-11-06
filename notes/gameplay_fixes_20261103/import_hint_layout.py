"""Guarded revised hint layout and retail Combo placement; Studio8080 lock required."""
from studio_import import *
import timing_display as timing
from bag2font import children
edits=ROOT/'patches/ghidra/edits.json';before=json.loads(edits.read_text())
print(script('BAG2CE_ExportEdits.java',[str(ROOT)]),flush=True)
assert json.loads(edits.read_text())==before,'Concurrent Studio bytes preserved; stop'
p=timing.make()
native=children((ROOT/'extracted/USA/BUST2.BIN').read_bytes())[4][12:]
at=0x800913E8;retail=native[at-0x8008F6C0:at-0x8008F6C0+4]
assert retail==bytes.fromhex('a6000224')
assert p.get('Game Flow',at,4) in (bytes.fromhex('92000224'),retail)
p.put('Game Flow',at,retail,'Restore original Combo/freeze y166',True)
apply_plan(p)
timing.RECEIPT.write_bytes((timing.WORK/'imported.next.json').read_bytes())
timing.record_annotations(json.loads(timing.RECEIPT.read_text()))
save('/CE Workspace/Game Flow')
print(script('BAG2CE_ExportEdits.java',[str(ROOT)]),flush=True)
print(script('BAG2CE_CompileC.java',[str(ROOT),'sync']),flush=True)
after=json.loads(edits.read_text())
a={c['name']:c for c in before['components']};b={c['name']:c for c in after['components']}
for name in a.keys()|b.keys():
 if name!='Game Flow':assert a.get(name)==b.get(name),('unrelated component changed',name)
print('Only Game Flow changed. Retail Combo word restored; explicit remaps preserved.',flush=True)
