"""Read-only BAG2 CE command audit and offline Move Studio generator.

Reads the existing candidate's packed files, never builds or edits a disc.
Exported edits are import plans, not blindly applicable file-offset patches.
"""
from __future__ import annotations

import argparse
import hashlib
import json
from pathlib import Path
import struct

import bust2inv

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_SOURCE = ROOT / 'BAG2_build/candidate/files'
DEFAULT_OUT = ROOT / 'BAG2_build/generated/typeface'
NAMES = ['Heat', 'Strike', 'Comet', 'Tsutomu', 'Kelly', 'Shorty', 'Pander',
         'Kitty-N', 'Hiro', 'Bi-O', 'Capoeira', 'Robo-Z Gold', 'Columbo',
         'Sushi Boy', 'Chichi & Sally', 'Michael Doi', 'McLoad', 'Hustle Kong']
MODES = {'easy': 2, 'normal': 0, 'mix': 1}
BUTTONS = {'up': 0x1000, 'right': 0x2000, 'down': 0x4000, 'left': 0x8000,
           'circle': 0x20, 'cross': 0x40, 'triangle': 0x10, 'square': 0x80}
BASES = (0x801CC510, 0x801D3B64)
IDS = list(range(1, 43)) + list(range(50, 81))


def digest(data):
    return hashlib.sha256(data).hexdigest()


def hx(value):
    return f'0x{value:08X}'


def u32(data, offset):
    if offset < 0 or offset + 4 > len(data):
        raise ValueError(f'Pointer read outside component at {offset:#x}')
    return struct.unpack_from('<I', data, offset)[0]


def read_sequence(body, offset):
    """Bounded, terminating u16 reader; return masks in the player's input order."""
    values = []
    for i in range(17):
        at = offset + 2*i
        if at < 0 or at + 2 > len(body):
            raise ValueError('Command outside overlay')
        value = struct.unpack_from('<H', body, at)[0]
        if value == 0:
            if not values:
                raise ValueError('Empty command')
            return values[::-1], body[offset:at+2].hex()
        if value not in BUTTONS.values():
            raise ValueError(f'Unrecognized command mask {value:#x}')
        values.append(value)
    raise ValueError('Unterminated command or more than 16 inputs')


def encode(inputs):
    if not 1 <= len(inputs) <= 7 or any(i not in BUTTONS for i in inputs):
        raise ValueError('Use 1 to 7 supported inputs')
    return b''.join(struct.pack('<H', BUTTONS[i]) for i in reversed(inputs)) + b'\0\0'


def group(cid):
    if cid < 50:
        return 'turn'
    return 'single' if cid < 53 else 'pair' if cid < 65 else 'chain'


def ex(address):
    """File offset of an executable address (load address 80010000, 2 KB header)."""
    return address - 0x80010000 + 0x800


def layout(exe):
    """Where this executable keeps the command pointer tables and the overlay rows.

    Retail and the early CE builds keep the command tables at 8004EDCC / 8004F00C ([id][cfg][side]
    pointers into the character's overlay, 18 ids). The relinked CE build (tools/native_tables.py,
    2026-10-27 on) moves both to its new data area with rows for 27 ids, and the overlay-row table
    CharOverlayRows ([costume][side][id] archive entries) to its own new place with 32 ids per row;
    retail 8004EDCC then holds Controller Remap code. Returns (short table, long table, overlay-row
    offset function (costume, side, id) -> file offset, label)."""
    first = u32(exe, ex(0x8004EDCC))
    if 0x801C0000 <= first < 0x801E0000:
        # CE relocates the three-costume overlay table to 8004A790. Verify the
        # reader actually references it rather than guessing from unused bytes.
        relocated = struct.unpack_from('<H', exe, ex(0x80033FA4))[0] == 0xA790
        table = 0x8004A790 if relocated else 0x80056778
        return 0x8004EDCC, 0x8004F00C, lambda c, s, i: ex(table) + (c*36 + s*18 + i)*2, \
            'ce-relocated' if relocated else 'retail'
    import native_tables as N
    N.layout()
    t = {x.name: x for x in N.TABLES}
    rows, ids = t['CharOverlayRows'], t['CharOverlayRows'].new_dims[2]
    return t['CommandTableShort'].new, t['CommandTableLong'].new, \
        lambda c, s, i: ex(rows.new) + ((c*2 + s)*ids + i)*2, 'relinked'


