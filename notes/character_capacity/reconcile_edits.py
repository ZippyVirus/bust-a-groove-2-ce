"""Separate this task's Studio deltas from another client's in an export.

Canonical Studio is shared, and the gameplay-fixes client (worktree C:/workspace/gameplay-fixes-20261103, its own export
and sources) imported Timing HUD and other edits while this task ran, so a fresh export holds both clients' bytes.
Its sources are not in this tree, so a build here must not take its bytes. This writes patches/ghidra/edits.json as:
the export this task started from + the bytes this task changed. Nothing in Studio changes, and the other client's
bytes stay in Studio and in its own export.

    python notes/character_capacity/reconcile_edits.py report
    python notes/character_capacity/reconcile_edits.py write
"""
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
BEFORE = ROOT/'notes/character_capacity/logs/edits_before_capacity.json'
EXPORT = ROOT/'patches/ghidra/edits.json'
SAVED = ROOT/'notes/character_capacity/logs/edits_export_with_both_clients.json'

# Studio bytes this task changed: component -> [(first address, end address, what)]
MINE = {
    'Main Executable': [(0x800187B4, 0x800187B8, 'route bound'), (0x800187D0, 0x800187D4, 'route bound'),
                        (0x80048560, 0x800485E4, 'CE_CampaignMapIcon + upload (campaign_icons.c)'),
                        (0x80032384, 0x80032388, 'campaign upload hook follows the recompiled address'),
                        (0x8002D9DC, 0x8002DA08, 'campaign bridge follows the recompiled address')],
    'Character Select': [(0x80090000, 0x80097000, 'select_pool.c, select_grid.c, select_flow.c: every Character Select change; the other client lists Game Flow, CE Options Menus, CE Options Pages, Title and Options as its components')],
    'Select Extension': [(0x800A1900, 0x800A2800, 'C_SelectExitCode, C_StagePreviewCode')],
    'CE Select Assets and Hooks': [(0x800A8C00, 0x800A9000, 'CE_DebugSelect_Update')],
}


def expand(component):
    """{offset: (old, new)} per byte."""
    out = {}
    for c in component['changes']:
        o = c['offset']; old = bytes.fromhex(c['old']); new = bytes.fromhex(c['new'])
        for i in range(len(new)):
            out[o + i] = (old[i], new[i])
    return out


def base_of(name):
    import ce_ghidra as g
    m = json.loads(g.MANIFEST.read_text())
    return int(next(c for c in m['components'] if c['name'] == name)['base'], 16)


def mine(name, address):
    return any(a <= address < b for a, b, _ in MINE.get(name, ()))


def ranges(offsets):
    out = []
    for o in sorted(offsets):
        if out and out[-1][1] == o:
            out[-1][1] = o + 1
        else:
            out.append([o, o + 1])
    return out


def main():
    sys.path.insert(0, str(ROOT/'tools'))
    before = json.loads(BEFORE.read_text())
    export = json.loads(EXPORT.read_text())
    SAVED.write_text(EXPORT.read_text())     # the full export, for the integration owner
    a = {c['name']: c for c in before['components']}
    b = {c['name']: c for c in export['components']}
    result = json.loads(json.dumps(before))
    other = {}
    for c in result['components']:
        name = c['name']
        ea, eb = expand(a[name]), expand(b[name])
        changed = {o for o in set(ea) | set(eb) if ea.get(o) != eb.get(o)}
        if not changed:
            continue
        base = base_of(name)
        keep = {o for o in changed if mine(name, base + o)}
        rest = changed - keep
        if rest:
            other[name] = [(f'{base + x:08X}', f'{base + y:08X}') for x, y in ranges(rest)]
        print(f'{name}: {len(changed)} bytes differ, mine {len(keep)}, other client {len(rest)}')
        for o in keep:
            if o in eb:
                ea[o] = eb[o]
            else:
                ea.pop(o, None)
        changes = []
        for x, y in ranges(ea):
            changes.append(dict(offset=x, old=bytes(ea[i][0] for i in range(x, y)).hex(),
                                new=bytes(ea[i][1] for i in range(x, y)).hex()))
        c['changes'] = changes
    print(json.dumps({k: v[:12] for k, v in other.items()}, indent=0)[:1800])
    if sys.argv[1:] == ['write']:
        EXPORT.write_text(json.dumps(result, indent=2) + '\n')
        print('wrote', EXPORT, 'other client byte ranges left out:', {k: len(v) for k, v in other.items()})


if __name__ == '__main__':
    main()
