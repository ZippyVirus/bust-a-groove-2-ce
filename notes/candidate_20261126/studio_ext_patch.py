"""Bring the canonical Studio's Game Flow Extension program to the newly registered baseline in place (2026-11-26).
BAG2CE_RefreshComponent refuses while the program is open in a CodeBrowser tab, so instead: under the ghidra lock,
select it, read its 16 KB (read_memory, 4 KB at a time), one guarded patch_bytes transaction (old = the live bytes,
new = the manifest baseline, code ranges disassembled again), save, apply the extension's annotations (linked), save,
export, and require every component to equal this checkout's edits.json. The program's stored "BAG2 CE baseline"
option keeps the old digest (RefreshComponent would replace the program at the next refresh: harmless)."""
import json, sys, time, urllib.error, urllib.parse, urllib.request
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import studio_sync as S


def get(endpoint, **params):
    url = 'http://127.0.0.1:8080/' + endpoint + '?' + urllib.parse.urlencode(params)
    with S.HTTP.open(url, timeout=120) as r:
        res = json.load(r)
    if res.get('error'):
        raise RuntimeError(res['error'])
    return res.get('data', res)


ext = next(c for c in S.MANIFEST['components'] if c['name'] == S.EXT)
base, size = int(ext['base'], 16), ext['size']
want = Path(ext['baseline']).read_bytes()
merged = json.loads(S.EDITS.read_text())
with S.ghidra_lock():
    S.request('select_program', dict(project=S.PROJECT, path=ext['project_path']))
    live = bytearray()
    for o in range(0, size, 4096):
        r = get('read_memory', address=f'{base + o:08X}', length=4096)
        hx = r['hex'] if isinstance(r, dict) and 'hex' in r else r
        live += bytes.fromhex(''.join(hx.split()) if isinstance(hx, str) else '')
    assert len(live) == size, (len(live), size)
    changes, i = [], 0
    while i < size:
        if live[i] == want[i]:
            i += 1
            continue
        s = i
        while i < size and live[i] != want[i] and i - s < 1024:
            i += 1
        changes.append(dict(address=f'{base + s:08X}', old=live[s:i].hex(), new=want[s:i].hex(), disassemble=True))
    S.say(f'{len(changes)} ranges, {sum(len(c["old"]) // 2 for c in changes)} bytes differ')
    if changes:
        S.request('patch_bytes', dict(project=S.PROJECT, path=ext['project_path'], changes=json.dumps(changes)))
    report = HERE / 'extension_annotations.txt'
    report.unlink(missing_ok=True)
    S.say(S.script('BAG2CE_ApplyAnnotations.java', [str(S.ROOT / 'decomp/game_flow/extension/annotations.json'),
                                                     'linked', str(report)])[-200:].strip())
    for attempt in range(20):
        try:
            S.request('save_program', dict(project=S.PROJECT, path=ext['project_path']))
            break
        except urllib.error.HTTPError as e:
            if e.code != 409 or attempt == 19:
                raise
            time.sleep(1.5)
    after = S.export_side()
    bad = S.differing(after, merged)
    S.say('components differing from the merged edits:', bad)
    S.request('select_program', dict(project=S.PROJECT, path='/CE Workspace/Character Select'))
    if bad:
        raise SystemExit(1)
S.say('done')
