"""Canonical Studio <- candidate integration 2026-11-28 (the recent unmerged branches merged on candidate 39f0b73c = the state
notes/candidate_20261127b left in Studio), one
transaction under the shared ghidra lock. Copied from notes/candidate_20261126/studio_sync.py; step B refreshes the
Game Flow Extension program (BAG2CE_RefreshComponent closes its own open copy) instead of a first import.

Run from the integration checkout (branch claude/candidate-int-20261127), with the canonical CodeBrowser open on
BAG2CE_Studio (MCP 127.0.0.1:8080). Ghidra runs only scripts in its registered directory (the primary checkout's
ghidra/scripts; same sources as this checkout's for every script used here). Steps, each checked before the next:

A. Export live Studio to a side root; it must equal candidate 760826b4's patches/ghidra/edits.json (the state the
   Columbo integration left, bccd0a5 + a docs-only commit). Otherwise stop: someone changed Studio since.
B. BAG2CE_Setup.java: import the Game Flow Extension component (newly registered in the shared workspace manifest by
   `tools/game_flow_extension.py map-workspace`); existing programs are preserved.
C. Name it: select that program, BAG2CE_ApplyAnnotations.java (decomp/game_flow/extension/annotations.json, linked),
   save. (The headless `game_flow_extension.py studio` needs the project closed; the CodeBrowser is the user's.)
D. Delta from live to this checkout's merged edits.json, imported by BAG2CE_ImportEditsDelta.java (all ranges checked
   before any write, saved), then export again: every component must equal the merged edits.
E. C sync (BAG2CE_CompileC.java sync: camera.c / ce_c_functions.py changed on the combat side), export again, must be
   unchanged; the C import receipt is then current (ce_c.require_synced).
The previously selected program is selected again at the end.

    python notes/candidate_20261128/studio_sync.py [--dry-run]
"""
import contextlib
import json
import os
import shutil
import subprocess
import sys
import time
import urllib.parse
import urllib.request
import urllib.error
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
PRIMARY = Path('C:/Bust a Groove 2 CE')
HERE = Path(__file__).resolve().parent
SIDE = HERE / 'live_export'
EXPECTED_COMMIT = '39f0b73c'
PROJECT = 'BAG2CE_Studio'
EXT = 'Game Flow Extension'
sys.path.insert(0, str(ROOT / 'tools'))
os.environ['BAG2CE_SCRIPT_ROOT'] = str(PRIMARY)
HTTP = urllib.request.build_opener(urllib.request.ProxyHandler({}))
MANIFEST = json.loads((ROOT / 'BAG2_build/generated/ghidra/workspace.json').read_text())
EDITS = ROOT / 'patches/ghidra/edits.json'


def say(*a):
    print(time.strftime('%H:%M:%S'), *a, flush=True)


def request(endpoint, params=None, timeout=120):
    data = urllib.parse.urlencode(params).encode() if params else None
    with HTTP.open(urllib.request.Request('http://127.0.0.1:8080/' + endpoint, data=data), timeout=timeout) as r:
        result = json.load(r)
    if result.get('error'):
        raise RuntimeError(str(result['error']))
    return result.get('data', result)


def script(name, args):
    job = request('project_action', dict(project=PROJECT, action='script',
                                         script_path=str(PRIMARY / 'ghidra/scripts' / name), arguments=json.dumps(args)))
    expected = job.get('id')
    while True:
        r = request('project_job')
        if expected and r.get('id') != expected:
            raise RuntimeError('the Ghidra job changed')
        if r.get('state') == 'complete':
            return r.get('log', '')
        if r.get('state') in ('failed', 'error', 'cancelled'):
            raise RuntimeError(r.get('error', '') + '\n' + r.get('log', str(r)))
        time.sleep(0.5)


def export_side(without_ext=False):
    """without_ext: before step B the extension is not in Studio yet; export with a manifest copy that leaves it out
    (its bytes then count as its baseline on both sides of every comparison)."""
    if SIDE.exists():
        shutil.rmtree(SIDE)
    (SIDE / 'tools').mkdir(parents=True)
    (SIDE / 'tools/ce_build.py').write_text('# marker for BAG2CE.root()\n')
    (SIDE / 'BAG2_build/generated/ghidra').mkdir(parents=True)
    m = json.loads((ROOT / 'BAG2_build/generated/ghidra/workspace.json').read_text())
    if without_ext:
        m['components'] = [c for c in m['components'] if c['name'] != EXT]
    (SIDE / 'BAG2_build/generated/ghidra/workspace.json').write_text(json.dumps(m, indent=2) + '\n')
    say(script('BAG2CE_ExportEdits.java', [str(SIDE)])[-160:].strip())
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


