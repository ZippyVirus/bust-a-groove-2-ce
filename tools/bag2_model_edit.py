"""bag2_model_edit.py: edit a BAG2 character costume in Blender and put it back on the disc.

    python tools/bag2_model_edit.py export ENTRY OUT.glb [--bin BUST2.BIN]
        Editable glTF of the costume model ENTRY (e.g. 195 = Bi-O's second costume) with its skeleton, textures
        (one image per texture page + palette row) and the rest pose. Open it in Blender (File > Import > glTF 2.0).
    python tools/bag2_model_edit.py check ENTRY IN.glb [--bin BUST2.BIN]
        Validate an edited .glb and report what changed and the memory budget. Writes nothing.
    python tools/bag2_model_edit.py import ENTRY IN.glb --out NEW_BUST2.BIN [--bin BUST2.BIN]
        Validate, then write a BUST2.BIN with the costume replaced (model entry ENTRY and its P2 copy ENTRY + 1,
        texture entries ENTRY - 36 and ENTRY - 35).

The modeller's rules are in docs/MODEL_EDITING.md. Format: docs/MODEL_FORMAT.md. What the import does:
  - Parts (nodes) whose faces are unchanged are copied byte for byte. A changed part is rebuilt: faces that match an
    original polygon keep its exact record (type, colours, normals); new faces become lit GT3/GT4 (textured
    material) or G3/G4 (colour material). Triangles are paired back into quads where they share an edge.
  - A face belongs to the part drawn last among its vertices' bones; vertices of earlier parts reach it through the
    game's seam tables (copy-out / copy-in, MODEL_FORMAT.md), which are extended when a new seam needs it.
  - Changed texture images are re-encoded into the same 4-bit pages and palettes (16 colours per palette row).
  - Budget: a player's model entry plus its run-time data (GPU packets, double-buffered) must fit the fixed
    per-player slot (P1 0x800DDF98..0x80155234, P2 0x80155234..0x801CC510).
"""
import argparse
import io
import json
import os
import re
import struct
import sys
from collections import defaultdict

import numpy as np
from PIL import Image, ImageDraw

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import bag2model as M          # noqa: E402
import bag2gltf as G           # noqa: E402

BIN = os.path.join(ROOT, 'extracted', 'USA', 'BUST2.BIN')
SCALE = 25000.0                # game units per glTF metre (bag2gltf's default)
PT = G.PT                      # primitive record layouts (bag2_primtable.json)
# GPU packet bytes per primitive, per frame buffer (builder 0x8001FF34). Solved exactly (zero residual) from the
# packet sizes the game stores in each run-time node (+0xA4) for Bi-O's 28 meshes.
PACKET = {0: 20, 1: 24, 2: 32, 3: 40, 4: 40, 5: 52, 6: 28, 7: 36, 8: 64, 9: 88}
# Per-player load slots: the model entry loads at the slot start, its run-time data (character struct, nodes, clip
# tables, double-buffered packets of meshes, shadow and extra models) follows (0x80032AC0 -> 0x80030A4C).
SLOTS = {'P1': 0x80155234 - 0x800DDF98, 'P2': 0x801CC510 - 0x80155234}
# Measured run-time bytes after the entry (DuckStation, P1, break 0x80032B24 v0) for entries with the same model
# structure. Run-time = this - 2 * retail mesh packets + 2 * new mesh packets.
RUNTIME = {123: 187036, 195: 187036, 129: 146364, 127: 151252, 131: 139788, 125: 158720}
MAX_SLOT = 5398                # seam slots stay within the range Bi-O's own tables use (retail max 6416)
NEW_TYPES = {('tex', 3): 4, ('tex', 4): 5, ('col', 3): 6, ('col', 4): 7}
MAT_RE = re.compile(r'^(tex|dtex|col)(?:_s(\d+)_p(\d+))?(_semi)?$')


# ---------------------------------------------------------------- disc access
def kids(b):
    n = struct.unpack_from('<I', b, 4)[0]
    return [b[o:o + s] for o, s in struct.iter_unpack('<II', b[8:8 + 8 * n])]


def dfs(children):
    head = 8 + 8 * len(children)
    table, p = [], head
    for c in children:
        p = (p + 3) & ~3
        table.append((p, len(c)))
        p += len(c)
    out = bytearray(b'DFS_' + struct.pack('<I', len(children)) + b''.join(struct.pack('<II', *t) for t in table))
    for (o, _), c in zip(table, children):
        out.extend(bytes(o - len(out)))
        out.extend(c)
    out.extend(bytes(-len(out) % 4))
    return bytes(out)


def toc(b):
    n = struct.unpack_from('<I', b, 4)[0]
    return [list(t) for t in struct.iter_unpack('<II', b[8:8 + 8 * n])]


def entry(b, e):
    o, s = toc(b)[e]
    return b[o:o + s]


# ---------------------------------------------------------------- model structure
def node_spans(model):
    """[(start, end)] byte span of every node record (type word .. end of the 40-byte transform), by node index."""
    nodes, order, end = M.parse_model(model)
    spans = [None] * len(nodes)
    p = 4 + 16 * len(nodes)
    for i in order:
        start = p
        t = struct.unpack_from('<i', model, p)[0]
        if t == 0:
            p += 4
        elif t == 2:
            p += 8
        elif t == 1:
            p = M.parse_mesh1(model, p)[1]
        elif t == 3:
            p += 0xC + 8 * struct.unpack_from('<i', model, p + 8)[0]
        elif t == 4:
            c1 = struct.unpack_from('<i', model, p + 0x10)[0]
            c2, c3 = struct.unpack_from('<hh', model, p + 0x14)
            p += 0x4C + 8 * (c1 + c2 + c3)
        p += 40
        spans[i] = (start, p)
    assert p == end == len(model), 'node spans do not cover the model block'
    return nodes, order, spans


def mesh_bytes(m):
    """Serialise a type-1 mesh dict (bag2model.parse_mesh1 layout) without its transform."""
    counts = [len(m['prims'].get(k, [])) for k in range(32)]
    ga, gb = m['ngroups']
    head = bytearray(0x120)
    struct.pack_into('<i', head, 0, 1)
    struct.pack_into('<6i', head, 0x94, len(m['verts']), m['x98'], ga, gb, len(m['copy_out']), len(m['copy_in']))
    struct.pack_into('<32h', head, 0xAC, *counts)
    struct.pack_into('<i', head, 0xEC, m['xec'])
    for i, v in enumerate(m['bbox']):
        struct.pack_into('<4h', head, 0xF0 + 8 * i, *v)
    out = bytearray(head)
    for v in m['verts']:
        out += struct.pack('<4h', *v, 0)
    for col, ns in m['normal_groups']:
        out += bytes(col) + struct.pack('<i', len(ns))
        for n in ns:
            out += struct.pack('<4h', *n, 0)
    out += b''.join(struct.pack('<I', w) for w in m['copy_out'])
    out += b''.join(struct.pack('<I', w) for w in m['copy_in'])
    for k in range(32):
        for r in m['prims'].get(k, []):
            out += r
    return bytes(out)


