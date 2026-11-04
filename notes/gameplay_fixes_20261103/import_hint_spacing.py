"""Import only the timing C change; preserve every other Studio component."""
from studio_import import *
import timing_display as timing
before=json.loads((ROOT/'patches/ghidra/edits.json').read_text())
print(script('BAG2CE_ExportEdits.java',[str(ROOT)]),flush=True)
assert json.loads((ROOT/'patches/ghidra/edits.json').read_text())==before
p=timing.make();apply_plan(p)
timing.RECEIPT.write_bytes((timing.WORK/'imported.next.json').read_bytes())
timing.record_annotations(json.loads(timing.RECEIPT.read_text()))
save('/CE Workspace/Game Flow')
print(script('BAG2CE_ExportEdits.java',[str(ROOT)]),flush=True)
print(script('BAG2CE_CompileC.java',[str(ROOT),'sync']),flush=True)
after=json.loads((ROOT/'patches/ghidra/edits.json').read_text())
def components(doc):return {c['name']:c for c in doc['components']}
a,b=components(before),components(after)
for name in a.keys()|b.keys():
 if name!='Game Flow':assert a.get(name)==b.get(name),('unrelated C sync byte change',name)
print('Only Game Flow bytes changed; native MISS remains at180 and blue attack hint moves to170.',flush=True)
