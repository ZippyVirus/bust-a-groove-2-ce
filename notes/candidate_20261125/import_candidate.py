"""Bring live canonical Studio bytes up to a reference edits.json (candidate), one locked transaction.

    python tools/multi_llm.py run --resource ghidra -- python notes/studio_candidate_sync_20261123/import_candidate.py [--dry-run]

1. Export live Studio to a side root (never patches/ghidra/edits.json) and require it to equal EXPECTED
   (the live state recorded before planning: candidate 8d7fc2e's edits.json).
2. Delta = every byte where baseline+reference differs from baseline+live, as guarded ranges
   (old = live bytes, new = reference bytes). Written to delta.json.
3. BAG2CE_ImportEditsDelta.java imports it (all ranges checked before any write), then export again and
   require the live bytes to equal the reference in every component.
"""
import json
import shutil
import subprocess
import sys
import time
import urllib.parse
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
HERE = Path(__file__).resolve().parent
HTTP = urllib.request.build_opener(urllib.request.ProxyHandler({}))
REFERENCE = Path('C:/workspace/candidate-build-20261112/patches/ghidra/edits.json')
EXPECTED_COMMIT = '2b33eb37d73697d4a52888ac542ee8bb9847af01'   # candidate before Columbo (1G); live Studio equalled it 2026-11-25
SIDE = HERE / 'live_export'
MANIFEST = json.loads((ROOT / 'BAG2_build/generated/ghidra/workspace.json').read_text())


def request(endpoint, params=None):
    data = urllib.parse.urlencode(params).encode() if params else None
    with HTTP.open(urllib.request.Request('http://127.0.0.1:8080/' + endpoint, data=data), timeout=120) as r:
        result = json.load(r)
    if result.get('error'):
        raise RuntimeError(str(result['error']))
    return result.get('data', result)


def script(name, args):
    job = request('project_action', dict(project='BAG2CE_Studio', action='script',
                                         script_path=str(ROOT / 'ghidra/scripts' / name),
                                         arguments=json.dumps(args)))
    expected = job.get('id')
    while True:
        r = request('project_job')
        if expected and r.get('id') != expected:
            raise RuntimeError('the Ghidra job changed')
        if r.get('state') == 'complete':
            return r.get('log', '')
        if r.get('state') in ('failed', 'error', 'cancelled'):
            raise RuntimeError(r.get('log', str(r)))
        time.sleep(0.5)


def export_side():
    (SIDE / 'tools').mkdir(parents=True, exist_ok=True)
    (SIDE / 'tools/ce_build.py').write_text('# marker for BAG2CE.root()\n')
    (SIDE / 'BAG2_build/generated/ghidra').mkdir(parents=True, exist_ok=True)
    shutil.copy2(ROOT / 'BAG2_build/generated/ghidra/workspace.json', SIDE / 'BAG2_build/generated/ghidra/workspace.json')
    print(script('BAG2CE_ExportEdits.java', [str(SIDE)])[-200:].strip(), flush=True)
    return json.loads((SIDE / 'patches/ghidra/edits.json').read_text())


def images(edits):
    out = {}
    by = {c['name']: c for c in edits['components']}
    for c in MANIFEST['components']:
        b = bytearray(Path(c['baseline']).read_bytes())
        for q in by.get(c['name'], {}).get('changes', []):
            o, old, new = q['offset'], bytes.fromhex(q['old']), bytes.fromhex(q['new'])
            assert b[o:o + len(old)] == old, (c['name'], o)
            b[o:o + len(new)] = new
        out[c['name']] = b
    return out


def components_key(edits):
    return json.dumps(edits['components'], sort_keys=True)


def main():
    dry = '--dry-run' in sys.argv
    state = request('project_job')
    if state.get('state') not in (None, 'complete', 'failed', 'error', 'cancelled', 'idle'):
        raise SystemExit(f'Studio busy: {state}')
    expected = json.loads(subprocess.run(['git', 'show', EXPECTED_COMMIT + ':patches/ghidra/edits.json'],
                                         cwd=ROOT, capture_output=True, check=True).stdout)
    live = export_side()
    if components_key(live) != components_key(expected):
        raise SystemExit('Live Studio changed since planning (no longer equals 2b33eb3). Re-plan.')
    ref = json.loads(REFERENCE.read_text())
    if ref['profile'] != live['profile']:
        raise SystemExit('profile differs')
    li, ri = images(live), images(ref)
    delta = dict(schema=1, reference=str(REFERENCE), live_equals=EXPECTED_COMMIT, components=[])
    total = 0
    for c in MANIFEST['components']:
        a, b, base = li[c['name']], ri[c['name']], int(c['base'], 16)
        changes, i = [], 0
        while i < len(a):
            if a[i] == b[i]:
                i += 1
                continue
            s = i
            while i < len(a) and a[i] != b[i] and i - s < 4096:
                i += 1
            changes.append(dict(address=f'{base + s:08X}', old=a[s:i].hex(), new=b[s:i].hex()))
            total += i - s
        if changes:
            delta['components'].append(dict(name=c['name'], changes=changes))
            print(f"{c['name']}: {len(changes)} ranges, {sum(len(x['old']) // 2 for x in changes)} bytes")
    (HERE / 'delta.json').write_text(json.dumps(delta, indent=1) + '\n')
    print('delta bytes', total, '->', HERE / 'delta.json', flush=True)
    if dry:
        return
    print(script('BAG2CE_ImportEditsDelta.java', [str(ROOT), str(HERE / 'delta.json')])[-600:].strip(), flush=True)
    after = export_side()
    ai = images(after)
    bad = [n for n in ri if ai[n] != ri[n]]
    print('components still differing from the reference:', bad)
    if bad:
        raise SystemExit(1)
    print('Live Studio bytes now equal the reference in every component.')


if __name__ == '__main__':
    main()
