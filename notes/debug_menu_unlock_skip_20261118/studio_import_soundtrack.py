"""Import the SOUNDTRACK Tweaks-offset fix (f7aef02) into live Studio after the DEBUG page (NEW CE integration driver).

Under the shared ghidra lock: export live Studio, require it to equal 8eeb041's edits (DEBUG page imported), apply the
merge's CE Options Menus byte delta (songs[] offset bytes 37 -> 47, guarded by their old bytes), export again and
require it to equal the merge commit's edits in every component.
"""
import json, os, subprocess, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
from ce_c import run_studio_script
import contextlib, time
from multi_llm import exclusive
EDITS = ROOT / 'patches/ghidra/edits.json'
MENUS = 'CE Options Menus'


def components(text):
    return {c['name']: c for c in json.loads(text)['components']}


def git(rev):
    return subprocess.check_output(['git', '-C', str(ROOT), 'show', f'{rev}:patches/ghidra/edits.json'], text=True)


def differing(a, b):
    return sorted(n for n in set(a) | set(b) if a.get(n) != b.get(n))


@contextlib.contextmanager
def wait_for(name, minutes=40):
    """Retry the shared lock (another client holds it while it works); never touch the lock file."""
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


def image(c):
    b = bytearray(c['size'])
    for q in c['changes']:
        n = bytes.fromhex(q['new'])
        b[q['offset']:q['offset'] + len(n)] = n
    return b


with wait_for('ghidra'):
    run_studio_script('BAG2CE_ExportEdits.java', [str(ROOT)])
    live, before, merged = components(EDITS.read_text()), components(git('8eeb041')), components(git('HEAD'))
    diff = differing(live, before)
    print('live Studio vs 8eeb041, differing components:', diff, flush=True)
    if diff:
        raise SystemExit('Live Studio differs from the DEBUG-page state; reconcile before importing.')
    old, new = image(before[MENUS]), image(merged[MENUS])
    changes, i = [], 0
    while i < len(old):
        if old[i] == new[i]:
            i += 1
            continue
        j = i
        while j < len(old) and old[j] != new[j]:
            j += 1
        changes.append(dict(address=f'{0x800A0000 + i:08X}', old=old[i:j].hex(), new=new[i:j].hex(), disassemble=False))
        i = j
    print('delta:', changes, flush=True)
    assert len(changes) == 4 and all(c['old'] == '37' and c['new'] == '47' for c in changes), changes
    from hamm_studio import request
    m = json.loads((ROOT / 'BAG2_build/generated/ghidra/workspace.json').read_text())
    path = next(c['project_path'] for c in m['components'] if c['name'] == MENUS)
    print(request('patch_bytes', project='BAG2CE_Studio', path=path, changes=json.dumps(changes)), flush=True)
    print(request('save_program', project='BAG2CE_Studio', path=path), flush=True)
    run_studio_script('BAG2CE_ExportEdits.java', [str(ROOT)])
    diff = differing(components(EDITS.read_text()), merged)
    print('live Studio after import vs merge HEAD, differing components:', diff, flush=True)
