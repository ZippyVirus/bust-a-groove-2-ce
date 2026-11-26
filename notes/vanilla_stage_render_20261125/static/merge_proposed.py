"""Merge a pass's annotations_proposed.json into the component annotation files (additive, idempotent).

    python notes/vanilla_stage_render_20261125/static/merge_proposed.py <proposed.json> <MARK> [--live <note>]

Routing by "component": Main Executable -> decomp/main_executable/annotations.json (externals/globals);
Game Flow -> decomp/game_flow/annotations.json (sections[0].functions by entry, globals); Stage Play ->
decomp/endings/annotations.json (sections[0].functions, globals); character overlays (names with " - P1"/" - P2" or
"overlay" of a character) -> decomp/character_overlays/annotations.json (created if missing; component kept per entry);
stage overlays -> decomp/stage_overlays/annotations.json. Existing entries (same address, same component) keep their
fields: the new evidence is appended once under MARK and confidence only rises. Each file keeps its own line ending and
indent. A function vs a data item comes from "kind", else a name starting with g_ is data.
"""
import json, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
ORDER = {'Unknown': 0, 'Likely': 1, 'Confirmed': 2}


def load(path):
    if not path.exists():
        return {'schema': 1, 'about': 'Retail character-overlay routines and data (USA), decompiled 2026-11-25 '
                'in the vanilla passes; component per entry.', 'globals': [], 'externals': []}, b'\n', 1
    raw = path.read_bytes()
    eol = b'\r\n' if b'\r\n' in raw[:200] else b'\n'
    text = raw.decode('utf-8').replace('\r\n', '\n')
    return json.loads(text), eol, (1 if text.startswith('{\n "') else 2)


def save(path, a, eol, indent):
    path.write_bytes((json.dumps(a, indent=indent, ensure_ascii=False) + '\n').encode('utf-8').replace(b'\n', eol))


def route(comp):
    c = comp.lower()
    if c == 'main executable':
        return 'decomp/main_executable/annotations.json', 'flat'
    if c == 'game flow':
        return 'decomp/game_flow/annotations.json', 'sections'
    if c == 'stage play':
        return 'decomp/endings/annotations.json', 'sections'
    if 'stage' in c and 'overlay' in c:
        return 'decomp/stage_overlays/annotations.json', 'flat'
    return 'decomp/character_overlays/annotations.json', 'flat'


def is_func(e):
    k = (e.get('kind') or '').lower()
    if k:
        return k.startswith('func') or k in ('routine', 'code')
    return not e['name'].startswith('g_')


def merge_one(a, mode, e, mark, live):
    addr = e['address'].upper().replace('0X', '')
    ev = f"{mark}: {e.get('evidence', '')}" + (f' {live}' if live else '')
    if mode == 'sections' and is_func(e):
        funcs = a['sections'][0]['functions']
        cur = next((f for f in funcs if f.get('entry', '').upper() == addr), None)
        if cur is None:
            funcs.append(dict(entry=addr, name=e['name'], confidence=e['confidence'], evidence=ev)); return 'add'
    else:
        sec = 'externals' if is_func(e) else 'globals'
        lst = a.setdefault(sec, [])
        cur = next((v for v in lst if v['address'].upper() == addr and v.get('component', e['component']) == e['component']), None)
        if cur is None:
            lst.append(dict(address=addr, component=e['component'], name=e['name'], confidence=e['confidence'], evidence=ev))
            return 'add'
    if mark not in cur.get('evidence', ''):
        if cur.get('name') and cur['name'] != e['name']:
            ev += f" (this pass names it {e['name']}; existing name kept)"
        cur['evidence'] = (cur.get('evidence', '') + ' ' + ev).strip()
    if ORDER.get(e['confidence'], 0) > ORDER.get(cur.get('confidence'), 0):
        cur['confidence'] = e['confidence']
    return 'upd'


if __name__ == '__main__':
    prop = json.loads(Path(sys.argv[1]).read_text(encoding='utf-8'))
    items = prop if isinstance(prop, list) else prop.get('entries')
    mark = sys.argv[2]
    live = sys.argv[sys.argv.index('--live') + 1] if '--live' in sys.argv else ''
    files = {}
    stats = {}
    for e in items:
        rel, mode = route(e['component'])
        if rel not in files:
            files[rel] = (*load(ROOT / rel), mode)
        a, eol, ind, mode = files[rel]
        r = merge_one(a, mode, e, mark, live)
        stats[(rel, r)] = stats.get((rel, r), 0) + 1
    for rel, (a, eol, ind, mode) in files.items():
        save(ROOT / rel, a, eol, ind)
    for k, v in sorted(stats.items()):
        print(k, v)
