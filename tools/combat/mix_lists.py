"""Apply the rebalanced Mix lists (tools/combat/mix_lists.json, written by tools/combat/mix_rebalance.py).

NEW CE 2026-11-19, combat rebalance Phase 3 step 26 (user request: balance every character's Mix commands,
new Mix lists for Frida, Hamm, Pinky and Gas-O, the 1st Groove ports inherit their counterpart's).

Two kinds of target:
- Studio components (the retail characters' four programs each, Frida's four, Hamm's four): each copy's
  command-list region is refilled with all three modes' lists (Normal and Easy unchanged, Mix new), identical
  lists shared, 2-byte aligned (every reader loads them as halfwords: the pad judge's matcher 80011758, the HUD
  row, the CPU), and the per-mode pointer tables are repointed. Only bytes inside the region and the tables
  may change (asserted). --offline writes the result into this checkout's patches/ghidra/edits.json, the way
  tools/timing_display.py --offline does; canonical Studio is untouched and receives these bytes through the
  integration owner's reconciliation.
  Regions: a retail character's own list region (every byte in it is list data or zero, asserted); Hamm's is
  Heat's retail region (his lists were repacked into it, tools/bag1_command_edits.py); Frida's is her pool
  build_frida_model.CMD_POOL (free space reserved for her lists).
- Port C tables (decomp/<port>/assets/<port>_commands.c): the MIX block is rewritten: Pinky, Gas-O and Burger
  Dog (Hamm's) with their own new lists, the 1st Groove ports with their BAG2 counterpart's.

    python tools/combat/mix_lists.py              # plan and check, write nothing
    python tools/combat/mix_lists.py --offline    # write edits.json, the C tables and the receipt
"""
import hashlib
import json
import re
import struct
import sys
from pathlib import Path
from types import SimpleNamespace

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import bag1_commands as b            # noqa: E402
import build_frida_model as f        # noqa: E402
import ce_ghidra as g                # noqa: E402

DATA = ROOT / 'tools/combat/mix_lists.json'
RECEIPT = ROOT / 'notes/combat_rebalance_20261117/mix_lists_receipt.json'
MASK = {'U': 0x1000, 'R': 0x2000, 'D': 0x4000, 'L': 0x8000, 'T': 0x10, 'O': 0x20, 'X': 0x40, 'S': 0x80}
C_NAME = {0x1000: 'UP', 0x2000: 'RIGHT', 0x4000: 'DOWN', 0x8000: 'LEFT', 0x10: 'TRIANGLE', 0x20: 'CIRCLE',
          0x40: 'CROSS', 0x80: 'SQUARE'}
SIDE_BASE = (0x801CC510, 0x801D3B64)
NAMES = ['Heat', 'Strike', 'Comet', 'Tsutomu', 'Kelly', 'Shorty', 'Pander', 'Kitty-N', 'Hiro', 'Bi-O', 'Capoeira',
         'Robo-Z Gold', 'Columbo', 'Sushi Boy', 'Chichi & Sally', 'Michael Doi', 'McLoad', 'Hustle Kong']
STUDIO_NAME = {'Chichi & Sally': 'Chichi and Sally'}
ASSETS = {'Pinky': 'pinky', 'Gas-O': 'gaso', 'Burger Dog': 'bdog', 'Heat (BAG1)': 'heat1', 'Strike (BAG1)': 'strike1',
          'Kelly (BAG1)': 'kelly1', 'Shorty (BAG1)': 'shorty1', 'Hiro (BAG1)': 'hiro1', 'Kitty-N (BAG1)': 'kittyn1',
          'Capoeira (BAG1)': 'capoeira1', 'Robo-Z (BAG1)': 'robo1'}


def mix_masks(lists):
    return {int(m): [MASK[x] for x in s.split()] for m, s in lists.items()}


def studio_targets(doc):
    """(character, Studio component, pointer id, region kind) for every program whose Mix lists change."""
    out = []
    for cid, name in enumerate(NAMES):
        if doc['characters'][name]['source'].startswith('reference'):
            continue
        # Capoeira's second costume loads his first costume's overlays (rows 89/90 for both), so it has no
        # programs of its own
        for costume in ((1,) if name == 'Capoeira' else (1, 2)):
            for p in (1, 2):
                out.append((name, f'{STUDIO_NAME.get(name, name)} - Costume {costume} - P{p}', cid, 'own'))
    for program in ('Frida - Green - P1', 'Frida - Green - P2', 'Frida - Blue - P1', 'Frida - Blue - P2'):
        out.append(('Frida', program, 0, 'pool'))
    for program in ('Hamm - P1', 'Hamm - P2', 'Hamm - Alt - P1', 'Hamm - Alt - P2'):
        out.append(('Hamm', program, 0, 'heat'))
    return out