def code_overlays(archive, toc, entry):
    """[(child path, code body)] of every DBI_ overlay in one archive entry."""
    off, size = toc[entry]
    rows = []
    bust2inv.walk(archive[off:off+size], '', rows)
    out = []
    for path, kind, _, dbi in rows:
        if kind != 'DBI_':
            continue
        length = u32(dbi, 4)
        body = dbi[12:12+length]
        if len(body) != length:
            raise ValueError('Truncated DBI')
        out.append((path, body))
    return out


def lists_in(exe, tables, body, base, pointer_id, side):
    """{cfg: {id: (masks, sequence address, table address, exe table pointer address, pointer address,
    raw hex)}} of one overlay copy, or None when the tables of `pointer_id` do not lead to command lists
    in this body."""
    out = {}
    for cfg in MODES.values():
        out[cfg] = {}
        for mid in IDS:
            tb, first = (tables[0], 0) if mid < 50 else (tables[1], 50)
            exe_at = tb + pointer_id*32 + cfg*8 + side*4
            table = u32(exe, ex(exe_at))
            ptr_at = table + (mid-first)*4
            if not base <= ptr_at < base + len(body) - 3:
                return None
            pointer = u32(body, ptr_at-base)
            try:
                masks, raw = read_sequence(body, pointer-base)
            except ValueError:
                return None
            out[cfg][mid] = (masks, pointer, table, exe_at, ptr_at, raw)
    return out


def extract(source=DEFAULT_SOURCE):
    source = Path(source)
    exe = (source / 'SLUS_011.59').read_bytes()
    archive = (source / 'BUST2.BIN').read_bytes()
    if exe[:8] != b'PS-X EXE' or archive[:4] != b'DF2_':
        raise ValueError('Expected CE executable and BUST2.BIN')
    toc = bust2inv.table(archive)
    if toc is None:
        raise ValueError('Invalid BUST2 archive')
    short, long_, row_at, kind = layout(exe)
    relocated = kind != 'retail'
    inverse = {v: k for k, v in BUTTONS.items()}
    cache = {}

    def overlay(entry, game_id, side, base):
        """The entry's code overlay that holds this character's command lists (an entry can carry
        several DBI_ children, e.g. Frida's rows)."""
        key = (entry, game_id, side)
        if key not in cache:
            found = [(p, b) for p, b in code_overlays(archive, toc, entry)
                     if lists_in(exe, (short, long_), b, base, game_id, side) is not None]
            if len(found) != 1:
                raise ValueError(f'Entry {entry} must contain exactly one code overlay with these command lists')
            cache[key] = found[0]
        return cache[key]

    characters = []
    for cid, name in enumerate(NAMES + (['Frida'] if relocated else [])):
        game_id = cid if cid < 18 else 0
        costumes = [0, 1] if cid < 18 else [2]
        modes = {}
        for mode, cfg in MODES.items():
            moves = []
            for mid in IDS:
                variants = []
                for costume in costumes:
                    for side, base in enumerate(BASES):
                        entry = struct.unpack_from('<H', exe, row_at(costume, side, game_id))[0]
                        path, body = overlay(entry, game_id, side, base)
                        tb, first = (short, 0) if mid < 50 else (long_, 50)
                        exe_at = tb + game_id*32 + cfg*8 + side*4
                        table = u32(exe, ex(exe_at))
                        ptr_at = table + (mid-first)*4
                        pointer = u32(body, ptr_at-base)
                        masks, old = read_sequence(body, pointer-base)
                        variants.append({'costume': costume, 'side': side+1,
                            'inputs': [inverse[m] for m in masks],
                            'source': {'file': 'BUST2.BIN', 'entry': entry,
                                'child_path': path, 'overlay_base': hx(base),
                                'overlay_sha256': digest(body),
                                'exe_table_pointer_address': hx(exe_at),
                                'table_address': hx(table), 'pointer_address': hx(ptr_at),
                                'pointer_offset': ptr_at-base,
                                'sequence_address': hx(pointer), 'sequence_offset': pointer-base,
                                'expected_pointer_hex': struct.pack('<I', pointer).hex(),
                                'expected_sequence_hex': old}})
                moves.append({'id': mid, 'group': group(mid), 'variants': variants})
                if len({tuple(v['inputs']) for v in variants}) != 1:
                    raise ValueError(f'{name}/{mode}/{mid}: variants differ; extend the editor before merging them')
            modes[mode] = moves
        characters.append({'id': cid, 'game_id': game_id, 'name': name, 'modes': modes})
    doc = {'schema': 'bag2-move-catalog/v1',
        'source': {'label': 'Existing CE candidate packed files',
            'files': {name: {'path': str(source/name), 'sha256': digest(data), 'size': len(data)}
                      for name, data in [('SLUS_011.59', exe), ('BUST2.BIN', archive)]}},
        'encoding': {'byte_order': 'little', 'word_bits': 16,
            'stored_order': 'last-input-first', 'terminator': 0, 'buttons': BUTTONS,
            'mode_indices': MODES, 'max_edit_inputs': 7},
        'characters': characters}
    doc['catalog_id'] = digest(json.dumps(doc, sort_keys=True).encode())
    return doc


