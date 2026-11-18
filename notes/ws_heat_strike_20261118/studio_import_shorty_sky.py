"""Import the Shorty sky edits (ws-shorty-sky, merged with ws-heat-strike) into live Studio (NEW CE integration driver).

    python notes/ws_heat_strike_20261118/studio_import_shorty_sky.py <offline edits.json>

Under the shared ghidra lock: export live Studio and require it to equal the candidate before the merge (HEAD^1);
plan tools/draw_speed_studio.py against it and require exactly the two Shorty edits (the panorama window and the
sprite routine); patch and save; export again and require that only Shorty changed and that its image equals the
offline-staged one the test builds used (<offline edits.json>, from the ws-heat-strike worktree).
"""
import contextlib, json, subprocess, sys, time
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
from ce_c import run_studio_script
from multi_llm import exclusive
EDITS = ROOT / 'patches/ghidra/edits.json'


def components(text):
    return {c['name']: c for c in json.loads(text)['components']}


def git(rev):
    return subprocess.check_output(['git', '-C', str(ROOT), 'show', f'{rev}:patches/ghidra/edits.json'], text=True)


def differing(a, b):
    return sorted(n for n in set(a) | set(b) if a.get(n) != b.get(n))


def image(c):
    b = bytearray(c['size'])
    for q in c['changes']:
        n = bytes.fromhex(q['new'])
        b[q['offset']:q['offset'] + len(n)] = n
    return bytes(b)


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


offline = components(Path(sys.argv[1]).read_text(encoding='utf-8'))
with wait_for('ghidra'):
    run_studio_script('BAG2CE_ExportEdits.java', [str(ROOT)])
    live, before = components(EDITS.read_text(encoding='utf-8')), components(git('HEAD^1'))
    diff = differing(live, before)
    print('live Studio vs HEAD^1, differing components:', diff, flush=True)
    if diff:
        raise SystemExit('Live Studio differs from the candidate before the merge; reconcile before importing.')
    import draw_speed_studio as D
    p = D.plan()
    print('plan:', {k: len(v) for k, v in p.changes.items()}, flush=True)
    assert set(p.changes) == {'Shorty'} and len(p.changes['Shorty']) == 2, p.changes
    D.apply(p)
    run_studio_script('BAG2CE_ExportEdits.java', [str(ROOT)])
    after = components(EDITS.read_text(encoding='utf-8'))
    diff = differing(after, before)
    print('live Studio after import vs HEAD^1, differing components:', diff, flush=True)
    assert diff == ['Shorty'], diff
    assert image(after['Shorty']) == image(offline['Shorty']), 'Shorty differs from the offline-staged image'
    print('Shorty equals the offline-staged image the test builds used', flush=True)