def extent(lists_at):
    """(lo, hi) offsets covering every list {offset: length in bytes}."""
    return min(lists_at), max(o + n for o, n in lists_at.items())


def heat_region(side):
    """Heat's retail list region (offsets) in the P1 / P2 overlay copy."""
    k = f.kids(f.kids(f.BAG2_BIN.read_bytes())[(93, 94)[side]])
    body = next(c for c in k if c[:4] == b'DBI_')[12:]
    return extent(current_lists(body, SIDE_BASE[side], 0, side)[1])


def current_lists(body, base, pid, side, where=None):
    """({(cfg, id): masks}, {offset: bytes}) of the lists this copy's tables point at; `where` (a dict)
    receives {(cfg, id): offset}."""
    lists, at = {}, {}
    for (cfg, first, n), t in b._tables(pid, side).items():
        for i in range(n):
            p = struct.unpack_from('<I', body, t - base + 4 * i)[0]
            if base <= p < base + len(body):
                masks = b._read_list(body, p - base)
                lists[(cfg, first + i)] = masks[::-1]
                at[p - base] = 2 * len(masks) + 2
                if where is not None:
                    where[(cfg, first + i)] = p - base
    return lists, at


def refill(body, base, pid, side, kind, mix, baseline=None):
    """New overlay bytes with the Mix lists replaced; returns (bytes, allowed ranges, region).
    A retail character's region is the extent of its lists in the baseline program (2026-11-20: measured on the
    current bytes it shrank after shorter lists had been packed once, and a re-apply then found too little room)."""
    body = bytearray(body)
    where = {}
    lists, at = current_lists(body, base, pid, side, where)
    if kind == 'own':
        lo, hi = extent(current_lists(bytes(baseline), base, pid, side)[1] if baseline is not None else at)
    elif kind == 'heat':
        lo, hi = heat_region(side)
        clo, chi = extent(at)
        assert lo <= clo and chi <= hi, 'Hamm lists outside Heat region'
    else:
        lo, hi = f.CMD_POOL
        # her unused id 0 entry still points at Heat's id 0 list outside the pool; entries outside a region
        # keep their pointers (below)
    if kind != 'pool':                       # every byte of the region is list data or zero (nothing else lives there)
        covered = bytearray(hi - lo)
        for o, n in at.items():
            if lo <= o < hi:
                covered[o - lo:o - lo + n] = b'\1' * n
        stray = [lo + i for i in range(hi - lo) if not covered[i] and body[lo + i]]
        assert not stray, f'region holds other data at {stray[:4]}'
    keep = {k for k, o in where.items() if not lo <= o < hi}      # entries pointing outside the region stay
    for (cfg, cid) in list(lists):
        if cfg == 1 and cid in mix:
            lists[(cfg, cid)] = mix[cid]
    missing = [cid for cid in mix if (1, cid) not in lists or (1, cid) in keep]
    assert not missing, f'Mix ids without a table entry: {missing}'
    body[lo:hi] = bytes(hi - lo)
    placed, pool = {}, lo
    tables = b._tables(pid, side)
    for (cfg, first, n), t in sorted(tables.items()):
        for i in range(n):
            key = (cfg, first + i)
            if key not in lists or key in keep:
                continue
            enc = b''.join(struct.pack('<H', m) for m in lists[key][::-1]) + bytes(2)
            if enc not in placed:
                assert pool + len(enc) <= hi, f'lists need more than the {hi - lo}-byte region'
                body[pool:pool + len(enc)] = enc
                placed[enc] = pool
                pool += len(enc)
            struct.pack_into('<I', body, t - base + 4 * i, base + placed[enc])
    allowed = [(lo, hi)] + [(t - base, t - base + 4 * n) for (_, _, n), t in tables.items()]
    got, _ = current_lists(body, base, pid, side)
    assert got == lists, 'read-back differs'
    return bytes(body), allowed, (lo, hi, pool - lo)


