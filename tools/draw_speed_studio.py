"""Stage draw speed-ups (2026-11-15) as guarded Studio edits: plan, offline write, or import into canonical Studio.

    python tools/draw_speed_studio.py             # plan only: BAG2_build/generated/draw_speed/plan.json
    python tools/draw_speed_studio.py --offline   # write the plan into this checkout's patches/ghidra/edits.json
    python tools/draw_speed_studio.py --apply     # patch and save canonical Studio (hold the Studio lock; export after)

What it installs (all Studio-owned ranges; sources of the bytes in parentheses):
  Main Executable
    80029624-80029C3F  mesh draw dispatcher tail: seam loops, "no renderers" exit, the ten common renderer calls, the
                       loop over primitive types 10-31 with its renderer table, CE_MeshBoxCull (tools/mesh_draw_skip.py)
    800295D8-800295FB  mesh draw prologue keeps its third argument                       (mesh_draw_skip.prologue_edit)
    80029E5C, 80029EBC Stage_DrawNode calls CE_MeshBoxCull and passes its answer on      (mesh_draw_skip.stage_node_edits)
    80029F04-80029F87  Stage_DrawNodeList, compact, starts the object's seam-side word   (mesh_draw_skip.node_list_edit)
    eight words        GTE busy-wait loops fall through                                  (tools/gte_waits.py)
  Stages/Comet, Stages/Shorty
    three words each   the floor grid's GTE busy-wait loops                              (tools/gte_waits.py)
    801E3508-801E3833  Comet: the floor grid, hand-scheduled, same effects   (tools/stage_speed.py, second session)
    801E33F8-801E3AFB  Shorty: the 62-quad strip, hand-scheduled, same effects                  (tools/stage_speed.py)

Evidence, measurements and limits: notes/widescreen_perf_20261115/HANDOFF.md.
"""
import json
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import ce_ghidra as g
import gte_waits as W
import mesh_draw_skip as M
import stage_speed as SS
from hamm_studio import Plan, request

ROOT = Path(__file__).resolve().parents[1]
WORK = ROOT / 'BAG2_build/generated/draw_speed'
MAIN = 'Main Executable'
STUDIO_OT = -0x1178         # Studio holds the pre-relink executable: the ordering-table pointer is 8006EE88


def plan():
    p = Plan()
    retail = M.EXE.read_bytes()
    tail = M.build(retail, STUDIO_OT)
    cut = lambda lo, hi: tail[lo - M.COPY_START:hi - M.COPY_START]
    p.put(MAIN, M.COPY_START, cut(M.COPY_START, M.RARE_TABLE),
          'mesh draw: seam loops, no-renderer exit, renderer calls, loop over types 10-31', True)
    # A data table, but Studio still lists the old call chain's instructions there: patch_bytes only clears the
    # listing for code edits, and refuses to write bytes over instructions (2026-11-16 integration). The bytes are
    # what matters (exported, built); Ghidra shows the 22 addresses as lb instructions until they are retyped.
    p.put(MAIN, M.RARE_TABLE, cut(M.RARE_TABLE, M.BOX_CULL), 'mesh draw: renderers of types 10-31 (22 addresses)', True)
    # M.FREE_TAIL..M.END (cleared by the generator) holds tools/shorty_tunnel_clip.py's fan since 2026-11-26.
    p.put(MAIN, M.BOX_CULL, cut(M.BOX_CULL, M.FREE_TAIL), 'CE_MeshBoxCull and the cleared rest of the old call chain', True)
    for address, old, new in M.edits(retail):
        if p.get(MAIN, address, len(old)) not in (old, new):
            raise ValueError(f'{MAIN} {address:08X}: neither the retail code nor this edit; reconcile it first')
        p.put(MAIN, address, new, 'stage mesh bounding-box cull (mesh_draw_skip.edits)', True)
    for address, old, new, why in W.edits(W.EXECUTABLE):
        if SS.covers(MAIN, address):        # inside a routine tools/stage_speed.py replaces (its code has no such loop)
            continue
        if p.get(MAIN, address, 4) not in (old, new):
            raise ValueError(f'{MAIN} {address:08X}: not the retail wait loop; reconcile it first')
        p.put(MAIN, address, new, 'GTE busy-wait falls through: ' + why, True)
    for name, (entry, sites) in W.OVERLAYS.items():
        for address, old, new, why in W.edits(sites):
            if p.get(name, address, 4) not in (old, new):
                raise ValueError(f'{name} {address:08X}: not the retail wait loop; reconcile it first')
            p.put(name, address, new, 'GTE busy-wait falls through: ' + why, True)
    previous = SS.previous_edits()
    for name, address, old, new, why in SS.edits_checked():
        live = p.get(name, address, len(old))
        if name == MAIN:                    # a superseded GTE wait edit may already sit inside the retail range
            for a, o, n, why_w in W.edits(W.EXECUTABLE):
                if address <= a < address + len(old) and live[a - address:a - address + 4] == n:
                    live = live[:a - address] + o + live[a - address + 4:]
        if live not in (old, new) and live not in previous.get((name, address), ()):
            raise ValueError(f'{name} {address:08X}: neither the retail routine nor a replacement; reconcile it first')
        p.put(name, address, new, 'hand-scheduled routine (tools/stage_speed.py): ' + why, True)
    return p