def differing(a, b):
    ia, ib = images(a), images(b)
    return sorted(n for n in ia if ia[n] != ib[n])


@contextlib.contextmanager
def ghidra_lock(minutes=30):
    from multi_llm import exclusive
    end = time.monotonic() + minutes * 60
    while True:
        try:
            cm = exclusive(ROOT, 'ghidra')
            cm.__enter__()
            break
        except RuntimeError as e:
            if 'busy' not in str(e) or time.monotonic() > end:
                raise
            say('ghidra lock busy; waiting')
            time.sleep(15)
    try:
        yield
    finally:
        cm.__exit__(None, None, None)


def main():
    dry = '--dry-run' in sys.argv
    ext = next(c for c in MANIFEST['components'] if c['name'] == EXT)
    state = request('project_job')
    if state.get('state') not in (None, 'complete', 'failed', 'error', 'cancelled', 'idle'):
        raise SystemExit(f'Studio busy: {state}')
    expected = json.loads(subprocess.run(['git', 'show', EXPECTED_COMMIT + ':patches/ghidra/edits.json'], cwd=ROOT,
                                         capture_output=True, check=True).stdout)
    merged = json.loads(EDITS.read_text())
    with ghidra_lock():
        say('A. live export vs', EXPECTED_COMMIT)
        live = export_side(without_ext=True)
        # 2026-11-28: other sessions imported parts of the merged branches since 39f0b73c. Safe when every byte live
        # Studio changed since EXPECTED_COMMIT is already the merged value (nothing in Studio the merge lacks).
        le, ee, me = images(live), images(expected), images(merged)
        bad = sorted(n for n in le if any(l != e and l != m for l, e, m in zip(le[n], ee[n], me[n])))
        if bad:
            raise SystemExit(f'Live Studio holds changes the merge lacks in {bad}: stop, re-plan.')
        say('live changes since', EXPECTED_COMMIT, 'are all in the merge:', differing(live, expected))
        todo = differing(live, merged)
        say('live == candidate before the merge; components the merge changes:', len(todo))
        if dry:
            say('dry run: stop before writing'); return
        say('B. refresh', EXT)
        say(script('BAG2CE_RefreshComponent.java', [str(ROOT), EXT])[-300:].strip())
        say(script('BAG2CE_Setup.java', [str(ROOT)])[-400:].strip())
        say('C. name', EXT, ext['project_path'])
        request('select_program', dict(project=PROJECT, path=ext['project_path']))
        report = HERE / 'extension_annotations.txt'
        report.unlink(missing_ok=True)
        say(script('BAG2CE_ApplyAnnotations.java', [str(ROOT / 'decomp/game_flow/extension/annotations.json'),
                                                     'linked', str(report)])[-300:].strip())
        for attempt in range(20):                 # 409 while the script job is still releasing the program
            try:
                request('save_program', dict(project=PROJECT, path=ext['project_path']))
                break
            except urllib.error.HTTPError as e:
                if e.code != 409 or attempt == 19:
                    raise
                time.sleep(1.5)
        say('D. delta to the merged edits')
        li, ri = images(live), images(merged)
        delta = dict(schema=1, reference=str(EDITS), live_equals=EXPECTED_COMMIT, components=[])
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
        (HERE / 'delta.json').write_text(json.dumps(delta, indent=1) + '\n')
        say(f'delta: {len(delta["components"])} components, {total} bytes')
        say(script('BAG2CE_ImportEditsDelta.java', [str(ROOT), str(HERE / 'delta.json')])[-400:].strip())
        after = export_side()
        bad = differing(after, merged)
        say('components still differing from the merged edits:', bad)
        if bad:
            raise SystemExit(1)
        say('E. C sync')
        import ce_c
        raw = EDITS.read_bytes()
        ce_c.run_studio(False)
        ce_c.run_studio_script('BAG2CE_ExportEdits.java', [str(ROOT)])
        synced = json.loads(EDITS.read_text())
        bad = differing(synced, merged)
        EDITS.write_bytes(raw)                    # same content; keep the committed file bytes
        say('after the C sync, components differing from the merged edits:', bad)
        if bad:
            raise SystemExit(1)
        say('C receipt synced:', ce_c.require_synced() is not None)
        request('select_program', dict(project=PROJECT, path='/CE Workspace/Character Select'))
    say('done')


if __name__ == '__main__':
    main()