def plan_studio(doc):
    m = json.loads(g.MANIFEST.read_text())
    edits = g.read_edits()
    out = {}
    for name, program, pid, kind in studio_targets(doc):
        comp = next(c for c in m['components'] if c['name'] == program)
        exported = next(c for c in edits['components'] if c['name'] == program)
        baseline = Path(comp['baseline']).read_bytes()
        assert hashlib.sha256(baseline).hexdigest() == exported['baseline_sha256'] == comp['baseline_sha256'], program
        cur = bytearray(baseline)
        for q in exported['changes']:
            new = bytes.fromhex(q['new'])
            assert cur[q['offset']:q['offset'] + len(new)] == bytes.fromhex(q['old']), (program, q['offset'])
            cur[q['offset']:q['offset'] + len(new)] = new
        base = int(comp['base'], 16)
        side = SIDE_BASE.index(base)
        new, allowed, region = refill(bytes(cur), base, pid, side, kind, mix_masks(doc['characters'][name]['lists']),
                                      baseline=baseline)
        bad = [i for i in range(len(new)) if new[i] != cur[i] and not any(a <= i < e for a, e in allowed)]
        assert not bad, f'{program}: change outside the command data at {bad[:4]}'
        out[program] = dict(character=name, base=base, current=bytes(cur), new=new, region=region,
                            changed=sum(1 for x, y in zip(cur, new) if x != y))
    return out


def c_rows(lists):
    rows = []
    for m in sorted(lists, key=int):
        names = ', '.join(C_NAME[MASK[x]] for x in lists[m].split())
        rows.append(f'        [{int(m)}] = {{{{ {names} }}}},')
    return rows


def asset_text(path, character, entry):
    s = path.read_text(encoding='utf-8')
    head, sep, rest = s.partition('    [1] = {   /* MIX */\n')
    assert sep, f'{path.name}: no MIX block'
    body, sep2, tail = rest.partition('\n    },\n    [2] = {')
    assert sep2, f'{path.name}: MIX block end not found'
    source = entry['source']
    if source.startswith('varies'):
        what = (f"{entry['parent']}'s rebalanced lists (BAG2 counterpart), {len(entry['varied'])} commands varied "
                'by one step (user request)')
    elif source.startswith('inherits'):
        what = f'{source} (user request)'
    else:
        what = 'new lists for this character'
    note = f'        /* rebalanced Mix (tools/combat/mix_lists.json, 2026-11-19): {what} */'
    return head + sep + '\n'.join([note] + c_rows(entry['lists'])) + sep2 + tail


def plan_assets(doc):
    out = {}
    for name, stem in ASSETS.items():
        path = ROOT / f'decomp/{stem}/assets/{stem}_commands.c'
        out[path] = asset_text(path, name, doc['characters'][name])
    return out


def main():
    doc = json.loads(DATA.read_text(encoding='utf-8'))
    studio = plan_studio(doc)
    for program, p in studio.items():
        lo, hi, used = p['region']
        print(f'{program:34s} region {hi - lo:5d} B, lists {used:5d} B, {p["changed"]:5d} bytes change')
    assets = plan_assets(doc)
    for path, text in assets.items():
        print(f'{path.relative_to(ROOT)}: MIX block {"changes" if text != path.read_text(encoding="utf-8") else "unchanged"}')
    if '--offline' not in sys.argv:
        return
    from widescreen import write_offline
    crlf = b'\r\n' in g.EDITS.read_bytes()[:200]
    write_offline(SimpleNamespace(changes={k: None for k in studio}, data={k: (None, v['new']) for k, v in studio.items()}))
    if crlf:                                 # keep the committed line endings of the export
        data = g.EDITS.read_bytes().replace(b'\r\n', b'\n')
        g.EDITS.write_bytes(data.replace(b'\n', b'\r\n'))
    for path, text in assets.items():
        nl = '\r\n' if b'\r\n' in path.read_bytes()[:400] else '\n'
        path.write_bytes(text.replace('\r\n', '\n').replace('\n', nl).encode('utf-8'))
    RECEIPT.write_text(json.dumps(dict(
        data_sha256=hashlib.sha256(DATA.read_bytes()).hexdigest(),
        studio={k: dict(character=v['character'], region_bytes=v['region'][1] - v['region'][0], list_bytes=v['region'][2],
                        new_sha256=hashlib.sha256(v['new']).hexdigest()) for k, v in studio.items()},
        assets={str(p.relative_to(ROOT)).replace('\\', '/'): hashlib.sha256(p.read_bytes()).hexdigest() for p in assets}),
        indent=1) + '\n', encoding='utf-8')
    print('wrote patches/ghidra/edits.json, the port C tables and', RECEIPT.name, '(offline)')


if __name__ == '__main__':
    main()