def model_bytes(model, nodes, order, spans, meshes):
    """Rebuild the model block: node records in load order; type-1 meshes from `meshes` (index -> mesh dict)."""
    out = bytearray(model[:4 + 16 * len(nodes)])
    for i in order:
        s, e = spans[i]
        if i in meshes:
            out += mesh_bytes(meshes[i]) + model[e - 40:e]
        else:
            out += model[s:e]
    return bytes(out)


def mesh_packets(meshes, nodes):
    tot = 0
    for i, nd in enumerate(nodes):
        m = meshes.get(i) if nd['type'] == 1 else (meshes.get(nd.get('ref')) if nd['type'] == 2 else None)
        if m:
            for k, recs in m['prims'].items():
                if k not in PACKET:
                    raise SystemExit(f'primitive type {k} has no packet size yet (only Bi-O types 0-9 are measured)')
                tot += PACKET[k] * len(recs)
    return tot


# ---------------------------------------------------------------- geometry of a costume
def fld(r, f):
    return (int.from_bytes(r[f[0]:f[0] + 4], 'little') >> f[1]) & 0xFF


def nfield(r, f):
    return (int.from_bytes(r[f[1]:f[1] + 4], 'little') >> f[2]) & 0xFFFF


def set_nfield(r, f, v):
    w = int.from_bytes(r[f[1]:f[1] + 4], 'little')
    w = (w & ~(0xFFFF << f[2])) | ((v & 0xFFFF) << f[2])
    r[f[1]:f[1] + 4] = w.to_bytes(4, 'little')


def mat_name(k, r):
    t = PT[k]
    if not t['textured']:
        return 'col' + ('_semi' if k in (18, 19, 20, 21, 22, 23, 30, 31) else '')
    fb = r[t['flags']]
    return f"{'dtex' if t['twopass'] else 'tex'}_s{fb & 31}_p{r[t['flags'] + 1]}" + ('_semi' if fb >> 5 else '')


class Costume:
    """One costume: model entry `e` (P1 copy), its texture entry e - 36. World matrices in game units come from
    bag2gltf.build (same placement of alternate hands as the viewer export)."""

    def __init__(self, binbytes, e):
        self.e = e
        self.entry = entry(binbytes, e)
        self.children = kids(self.entry)
        self.model = self.children[0]
        self.nodes, self.order, self.spans = node_spans(self.model)
        hands = G.HT.get(str(e))
        _, self.world, _, _, _, self.parent = G.build(self.model, 1.0, hands)
        self.meshes = {i: nd['mesh'] for i, nd in enumerate(self.nodes) if nd['type'] == 1}
        self.draw = [i for i in self.order if i in self.meshes]          # draw order of type-1 meshes
        self.rank = {i: k for k, i in enumerate(self.draw)}
        self.tex_entry = entry(binbytes, e - 36)
        self.tex_children = kids(self.tex_entry)
        self.slots = []                                                    # slot -> index of its TIM child
        for ci, c in enumerate(self.tex_children):
            if c[:4] == b'\x10\0\0\0':
                f = struct.unpack_from('<I', c, 4)[0]
                L = struct.unpack_from('<I', c, 8)[0] if f & 8 else 0
                if struct.unpack_from('<2H', c, 8 + L + 4) != (960, 200):
                    self.slots.append(ci)
        self.tims = [G.tim_parse(self.tex_children[ci]) for ci in self.slots]
        self.faces = self._faces()

    def _faces(self):
        """Every primitive as a face: owner node, type, record, corners [(world pos, joint, local index, uv)].
        Seam (copy-in) corners are bound to the node that wrote them (copy-out), as the game resolves them."""
        shared = {}
        faces = []
        for i in self.draw:
            m = self.meshes[i]
            W = self.world[i]
            V = np.array(m['verts'], float)
            wv = (W @ np.c_[V, np.ones(len(V))].T).T[:, :3]
            for w in m['copy_out']:
                shared[w >> 16] = (wv[w & 0xFF], i)
            buf = {k: (p, i) for k, p in enumerate(wv)}
            for w in m['copy_in']:
                buf[w >> 16] = shared[w & 0xFFFF]
            for k, recs in sorted(m['prims'].items()):
                t = PT[k]
                for r in recs:
                    cs = []
                    for c in t['corners']:
                        p, j = buf[fld(r, c['idx'])]
                        uv = (r[c['uv']], r[c['uv'] + 1]) if t['textured'] else None
                        cs.append((p, j, fld(r, c['idx']), uv))
                    faces.append({'owner': i, 'type': k, 'rec': r, 'corners': cs, 'mat': mat_name(k, r)})
        return faces

    def normal_table(self):
        """Model-wide normal index -> (unit normal in world space, rgb)."""
        out = {}
        for i in self.draw:
            m = self.meshes[i]
            R = self.world[i][:3, :3]
            j = m['x98']
            for col, ns in m['normal_groups']:
                for n in ns:
                    v = R @ (np.array(n, float) / 4096)
                    out[j] = (v / (np.linalg.norm(v) or 1), tuple(col[:3]))
                    j += 1
        return out


def tex_slots(children):
    """Texture slot -> child index: the TIMs of an overlay+texture entry, skipping the 64x56 one at VRAM (960,200)
    (MODEL_FORMAT.md, Textures)."""
    out = []
    for ci, c in enumerate(children):
        if c[:4] == b'\x10\0\0\0':
            f = struct.unpack_from('<I', c, 4)[0]
            L = struct.unpack_from('<I', c, 8)[0] if f & 8 else 0
            if struct.unpack_from('<2H', c, 8 + L + 4) != (960, 200):
                out.append(ci)
    return out


def corner_key(pos, uv):
    return (tuple(int(round(x)) for x in pos), uv)


def face_key(mat, corners):
    """Order-independent identity of a face: material + set of (rounded world position, uv)."""
    return (mat, frozenset(corner_key(p, uv) for p, uv in corners))


# ---------------------------------------------------------------- export
def srgb_to_lin(x):
    x = min(1.0, max(0.0, x))
    return x / 12.92 if x <= 0.04045 else ((x + 0.055) / 1.055) ** 2.4


def lin_to_srgb(x):
    x = min(1.0, max(0.0, x))
    return x * 12.92 if x <= 0.0031308 else 1.055 * x ** (1 / 2.4) - 0.055


def export(cos, path):
    norms = cos.normal_table()
    tris = defaultdict(list)          # material -> [corner dicts x3]
    for f in cos.faces:
        t = PT[f['type']]
        r = f['rec']
        corners = []
        for ci, (p, j, li, uv) in enumerate(f['corners']):
            col = t['corners'][ci]['col']
            if col and col[0] == 'N':
                n, rgb = norms.get(nfield(r, col), (None, (128, 128, 128)))
            else:
                n, rgb = None, tuple(r[col[1]:col[1] + 3]) if col else (128, 128, 128)
            corners.append({'p': p, 'j': j, 'n': n, 'rgb': rgb, 'uv': uv})
        # the game's corner order is clockwise seen from outside (its normals point outward against it); glTF and
        # Blender take counter-clockwise as the front, so each triangle is written reversed (read_edit undoes it)
        order = [(0, 2, 1)] if len(corners) == 3 else [(0, 2, 1), (1, 2, 3)]
        for a, b, c in order:
            tris[f['mat']].append([corners[a], corners[b], corners[c]])
    write_glb(cos, path, tris)
    return sum(len(v) for v in tris.values())


