"""One-time exporter: write Pinky's character assets as editable C source.

This is the "first draft" step only, like a decompiler's output. It reads the
BAG1 discs (and Kelly's retail clips for the donor slots) through the existing
Python producers and writes structured C initialisers under
decomp/pinky/assets/. After that the C files are the source of truth: edit
them and rebuild with tools/c_assets.py; do not re-run this exporter to pick up
an edit (it refuses to overwrite existing C unless --force is given).

Files written (one top-level const object per asset, see README.md there):
  pinky_model.c      pinky_model        BAG2 model block (BAG1 P_PINKA2 child 0, bag1conv layout)
  pinky_alt_model.c  pinky_alt_model    BAG2 model block (BAG1 P_PINKA4 child 0)
  pinky_clips.c      pinky_clips        101-slot BAG2 clip block (pinky_assets.clip_block)
  pinky_textures.c   pinky_tim_main0, pinky_tim_main1, pinky_tim_costume2
                                         model TIMs: P_PINKA1 children 4, 5; P_PINKA3 child 4
  pinky_sounds.c     pinky_sfx_bank     her SFX SEDT, ids 0x16xx -> 0x23xx (pinky_assets.sound_bank)
                     pinky_name_calls   BAG1 name-call SEDT reduced to her two calls (0x2060, 0x2061)
  pinky_fever.c      pinky_fever_clip_a, pinky_fever_clip_b
                                         Fever routines: BAG1 clips 82 and 83 after pinky_assets.events()
                                         (bare clips, no size word; FEVER_CLIPS plays a, b, a)

No BAG1 2D artwork (docs/PORTING_BAG1.md s0): P_PINKA1 children 0-2 are never
exported. The exporter only ever touches children 4-7 of P_PINKA1.

Usage:
  python tools/pinky_asset_export.py [--force] [--out DIR] [--check] [--only FILE ...]
  e.g. python tools/pinky_asset_export.py --only pinky_fever.c --check   (adds one new file, touches no other)
"""
import argparse
import json
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
OUT_DIR = ROOT / 'decomp/pinky/assets'
PT = {int(k): v for k, v in json.loads((ROOT / 'tools/bag2_primtable.json').read_text()).items()}
PRIM_SIZE = [PT[k]['size'] for k in range(32)]
FORBIDDEN_CHILDREN = (0, 1, 2)      # P_PINKA1: portrait, name TIM, caption (BAG1 2D art)
NAME_CALL_IDS = (0x2060, 0x2061)    # BAG1 exe table 0x80059B78, Pinky P1 / P2


# ----------------------------------------------------------------------------- sources

def sources():
    """Asset name -> bytes, from the current Python producers (the round-trip target)."""
    import pinky_assets as p
    f = p.f
    bag = p.source('PLAYER1E/P_PINKA1.DFS')
    package = p.source('PLAYER2/P_PINKA2.DFS')
    alternate = p.source('PLAYER4/P_PINKA4.DFS')
    third = p.source('PLAYER3E/P_PINKA3.DFS')
    return {
        'model': f.conv.convert(package[0]),
        'alt_model': f.conv.convert(alternate[0]),
        'clips': p.clip_block(),
        'tim_main0': bag[4],
        'tim_main1': bag[5],
        'tim_costume2': third[4],
        'sfx_bank': p.sound_bank(bag[6]),
        'name_calls': prune_sedt(bag[7], NAME_CALL_IDS),
        **fever_sources(p, package),
    }


FEVER_DISTINCT = {'fever_a': 82, 'fever_b': 83}   # pinky_assets.FEVER_CLIPS = (82, 83, 82)


def fever_sources(p, package):
    """The two distinct Fever routine clips, exactly as pinky_assets builds them (events() applied)."""
    own, _ = p.f.anim.clip_list(package[1])
    assert sorted(set(p.FEVER_CLIPS)) == sorted(FEVER_DISTINCT.values())
    return {k: p.events(own[j]) for k, j in FEVER_DISTINCT.items()}


def _u16(b, o): return struct.unpack_from('<H', b, o)[0]


