"""Refresh the final checkout's C receipt against the already verified live bytes."""
from studio_import import *
edits=ROOT/'patches/ghidra/edits.json';before=json.loads(edits.read_text())
print(script('BAG2CE_CompileC.java',[str(ROOT),'sync']),flush=True)
print(script('BAG2CE_ExportEdits.java',[str(ROOT)]),flush=True)
assert json.loads(edits.read_text())==before,'Review any unexpected byte delta before building'
import ce_c,timing_display
receipt=ce_c.require_synced();timing=timing_display.verify_import()
report=dict(endpoint='http://127.0.0.1:8080/',project='BAG2CE_Studio',
    source_commit=__import__('subprocess').check_output(['git','rev-parse','HEAD'],text=True).strip(),
    live_export_unchanged=True,studio_sha256=hashlib.sha256(edits.read_bytes()).hexdigest(),
    c_inputs=receipt['inputs'],timing=timing)
(Path(__file__).parent/'integration_source_receipts.json').write_text(json.dumps(report,indent=2)+'\n')
print('Live byte union and final C/timing receipts verified',flush=True)