def write_glb(cos, path, tris):
    bin_ = bytearray()
    views, accs = [], []

    def add(arr, target=None, comp=5126, typ='VEC3', minmax=False):
        arr = np.ascontiguousarray(arr)
        bin_.extend(bytes(-len(bin_) % 4))
        off = len(bin_)
        bin_.extend(arr.tobytes())
        v = {'buffer': 0, 'byteOffset': off, 'byteLength': arr.nbytes}
        if target:
            v['target'] = target
        views.append(v)
        a = {'bufferView': len(views) - 1, 'componentType': comp, 'count': len(arr), 'type': typ}
        if minmax:
            a['min'] = arr.min(0).tolist()
            a['max'] = arr.max(0).tolist()
        accs.append(a)
        return len(accs) - 1

    images, textures, materials, prims = [], [], [], []
    img_index = {}
    for mat in sorted(tris):
        kind, slot, row, semi = MAT_RE.match(mat).groups()
        m = {'name': mat, 'doubleSided': True,
             'pbrMetallicRoughness': {'metallicFactor': 0.0, 'roughnessFactor': 1.0}}
        if kind != 'col':
            key = (int(slot), int(row), bool(semi))
            if key not in img_index:
                png = G.tim_png(cos.tims[key[0]], key[1], key[2])
                bin_.extend(bytes(-len(bin_) % 4))
                off = len(bin_)
                bin_.extend(png)
                views.append({'buffer': 0, 'byteOffset': off, 'byteLength': len(png)})
                images.append({'bufferView': len(views) - 1, 'mimeType': 'image/png',
                               'name': f's{slot}_p{row}' + ('_semi' if semi else '')})
                textures.append({'source': len(images) - 1, 'sampler': 0})
                img_index[key] = len(textures) - 1
            m['pbrMetallicRoughness']['baseColorTexture'] = {'index': img_index[key]}
            m['alphaMode'] = 'BLEND' if semi else 'MASK'
            if not semi:
                m['alphaCutoff'] = 0.5
        materials.append(m)
        # shared vertices where every attribute matches, so Blender keeps surfaces connected
        vmap, P, N, C, J, UV, idx = {}, [], [], [], [], [], []
        for tr in tris[mat]:
            P3 = np.array([c['p'] for c in tr], float)
            fn = np.cross(P3[1] - P3[0], P3[2] - P3[0])
            fn = fn / (np.linalg.norm(fn) or 1)
            for c in tr:
                n = c['n'] if c['n'] is not None else fn
                div = 255.0 if kind == 'col' else 128.0
                rgb = tuple(srgb_to_lin(v / div) for v in c['rgb'])
                uv = ((c['uv'][0] + 0.5) / 256, (c['uv'][1] + 0.5) / 256) if c['uv'] else (0.0, 0.0)
                key = (tuple(np.round(c['p'], 3)), c['j'], tuple(np.round(n, 4)), rgb, uv)
                if key not in vmap:
                    vmap[key] = len(P)
                    P.append(c['p'] / SCALE)
                    N.append(n)
                    C.append(list(rgb) + [1.0])
                    J.append([c['j'], 0, 0, 0])
                    UV.append(uv)
                idx.append(vmap[key])
        attrs = {'POSITION': add(np.array(P, np.float32), 34962, minmax=True),
                 'NORMAL': add(np.array(N, np.float32), 34962),
                 'COLOR_0': add(np.array(C, np.float32), 34962, typ='VEC4'),
                 'JOINTS_0': add(np.array(J, np.uint16), 34962, 5123, 'VEC4'),
                 'WEIGHTS_0': add(np.tile(np.array([[1, 0, 0, 0]], np.float32), (len(P), 1)), 34962, typ='VEC4')}
        if kind != 'col':
            attrs['TEXCOORD_0'] = add(np.array(UV, np.float32), 34962, typ='VEC2')
        prims.append({'attributes': attrs, 'indices': add(np.array(idx, np.uint32), 34963, 5125, 'SCALAR'),
                      'material': len(materials) - 1, 'mode': 4})

    n = len(cos.nodes)
    world = [w.copy() for w in cos.world]
    for w in world:
        w[:3, 3] /= SCALE
    ibm = np.array([np.linalg.inv(world[j]).T.reshape(-1) for j in range(n)], np.float32)
    gnodes = []
    for i in range(n):
        p = cos.parent[i]
        L = np.linalg.inv(world[p]) @ world[i] if p >= 0 else world[i]
        g = {'name': joint_name(cos, i), 'translation': L[:3, 3].tolist(), 'rotation': G.quat(L[:3, :3])}
        ch = [j for j in range(n) if cos.parent[j] == i]
        if ch:
            g['children'] = ch
        gnodes.append(g)
    roots = [i for i in range(n) if cos.parent[i] < 0]
    gnodes.append({'name': f'bag2_{cos.e}', 'mesh': 0, 'skin': 0})
    gltf = {'asset': {'version': '2.0', 'generator': 'BAG2 CE bag2_model_edit.py'},
            'scene': 0, 'scenes': [{'name': f'bag2_{cos.e}', 'nodes': roots + [n]}], 'nodes': gnodes,
            'meshes': [{'name': f'bag2_{cos.e}', 'primitives': prims}],
            'skins': [{'name': 'skeleton', 'joints': list(range(n)), 'inverseBindMatrices': add(ibm, None, typ='MAT4')}],
            'materials': materials, 'accessors': accs, 'bufferViews': views, 'buffers': [{'byteLength': len(bin_)}]}
    if images:
        gltf['images'], gltf['textures'] = images, textures
        gltf['samplers'] = [{'magFilter': 9728, 'minFilter': 9728, 'wrapS': 33071, 'wrapT': 33071}]
    write_container(path, gltf, bin_)


def merge_clashes(cos, dist=0.0001):
    """Vertex positions of different bones closer than Blender's default Merge by Distance (0.0001 units)."""
    pts = defaultdict(set)
    for f in cos.faces:
        for p, j, li, uv in f['corners']:
            pts[tuple(np.array(p) / SCALE)].add(j)
    keys = list(pts)
    P = np.array(keys)
    out = []
    for k, p in enumerate(P):
        near = np.nonzero(np.abs(P - p).max(1) < dist)[0]
        bones = set().union(*(pts[keys[q]] for q in near))
        if len(bones) > 1:
            out.append(keys[k])
    return out


def joint_name(cos, i):
    t = cos.nodes[i]['type']
    what = {0: 'bone', 1: 'mesh', 2: 'mesh', 3: 'small', 4: 'shadow'}.get(t, 'node')
    return f'node{i:02d}_{what}'


def write_container(path, gltf, bin_):
    js = json.dumps(gltf, separators=(',', ':')).encode()
    js += b' ' * (-len(js) % 4)
    bin_ = bytes(bin_) + bytes(-len(bin_) % 4)
    out = struct.pack('<III', 0x46546C67, 2, 12 + 8 + len(js) + 8 + len(bin_))
    out += struct.pack('<II', len(js), 0x4E4F534A) + js + struct.pack('<II', len(bin_), 0x004E4942) + bin_
    with open(path, 'wb') as f:
        f.write(out)


