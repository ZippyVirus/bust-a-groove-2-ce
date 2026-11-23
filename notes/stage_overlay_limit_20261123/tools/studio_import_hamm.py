"""Import the Hamm - Stage `.far` move (tools/hamm_floor.py, 2026-11-23) into canonical Studio. NEW CE 2026-11-23.

    python tools/multi_llm.py run --resource ghidra -- python <this> [--dry-run]

Recipe of notes/studio_candidate_sync_20261123/import_candidate.py, limited to one component:
1. Export live Studio to a side root (never patches/ghidra/edits.json); require live Hamm - Stage to equal the
   Hamm - Stage edits of candidate e4af895 (before the fix). Other components are reported, never touched.
2. Delta = the bytes where baseline + reference (candidate 5d3d0cd) differs from baseline + live, Hamm - Stage only.
3. ghidra/scripts/BAG2CE_ImportEditsDelta.java (guarded: every old range checked before any write; code ranges
   disassembled again), then export again and require live Hamm - Stage to equal the reference.
"""
import json
import shutil
import subprocess
import sys
import time
import urllib.parse
import urllib.request
from pathlib import Path

PRIMARY = Path('C:/Bust a Groove 2 CE')                 # Ghidra runs the CE scripts from the primary checkout
CANDIDATE = Path('C:/workspace/candidate-build-20261112')
HERE = Path(__file__).resolve().parent
SIDE = HERE.parent / 'studio_live_export'
COMPONENT = 'Hamm - Stage'
BEFORE, AFTER = 'e4af895', '5d3d0cd'
HTTP = urllib.request.build_opener(urllib.request.ProxyHandler({}))
MANIFEST = json.loads((PRIMARY / 'BAG2_build/generated/ghidra/workspace.json').read_text())


def request(endpoint, params=None):
    data = urllib.parse.urlencode(params).encode() if params else None
    with HTTP.open(urllib.request.Request('http://127.0.0.1:8080/' + endpoint, data=data), timeout=120) as r:
        result = json.load(r)
    if result.get('error'):
        raise RuntimeError(str(result['error']))
    return result.get('data', result)


def script(name, args):
    job = request('project_action', dict(project='BAG2CE_Studio', action='script',
                                         script_path=str(PRIMARY / 'ghidra/scripts' / name),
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
    shutil.copy2(PRIMARY / 'BAG2_build/generated/ghidra/workspace.json', SIDE / 'BAG2_build/generated/ghidra/workspace.json')
    print(script('BAG2CE_ExportEdits.java', [str(SIDE)])[-200:].strip(), flush=True)
    return json.loads((SIDE / 'patches/ghidra/edits.json').read_text())


def at(commit):
    return json.loads(subprocess.run(['git', 'show', commit + ':patches/ghidra/edits.json'], cwd=CANDIDATE,
                                     capture_output=True, check=True).stdout)


def image(edits, name):
    c = next(x for x in MANIFEST['components'] if x['name'] == name)
    b = bytearray(Path(c['baseline']).read_bytes())
    for q in next((x for x in edits['components'] if x['name'] == name), {}).get('changes', []):
        o, old, new = q['offset'], bytes.fromhex(q['old']), bytes.fromhex(q['new'])
        assert b[o:o + len(old)] == old, (name, o)
        b[o:o + len(new)] = new
    return b, int(c['base'], 16)


def main():
    dry = '--dry-run' in sys.argv
    state = request('project_job')
    if state.get('state') not in (None, 'complete', 'failed', 'error', 'cancelled', 'idle'):
        raise SystemExit(f'Studio busy: {state}')
    live, before, ref = export_side(), at(BEFORE), at(AFTER)
    drift = [c['name'] for c in MANIFEST['components'] if image(live, c['name'])[0] != image(before, c['name'])[0]]
    print('components where live Studio differs from candidate', BEFORE, '(reported, not touched):', drift)
    a, base = image(live, COMPONENT)
    if a != image(before, COMPONENT)[0]:
        raise SystemExit(f'live {COMPONENT} is not candidate {BEFORE}\'s: re-plan')
    b, _ = image(ref, COMPONENT)
    changes, i = [], 0
    while i < len(a):
        if a[i] == b[i]:
            i += 1
            continue
        s = i
        while i < len(a) and a[i] != b[i]:
            i += 1
        changes.append(dict(address=f'{base + s:08X}', old=a[s:i].hex(), new=b[s:i].hex()))
    delta = dict(schema=1, reference=f'candidate {AFTER}', live_equals=f'candidate {BEFORE} ({COMPONENT})',
                 components=[dict(name=COMPONENT, changes=changes)])
    (HERE.parent / 'studio_delta.json').write_text(json.dumps(delta, indent=1) + '\n', newline='\n')
    print(f'{COMPONENT}: {len(changes)} ranges, {sum(len(x["old"]) // 2 for x in changes)} bytes:',
          [(x['address'], len(x['old']) // 2) for x in changes], flush=True)
    if dry:
        return
    print(script('BAG2CE_ImportEditsDelta.java', [str(PRIMARY), str(HERE.parent / 'studio_delta.json')])[-600:].strip(),
          flush=True)
    after = export_side()
    if image(after, COMPONENT)[0] != b:
        raise SystemExit(f'live {COMPONENT} still differs from candidate {AFTER}')
    still = [c['name'] for c in MANIFEST['components'] if c['name'] != COMPONENT
             and image(after, c['name'])[0] != image(live, c['name'])[0]]
    print(f'Live {COMPONENT} now equals candidate {AFTER}; other components unchanged: {not still} {still}')


if __name__ == '__main__':
    main()
