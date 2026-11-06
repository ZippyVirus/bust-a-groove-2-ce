"""Guarded offline equivalent of `tools/timing_display.py --apply` + BAG2CE_ExportEdits,
for this task worktree only (2026-11-05, css-glyph-persist-20261105).

ce_build verifies the timing receipt against the *worktree's* patches/ghidra/edits.json
(hamm_studio.Plan is offline). The canonical BAG2CE_Studio is shared with concurrent
clients, so this task does not import there. It applies the same guarded plan (timing_display.make(): current bytes
must equal the baseline or the previous receipt) to the worktree's
patches/ghidra/edits.json, recomputing the Game Flow component's change runs exactly
as BAG2CE.export does (maximal runs that differ from the baseline). The integration
owner reconciles canonical Studio from this delta (MULTI_LLM_WORKFLOW.md)."""
import json, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT/'tools'))
import timing_display as T

T.WORK = Path(sys.argv[1])
plan = T.make()                                   # guarded; raises on independent edits
edits_path = ROOT/'patches/ghidra/edits.json'
raw = edits_path.read_bytes(); crlf = b'\r\n' in raw
doc = json.loads(raw)
manifest = json.loads((ROOT/'BAG2_build/generated/ghidra/workspace.json').read_text())
for name in plan.changes:
    comp = next(c for c in manifest['components'] if c['name'] == name)
    before = Path(comp['baseline']).read_bytes()
    base, after = plan.data[name]
    assert len(after) == len(before)
    runs = []; i = 0
    while i < len(before):
        if before[i] == after[i]: i += 1; continue
        s = i; i += 1
        while i < len(before) and before[i] != after[i]: i += 1
        runs.append(dict(offset=s, old=before[s:i].hex(), new=bytes(after[s:i]).hex()))
    out = next(c for c in doc['components'] if c['name'] == name)
    print(name, len(out['changes']), '->', len(runs), 'runs')
    out['changes'] = runs
text = json.dumps(doc, indent=2) + '\n'
edits_path.write_bytes((text.replace('\n', '\r\n') if crlf else text).encode())
T.RECEIPT.write_bytes((T.WORK/'imported.next.json').read_bytes())
T.record_annotations(json.loads(T.RECEIPT.read_text()))
print('verify_import:', T.verify_import()['elf_sha256'])