# ---------------------------------------------------------------- reading an edited .glb
COMP = {5120: np.int8, 5121: np.uint8, 5122: np.int16, 5123: np.uint16, 5125: np.uint32, 5126: np.float32}
NCOMP = {'SCALAR': 1, 'VEC2': 2, 'VEC3': 3, 'VEC4': 4, 'MAT4': 16}


class Glb:
    def __init__(self, path):
        b = open(path, 'rb').read()
        assert struct.unpack_from('<I', b, 0)[0] == 0x46546C67, 'not a .glb file (export as glTF Binary)'
        p, self.bin = 12, b''
        while p < len(b):
            n, kind = struct.unpack_from('<II', b, p)
            if kind == 0x4E4F534A:
                self.js = json.loads(b[p + 8:p + 8 + n])
            elif kind == 0x004E4942:
                self.bin = b[p + 8:p + 8 + n]
            p += 8 + n

    def acc(self, i):
        a = self.js['accessors'][i]
        v = self.js['bufferViews'][a['bufferView']]
        dt = COMP[a['componentType']]
        nc = NCOMP[a['type']]
        size = np.dtype(dt).itemsize * nc
        stride = v.get('byteStride', 0) or size
        start = v.get('byteOffset', 0) + a.get('byteOffset', 0)
        rows = [self.bin[start + k * stride:start + k * stride + size] for k in range(a['count'])] \
            if stride != size else [self.bin[start:start + size * a['count']]]
        arr = np.frombuffer(b''.join(rows), dt).reshape(a['count'], nc).astype(np.float64)
        if a.get('normalized'):
            arr /= {np.uint8: 255.0, np.uint16: 65535.0, np.int8: 127.0, np.int16: 32767.0}[dt]
        return arr

    def image(self, i):
        im = self.js['images'][i]
        if 'bufferView' in im:
            v = self.js['bufferViews'][im['bufferView']]
            data = self.bin[v.get('byteOffset', 0):v.get('byteOffset', 0) + v['byteLength']]
        else:
            raise SystemExit(f"image {im.get('name')} is not embedded: export as glTF Binary (.glb)")
        return np.array(Image.open(io.BytesIO(data)).convert('RGBA'))

    def world(self):
        """World matrix of every glTF node (rest pose as written by the exporter)."""
        nodes = self.js['nodes']
        parent = {}
        for i, n in enumerate(nodes):
            for c in n.get('children', []):
                parent[c] = i
        def local(n):
            if 'matrix' in n:
                return np.array(n['matrix'], float).reshape(4, 4).T
            t = np.array(n.get('translation', [0, 0, 0]), float)
            x, y, z, w = n.get('rotation', [0, 0, 0, 1])
            s = np.array(n.get('scale', [1, 1, 1]), float)
            R = np.array([[1 - 2 * (y * y + z * z), 2 * (x * y - z * w), 2 * (x * z + y * w)],
                          [2 * (x * y + z * w), 1 - 2 * (x * x + z * z), 2 * (y * z - x * w)],
                          [2 * (x * z - y * w), 2 * (y * z + x * w), 1 - 2 * (x * x + y * y)]])
            m = np.eye(4)
            m[:3, :3] = R * s
            m[:3, 3] = t
            return m
        cache = {}
        def W(i):
            if i not in cache:
                cache[i] = (W(parent[i]) if i in parent else np.eye(4)) @ local(nodes[i])
            return cache[i]
        return [W(i) for i in range(len(nodes))]


def read_edit(cos, path, log):
    """-> list of faces {mat, corners [(game world pos, game node, normal(world) or None, rgb 0-1 sRGB, uv)]},
    {(slot, row, semi): image}."""
    g = Glb(path)
    gw = g.world()
    byname = {}
    for i, n in enumerate(g.js['nodes']):
        m = re.match(r'^node(\d+)_', n.get('name', ''))
        if m:
            byname[i] = int(m.group(1))
    faces, images = [], {}
    bad_weight = 0
    for ni, n in enumerate(g.js['nodes']):
        if 'mesh' not in n:
            continue
        skin = g.js['skins'][n['skin']] if 'skin' in n else None
        if skin is None:
            raise SystemExit(f"mesh object {n.get('name')!r} is not skinned to the armature: every mesh must be "
                             'parented to the armature with vertex groups')
        joints = skin['joints']
        ibm = g.acc(skin['inverseBindMatrices']).reshape(-1, 4, 4).transpose(0, 2, 1)
        jm = [gw[j] @ ibm[k] for k, j in enumerate(joints)]
        for prim in g.js['meshes'][n['mesh']]['primitives']:
            if prim.get('mode', 4) != 4:
                raise SystemExit('only triangle meshes can be imported (no loose edges or points)')
            mi = prim.get('material')
            mname = g.js['materials'][mi]['name'] if mi is not None else '(none)'
            mname = re.sub(r'\.\d{3}$', '', mname)
            mm = MAT_RE.match(mname)
            if not mm:
                raise SystemExit(f'material {mname!r} is not one of the exported materials '
                                 '(tex_sS_pR, dtex_sS_pR, col): assign an existing material to new faces')
            kind, slot, row, semi = mm.groups()
            if kind != 'col':
                key = (int(slot), int(row), bool(semi))
                tex = g.js['materials'][mi].get('pbrMetallicRoughness', {}).get('baseColorTexture')
                if tex is None:
                    raise SystemExit(f'material {mname} lost its texture')
                img = g.image(g.js['textures'][tex['index']]['source'])
                if img.shape[:2] != (256, 256):
                    raise SystemExit(f'image of {mname} is {img.shape[1]}x{img.shape[0]}; texture pages stay 256x256')
                if key in images and not np.array_equal(images[key], img):
                    raise SystemExit(f'two different images for page {slot} palette {row}')
                images[key] = img
            a = prim['attributes']
            P = g.acc(a['POSITION'])
            Nn = g.acc(a['NORMAL']) if 'NORMAL' in a else None
            Cc = g.acc(a['COLOR_0']) if 'COLOR_0' in a else None
            UV = g.acc(a['TEXCOORD_0']) if 'TEXCOORD_0' in a else None
            Jj = g.acc(a['JOINTS_0']).astype(int)
            Ww = g.acc(a['WEIGHTS_0'])
            if kind != 'col' and UV is None:
                raise SystemExit(f'faces with material {mname} have no UVs')
            vpos, vnode, vnorm = [], [], []
            for v in range(len(P)):
                k = int(np.argmax(Ww[v]))
                if Ww[v][k] < 0.999:
                    bad_weight += 1
                j = joints[Jj[v][k]]
                M4 = jm[Jj[v][k]]
                wp = (M4 @ np.r_[P[v], 1])[:3] * SCALE
                if j not in byname:
                    raise SystemExit(f"vertex weighted to bone {g.js['nodes'][j].get('name')!r}, which is not one of "
                                     'the costume bones (node00_..)')
                vpos.append(wp)
                vnode.append(byname[j])
                vnorm.append(None if Nn is None else M4[:3, :3] @ Nn[v])
            idx = g.acc(prim['indices']).astype(int).ravel() if 'indices' in prim else np.arange(len(P))
            for t in range(0, len(idx), 3):
                cs = []
                for v in idx[t:t + 3][[0, 2, 1]]:          # back to the game's (clockwise) corner order
                    rgb = tuple(lin_to_srgb(x) for x in Cc[v][:3]) if Cc is not None else (1.0, 1.0, 1.0)
                    uv = None
                    if UV is not None and kind != 'col':
                        uv = tuple(int(np.clip(round(x * 256 - 0.5), 0, 255)) for x in UV[v])
                    cs.append((vpos[v], vnode[v], vnorm[v], rgb, uv))
                faces.append({'mat': mname, 'corners': cs})
    if bad_weight:
        log.append(f'WARNING: {bad_weight} vertices are not weighted 100% to one bone; the strongest bone was used')
    return faces, images