def write_offline(p):
    """Write the plan into this checkout's patches/ghidra/edits.json only (no Studio): every touched component's
    change list is rebuilt as baseline-versus-result runs, like a Studio export."""
    raw = g.EDITS.read_bytes()
    eol = '\r\n' if b'\r\n' in raw else '\n'        # keep the checkout's line endings so the diff stays readable
    doc = json.loads(raw)
    for name in p.changes:
        c = next(x for x in p.m['components'] if x['name'] == name)
        old, new = Path(c['baseline']).read_bytes(), bytes(p.data[name][1])
        comp = next((x for x in doc['components'] if x['name'] == name), None)
        if comp is None:
            comp = dict(name=name, file=c['file'], locator=c['locator'], size=c['size'],
                        baseline_sha256=c['baseline_sha256'], changes=[])
            doc['components'].append(comp)
        keys = set(comp['changes'][0]) if comp['changes'] else {'offset', 'old', 'new'}
        runs, i = [], 0
        while i < len(old):
            if old[i] == new[i]:
                i += 1
                continue
            j = i
            while j < len(old) and old[j] != new[j]:
                j += 1
            q = dict(offset=i, old=old[i:j].hex(), new=new[i:j].hex())
            if 'address' in keys:
                q['address'] = f'{int(c["base"], 16) + i:08X}'
            runs.append(q)
            i = j
        comp['changes'] = runs
    for attempt in range(10):           # another program can hold the file open briefly
        try:
            g.EDITS.write_text(json.dumps(doc, indent=2) + '\n', encoding='utf-8', newline=eol)
            break
        except OSError:
            if attempt == 9:
                raise
            time.sleep(0.5)


def apply(p):
    for name, changes in p.changes.items():
        path = next(c['project_path'] for c in p.m['components'] if c['name'] == name)
        print(name, request('patch_bytes', project='BAG2CE_Studio', path=path,
                            changes=json.dumps([{k: v for k, v in c.items() if k in ('address', 'old', 'new', 'disassemble')}
                                                for c in changes])))
        print(request('save_program', project='BAG2CE_Studio', path=path))


if __name__ == '__main__':
    p = plan()
    WORK.mkdir(parents=True, exist_ok=True)
    (WORK / 'plan.json').write_text(json.dumps(p.changes, indent=2) + '\n')
    print('Prepared', sum(map(len, p.changes.values())), 'guarded edits in', ', '.join(p.changes) or 'no component (already installed)')
    if '--offline' in sys.argv:
        write_offline(p)
        print('wrote them into patches/ghidra/edits.json (this checkout only)')
    elif '--apply' in sys.argv:
        apply(p)