def prune_sedt(b, keep):
    """Single-bank SEDT reduced to the programs of the SFX ids in `keep` (in that order), with its
    tone program/VAG numbers, VAG size table, counts and sizes renumbered. build_frida_model.name_bank
    reads only the first tone and the VAG of the requested id, so it gives the same result on it."""
    assert b[:4] == b'SEDT' and struct.unpack_from('<4I', b, 4)[:2] == (3, 20)
    oh, ob, ot = struct.unpack_from('<3I', b, 8)
    hdr, body, tab = b[oh:ob], b[ob:ot], b[ot:]
    ps, vs = _u16(hdr, 0x12), _u16(hdr, 0x16)
    sizes = [8 * _u16(hdr, 0x820 + 512 * ps + 2 * i) for i in range(1, vs + 1)]
    starts = [sum(sizes[:i]) for i in range(vs)]
    count = struct.unpack_from('<I', tab, 0)[0]
    entries = {_u16(tab, 4 + 8 * j): (j, tab[4 + 8 * j:12 + 8 * j]) for j in range(count)}
    used = [i for i in range(128) if hdr[0x20 + 16 * i]]
    filler = next(hdr[0x20 + 16 * i:0x30 + 16 * i] for i in range(128) if i not in used)
    n = len(keep)
    out = bytearray(0x820 + 512 * n + 512)
    out[:0x20] = hdr[:0x20]
    vags, tones = [], 0
    for new, sfx in enumerate(keep):
        prog = entries[sfx][0]
        out[0x20 + 16 * new:0x30 + 16 * new] = hdr[0x20 + 16 * prog:0x30 + 16 * prog]
        tones += hdr[0x20 + 16 * prog]
        for t in range(16):
            rec = bytearray(hdr[0x820 + 32 * (16 * prog + t):0x840 + 32 * (16 * prog + t)])
            struct.pack_into('<h', rec, 0x14, new)
            v = struct.unpack_from('<h', rec, 0x16)[0]
            if v > 0:
                if v not in vags:
                    vags.append(v)
                struct.pack_into('<h', rec, 0x16, vags.index(v) + 1)
            out[0x820 + 32 * (16 * new + t):0x840 + 32 * (16 * new + t)] = rec
    for i in range(n, 128):
        out[0x20 + 16 * i:0x30 + 16 * i] = filler
    for i, v in enumerate(vags):
        struct.pack_into('<H', out, 0x820 + 512 * n + 2 * (i + 1), sizes[v - 1] // 8)
    new_body = b''.join(body[starts[v - 1]:starts[v - 1] + sizes[v - 1]] for v in vags)
    struct.pack_into('<I', out, 0x0C, len(out) + len(new_body))
    struct.pack_into('<3H', out, 0x12, n, tones, len(vags))
    new_tab = struct.pack('<I', n) + b''.join(entries[s][1] for s in keep)
    head = 20
    return (b'SEDT' + struct.pack('<4I', 3, head, head + len(out), head + len(out) + len(new_body))
            + bytes(out) + new_body + new_tab)


# ----------------------------------------------------------------------------- C text helpers

def c(v):
    """Positional C initialiser for an int or a (nested) list."""
    if isinstance(v, (list, tuple)):
        return '{' + ', '.join(c(x) for x in v) + '}'
    return str(v)


def hx(v, w=2):
    return f'0x{v:0{w}X}'


def wrap(items, indent, width=100):
    """Comma-separated items as lines of at most ~width characters."""
    lines, cur = [], ''
    for it in items:
        piece = it + ','
        if cur and len(cur) + 1 + len(piece) > width - len(indent):
            lines.append(indent + cur); cur = piece
        else:
            cur = f'{cur} {piece}' if cur else piece
    if cur:
        lines.append(indent + cur)
    return lines


def block(name, items, indent, width=100):
    """'.name = { ... },' over several lines."""
    return [f'{indent}.{name} = {{', *wrap(items, indent + '    ', width), f'{indent}}},']


def hexbytes(data, indent, per_line=16):
    return [indent + ' '.join(f'0x{x:02X},' for x in data[i:i + per_line]) for i in range(0, len(data), per_line)]


HEADER_NOTE = ('/* Generated once by tools/pinky_asset_export.py from the original discs; this file is now\n'
               ' * the source of truth. Edit it here and rebuild (python tools/c_assets.py). Formats and\n'
               ' * field meanings: include/bag2_assets.h. */')


# ----------------------------------------------------------------------------- primitives

def _runs(offsets, step):
    runs = []
    for o in sorted(offsets):
        if runs and o == runs[-1][-1] + step:
            runs[-1].append(o)
        else:
            runs.append([o])
    return runs


def prim_layout(k):
    """Fields of primitive record kind k from tools/bag2_primtable.json (derived from the renderers):
    [(offset, ctype, name, count, element size)], covering the record exactly."""
    t = PT[k]

    def offs(key, kind):
        s = set()
        for corner in t['corners']:
            v = corner.get(key)
            if v and v[0] == kind:
                s.add(v[1] + (v[2] // 8 if kind == 'N' else 0))
        return s

    n_col, r_col = offs('col', 'N'), offs('col', 'RGB')
    groups = [('u16', 'normal', n_col, 2), ('u16', 'top_normal', offs('ocol', 'N') - n_col, 2),
              ('Bag2Rgb', 'rgb', r_col, 4), ('Bag2Rgb', 'top_rgb', offs('ocol', 'RGB') - r_col, 4),
              ('Bag2Uv', 'uv', {cn['uv'] for cn in t['corners'] if 'uv' in cn}, 2)]
    fields = [(0, 'u8', 'vtx', 4, 1)]
    for ctype, name, o, step in groups:
        runs = _runs(o, step)
        for i, r in enumerate(runs):
            fields.append((r[0], ctype, name if len(runs) == 1 else f'{name}_{chr(97 + i)}', len(r), step))
    if t['flags'] is not None:
        fields += [(t['flags'], 'u8', 'tex', 1, 1), (t['flags'] + 1, 'u8', 'clut_row', 1, 1)]
    out, p = [], 0
    for fld in sorted(fields):
        assert fld[0] >= p, (k, fld, p)
        if fld[0] > p:
            out.append((p, 'u8', f'unk{p:02X}', fld[0] - p, 1))
        out.append(fld)
        p = fld[0] + fld[3] * fld[4]
    if p < t['size']:
        out.append((p, 'u8', f'unk{p:02X}', t['size'] - p, 1))
    assert p <= t['size'], k
    return out


def prim_struct_c(k):
    """C typedef text for primitive kind k (used once to write include/bag2_assets.h)."""
    t = PT[k]
    lit = any(cn['col'] and cn['col'][0] == 'N' for cn in t['corners'])
    desc = '+'.join(t['kind']) + (', lit (normal indices)' if lit else ', baked RGB') + \
        (', two-pass decal' if t['twopass'] else '') + (', semi-transparent draw mode' if t['drmode'] else '')
    corners = '; '.join(
        f"c{i}: vtx[{cn['idx'][1] // 8}]"
        + (f", uv +{cn['uv']}" if 'uv' in cn else '') for i, cn in enumerate(t['corners']))
    lines = [f'/* kind {k}: {desc}; {t["size"]} bytes. Corners: {corners}. */', 'typedef struct {']
    for off, ctype, name, count, _ in prim_layout(k):
        decl = f'{ctype} {name}' + (f'[{count}]' if count > 1 or name == 'vtx' else '') + ';'
        note = {'vtx': 'local vertex indices', 'tex': 'texture slot (low 5 bits) | semi-transparency << 5',
                'clut_row': 'palette row added to the slot CLUT', 'normal': 'normal indices (model-wide table)',
                'rgb': 'baked colour (r, g, b, code)', 'uv': 'texture coordinates'}.get(name, '')
        if name.startswith('unk'):
            note = 'not read by the record table; kept as found'
        elif 'top_' in name:
            note = 'top (textured) layer of the decal'
        lines.append(f'    {decl:<24}/* +0x{off:02X}{" " + note if note else ""} */')
    lines += [f'}} Bag2Prim{k:02d};', f'_Static_assert(sizeof(Bag2Prim{k:02d}) == {t["size"]}, "Bag2Prim{k:02d}");']
    return '\n'.join(lines)


def prim_value(k, rec):
    vals = []
    for off, ctype, name, count, size in prim_layout(k):
        if ctype == 'u16':
            v = list(struct.unpack_from(f'<{count}H', rec, off))
        elif ctype in ('Bag2Rgb', 'Bag2Uv'):
            v = [list(rec[off + size * i:off + size * (i + 1)]) for i in range(count)]
        else:
            v = list(rec[off:off + count])
            if name == 'tex':
                v = [hx(v[0])]
        vals.append(v[0] if count == 1 and name != 'vtx' else v)
    return c(vals)


# ----------------------------------------------------------------------------- model

MESH_RT = ['rt_vertices', 'rt_normal_groups', 'rt_copy_out', 'rt_copy_in']
MESH_COUNTS = ['vertex_count', 'normal_base', 'group_count_a', 'group_count_b', 'copy_out_count', 'copy_in_count']


def svec(b, o):
    return list(struct.unpack_from('<4h', b, o))


def xform_value(b, o):
    rot = list(struct.unpack_from('<4h', b, o))
    sc = list(struct.unpack_from('<4i', b, o + 8))
    tr = list(struct.unpack_from('<4i', b, o + 24))
    return c([rot[:3], rot[3], sc[:3], sc[3], tr[:3], tr[3]])


def node_records(data):
    """[(node index, record start, type, end of type data)] in load order."""
    import bag2model as M
    nodes, order, end = M.parse_model(data)
    assert end == len(data)
    p, out = 4 + 16 * len(nodes), []
    for i in order:
        t = struct.unpack_from('<i', data, p)[0]
        if t == 0:
            q = p + 4
        elif t == 2:
            q = p + 8
        elif t == 1:
            q = M.parse_mesh1(data, p)[1]
        elif t == 3:
            q = p + 0xC + 8 * struct.unpack_from('<i', data, p + 8)[0]
        else:
            c1 = struct.unpack_from('<i', data, p + 0x10)[0]; c2, c3 = struct.unpack_from('<hh', data, p + 0x14)
            q = p + 0x4C + 8 * (c1 + c2 + c3)
        out.append((i, p, t, q))
        p = q + 40
    assert p == len(data)
    return nodes, out


def mesh1_node(data, p, q, tname, member, ind):
    """(typedef lines, initialiser lines) of a type-1 mesh node record."""
    nv, nb, ga, gb, nco, nci = struct.unpack_from('<6i', data, p + 0x94)
    counts = struct.unpack_from('<32h', data, p + 0xAC)
    td = ['typedef struct {', '    Bag2Mesh1Header header;']
    init = [f'{ind}.{member} = {{', f'{ind}    .header = {{', f'{ind}        .type = 1,']
    rt = struct.unpack_from('<36I', data, p + 4)
    for name, v in zip(MESH_RT, rt[:4]):
        if v:
            init.append(f'{ind}        .{name} = {hx(v, 8)},')
    if any(rt[4:]):
        init.append(f'{ind}        .rt_prim_list = {c([hx(v, 8) for v in rt[4:]])},')
    init.append(f'{ind}        ' + ', '.join(f'.{n} = {v}' for n, v in zip(MESH_COUNTS, (nv, nb, ga, gb, nco, nci))) + ',')
    init.append(f'{ind}        .prim_count = {{' + ', '.join(f'[{k}] = {n}' for k, n in enumerate(counts) if n) + '},')
    xec = struct.unpack_from('<I', data, p + 0xEC)[0]
    if xec:
        init.append(f'{ind}        .runtime_ec = {hx(xec, 8)},')
    init += block('bbox', [c(svec(data, p + 0xF0 + 8 * i)) for i in range(6)], ind + '        ') + [f'{ind}    }},']
    r = p + 0x120
    if nv:
        td.append(f'    Bag2SVec vertices[{nv}];')
        init += block('vertices', [c(svec(data, r + 8 * i)) for i in range(nv)], ind + '    ')
        r += 8 * nv
    for g in range(ga + gb):
        col, n = list(data[r:r + 4]), struct.unpack_from('<i', data, r + 4)[0]
        label = f'group{g}'
        if n:
            td.append(f'    struct {{ Bag2NormalGroupHeader head; Bag2SVec normals[{n}]; }} {label};'
                      + ('  /* B group */' if g >= ga else ''))
            init.append(f'{ind}    .{label} = {{ {{{c(col)}, {n}}}, {{')
            init += wrap([c(svec(data, r + 8 + 8 * i)) for i in range(n)], ind + '        ')
            init.append(f'{ind}    }} }},')
        else:
            td.append(f'    Bag2NormalGroupHeader {label};')
            init.append(f'{ind}    .{label} = {{{c(col)}, 0}},')
        r += 8 + 8 * n
    for name, n, macro, split in (('copy_out', nco, 'BAG2_COPY_OUT', lambda v: (v & 0xFF, v >> 16, v & 0xFF00)),
                                  ('copy_in', nci, 'BAG2_COPY_IN', lambda v: (v & 0xFFFF, v >> 16, 0))):
        if not n:
            continue
        td.append(f'    u32 {name}[{n}];')
        items = []
        for i in range(n):
            v = struct.unpack_from('<I', data, r + 4 * i)[0]
            a, b2, rest = split(v)
            items.append(f'{macro}({a}, {b2})' if not rest else hx(v, 8))
        init += block(name, items, ind + '    ')
        r += 4 * n
    for k, n in enumerate(counts):
        if not n:
            continue
        td.append(f'    Bag2Prim{k:02d} prims{k:02d}[{n}];')
        init.append(f'{ind}    .prims{k:02d} = {{')
        init += [f'{ind}        {prim_value(k, data[r + PRIM_SIZE[k] * i:r + PRIM_SIZE[k] * (i + 1)])},' for i in range(n)]
        init.append(f'{ind}    }},')
        r += PRIM_SIZE[k] * n
    assert r == q
    return td, init


def model_c(data, sym, prefix, title):
    nodes, recs = node_records(data)
    typedefs, inits = [], []
    ind = '    '
    for i, p, t, q in recs:
        tname, member = f'{prefix}Node{i:02d}', f'node{i:02d}'
        nd = nodes[i]
        note = f'/* node {i}: type {t}, parent {nd["a"]}, next sibling {nd["b"]}, first child {nd["c"]}, next root {nd["d"]} */'
        if t == 1:
            td, init = mesh1_node(data, p, q, tname, member, ind)
            typedefs += [note, *td, f'    Bag2NodeTransform transform;', f'}} {tname};', '']
            inits += [ind + note, *init, f'{ind}    .transform = {xform_value(data, q)},', f'{ind}}},']
        elif t == 4:
            c1 = struct.unpack_from('<i', data, p + 0x10)[0]; c2, c3 = struct.unpack_from('<hh', data, p + 0x14)
            rt = struct.unpack_from('<3I', data, p + 4); x18 = struct.unpack_from('<I', data, p + 0x18)[0]
            td = ['typedef struct {', '    Bag2Type4Header header;']
            init = [f'{ind}.{member} = {{',
                    f'{ind}    .header = {{ .type = 4, ' + (f'.rt = {c([hx(v, 8) for v in rt])}, ' if any(rt) else '')
                    + f'.vertex_count = {c1}, .tri_count = {c2}, .quad_count = {c3},'
                    + (f' .unk18 = {hx(x18, 8)},' if x18 else ''),
                    f'{ind}        .bbox = {c([svec(data, p + 0x1C + 8 * j) for j in range(6)])} }},']
            r = p + 0x4C
            for name, n, fn in (('vertices', c1, lambda o: c(svec(data, o))),
                                ('tris', c2, lambda o: c([list(data[o:o + 4]), list(data[o + 4:o + 8])])),
                                ('quads', c3, lambda o: c([list(data[o:o + 4]), list(data[o + 4:o + 8])]))):
                if n:
                    td.append(f'    {"Bag2SVec" if name == "vertices" else "Bag2FlatPrim"} {name}[{n}];')
                    init += block(name, [fn(r + 8 * j) for j in range(n)], ind + '    ')
                r += 8 * n
            typedefs += [note, *td, '    Bag2NodeTransform transform;', f'}} {tname};', '']
            inits += [ind + note, *init, f'{ind}    .transform = {xform_value(data, q)},', f'{ind}}},']
        elif t == 3:
            n = struct.unpack_from('<i', data, p + 8)[0]
            typedefs += [note, 'typedef struct {', '    Bag2Type3Header header;',
                         *([f'    u8 items[{n}][8];  /* meaning not decoded */'] if n else []),
                         '    Bag2NodeTransform transform;', f'}} {tname};', '']
            inits += [ind + note, f'{ind}.{member} = {{',
                      f'{ind}    .header = {{3, {hx(struct.unpack_from("<I", data, p + 4)[0], 8)}, {n}}},']
            if n:
                inits += [f'{ind}    .items = {{'] + [f'{ind}        {{{", ".join(hx(x) for x in data[p + 12 + 8 * j:p + 20 + 8 * j])}}},' for j in range(n)] + [f'{ind}    }},']
            inits += [f'{ind}    .transform = {xform_value(data, q)},', f'{ind}}},']
        else:
            typed = 'Bag2Node0' if t == 0 else 'Bag2Node2'
            typedefs += [note, f'typedef {typed} {tname};', '']
            val = f'0, {xform_value(data, q)}' if t == 0 else f'2, {struct.unpack_from("<i", data, p + 4)[0]}, {xform_value(data, q)}'
            inits += [ind + note, f'{ind}.{member} = {{{val}}},']
    order = [i for i, *_ in recs]
    top = ['typedef struct {', '    s32 node_count;', f'    Bag2NodeLink links[{len(nodes)}];']
    top += [f'    {prefix}Node{i:02d} node{i:02d};' for i in order]
    top += [f'}} {prefix};', f'_Static_assert(sizeof({prefix}) == {len(data)}, "{prefix}: model block size");', '']
    links = [c([nd['a'], nd['b'], nd['c'], nd['d']]) for nd in nodes]
    lines = [f'/* {title} */', HEADER_NOTE, '#include "bag2_assets.h"', '',
             '/* Node records follow the node table in load order (node, its next-sibling subtree, then its',
             ' * first-child subtree; roots chained through next_root). Each type-1 header count must match the',
             ' * array it describes; c_assets.py re-parses the compiled block to check. */', '',
             *typedefs, *top, f'const {prefix} {sym} = {{', f'    .node_count = {len(nodes)},',
             *block('links', links, '    '), *inits, '};', '']
    return '\n'.join(lines)


# ----------------------------------------------------------------------------- clips

EVENT_NAMES = {1: 'BAG2_EVENT_HAND', 2: 'BAG2_EVENT_SOUND', 0x10: 'BAG2_EVENT_ATTACK'}


def stream_tokens(data, pos, end, root):
    """Delta codes of one stream as macro calls, or None if it does not end on a code boundary."""
    out = []
    while pos < end:
        b = data[pos]
        if root:
            if b == 0x80:
                if pos + 3 > end:
                    return None
                d = struct.unpack_from('>h', data, pos + 1)[0]; out.append(f'R16({d})'); pos += 3
            else:
                out.append(f'R8({b - 256 if b & 0x80 else b})'); pos += 1
        else:
            if b & 0xF0 == 0xF0:
                if pos + 2 > end:
                    return None
                d = ((b << 8) | data[pos + 1]) & 0xFFF; d = d - 0x1000 if d & 0x800 else d
                out.append(f'B12({d})'); pos += 2
            else:
                d = (b - 0x78) & 0xFF; out.append(f'B8({d - 256 if d & 0x80 else d})'); pos += 1
    return out if pos == end else None


def clip_c(clip, tname, member, comment, prefixed=True):
    """(typedef lines, initialiser lines, type name) of one {u32 size; clip} entry, or of a bare clip
    (prefixed=False: no size word, as in a Fever entry's separate clip objects)."""
    ind = '    '
    n = len(clip)
    size_td = ['    u32 size;'] if prefixed else []
    if prefixed and n == 4 and clip == bytes(4):
        return ([], [f'{ind}.{member} = {{4, 0}},  /* {comment} */'], 'Bag2EmptyClip')

    def raw():
        td = [f'typedef struct BAG2_PACKED {{ {"u32 size; " if prefixed else ""}u8 bytes[{n}]; }} {tname};  /* not structured */']
        return td, [f'{ind}.{member} = {{ {f"{n}, " if prefixed else ""}{{  /* {comment} */', *hexbytes(clip, ind + '    '),
                    f'{ind}}} }},'], tname

    if n < 8:
        return raw()
    off, frames = struct.unpack_from('<IH', clip, 0)
    step, ntr = clip[6], clip[7]
    if off < 8 + ntr or off + 4 > n:
        return raw()
    rel = struct.unpack_from('<I', clip, off)[0]
    td = [f'/* {comment} */', f'typedef struct BAG2_PACKED {{', *size_td, '    Bag2ClipHeader head;']
    init = [f'{ind}/* {comment} */', f'{ind}.{member} = {{', *([f'{ind}    .size = {n},'] if prefixed else []),
            f'{ind}    .head = {{ .stream_offset = {off}, .frames = {frames}, .step = {step}, .track_count = {ntr} }},']
    if ntr:
        td.append(f'    u8 tracks[{ntr}];')
        init.append(f'{ind}    .tracks = {c(list(clip[8:8 + ntr]))},')
    if off > 8 + ntr:
        td.append(f'    u8 pad[{off - 8 - ntr}];')
        init.append(f'{ind}    .pad = {c(list(clip[8 + ntr:off]))},')
    td.append('    u32 event_offset;  /* event block = (u8 *)&event_offset + event_offset */')
    init.append(f'{ind}    .event_offset = {rel},')
    p = off + 4
    for t in [-1] + list(clip[8:8 + ntr]):
        for axis in 'xyz':
            if p + 4 > n:
                return raw()
            size, start = struct.unpack_from('<Hh', clip, p)
            if size < 4 or p + size > n:
                return raw()
            name = f'root_{axis}' if t < 0 else f'bone{t:02d}_{axis}'
            toks = stream_tokens(clip, p + 4, p + size, t < 0)
            td.append(f'    struct BAG2_PACKED {{ Bag2StreamHeader head; u8 deltas[{size - 4}]; }} {name};')
            if toks is None:
                init.append(f'{ind}    .{name} = {{ BAG2_STREAM({size - 4}, {start}), {{  /* raw: not decodable */')
                init += hexbytes(clip[p + 4:p + size], ind + '        ')
            else:
                init.append(f'{ind}    .{name} = {{ BAG2_STREAM({size - 4}, {start}), {{')
                init += wrap(toks, ind + '        ', 110)
            init.append(f'{ind}    }} }},')
            p += size
    r = off + rel
    if r < p or r + 4 > n:
        return raw()
    if r > p:
        td.append(f'    u8 align[{r - p}];')
        init.append(f'{ind}    .align = {c(list(clip[p:r]))},')
    unk0, beats = struct.unpack_from('<HH', clip, r)
    q = r + 4 + 2 * beats
    events = []
    while q + 2 <= n and struct.unpack_from('<H', clip, q)[0]:
        if q + 6 > n:
            return raw()
        events.append(struct.unpack_from('<3H', clip, q)); q += 6
    if q + 2 > n:
        return raw()
    td.append('    Bag2EventBlockHeader event_head;')
    init.append(f'{ind}    .event_head = {{ .unk0 = {unk0}, .beats = {beats} }},')
    if beats:
        td.append(f'    u16 beat_marks[{beats}];')
        init.append(f'{ind}    .beat_marks = {c(list(struct.unpack_from(f"<{beats}H", clip, r + 4)))},')
    if events:
        td.append(f'    Bag2ClipEvent events[{len(events)}];')
        init.append(f'{ind}    .events = {{')
        for typ, frame, val in events:
            init.append(f'{ind}        {{ {EVENT_NAMES.get(typ, hx(typ))}, {frame}, {hx(val, 4) if typ == 2 else val} }},')
        init.append(f'{ind}    }},')
    td.append('    u16 events_end;  /* type 0 ends the list */')
    init.append(f'{ind}    .events_end = 0,')
    tail = clip[q + 2:]
    if tail:
        td.append(f'    u8 tail[{len(tail)}];  /* cleared event slots and padding */')
        init.append(f'{ind}    .tail = {c(list(tail))},')
    td.append(f'}} {tname};')
    init.append(f'{ind}}},')
    return td, init, tname


def clip_comments():
    """Where each of the 101 slots comes from (pinky_assets.clip_block), for the comments only."""
    try:
        import pinky_assets as p
        from bag1_animation_policy import own_result
        f = p.f
        out = []
        for i in range(101):
            kind, j = f.ROLE[i]
            if f.SLOT[f.ROLE[i]] != i:
                out.append(f'BAG2 clip {i}: empty, aliased at run time to clip {f.SLOT[f.ROLE[i]]}')
            elif own_result(i) is not None:
                out.append(f'BAG2 clip {i}: BAG1 Pinky clip {own_result(i)} (result clip)')
            elif kind == 'F':
                out.append(f'BAG2 clip {i}: BAG1 Pinky clip {j}')
            else:
                out.append(f'BAG2 clip {i}: Kelly (archive row {p.MODEL_ROW}) clip {i}, root height rescaled')
        return out
    except Exception:  # noqa: BLE001 - comments only
        return [f'BAG2 clip {i}' for i in range(101)]


def clips_c(data, sym, prefix, title):
    p, clips = 0, []
    while True:
        size = struct.unpack_from('<I', data, p)[0]
        if not size:
            break
        clips.append(data[p + 4:p + 4 + size]); p += 4 + size
    assert data[p:] == bytes(4), 'clip block must end with one zero size word'
    notes = clip_comments() if len(clips) == 101 else [f'clip {i}' for i in range(len(clips))]
    typedefs, inits, members = [], [], []
    for i, clip in enumerate(clips):
        td, init, tname = clip_c(clip, f'{prefix}{i:03d}', f'clip{i:03d}', notes[i])
        typedefs += td + ([''] if td else [])
        inits += init
        members.append(f'    {tname} clip{i:03d};')
    lines = [f'/* {title} */', HEADER_NOTE, '#include "bag2_assets.h"', '',
             '/* Streams hold per-key deltas: R8/R16 (root translation) and B8/B12 (bone angles, 4096 = 360',
             ' * degrees), exactly the codes the decoder (exe 0x800126B8) reads. BAG2_STREAM(n, start) gives the',
             ' * stream header for n delta bytes; keep n equal to the deltas[] size of the typedef. */', '',
             *typedefs, 'typedef struct BAG2_PACKED {', *members, '    u32 end;  /* zero size word ends the list */',
             f'}} {prefix}s;', f'_Static_assert(sizeof({prefix}s) == {len(data)}, "{prefix}s: clip block size");', '',
             f'const {prefix}s {sym} = {{', *inits, '    .end = 0,', '};', '']
    return '\n'.join(lines)


def single_clip_c(clip, sym, tname, comment):
    """A bare clip as one top-level object (no size word)."""
    td, init, t = clip_c(clip, tname, sym, comment, prefixed=False)
    assert t == tname
    init = [ln[4:] for ln in init]
    k = next(i for i, ln in enumerate(init) if ln.startswith(f'.{sym} = '))
    init[k] = f'const {tname} {sym} = ' + init[k][len(f'.{sym} = '):]
    init[-1] = init[-1].rstrip(',') + ';'
    return td + [f'_Static_assert(sizeof({tname}) == {len(clip)}, "{tname}: clip size");', ''] + init + ['']


def fever_c(clips):
    lines = ['/* Pinky Fever Time routines: her BAG1 32-beat clips (P_PINKA2.DFS child 1, clips 82 and 83) with',
             ' * pinky_assets.events() applied (sound ids 0x16xx -> 0x23xx). The Fever entry plays them as',
             " * a, b, a in place of the template's three Fever clips. Each object is one bare clip (no size",
             ' * word); the build adds the length prefixes when it assembles the Fever clip list. */',
             HEADER_NOTE, '#include "bag2_assets.h"', '']
    for data, sym, tname, comment in clips:
        lines += single_clip_c(data, sym, tname, comment)
    return '\n'.join(lines)


# ----------------------------------------------------------------------------- TIMs

def tim_parts(data):
    tid, flags = struct.unpack_from('<II', data, 0)
    assert tid == 0x10 and flags & 8, 'model TIMs carry a CLUT'
    cs, cx, cy, cw, ch = struct.unpack_from('<I4H', data, 8)
    q = 8 + cs
    ps, px, py, pw, ph = struct.unpack_from('<I4H', data, q)
    assert cs == 12 + 2 * cw * ch and ps == 12 + 2 * pw * ph and q + ps == len(data)
    return flags, (cs, cx, cy, cw, ch), (ps, px, py, pw, ph), q


def tim_c(data, sym, tname, title):
    flags, cl, px, q = tim_parts(data)
    bpp = {8: '4-bit', 9: '8-bit'}.get(flags, f'flags {flags}')
    td = [f'/* {title} */', 'typedef struct {', '    Bag2TimHeader head;', '    Bag2TimBlockHeader clut_head;',
          f'    u16 clut[{cl[4]}][{cl[3]}];  /* 15-bit colours (bit 15 = STP), one palette per row */',
          '    Bag2TimBlockHeader pixel_head;',
          f'    u8 pixels[{px[4]}][{px[3] * 2}];  /* {bpp} indices, low nibble/byte = left pixel */',
          f'}} {tname};', f'_Static_assert(sizeof({tname}) == {len(data)}, "{tname}: TIM size");', '']
    init = [f'const {tname} {sym} = {{', f'    .head = {{ 0x10, {flags} }},',
            f'    .clut_head = {{ {cl[0]}, {cl[1]}, {cl[2]}, {cl[3]}, {cl[4]} }},', '    .clut = {']
    for r in range(cl[4]):
        row = struct.unpack_from(f'<{cl[3]}H', data, 20 + 2 * cl[3] * r)
        init.append('        {' + ', '.join(hx(v, 4) for v in row) + '},')
    init += ['    },', f'    .pixel_head = {{ {px[0]}, {px[1]}, {px[2]}, {px[3]}, {px[4]} }},', '    .pixels = {  /* opaque pixel data, one image row per brace */']
    row = px[3] * 2
    for y in range(px[4]):
        rb = data[q + 12 + row * y:q + 12 + row * (y + 1)]
        init.append('        {' + ''.join(hexbytes(rb, '', row)).rstrip(',') + '},')
    init += ['    },', '};', '']
    return td + init


def textures_c(tims):
    lines = ['/* Pinky model textures (BAG1 3D model TIMs; BAG1 2D art is never exported here). */', HEADER_NOTE,
             '#include "bag2_assets.h"', '',
             '/* The build moves each TIM to the CLUT/pixel VRAM position of the TIM it replaces',
             ' * (build_frida_model.with_position); the positions below are BAG1\'s. */', '']
    for data, sym, tname, title in tims:
        lines += tim_c(data, sym, tname, title)
    return '\n'.join(lines)


# ----------------------------------------------------------------------------- SEDT / pBAV

def sedt_c(data, sym, tname, title):
    magic, nb, oh, ob, ot = struct.unpack_from('<4s4I', data, 0)
    assert magic == b'SEDT' and nb == 3 and oh == 20
    hdr, body, tab = data[oh:ob], data[ob:ot], data[ot:]
    assert hdr[:4] == b'pBAV'
    ps, ts, vs = struct.unpack_from('<3H', hdr, 0x12)
    assert len(hdr) == 0x820 + 512 * ps + 512
    vsz = struct.unpack_from('<256H', hdr, 0x820 + 512 * ps)
    sizes = [8 * vsz[i] for i in range(1, vs + 1)]
    assert sum(sizes) == len(body)
    count = struct.unpack_from('<I', tab, 0)[0]
    assert len(tab) == 4 + 8 * count
    td = [f'/* {title} */', 'typedef struct {', '    Bag2SedtHeader sedt;', '    Bag2VabHeader vab;',
          '    Bag2ProgAtr programs[128];', f'    Bag2VagAtr tones[{ps}][16];',
          '    u16 vag_size[256];  /* VAG sizes in 8-byte units; [0] unused */']
    td += [f'    u8 vag{i + 1:02d}[{s}];' for i, s in enumerate(sizes)]
    td += ['    u32 sfx_count;', f'    Bag2SfxEntry sfx[{count}];  /* entry j plays program j */', f'}} {tname};',
           f'_Static_assert(sizeof({tname}) == {len(data)}, "{tname}: SEDT size");', '']
    v = struct.unpack_from('<4sIIIHHHHBBBBI', hdr, 0)
    init = [f'const {tname} {sym} = {{', f"    .sedt = {{ {{'S', 'E', 'D', 'T'}}, 3, {oh}, {ob}, {ot} }},",
            f"    .vab = {{ {{'p', 'B', 'A', 'V'}}, {v[1]}, {v[2]}, {v[3]}, {hx(v[4], 4)}, {v[5]}, {v[6]}, {v[7]}, "
            f"{v[8]}, {v[9]}, {v[10]}, {v[11]}, {hx(v[12], 8)} }},", '    .programs = {']
    for i in range(128):
        pr = struct.unpack_from('<6BhII', hdr, 0x20 + 16 * i)
        init.append(f'        {{{", ".join(str(x) for x in pr[:7])}, {hx(pr[7], 8)}, {hx(pr[8], 8)}}},'
                    + (f'  /* program {i} */' if pr[0] else ''))
    init += ['    },', '    .tones = {']
    for pr in range(ps):
        init.append('        {  /* program %d */' % pr)
        for t in range(16):
            a = struct.unpack_from('<16B2H2h4H', hdr, 0x820 + 32 * (16 * pr + t))
            init.append('            {' + ', '.join(str(x) for x in a[:16]) + ', ' + ', '.join(hx(x, 4) for x in a[16:18])
                        + f', {a[18]}, {a[19]}, {{' + ', '.join(hx(x, 4) for x in a[20:]) + '}},')
        init.append('        },')
    init += ['    },', '    .vag_size = {' + ', '.join(f'[{i}] = {s}' for i, s in enumerate(vsz) if s) + '},']
    p = 0
    for i, s in enumerate(sizes):
        init.append(f'    .vag{i + 1:02d} = {{  /* SPU ADPCM, one 16-byte block per line (opaque) */')
        init += hexbytes(body[p:p + s], '        ')
        init.append('    },')
        p += s
    init += [f'    .sfx_count = {count},', '    .sfx = {']
    for j in range(count):
        e = struct.unpack_from('<4H', tab, 4 + 8 * j)
        init.append('        {' + ', '.join(hx(x, 4) for x in e) + '},')
    init += ['    },', '};', '']
    return td + init


def sounds_c(banks):
    lines = ['/* Pinky sound banks (SEDT: pBAV v7 header + SPU ADPCM samples + SFX id table). */', HEADER_NOTE,
             '#include "bag2_assets.h"', '']
    for data, sym, tname, title in banks:
        lines += sedt_c(data, sym, tname, title)
    return '\n'.join(lines)


# ----------------------------------------------------------------------------- main

FILES = {
    'pinky_model.c': lambda s: model_c(s['model'], 'pinky_model', 'PinkyModel',
                                       'Pinky model: BAG1 PLAYER2/P_PINKA2.DFS child 0 in the BAG2 layout (bag1conv).'),
    'pinky_alt_model.c': lambda s: model_c(s['alt_model'], 'pinky_alt_model', 'PinkyAltModel',
                                           'Pinky alternate model: BAG1 PLAYER4/P_PINKA4.DFS child 0 in the BAG2 layout.'),
    'pinky_clips.c': lambda s: clips_c(s['clips'], 'pinky_clips', 'PinkyClip',
                                       'Pinky clip block: 101 BAG2 clip slots (her BAG1 clips by role, Kelly donors).'),
    'pinky_textures.c': lambda s: textures_c([
        (s['tim_main0'], 'pinky_tim_main0', 'PinkyTimMain0', 'Model TIM 0: BAG1 PLAYER1E/P_PINKA1.DFS child 4'),
        (s['tim_main1'], 'pinky_tim_main1', 'PinkyTimMain1', 'Model TIM 1: BAG1 PLAYER1E/P_PINKA1.DFS child 5'),
        (s['tim_costume2'], 'pinky_tim_costume2', 'PinkyTimCostume2',
         'Costume 2 model TIM 0: BAG1 PLAYER3E/P_PINKA3.DFS child 4')]),
    'pinky_sounds.c': lambda s: sounds_c([
        (s['sfx_bank'], 'pinky_sfx_bank', 'PinkySfxBank',
         'Pinky SFX bank: BAG1 P_PINKA1.DFS child 6, SFX ids 0x16xx renumbered to 0x23xx'),
        (s['name_calls'], 'pinky_name_calls', 'PinkyNameCalls',
         'Pinky name calls: BAG1 P_PINKA1.DFS child 7 reduced to ids 0x2060 / 0x2061 (P1 / P2)')]),
    'pinky_fever.c': lambda s: fever_c([
        (s['fever_a'], 'pinky_fever_clip_a', 'PinkyFeverClipA', 'Fever clip a: BAG1 Pinky clip 82 (played 1st and 3rd)'),
        (s['fever_b'], 'pinky_fever_clip_b', 'PinkyFeverClipB', 'Fever clip b: BAG1 Pinky clip 83 (played 2nd)')]),
}


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--force', action='store_true', help='overwrite existing C files')
    ap.add_argument('--out', type=Path, default=OUT_DIR, help='output folder (default decomp/pinky/assets)')
    ap.add_argument('--check', action='store_true', help='compile the written files and compare with the producers')
    ap.add_argument('--only', nargs='+', choices=sorted(FILES), metavar='FILE',
                    help=f'export only these files (choices: {", ".join(sorted(FILES))}); others are not touched')
    args = ap.parse_args()
    selected = args.only or list(FILES)
    existing = [n for n in selected if (args.out / n).exists()]
    if existing and not args.force:
        raise SystemExit(f'Refusing to overwrite existing C (the C is the source of truth): {", ".join(existing)}. '
                         'Use --force only to discard those edits.')
    s = sources()
    args.out.mkdir(parents=True, exist_ok=True)
    for name in selected:
        text = FILES[name](s)
        (args.out / name).write_text(text, encoding='utf-8', newline='\n')
        print(f'{name}: {len(text.encode()):,} bytes of C')
    if args.check:
        import c_assets
        built = c_assets.build_all(args.out, {k: v for k, v in c_assets.PINKY_ASSETS.items() if v[0] in selected})
        bad = [k for k in built if built[k] != s[k]]
        print('round trip:', 'OK' if not bad else f'MISMATCH {bad}')
        if bad:
            raise SystemExit(1)


if __name__ == '__main__':
    main()