# ---------------------------------------------------------------- import
class ImportError_(Exception):
    pass


def import_costume(binbytes, e, path, log):
    cos = Costume(binbytes, e)
    faces, images = read_edit(cos, path, log)
    errors = []

    # 1. match faces to the original primitives
    by_key = defaultdict(list)
    for fi, f in enumerate(faces):
        by_key[face_key(f['mat'], [(c[0], c[4]) for c in f['corners']])].append(fi)
    used = set()
    matched = {}                      # original face index -> imported face indices
    for oi, of in enumerate(cos.faces):
        cs = of['corners']
        tri_sets = [[(0, 1, 2)]] if len(cs) == 3 else [[(0, 1, 2), (1, 3, 2)], [(0, 1, 3), (0, 3, 2)]]
        for split in tri_sets:
            got = []
            for tri in split:
                k = face_key(of['mat'], [(cs[x][0], cs[x][3]) for x in tri])
                cand = [fi for fi in by_key.get(k, []) if fi not in used and fi not in got]
                if not cand:
                    break
                got.append(cand[0])
            if len(got) == len(split):
                matched[oi] = got
                used.update(got)
                break
    exact = set(matched)
    # moved faces: same material and the same UV at every corner, vertices moved -> keep the original record type
    by_uv = defaultdict(list)
    for fi, f in enumerate(faces):
        if fi not in used and f['mat'] != 'col':
            by_uv[(f['mat'], frozenset(c[4] for c in f['corners']))].append(fi)
    for oi, of in enumerate(cos.faces):
        cs = of['corners']
        if oi in matched or of['mat'] == 'col' or len({c[3] for c in cs}) < len(cs):
            continue
        tri_sets = [[(0, 1, 2)]] if len(cs) == 3 else [[(0, 1, 2), (1, 3, 2)], [(0, 1, 3), (0, 3, 2)]]
        for split in tri_sets:
            got = []
            for tri in split:
                cand = [fi for fi in by_uv.get((of['mat'], frozenset(cs[x][3] for x in tri)), [])
                        if fi not in used and fi not in got and {c[1] for c in faces[fi]['corners']} <=
                        {cs[x][1] for x in range(len(cs))}]
                if not cand:
                    break
                got.append(cand[0])
            if len(got) == len(split):
                matched[oi] = got
                used.update(got)
                break
    new_faces = [f for fi, f in enumerate(faces) if fi not in used]
    lost = [oi for oi in range(len(cos.faces)) if oi not in exact]
    moved = len(matched) - len(exact)
    log.append(f'faces: {len(cos.faces)} original polygons: {len(exact)} unchanged, {moved} moved, '
               f'{len(cos.faces) - len(matched)} removed or reshaped; {len(new_faces)} new triangles')

    # 2. which parts change
    for f in new_faces:
        for c in f['corners']:
            if c[1] not in cos.meshes:
                errors.append(f'a new face uses bone node{c[1]:02d}, which has no mesh in the game '
                              '(weight it to a body-part bone)')
    changed = {cos.faces[oi]['owner'] for oi in lost}
    owner_new = []
    for f in new_faces:
        nodes_ = {c[1] for c in f['corners']}
        o = max(nodes_, key=lambda j: cos.rank.get(j, -1))
        owner_new.append(o)
        changed.add(o)
    if errors:
        raise ImportError_('\n'.join(errors))
    log.append('parts rebuilt: ' + (', '.join(f'node{i:02d}' for i in sorted(changed)) or 'none'))

    meshes = {i: dict(m) for i, m in cos.meshes.items()}
    if changed:
        meshes = rebuild(cos, meshes, changed, matched, faces, new_faces, owner_new, log, errors)
    if errors:
        raise ImportError_('\n'.join(errors))
    # every mesh is written: other parts may have new copy-outs or shifted normal indices
    new_model = model_bytes(cos.model, cos.nodes, cos.order, cos.spans, meshes) if changed else cos.model
    nodes2, order2, end2 = M.parse_model(new_model)
    assert end2 == len(new_model)

    # 3. textures
    final_faces = faces_of(new_model, cos)
    new_tims = encode_textures(cos, images, final_faces, log)

    # 4. budget
    old_pk = mesh_packets(cos.meshes, cos.nodes)
    new_pk = mesh_packets({i: n['mesh'] for i, n in enumerate(nodes2) if n['type'] == 1}, nodes2)
    new_entry = dfs([new_model] + cos.children[1:])
    if e not in RUNTIME:
        raise ImportError_(f'no measured run-time size for entry {e}; measure it first (see docs/MODEL_EDITING.md)')
    runtime = RUNTIME[e] - 2 * old_pk + 2 * new_pk
    total = ((len(new_entry) + 3) & ~3) + runtime
    old_total = ((len(cos.entry) + 3) & ~3) + RUNTIME[e]
    for side, limit in SLOTS.items():
        msg = (f'memory {side}: {total} of {limit} bytes ({limit - total:+d} spare; original costume '
               f'{limit - old_total:+d} spare). Model block {len(cos.model)} -> {len(new_model)} B, '
               f'GPU packets {old_pk} -> {new_pk} B per frame buffer')
        log.append(msg)
        if total > limit:
            errors.append(f'over the {side} memory budget by {total - limit} bytes: remove faces '
                          f'(a textured quad costs about 128 bytes, a textured triangle about 100)')
    if errors:
        raise ImportError_('\n'.join(errors))
    return cos, new_entry, new_tims


def faces_of(model, cos):
    c2 = object.__new__(Costume)
    c2.__dict__.update(cos.__dict__)
    c2.model = model
    c2.nodes, c2.order, c2.spans = node_spans(model)
    c2.meshes = {i: nd['mesh'] for i, nd in enumerate(c2.nodes) if nd['type'] == 1}
    c2.draw = [i for i in c2.order if i in c2.meshes]
    return Costume._faces(c2)


def quantize_normal(v):
    v = np.asarray(v, float)
    l = np.linalg.norm(v)
    v = v / l if l else np.array([0.0, 1.0, 0.0])
    return tuple(int(np.clip(round(x * 4096), -4096, 4096)) for x in v)


