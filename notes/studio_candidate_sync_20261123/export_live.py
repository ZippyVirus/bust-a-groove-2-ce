"""Export live canonical Studio bytes to a side root (not patches/ghidra/edits.json) and diff them
with a reference edits.json (default: the candidate worktree's).

    python tools/multi_llm.py run --resource ghidra -- python notes/studio_candidate_sync_20261123/export_live.py [OUT_ROOT] [REFERENCE]

OUT_ROOT gets tools/ce_build.py (empty marker) and a copy of the primary workspace.json so
BAG2CE_ExportEdits writes OUT_ROOT/patches/ghidra/edits.json. Run under the ghidra lock.
"""
import json
import shutil
import sys
import time
import urllib.parse
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
HTTP = urllib.request.build_opener(urllib.request.ProxyHandler({}))
OUT = Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / 'notes/studio_candidate_sync_20261123/live_export'
REF = Path(sys.argv[2]) if len(sys.argv) > 2 else Path('C:/workspace/candidate-build-20261112/patches/ghidra/edits.json')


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


def ranges(edits):
    out = {}
    for c in edits['components']:
        b = {}
        for ch in c['changes']:
            o = ch['offset']
            for i, v in enumerate(bytes.fromhex(ch['new'])):
                b[o + i] = v
        out[c['name']] = b
    return out


def main():
    (OUT / 'tools').mkdir(parents=True, exist_ok=True)
    (OUT / 'tools/ce_build.py').write_text('# marker for BAG2CE.root()\n')
    (OUT / 'BAG2_build/generated/ghidra').mkdir(parents=True, exist_ok=True)
    shutil.copy2(ROOT / 'BAG2_build/generated/ghidra/workspace.json', OUT / 'BAG2_build/generated/ghidra/workspace.json')
    state = request('project_job')
    if state.get('state') not in (None, 'complete', 'failed', 'error', 'cancelled', 'idle'):
        raise SystemExit(f'Studio busy: {state}')
    print(script('BAG2CE_ExportEdits.java', [str(OUT)])[-400:])
    live = json.loads((OUT / 'patches/ghidra/edits.json').read_text())
    ref = json.loads(REF.read_text())
    lr, rr = ranges(live), ranges(ref)
    report = {}
    for name in sorted(set(lr) | set(rr)):
        a, b = lr.get(name, {}), rr.get(name, {})
        if a == b:
            continue
        missing = sum(1 for k in b if a.get(k) != b[k])
        extra = sum(1 for k in a if k not in b)
        report[name] = dict(differ_or_missing_in_live=missing, live_only=extra)
    print(json.dumps(report, indent=1))
    print('components differing:', len(report))


if __name__ == '__main__':
    main()