def build(source=DEFAULT_SOURCE, out=DEFAULT_OUT):
    out = Path(out)
    if out.resolve().is_relative_to((ROOT/'extracted').resolve()):
        raise ValueError('Outputs under extracted/ are prohibited')
    doc = extract(source)
    out.mkdir(parents=True, exist_ok=True)
    (out/'bag2_move_catalog.json').write_text(json.dumps(doc, indent=2), encoding='utf-8')
    template = (ROOT/'tools/move_studio/index.html').read_text(encoding='utf-8')
    core = (ROOT/'tools/move_studio/move_studio_core.js').read_text(encoding='utf-8')
    template = template.replace('<script src="move_studio_core.js"></script>', '<script>'+core+'</script>')
    (out/'BAG2_Move_Studio.html').write_text(template.replace('__MOVE_DATA__',
        json.dumps(doc, separators=(',', ':'))), encoding='utf-8')
    print(f'{len(doc["characters"])} characters, 3 modes, 73 moves per mode; wrote {out}')
    return doc


# ---- Command audit (combat rebalance plan 10.3 step 1, NEW CE 2026-11-19) ----------------------------
# Every character the build can field (the 18 retail ids in both costumes, Frida and Hamm as Heat's costumes
# 2..5, and every registered port), every mode and id: length, face-button share, repeats, and the speed the
# list asks for at the character's own song tempo.
RETAIL = ROOT / 'extracted/USA'
STAGE_CHART, STAGE_ENTRY, STAGE_BASE = 0x8004F280, 0x80056958, 0x801DB1B8   # retail exe: chart ptr / entry per stage
SECRET_ALIAS = 0x80052E08          # retail exe [stage] -> retail stage, for the secret characters' stages 12..18
DIRECTIONS = {'up', 'right', 'down', 'left'}
SHORT = {'up': 'U', 'right': 'R', 'down': 'D', 'left': 'L', 'circle': 'O', 'cross': 'X', 'triangle': 'T', 'square': 'S'}
MODE_NAMES = {v: k for k, v in MODES.items()}


def level(mid):
    """Command level of a both-dancer id (tier start ids 1, 5, 11, 17, 23 at exe 8004ED8C); '' for solo ids."""
    return '' if mid >= 50 else sum(mid >= t for t in (5, 11, 17, 23))


def chart_bpm(header):
    """Chart header (first beat, frames, beats, intro beats) -> BPM at 60 frames a second, or None."""
    _, frames, beats, _ = header
    if not beats or not 5000 <= frames <= 12000 or not 18 <= frames / beats <= 40:
        return None
    return 3600 * beats / frames