def rebuild(cos, meshes, changed, matched, faces, new_faces, owner_new, log, errors):
    """Rebuild every changed part; adjust normal bases of all parts and add copy-outs for new seams."""
    norms = cos.normal_table()
    inv = {i: np.linalg.inv(cos.world[i]) for i in range(len(cos.nodes))}
    # per part: polygons [(type, record template or None, corners [(world pos, node, normal world, rgb, uv)])]
    polys = defaultdict(list)
    for oi, of in enumerate(cos.faces):
        if of['owner'] not in changed or oi not in matched:
            continue
        imp = [c for fi in matched[oi] for c in faces[fi]['corners']]
        cs = []
        for p, j, li, uv in of['corners']:
            if uv is not None:
                c = next(c for c in imp if c[4] == uv)
            else:
                c = next(c for c in imp if corner_key(c[0], None) == corner_key(p, None))
            cs.append((c[0], c[1], c[2], c[3], uv))
        polys[of['owner']].append(('orig', of, cs))
    tri_by_owner = defaultdict(list)
    for f, o in zip(new_faces, owner_new):
        tri_by_owner[o].append(f)
    for o, fs in tri_by_owner.items():
        for q in pair_quads(fs):
            polys[o].append(('new', None, q))

    # vertices each changed part needs from earlier parts (seams)
    # shared slots in use: slot -> writer node
    slot_of = {}                                         # (writer node, local index) -> slot
    for i in cos.draw:
        for w in meshes[i]['copy_out']:
            slot_of[(i, w & 0xFF)] = w >> 16
    used_slots = {s for s in slot_of.values()}
    free_slots = (s for s in range(MAX_SLOT, -1, -1) if s not in used_slots)

    new_meshes = dict(meshes)
    for i in sorted(changed, key=lambda x: cos.rank[x]):
        m0 = meshes[i]
        own = {}                                          # rounded local pos -> local index
        verts = []
        def own_index(wp):
            lp = (inv[i] @ np.r_[wp, 1])[:3]
            key = tuple(int(round(x)) for x in lp)
            if key not in own:
                if any(abs(x) > 32767 for x in key):
                    errors.append(f'node{i:02d}: a vertex is {max(abs(x) for x in key)} game units from its bone '
                                  '(limit 32767, about 1.3 Blender units)')
                own[key] = len(verts)
                verts.append(key)
            return own[key]
        copy_in = {}                                      # (writer node, writer local index) -> local index
        groups = defaultdict(list)                        # rgb4 -> [normal]
        gindex = {}
        def normal_index(rgb4, n):
            key = (rgb4, n)
            if key not in gindex:
                gindex[key] = None
                groups[rgb4].append(n)
            return key
        corner_refs = []
        for kind, of, cs in polys[i]:
            loc = []
            for c in cs:
                p, j = c[0], c[1]
                if j == i:
                    loc.append(('own', own_index(p)))
                else:
                    if cos.rank.get(j, 10 ** 9) > cos.rank[i]:
                        errors.append(f'node{i:02d}: face shares a vertex with node{j:02d}, which is drawn later')
                        loc.append(('own', 0))
                        continue
                    loc.append(('in', j, c[0]))
            corner_refs.append((kind, of, cs, loc))
        # writer-side local indices for seam vertices
        def writer_local(j, wp):
            mj = new_meshes[j]
            lp = (inv[j] @ np.r_[wp, 1])[:3]
            key = tuple(int(round(x)) for x in lp)
            for k, v in enumerate(mj['verts']):
                if tuple(v) == key:
                    return k
            errors.append(f'node{i:02d}: seam vertex of node{j:02d} at {key} does not exist on node{j:02d}')
            return 0
        n_own = len(verts)
        for kind, of, cs, loc in corner_refs:
            for x in loc:
                if x[0] == 'in':
                    wl = writer_local(x[1], x[2])
                    if (x[1], wl) not in copy_in:
                        copy_in[(x[1], wl)] = None
        # local buffer: own vertices first, then copy-ins (retail layout)
        for k, key in enumerate(list(copy_in)):
            copy_in[key] = n_own + k
        if n_own + len(copy_in) > 256:
            errors.append(f'node{i:02d}: {n_own} vertices + {len(copy_in)} seam vertices = '
                          f'{n_own + len(copy_in)}, over the limit of 256 per part')
            continue
        # copy-outs on writers
        cin_words = []
        for (j, wl), li in copy_in.items():
            if (j, wl) not in slot_of:
                s = next(free_slots)
                slot_of[(j, wl)] = s
                mj = dict(new_meshes[j])
                mj['copy_out'] = list(mj['copy_out']) + [(s << 16) | wl]
                new_meshes[j] = mj
                if j not in changed:
                    log.append(f'node{j:02d}: copy-out added for a new seam (slot {s})')
            cin_words.append((li << 16) | slot_of[(j, wl)])
        # primitives
        prims = defaultdict(list)
        pending_normals = []
        for kind, of, cs, loc in corner_refs:
            lidx = [own[tuple(int(round(x)) for x in (inv[i] @ np.r_[c[0], 1])[:3])] if l[0] == 'own'
                    else copy_in[(l[1], writer_local(l[1], l[2]))] for c, l in zip(cs, loc)]
            if kind == 'orig':
                k = of['type']
                t = PT[k]
                r = bytearray(of['rec'])
                for ci, c in enumerate(t['corners']):
                    w = int.from_bytes(r[c['idx'][0]:c['idx'][0] + 4], 'little')
                    w = (w & ~(0xFF << c['idx'][1])) | (lidx[ci] << c['idx'][1])
                    r[c['idx'][0]:c['idx'][0] + 4] = w.to_bytes(4, 'little')
                fields = []
                for ci, c in enumerate(t['corners']):
                    for key in ('col', 'ocol'):
                        f = c.get(key)
                        if f and f[0] == 'N' and f not in [x[0] for x in fields]:
                            n0, rgb = norms[nfield(of['rec'], f)]
                            # corners lit by this normal field (flat types share one normal for the face)
                            users = [cs[q][2] for q, cq in enumerate(t['corners'])
                                     if (cq.get('col') == f or cq.get('ocol') == f) and cs[q][2] is not None]
                            n = np.mean(users, 0) if users else face_normal(cs)
                            if np.linalg.norm(n) < 1e-6:
                                n = n0
                            fields.append((f, normal_index(tuple(rgb) + (0,),
                                                           quantize_normal(cos.world[i][:3, :3].T @ n))))
                pending_normals.append((k, r, fields))
            else:
                kname = cs[0][6]
                cls = 'col' if kname == 'col' else 'tex'
                if kname.startswith('dtex'):
                    log.append(f'node{i:02d}: new face with decal material {kname} is drawn single-pass')
                k = NEW_TYPES[(cls, len(cs))]
                t = PT[k]
                r = bytearray(t['size'])
                fields = []
                for ci, c in enumerate(t['corners']):
                    w = int.from_bytes(r[c['idx'][0]:c['idx'][0] + 4], 'little')
                    w |= lidx[ci] << c['idx'][1]
                    r[c['idx'][0]:c['idx'][0] + 4] = w.to_bytes(4, 'little')
                    corner = cs[ci]
                    div = 255 if cls == 'col' else 128
                    rgb = tuple(int(np.clip(round(x * div), 0, 255)) for x in corner[3])
                    n = corner[2] if corner[2] is not None else face_normal(cs)
                    fields.append((c['col'], normal_index(rgb + (0,), quantize_normal(cos.world[i][:3, :3].T @ n))))
                    if t['textured']:
                        r[c['uv']], r[c['uv'] + 1] = corner[4]
                if t['textured']:
                    m_ = MAT_RE.match(kname)
                    r[t['flags']] = int(m_.group(2)) & 31 | ((1 << 5) if m_.group(4) else 0)
                    r[t['flags'] + 1] = int(m_.group(3))
                pending_normals.append((k, r, fields))
        # normal groups (A only), then the normal index fields
        order_ = list(groups)
        base = {}
        n = 0
        for rgb4 in order_:
            for nv in groups[rgb4]:
                base[(rgb4, nv)] = n
                n += 1
        nm = {'type': 1, 'verts': verts, 'x98': m0['x98'], 'xec': 0,
              'ngroups': (len(order_), 0), 'normal_groups': [(bytes(rgb4), groups[rgb4]) for rgb4 in order_],
              'copy_out': list(new_meshes[i]['copy_out']), 'copy_in': cin_words, 'prims': prims,
              '_fields': pending_normals, '_base': base}
        V = np.array(verts, float) if verts else np.zeros((1, 3))
        seam_local = []
        for (j, wl) in copy_in:
            wp = cos.world[j] @ np.r_[np.array(new_meshes[j]['verts'][wl], float), 1]
            seam_local.append((inv[i] @ wp)[:3])
        A = np.vstack([V] + ([np.array(seam_local)] if seam_local else []))
        lo, hi = np.floor(A.min(0)).astype(int), np.ceil(A.max(0)).astype(int)
        nm['bbox'] = [(lo[0], lo[1], lo[2], 0), (hi[0], hi[1], hi[2], 0), (lo[0], lo[1], lo[2], 0),
                      (hi[0], lo[1], lo[2], 0), (lo[0], lo[1], hi[2], 0), (lo[0], hi[1], lo[2], 0)]
        new_meshes[i] = nm
    # copy-outs added to changed parts after they were rebuilt are already in new_meshes[i]['copy_out'] only if
    # the writer was rebuilt first (draw order guarantees writers come first)
    # assign normal bases in draw order and patch normal fields
    x98 = 0
    for i in cos.draw:
        m = new_meshes[i]
        if '_fields' in m:
            m['x98'] = x98
            prims = defaultdict(list)
            for k, r, fields in m.pop('_fields'):
                for f, key in fields:
                    set_nfield(r, f, x98 + m['_base'][key])
                prims[k].append(bytes(r))
            m['prims'] = dict(prims)
            m.pop('_base')
        else:
            delta = x98 - m['x98']
            if delta:
                m = dict(m)
                prims = {}
                for k, recs in m['prims'].items():
                    t = PT[k]
                    fs = []
                    for c in t['corners']:
                        for key in ('col', 'ocol'):
                            f = c.get(key)
                            if f and f[0] == 'N' and f not in fs:
                                fs.append(f)
                    out = []
                    for r in recs:
                        r = bytearray(r)
                        for f in fs:
                            set_nfield(r, f, nfield(r, f) + delta)
                        out.append(bytes(r))
                    prims[k] = out
                m['prims'] = prims
                m['x98'] = x98
                new_meshes[i] = m
        x98 += sum(len(ns) for c, ns in new_meshes[i]['normal_groups'])
    return new_meshes


