"""Re-sync the C import receipt from this checkout without changing Studio (integration helper, 2026-11-18).

Under the shared ghidra lock: keep the current patches/ghidra/edits.json (the merged state after the Shorty import),
run the C sync (BAG2CE_CompileC.java 'sync', which re-imports this checkout's C and writes
BAG2_build/generated/c_source/applied.json), export Studio again and require every component to be unchanged.
"""
import contextlib, json, sys, time
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import ce_c
from multi_llm import exclusive
EDITS = ROOT / 'patches/ghidra/edits.json'


def components(text):
    return {c['name']: c for c in json.loads(text)['components']}


@contextlib.contextmanager
def wait_for(name, minutes=40):
    end = time.monotonic() + minutes * 60
    while True:
        try:
            cm = exclusive(ROOT, name)
            cm.__enter__()
            break
        except RuntimeError as e:
            if 'busy' not in str(e) or time.monotonic() > end:
                raise
            time.sleep(15)
    try:
        yield
    finally:
        cm.__exit__(None, None, None)


expected = components(EDITS.read_text(encoding='utf-8'))
raw = EDITS.read_bytes()
with wait_for('ghidra'):
    ce_c.run_studio(False)
    ce_c.run_studio_script('BAG2CE_ExportEdits.java', [str(ROOT)])
    after = components(EDITS.read_text(encoding='utf-8'))
    diff = sorted(n for n in set(after) | set(expected) if after.get(n) != expected.get(n))
    print('after the C sync, components differing from the merged edits:', diff, flush=True)
    assert not diff, diff
EDITS.write_bytes(raw)          # same content; keep the committed line endings
print('receipt synced:', ce_c.require_synced() is not None)