def retail_stage_bpm(stage):
    """Tempo of retail stage 0..11 from its chart (notes/frida_port_research/charts/b2charts.py)."""
    exe = (RETAIL / 'SLUS_011.59').read_bytes()
    archive = (RETAIL / 'BUST2.BIN').read_bytes()
    entry = struct.unpack_from('<H', exe, ex(STAGE_ENTRY) + 2*stage)[0]
    pointer = u32(exe, ex(STAGE_CHART) + 4*stage)
    body = code_overlays(archive, bust2inv.table(archive), entry)[0][1]
    return chart_bpm(struct.unpack_from('<4H', body, pointer - STAGE_BASE))


def port_stage_bpm(archive, toc, row, offset=None):
    """Tempo of a port's own stage: its chart sits at `offset` of the stage overlay (64 for the BAG1
    ports, tools/bag1_ports.json chart_offset; 0 for Frida's and Hamm's)."""
    body = code_overlays(archive, toc, row)[0][1]
    for o in ([offset] if offset is not None else [64, 0]):
        bpm = chart_bpm(struct.unpack_from('<4H', body, o))
        if bpm:
            return bpm, o
    return None, None


def fielded(exe, archive, toc):
    """[(name, character id, pointer id, [(costume, side, entry)], bpm, tempo source)] for every character."""
    import port_registry
    short, long_, row_at, kind = layout(exe)
    if kind != 'relinked':
        raise ValueError('the audit reads the relinked CE build (roster ports)')
    retail = json.loads((ROOT / 'tools/bag1_ports.json').read_text(encoding='utf-8'))
    ports = {p['name']: p for p in retail['ports']}
    rexe = (RETAIL / 'SLUS_011.59').read_bytes()
    out = []
    row = lambda c, s, i: struct.unpack_from('<H', exe, row_at(c, s, i))[0]
    for cid, name in enumerate(NAMES):
        stage = cid if cid < 12 else rexe[ex(SECRET_ALIAS) + cid]
        src = f'stage {cid} chart' if cid < 12 else f'secret stage {cid} -> stage {stage} (Practice alias table 80052E08)'
        out.append((name, cid, cid, [(c, s, row(c, s, cid)) for c in (0, 1) for s in (0, 1)],
                    retail_stage_bpm(stage), src))
    for name, costumes in (('Frida', (2, 3)), ('Hamm', None)):
        p = ports[name]
        if costumes:
            rows = [(c, s, row(c, s, 0)) for c in costumes for s in (0, 1)]
        else:      # costumes 4/5 come from CE loader hooks; the registry's reflect rows list them per side
            r = [x[0] for x in p['attack']['reflect']['rows']]
            rows = [(4, 0, r[0]), (4, 1, r[1]), (5, 0, r[2]), (5, 1, r[3])]
        bpm, o = port_stage_bpm(archive, toc, p['stage_row'], 0)
        out.append((name, 0, 0, rows, bpm, f'own stage row {p["stage_row"]} chart at {o}'))
    for p in port_registry.characters():
        r = p['rows']
        rows = [(0, 0, r['tex1']), (0, 1, r['tex2']), (1, 0, r['alt_tex1']), (1, 1, r['alt_tex2'])]
        pointer_id = p['id'] if p['id'] < 27 else p['template']      # roster ids dance as slots with the template's tables
        rec = ports.get(p['name'], {})
        stage_row = r.get('stage', rec.get('stage_row'))
        bpm, o = port_stage_bpm(archive, toc, stage_row, rec.get('chart_offset'))
        out.append((p['name'], p['id'], pointer_id, rows, bpm, f'own stage row {stage_row} chart at {o}'))
    return out, (short, long_)