def face_normal(cs):
    """Outward normal of a face in the game's corner order (clockwise seen from outside)."""
    P = np.array([c[0] for c in cs[:3]], float)
    n = np.cross(P[2] - P[0], P[1] - P[0])
    return n / (np.linalg.norm(n) or 1)


def pair_quads(faces):
    """Triangles -> polygons (3 or 4 corners, game corner order). Two triangles of the same material that share an
    edge and lie in about one plane become a quad (v0 v1 v2 v3 drawn as v0-v1-v2 and v1-v3-v2)."""
    tris = [[c + (None, f['mat']) for c in f['corners']] for f in faces]
    key = lambda c: (tuple(int(round(x)) for x in c[0]), c[4])
    edges = defaultdict(list)
    for ti, t in enumerate(tris):
        for a in range(3):
            edges[frozenset((key(t[a]), key(t[(a + 1) % 3])))].append((ti, a))
    done = set()
    out = []
    for ti, t in enumerate(tris):
        if ti in done:
            continue
        best = None
        for a in range(3):
            for tj, b in edges[frozenset((key(t[a]), key(t[(a + 1) % 3])))]:
                if tj == ti or tj in done or tris[tj][0][6] != t[0][6]:
                    continue
                u = tris[tj]
                # rotate t so the shared edge is v1 -> v2, u so it is v2 -> v1 (consistent winding)
                v0, v1, v2 = t[(a + 2) % 3], t[a], t[(a + 1) % 3]
                if key(u[b]) != key(v2) or key(u[(b + 1) % 3]) != key(v1):
                    continue
                v3 = u[(b + 2) % 3]
                n1, n2 = face_normal([v0, v1, v2]), face_normal([v1, v3, v2])
                if np.dot(n1, n2) < 0.97:
                    continue
                best = (tj, [v0, v1, v2, v3])
                break
            if best:
                break
        done.add(ti)
        if best:
            done.add(best[0])
            out.append(best[1])
        else:
            out.append(list(t))
    return out


# ---------------------------------------------------------------- textures
def c15(rgba, semi):
    r, g, b, a = (int(x) for x in rgba)
    if a < 64:
        return 0x0000                                     # not drawn
    v = (r >> 3) | (g >> 3) << 5 | (b >> 3) << 10
    if semi and a < 192:
        v |= 0x8000                                       # blended texel (STP)
    elif v == 0:
        v = 0x8000 if not semi else 0x0421                # opaque black must not be 0x0000 (transparent)
    return v


def encode_textures(cos, images, faces, log):
    """Re-encode texture pages whose images changed. Returns {slot: (4-bit index image, palette rows)}."""
    changed_pages = set()
    for (slot, row, semi), img in images.items():
        if slot >= len(cos.tims):
            raise ImportError_(f'material uses texture page {slot}, which this costume does not have')
        tim = cos.tims[slot]
        if row >= tim['clut'].shape[0]:
            raise ImportError_(f'material uses palette {row} of page {slot}, which has {tim["clut"].shape[0]}')
        orig = np.array(Image.open(io.BytesIO(G.tim_png(tim, row, semi))).convert('RGBA'))
        if not np.array_equal(orig, img):
            changed_pages.add(slot)
    out = {}
    for slot in sorted(changed_pages):
        tim = cos.tims[slot]
        cover = {}
        for f in faces:
            m = MAT_RE.match(f['mat'])
            if m.group(1) == 'col' or int(m.group(2)) != slot:
                continue
            row = int(m.group(3))
            mask = cover.setdefault((row, bool(m.group(4))), Image.new('1', (256, 256)))
            ImageDraw.Draw(mask).polygon([c[3] for c in f['corners']], fill=1, outline=1)
        sig = {}                                          # texel -> {row: c15}
        for (row, semi), mask in cover.items():
            img = images.get((slot, row, semi))
            if img is None:
                img = np.array(Image.open(io.BytesIO(G.tim_png(tim, row, semi))).convert('RGBA'))
            ys, xs = np.nonzero(np.array(mask))
            for y, x in zip(ys, xs):
                sig.setdefault((y, x), {})[row] = c15(img[y, x], semi)
        semi_rows = {row for (row, semi) in cover if semi}
        idx, pal, report = assign_indices(tim['idx'], tim['clut'], sig, semi_rows)
        log.append(f'texture page {slot}: re-encoded; {report}')
        out[slot] = (idx, pal)
    return out


