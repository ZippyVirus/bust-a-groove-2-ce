from pathlib import Path
import json,hashlib
root=Path('.')
receipt=json.loads(Path('BAG2_build/candidate/BUILD.json').read_text())
sha=lambda p:hashlib.file_digest(open(p,'rb'),'sha256').hexdigest()
checks={n:sha(Path('BAG2_build/candidate')/n)==receipt[n] for n in ('BAG2CE_USA.bin','BAG2CE_USA.cue','BAG2CE_USA.xml','MANIFEST.txt')}
checks['ghidra_edits']=sha('patches/ghidra/edits.json')==receipt['ghidra_edits']
checks['port_compatibility']=sha('BAG2_build/candidate/PORT_COMPATIBILITY.json')==receipt['port_compatibility']
import sys
sys.path.insert(0,'tools')
import ce_c
ce_c.require_synced();checks['c_source']=True
Path('notes/options_vs_debug_20261025/build_verification.json').write_text(json.dumps(checks,indent=2)+'\n')
print(receipt['BAG2CE_USA.bin']);print(checks)
assert all(checks.values())