def audit(source=DEFAULT_SOURCE):
    """Rows of the command audit (one per character, mode, id and distinct list) and per-character summaries."""
    source = Path(source)
    exe = (source / 'SLUS_011.59').read_bytes()
    archive = (source / 'BUST2.BIN').read_bytes()
    toc = bust2inv.table(archive)
    inverse = {v: k for k, v in BUTTONS.items()}
    chars, tables = fielded(exe, archive, toc)
    rows, summary = [], []
    for name, cid, pid, copies, bpm, tempo_src in chars:
        lists = {}
        for costume, side, entry in copies:
            found = [(p, lists_in(exe, tables, b, BASES[side], pid, side)) for p, b in code_overlays(archive, toc, entry)]
            found = [(p, x) for p, x in found if x is not None]
            if not found:
                raise ValueError(f'{name}: entry {entry} has no overlay with the lists of id {pid}')
            lists[(costume, side)] = found[0][1]
        nominal = round(bpm) if bpm else None        # plan 10.3: 7 steps up to 140 BPM, 6 up to 165, 5 above
        budget = 7 if nominal and nominal <= 140 else 6 if nominal and nominal <= 165 else 5
        for cfg in sorted(MODES.values()):
            steps_total = face_total = sevens = over = arrows_final = ones = 0
            for mid in IDS:
                distinct = {}
                for key, lst in lists.items():
                    distinct.setdefault(tuple(lst[cfg][mid][0]), []).append(key)
                for masks, keys in distinct.items():
                    names = [inverse[m] for m in masks]
                    prelim = names[:-1]
                    face = sum(n not in DIRECTIONS for n in names)
                    runs, run = 1, 1
                    for a, b in zip(names, names[1:]):
                        run = run + 1 if a == b else 1
                        runs = max(runs, run)
                    ticks = round((3 * 3600 / bpm - 15) / len(prelim), 1) if bpm and prelim else ''
                    rows.append(dict(character=name, char_id=cid, pointer_id=pid, mode=MODE_NAMES[cfg], id=mid,
                        group=group(mid), level=level(mid), copies=' '.join(f'c{c}s{s + 1}' for c, s in keys),
                        all_copies_equal=int(len(distinct) == 1), steps=len(names),
                        inputs=' '.join(SHORT[n] for n in names), preliminary=len(prelim), face_buttons=face,
                        face_share=round(face / len(names), 3), preliminary_face=sum(n not in DIRECTIONS for n in prelim),
                        distinct_inputs=len(set(names)),
                        adjacent_repeats=sum(a == b for a, b in zip(names, names[1:])), longest_run=runs,
                        bpm=round(bpm, 2) if bpm else '', tempo_source=tempo_src,
                        inputs_per_second=round(len(names) * bpm / 240, 2) if bpm else '',
                        ticks_per_preliminary_input=ticks, tempo_max_steps=budget,
                        over_tempo_budget=int(len(names) > budget)))
                masks = next(iter(distinct))
                n = len(masks)
                steps_total += n
                face_total += sum(inverse[m] not in DIRECTIONS for m in masks)
                sevens += n == 7
                over += n > budget
                ones += n == 1
                arrows_final += n >= 2 and all(inverse[m] in DIRECTIONS for m in masks[:-1])
            summary.append(dict(character=name, char_id=cid, mode=MODE_NAMES[cfg], commands=len(IDS),
                bpm=round(bpm, 2) if bpm else '', tempo_max_steps=budget, steps=steps_total,
                mean_steps=round(steps_total / len(IDS), 2), face_share=round(face_total / steps_total, 3),
                seven_step=sevens, one_step=ones, over_tempo_budget=over, arrows_then_one_button=arrows_final,
                copies_differ=sum(len({tuple(l[cfg][mid][0]) for l in lists.values()}) > 1 for mid in IDS)))
    return rows, summary


def write_audit(source, folder):
    import csv
    rows, summary = audit(source)
    folder = Path(folder)
    folder.mkdir(parents=True, exist_ok=True)
    for name, data in (('mix_audit.csv', rows), ('mix_audit_summary.csv', summary)):
        with (folder / name).open('w', newline='', encoding='utf-8') as f:
            w = csv.DictWriter(f, fieldnames=list(data[0]))
            w.writeheader()
            w.writerows(data)
    print(f'{len(rows)} audit rows, {len(summary)} character-mode summaries; wrote {folder}')
    return rows, summary


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--source', type=Path, default=DEFAULT_SOURCE)
    p.add_argument('--out', type=Path, default=DEFAULT_OUT)
    p.add_argument('--audit', type=Path, help='write mix_audit.csv and mix_audit_summary.csv to this folder')
    args = p.parse_args()
    if args.audit:
        write_audit(args.source, args.audit)
    else:
        build(args.source, args.out)