def same_colour(a, b, semi):
    """Equal as drawn: for opaque palettes the STP bit (15) does not matter, but 0x0000 (not drawn) does."""
    if semi:
        return a == b
    return (a == 0) == (b == 0) and (a & 0x7FFF) == (b & 0x7FFF)


def colour_cost(a, b, semi):
    if same_colour(a, b, semi):
        return 0.0
    if (a == 0) != (b == 0) or (semi and (a >> 15) != (b >> 15)):
        return 1e6                                        # transparency must never change
    ca = np.array([a & 31, (a >> 5) & 31, (a >> 10) & 31], float)
    cb = np.array([b & 31, (b >> 5) & 31, (b >> 10) & 31], float)
    return float(((ca - cb) ** 2).sum())


def assign_indices(idx0, pal0, sig, semi_rows):
    """A 4-bit page has ONE index per pixel; each palette row maps the 16 indices to its own colours.
    sig: pixel (y, x) -> {palette row: wanted colour} for the rows whose faces cover that pixel.
    Pixels whose wanted colours equal what they show today keep their index (so unedited palettes stay exact).
    Every other pixel gets an index whose colour in each of its rows is either already the wanted colour or not
    used by that row yet (so that palette entry can be set); its old index is tried first. Only when no index fits
    is the nearest one used, and those pixels are counted."""
    idx = idx0.copy()
    pal = pal0.copy()
    need = defaultdict(dict)                              # index -> row -> colour fixed by some pixel
    changed = defaultdict(list)                           # signature -> pixels
    for (y, x), want in sig.items():
        k = int(idx0[y, x])
        if all(same_colour(c, int(pal0[r, k]), r in semi_rows) for r, c in want.items()):
            for r in want:
                need[k][r] = int(pal0[r, k])
        else:
            changed[tuple(sorted(want.items()))].append((y, x))
    approx = 0
    for want_t, pixels in sorted(changed.items(), key=lambda kv: -len(kv[1])):
        want = dict(want_t)
        olds = [int(idx0[p]) for p in pixels]
        prefer = max(set(olds), key=olds.count)
        def fits(k):
            return all(r not in need[k] or same_colour(need[k][r], c, r in semi_rows) for r, c in want.items())
        cands = [k for k in range(16) if fits(k)]
        if cands:
            # old index first, then the index that already shows most of these colours
            k = prefer if prefer in cands else max(cands, key=lambda k: sum(r in need[k] for r in want))
        else:
            k = min(range(16), key=lambda k: sum(colour_cost(need[k][r], c, r in semi_rows)
                                                 for r, c in want.items() if r in need[k]))
            approx += len(pixels)
        for r, c in want.items():
            need[k].setdefault(r, c)
        for p in pixels:
            idx[p] = k
    for k, rows in need.items():
        for r, c in rows.items():
            pal[r, k] = c
    n = sum(len(v) for v in changed.values())
    report = f'{n} pixels changed'
    if approx:
        report += (f'; WARNING {approx} pixels got the nearest available colour instead: a palette can show at '
                   'most 16 colours (fewer where palettes share pixels)')
    return idx, pal, report


def tim_bytes(orig, idx, pal):
    b = bytearray(orig)
    f = struct.unpack_from('<I', b, 4)[0]
    assert f & 7 == 0 and f & 8, 'only 4-bit TIMs with a CLUT are supported'
    L = struct.unpack_from('<I', b, 8)[0]
    cw, ch = struct.unpack_from('<2H', b, 16)
    assert pal.shape == (ch, cw)
    b[20:20 + 2 * cw * ch] = pal.astype('<u2').tobytes()
    o = 8 + L
    w, h = struct.unpack_from('<2H', b, o + 8)
    words = np.zeros((h, w), np.uint16)
    for k in range(4):
        words |= (idx[:h, k::4].astype(np.uint16) & 15) << (4 * k)
    b[o + 12:o + 12 + 2 * w * h] = words.astype('<u2').tobytes()
    return bytes(b)


# ---------------------------------------------------------------- writing BUST2.BIN
def write_bin(binbytes, e, new_entry, new_tims, cos):
    b = bytearray(binbytes)
    t = toc(b)
    # model entry: appended (its size may change), both player copies (e, e + 1) point at it
    end = (len(b) + 0x7FF) & ~0x7FF
    b.extend(bytes(end - len(b)))
    for row in (e, e + 1):
        assert entry(binbytes, row) == cos.entry, f'entry {row} is not a copy of entry {e}'
        struct.pack_into('<II', b, 8 + 8 * row, end, len(new_entry))
    b.extend(new_entry)
    b.extend(bytes(-len(b) % 0x800))
    # texture pages: same size, written in place in both players' overlay+texture entries. Their layouts differ
    # (P2's has no 64x56 TIM and a relocated overlay), so slots are found per entry with the same rule.
    for row in (e - 36, e - 35):
        o, s = t[row]
        ch = kids(binbytes[o:o + s])
        offs = list(struct.iter_unpack('<II', binbytes[o + 8:o + 8 + 8 * len(ch)]))
        slots = tex_slots(ch)
        for slot, (idx, pal) in new_tims.items():
            ci = slots[slot]
            old = G.tim_parse(ch[ci])
            ref = cos.tims[slot]
            if not (np.array_equal(old['idx'], ref['idx']) and np.array_equal(old['clut'], ref['clut'])):
                raise ImportError_(f'texture page {slot} of entry {row} differs from entry {e - 36}')
            tim = tim_bytes(ch[ci], idx, pal)
            co, cs = offs[ci]
            assert len(tim) == cs
            b[o + co:o + co + cs] = tim
    return bytes(b)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('command', choices=('export', 'check', 'import'))
    ap.add_argument('entry', type=int)
    ap.add_argument('glb')
    ap.add_argument('--bin', default=BIN)
    ap.add_argument('--out')
    a = ap.parse_args()
    binbytes = open(a.bin, 'rb').read()
    if a.command == 'export':
        cos = Costume(binbytes, a.entry)
        n = export(cos, a.glb)
        print(f'{a.glb}: {len(cos.nodes)} bones, {len(cos.faces)} polygons ({n} triangles), '
              f'{len(cos.tims)} texture pages')
        clash = merge_clashes(cos)
        print('Merge by Distance (0.0001) on the whole mesh is safe: no two bones have vertices that close'
              if not clash else f'WARNING: {len(clash)} places have vertices of different bones within 0.0001 '
              'Blender units; merge per vertex group (tools/blender/bag2_merge_by_bone.py), not on the whole mesh')
        return
    log = []
    try:
        cos, new_entry, new_tims = import_costume(binbytes, a.entry, a.glb, log)
    except ImportError_ as ex:
        print('\n'.join(log))
        print('IMPORT REFUSED:\n' + str(ex))
        sys.exit(2)
    print('\n'.join(log))
    if a.command == 'import':
        if not a.out:
            sys.exit('--out is required for import')
        out = write_bin(binbytes, a.entry, new_entry, new_tims, cos)
        os.makedirs(os.path.dirname(os.path.abspath(a.out)), exist_ok=True)
        with open(a.out, 'wb') as f:
            f.write(out)
        print(f'wrote {a.out}')


if __name__ == '__main__':
    main()
