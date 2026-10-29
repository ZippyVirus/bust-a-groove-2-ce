"""Compile the staged ce_pages.c with the staged payload compiler (no shared files touched)."""
import json, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
sys.path.insert(0, str(HERE)); sys.path.insert(0, str(ROOT/'tools'))
import ce_c_payload as p
p.ROOT, p.OPTIONS = ROOT, ROOT/'decomp/options/readable'
source = Path(sys.argv[1]) if len(sys.argv) > 1 else HERE/'ce_pages.c'
payload, sym, layout, r = p.compile_payload(source, HERE/'out')
import ce_ghidra
r['packed_size'] = len(ce_ghidra.lz_encode(payload))
(HERE/'out/symbols.json').write_text(json.dumps(r['symbols'], indent=1) + '\n')
print(json.dumps(dict({k: r[k] for k in ('size', 'packed_size', 'payload_sha256', 'symbols', 'used_bindings')}, layout=layout), indent=1))
