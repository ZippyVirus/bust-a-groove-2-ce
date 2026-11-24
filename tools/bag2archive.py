"""bag2archive.py: archive-grade export of Bust a Groove 2 models (for The Models Resource and similar archives).

Differences from bag2gltf.py (whose .glb files stay the viewer-friendly previews):
  * exact game data: no decal push, vertex colours unclamped (.dae: byte/255 as a display value; .gltf: the same
    display value stored as linear, as glTF requires - both import into Blender as the identical byte),
    texture coordinates are the record's bytes / real texture size (no padding of the images)
  * textures as separate PNG files at their real size (one per texture + palette row; a '_semi' copy where a
    semi-transparent polygon uses it: texels with the STP bit get alpha 128 = the game's 50/50 blend)
  * .dae (Collada 1.4.1, skinned, vertex colours) + .gltf/.bin (same mesh, plus every dance clip and hand swap)
  * the mesh is split into named parts (body, each hand variant, each prop, unused parts) so they can be hidden

How the game colours a textured polygon:  colour = texture x vertex colour x 2  (vertex byte 128 = unchanged),
done on display (gamma-encoded) values, result clamped. Untextured: colour = vertex colour. See ARCHIVE_README.txt.

Usage: python tools\\bag2archive.py <BUST2.BIN> <outdir> [--scale N] [--fps N] [--only E,E]
"""
import sys, os, json, struct, math, io, hashlib, importlib.util, datetime
import numpy as np
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
_spec = importlib.util.spec_from_file_location('bag2gltf', os.path.join(HERE, 'bag2gltf.py'))
G = importlib.util.module_from_spec(_spec); _spec.loader.exec_module(G)

NAMES = {123: 'Bi-O', 125: 'Capoeira', 127: 'Comet', 129: 'Heat'}   # user-confirmed names; others by entry


# ---------------------------------------------------------------- textures
def tim_rgba(tim, row, semi=False):
    """Exact 15-bit -> 8-bit expansion (bit replication). 0x0000 = transparent (never drawn by the GPU).
    semi: texels with the STP bit (bit 15) get alpha 128 (blend mode 0 = 50 % back + 50 % front)."""
    if tim['bpp'] in (0, 1):
        raw = tim['clut'][min(row, tim['clut'].shape[0] - 1)]
        pal = G.c15_to_rgba(raw)
        if semi: pal[(raw & 0x8000) != 0, 3] = 128
        return pal[tim['idx']]
    img = G.c15_to_rgba(tim['idx'])
    if semi: img[(np.asarray(tim['idx']) & 0x8000) != 0, 3] = 128
    return img


def png_bytes(arr):
    bio = io.BytesIO(); Image.fromarray(arr, 'RGBA').save(bio, 'PNG', optimize=True); return bio.getvalue()


# ---------------------------------------------------------------- parts
def part_labels(nodes, world, parent, hands, tris, owners):
    """node -> part name. Dancers: every node the game links at run time is its own part (named after the event
    code that shows it); nodes never drawn by the game are 'unused_nodeNN'; everything else is 'body'."""
    n = len(nodes)
    if not hands:
        return {i: 'mesh' for i in range(n)}, {}
    label = {}; info = {}
    side = {}
    for code in sorted(int(c) for c in hands['codes']):
        for f, h in hands['codes'][str(code)]['links']:
            if h is None or h in label: continue
            if code in (1, 2, 3, 4, 5, 6):
                s = side.setdefault(f, 'left' if world[f][0, 3] > 0 else 'right')   # facing +Z: character's left = +X
                label[h] = f'hand_{s}_{"ABC"[(code - 1) % 3]}'
            else:
                label[h] = f'prop_code{code}'
            info[label[h]] = {'node': h, 'shown_by_code': code, 'attached_to_node': f}
    # never drawn: second-root nodes that no code links
    child, sib = G.hand_runtime(nodes)
    for c in hands['start_codes']: G.hand_apply(child, hands, c)
    ever = set(G.hand_visible(child, sib))
    for code in hands['codes']:
        ch2 = list(child); G.hand_apply(ch2, hands, code); ever |= G.hand_visible(ch2, sib)
    # second-root chain (file child links)
    k = nodes[0]['d']; chain = set()
    while k >= 0: chain.add(k); k = nodes[k]['c']
    out = {}
    for i in range(n):
        if i in chain and i not in label and i not in ever:
            out[i] = f'unused_node{i:02d}'; info[out[i]] = {'node': i, 'note': 'never linked by the game code'}
            continue
        j = i
        while j >= 0 and j not in label and not (j in chain and j != i): j = parent[j]
        out[i] = label[j] if j >= 0 and j in label else 'body'
    return out, info


# ---------------------------------------------------------------- shared prep
def prepare(tris, owners, labels, tex):
    """-> parts {name: {material key: [corner tuples]}}, materials {key: dict}, warnings"""
    parts = {}; warn = []
    for (key, cs), o in zip(tris, owners):
        parts.setdefault(labels.get(o, 'body'), {}).setdefault(key, []).append(cs)
    mats = {}
    for p in parts.values():
        for key in p:
            kind, slot, row, semi = key
            if key in mats: continue
            pre = {'tex': 'tex', 'dtex': 'decal'}.get(kind)
            m = {'name': f'{pre}_s{slot}_p{row}' + ('_semi' if semi else '') if pre else ('col_semi' if semi else 'col'),
                 'semi': bool(semi), 'tex': None, 'decal': kind == 'dtex'}
            if pre and slot < len(tex) and tex[slot] is not None:
                h, w = tex[slot]['idx'].shape
                m['tex'] = (slot, row, bool(semi)); m['size'] = (w, h)
            elif pre:
                warn.append(f'texture slot {slot} not found: {m["name"]} is vertex colour only')
            mats[key] = m
    return parts, mats, warn


def srgb_to_linear(x):
    x = np.asarray(x, np.float64)
    return np.where(x <= 0.04045, x / 12.92, ((x + 0.055) / 1.055) ** 2.4)


def corner_arrays(trilist, size):
    P = np.array([c[0] for tr in trilist for c in tr], np.float32)
    N = []
    for tr in trilist:
        fn = np.cross(tr[1][0] - tr[0][0], tr[2][0] - tr[0][0]); l = np.linalg.norm(fn)
        fn = fn / l if l else np.array([0, 1, 0.])
        for c in tr: N.append(c[2] if c[2] is not None and np.linalg.norm(c[2]) > 1e-6 else fn)
    N = np.array(N, np.float32); N /= np.maximum(np.linalg.norm(N, axis=1, keepdims=True), 1e-9)
    C = np.array([[v / 255.0 for v in c[3]] + [1.0] for tr in trilist for c in tr], np.float32)   # raw game bytes
    # second colour set: base-layer colour of two-pass (decal) polygons, black elsewhere
    C1 = np.array([[v / 255.0 for v in c[5]] + [1.0] if len(c) > 5 else [0, 0, 0, 1.0] for tr in trilist for c in tr], np.float32)
    J = np.array([c[1] for tr in trilist for c in tr], np.int32)
    if size:
        w, h = size
        UV = np.array([[c[4][0] / w, c[4][1] / h] for tr in trilist for c in tr], np.float32)
        raw = np.array([c[4] for tr in trilist for c in tr])
        over = int(((raw[:, 0] > w) | (raw[:, 1] > h)).sum())
    else:
        UV = None; over = 0
    return P, N, C, J, UV, over, C1


# ---------------------------------------------------------------- Collada
def fmt(a): return ' '.join('%.7g' % x for x in np.asarray(a).reshape(-1))


def write_dae(path, name, nodes, world, parent, parts, mats, texfiles):
    n = len(nodes)
    now = datetime.datetime.now(datetime.timezone.utc).strftime('%Y-%m-%dT%H:%M:%SZ')
    X = ['<?xml version="1.0" encoding="utf-8"?>',
         '<COLLADA xmlns="http://www.collada.org/2005/11/COLLADASchema" version="1.4.1">',
         f'<asset><contributor><authoring_tool>BAG2 CE bag2archive.py</authoring_tool></contributor><created>{now}</created>'
         f'<modified>{now}</modified><unit name="meter" meter="1"/><up_axis>Y_UP</up_axis></asset>']
    # images / effects / materials
    X.append('<library_images>')
    for key, m in mats.items():
        if m['tex']: X.append(f'<image id="img_{m["name"]}" name="{m["name"]}"><init_from>{texfiles[m["tex"]]}</init_from></image>')
    X.append('</library_images><library_effects>')
    for key, m in mats.items():
        X.append(f'<effect id="fx_{m["name"]}"><profile_COMMON>')
        if m['tex']:
            X.append(f'<newparam sid="surf_{m["name"]}"><surface type="2D"><init_from>img_{m["name"]}</init_from></surface></newparam>'
                     f'<newparam sid="samp_{m["name"]}"><sampler2D><source>surf_{m["name"]}</source><minfilter>NEAREST</minfilter>'
                     f'<magfilter>NEAREST</magfilter></sampler2D></newparam>')
            X.append(f'<technique sid="common"><lambert><diffuse><texture texture="samp_{m["name"]}" texcoord="UVMap"/></diffuse>'
                     f'<transparent opaque="A_ONE"><texture texture="samp_{m["name"]}" texcoord="UVMap"/></transparent>'
                     '</lambert></technique>')
        else:
            a = '0.5' if m['semi'] else '1'
            X.append(f'<technique sid="common"><lambert><diffuse><color>1 1 1 1</color></diffuse>'
                     f'<transparent opaque="A_ONE"><color>1 1 1 {a}</color></transparent></lambert></technique>')
        X.append('</profile_COMMON></effect>')
    X.append('</library_effects><library_materials>')
    for key, m in mats.items():
        X.append(f'<material id="mat_{m["name"]}" name="{m["name"]}"><instance_effect url="#fx_{m["name"]}"/></material>')
    X.append('</library_materials><library_geometries>')
    pdata = {}
    for pname, groups in parts.items():
        g = f'geo_{pname}'
        allc = []; tri_sets = []
        for key, trl in groups.items():
            P, N, C, J, UV, over, C1 = corner_arrays(trl, mats[key].get('size'))
            if UV is None: UV = np.zeros((len(P), 2), np.float32)
            UV = np.c_[UV[:, 0], 1.0 - UV[:, 1]]           # Collada: V up
            start = sum(len(a[0]) for a in allc)
            allc.append((P, N, C, J, UV, C1)); tri_sets.append((key, start, len(P)))
        P = np.concatenate([a[0] for a in allc]); N = np.concatenate([a[1] for a in allc])
        C = np.concatenate([a[2] for a in allc]); J = np.concatenate([a[3] for a in allc]); UV = np.concatenate([a[4] for a in allc])
        C1 = np.concatenate([a[5] for a in allc])
        V = len(P); pdata[pname] = (J, tri_sets)
        X.append(f'<geometry id="{g}" name="{pname}"><mesh>')
        for sid, arr, params in (('pos', P, 'XYZ'), ('nrm', N, 'XYZ'), ('uv', UV, 'ST'), ('col', C, 'RGBA'), ('col1', C1, 'RGBA')):
            k = len(params)
            X.append(f'<source id="{g}_{sid}"><float_array id="{g}_{sid}_a" count="{V * k}">{fmt(arr)}</float_array>'
                     f'<technique_common><accessor source="#{g}_{sid}_a" count="{V}" stride="{k}">'
                     + ''.join(f'<param name="{c}" type="float"/>' for c in params) + '</accessor></technique_common></source>')
        X.append(f'<vertices id="{g}_vtx"><input semantic="POSITION" source="#{g}_pos"/></vertices>')
        for key, start, cnt in tri_sets:
            idx = ' '.join(str(i) for i in range(start, start + cnt))
            X.append(f'<triangles material="mat_{mats[key]["name"]}" count="{cnt // 3}">'
                     f'<input semantic="VERTEX" source="#{g}_vtx" offset="0"/><input semantic="NORMAL" source="#{g}_nrm" offset="0"/>'
                     f'<input semantic="TEXCOORD" source="#{g}_uv" offset="0" set="0"/><input semantic="COLOR" source="#{g}_col" offset="0" set="0"/>'
                     f'<input semantic="COLOR" source="#{g}_col1" offset="0" set="1"/>'
                     f'<p>{idx}</p></triangles>')
        X.append('</mesh></geometry>')
    X.append('</library_geometries><library_controllers>')
    jn = [f'node{i:02d}' for i in range(n)]
    ibm = np.array([np.linalg.inv(world[i]) for i in range(n)])
    for pname, (J, tri_sets) in pdata.items():
        c = f'skin_{pname}'; V = len(J)
        X.append(f'<controller id="{c}" name="{pname}"><skin source="#geo_{pname}"><bind_shape_matrix>{fmt(np.eye(4))}</bind_shape_matrix>'
                 f'<source id="{c}_j"><Name_array id="{c}_j_a" count="{n}">{" ".join(jn)}</Name_array><technique_common>'
                 f'<accessor source="#{c}_j_a" count="{n}" stride="1"><param name="JOINT" type="name"/></accessor></technique_common></source>'
                 f'<source id="{c}_b"><float_array id="{c}_b_a" count="{16 * n}">{fmt(ibm)}</float_array><technique_common>'
                 f'<accessor source="#{c}_b_a" count="{n}" stride="16"><param name="TRANSFORM" type="float4x4"/></accessor></technique_common></source>'
                 f'<source id="{c}_w"><float_array id="{c}_w_a" count="1">1</float_array><technique_common>'
                 f'<accessor source="#{c}_w_a" count="1" stride="1"><param name="WEIGHT" type="float"/></accessor></technique_common></source>'
                 f'<joints><input semantic="JOINT" source="#{c}_j"/><input semantic="INV_BIND_MATRIX" source="#{c}_b"/></joints>'
                 f'<vertex_weights count="{V}"><input semantic="JOINT" source="#{c}_j" offset="0"/>'
                 f'<input semantic="WEIGHT" source="#{c}_w" offset="1"/><vcount>{" ".join(["1"] * V)}</vcount>'
                 f'<v>{" ".join(f"{j} 0" for j in J)}</v></vertex_weights></skin></controller>')
    X.append('</library_controllers><library_visual_scenes><visual_scene id="scene" name="scene">')
    kids = {i: [j for j in range(n) if parent[j] == i] for i in range(n)}
    def joint(i, d):
        L = np.linalg.inv(world[parent[i]]) @ world[i] if parent[i] >= 0 else world[i]
        s = [f'<node id="{jn[i]}" sid="{jn[i]}" name="{jn[i]}" type="JOINT"><matrix sid="transform">{fmt(L)}</matrix>']
        for k in kids[i]: s += joint(k, d + 1)
        s.append('</node>'); return s
    roots = [i for i in range(n) if parent[i] < 0]
    X.append(f'<node id="{name}_skeleton" name="{name}_skeleton" type="NODE">')
    for r in roots: X += joint(r, 0)
    X.append('</node>')
    for pname, (J, tri_sets) in pdata.items():
        X.append(f'<node id="part_{pname}" name="{pname}" type="NODE"><instance_controller url="#skin_{pname}">'
                 + ''.join(f'<skeleton>#{jn[r]}</skeleton>' for r in roots) + '<bind_material><technique_common>')
        for key, start, cnt in tri_sets:
            mn = mats[key]['name']
            X.append(f'<instance_material symbol="mat_{mn}" target="#mat_{mn}">'
                     '<bind_vertex_input semantic="UVMap" input_semantic="TEXCOORD" input_set="0"/></instance_material>')
        X.append('</technique_common></bind_material></instance_controller></node>')
    X.append('</visual_scene></library_visual_scenes><scene><instance_visual_scene url="#scene"/></scene></COLLADA>')
    open(path, 'w', encoding='utf-8').write('\n'.join(X))


# ---------------------------------------------------------------- glTF (external files)
def write_gltf(path, name, nodes, world, parent, parts, mats, texfiles, anims, hidden, labels=None, info=None):
    n = len(nodes)
    binb = bytearray(); views = []; accs = []
    def add(arr, target=None, comp=5126, typ='VEC3', minmax=False):
        arr = np.ascontiguousarray(arr)
        while len(binb) % 4: binb.append(0)
        off = len(binb); binb.extend(arr.tobytes())
        v = {'buffer': 0, 'byteOffset': off, 'byteLength': arr.nbytes}
        if target: v['target'] = target
        views.append(v)
        a = {'bufferView': len(views) - 1, 'componentType': comp, 'count': len(arr), 'type': typ}
        if minmax: a['min'] = np.asarray(arr).min(0).tolist(); a['max'] = np.asarray(arr).max(0).tolist()
        accs.append(a); return len(accs) - 1
    images = []; textures = []; tex_index = {}; materials = []; mat_index = {}
    for key, m in mats.items():
        g = {'name': m['name'], 'doubleSided': True,
             'pbrMetallicRoughness': {'metallicFactor': 0.0, 'roughnessFactor': 1.0},
             'extras': {'bag2_colour_rule': ('mix(COLOR_1, texture x COLOR_0 x 2, texture alpha) (display values)' if m.get('decal')
                                             else 'texture x COLOR_0 x 2 (display values)') if m['tex'] else 'COLOR_0',
                        'bag2_semi_transparent': m['semi']}}
        if m['tex']:
            if m['tex'] not in tex_index:
                images.append({'uri': texfiles[m['tex']], 'name': os.path.basename(texfiles[m['tex']])[:-4]})
                textures.append({'source': len(images) - 1, 'sampler': 0}); tex_index[m['tex']] = len(textures) - 1
            g['pbrMetallicRoughness']['baseColorTexture'] = {'index': tex_index[m['tex']]}
            g['alphaMode'] = 'BLEND' if m['semi'] else 'MASK'
            if not m['semi']: g['alphaCutoff'] = 0.5
        elif m['semi']:
            g['alphaMode'] = 'BLEND'; g['pbrMetallicRoughness']['baseColorFactor'] = [1, 1, 1, 0.5]
        mat_index[key] = len(materials); materials.append(g)
    animated = {ch[0] for an in anims for ch in an['channels'] if ch[1] in ('rotation', 'translation')}
    meshes = []
    for pname, groups in parts.items():
        prims = []
        for key, trl in groups.items():
            P, N, C, J, UV, over, C1 = corner_arrays(trl, mats[key].get('size'))
            # glTF colours are linear by definition: store the game's display value b/255 as its linear equivalent.
            # Exactly invertible (an 8-bit sRGB store gives back the game byte), and never clamped.
            C = np.c_[srgb_to_linear(C[:, :3]), C[:, 3:]].astype(np.float32)
            h = (info or {}).get(pname, {}).get('node')
            if h is not None and h not in animated and parent[h] >= 0:
                # A part the game shows or hides as a whole (hand variant / prop) whose own transform is never animated:
                # its seam corners, bound to the parent (forearm) for the game's stitching, are rebound to the part's
                # own joint. Same position in every frame (constant offset), but now they vanish with it when hidden.
                J = np.where(J == parent[h], h, J)
            at = {'POSITION': add(P, 34962, minmax=True), 'NORMAL': add(N, 34962), 'COLOR_0': add(C, 34962, typ='VEC4'),
                  'JOINTS_0': add(np.c_[J, np.zeros((len(J), 3), np.int32)].astype(np.uint16), 34962, 5123, 'VEC4'),
                  'WEIGHTS_0': add(np.tile(np.array([[1, 0, 0, 0]], np.float32), (len(J), 1)), 34962, typ='VEC4')}
            if UV is not None: at['TEXCOORD_0'] = add(UV, 34962, typ='VEC2')
            if mats[key].get('decal'):
                at['COLOR_1'] = add(np.c_[srgb_to_linear(C1[:, :3]), C1[:, 3:]].astype(np.float32), 34962, typ='VEC4')
            prims.append({'attributes': at, 'material': mat_index[key], 'mode': 4})
        meshes.append({'name': pname, 'primitives': prims})
    ganims = []
    for an in anims:
        samplers = []; channels = []
        t_acc = add(np.array(an['times'], np.float32).reshape(-1, 1), None, typ='SCALAR', minmax=True)
        for chan in an['channels']:
            node, path_, vals = chan[:3]
            o = add(np.array(vals, np.float32), None, typ='VEC4' if path_ == 'rotation' else 'VEC3')
            if len(chan) > 3:
                ti = add(np.array(chan[3], np.float32).reshape(-1, 1), None, typ='SCALAR', minmax=True)
                samplers.append({'input': ti, 'output': o, 'interpolation': chan[4]})
            else:
                samplers.append({'input': t_acc, 'output': o, 'interpolation': an.get('interp', 'LINEAR')})
            channels.append({'sampler': len(samplers) - 1, 'target': {'node': node, 'path': path_}})
        ganims.append({'name': an['name'], 'samplers': samplers, 'channels': channels})
    ibm = np.array([np.linalg.inv(world[j]).T.reshape(-1) for j in range(n)], np.float32)
    ibm_acc = add(ibm, None, typ='MAT4')
    gnodes = []
    for i in range(n):
        L = np.linalg.inv(world[parent[i]]) @ world[i] if parent[i] >= 0 else world[i]
        g = {'name': f'node{i:02d}', 'translation': L[:3, 3].tolist(), 'rotation': G.quat(L[:3, :3])}
        if i in hidden: g['scale'] = [0.0, 0.0, 0.0]
        kids = [j for j in range(n) if parent[j] == i]
        if kids: g['children'] = kids
        gnodes.append(g)
    roots = [i for i in range(n) if parent[i] < 0]
    part_nodes = []
    for mi, m in enumerate(meshes):
        part_nodes.append(len(gnodes)); gnodes.append({'name': m['name'], 'mesh': mi, 'skin': 0})
    while len(binb) % 4: binb.append(0)
    binname = os.path.basename(path)[:-5] + '.bin'
    js = {'asset': {'version': '2.0', 'generator': 'BAG2 CE bag2archive.py',
                    'extras': {'note': 'COLOR_0 = the game vertex colour byte b as a linear value: srgb_to_linear(b/255) '
                                       '(sRGB-encode it and x255 to get b back). Textured: colour = texture x b/128 on display '
                                       'values, clamped. See ARCHIVE_README.txt.'}},
          'scene': 0, 'scenes': [{'nodes': roots + part_nodes}], 'nodes': gnodes, 'meshes': meshes,
          'skins': [{'joints': list(range(n)), 'inverseBindMatrices': ibm_acc, 'skeleton': roots[0]}],
          'materials': materials, 'buffers': [{'uri': binname, 'byteLength': len(binb)}],
          'bufferViews': views, 'accessors': accs}
    if images:
        js['images'] = images; js['textures'] = textures
        js['samplers'] = [{'magFilter': 9728, 'minFilter': 9728, 'wrapS': 33071, 'wrapT': 33071}]
    if ganims: js['animations'] = ganims
    open(path, 'w').write(json.dumps(js, separators=(',', ':')))
    open(os.path.join(os.path.dirname(path), binname), 'wb').write(binb)


# ---------------------------------------------------------------- one model
def export_model(R, p, b, tex, outdir, scale, fps, log, output_name=None):
    top, sub = p.split('/')[1], p.split('/')[2]
    name = output_name or 'bag2_' + p.strip('/').replace('/', '_')
    hands = G.HT.get(top) if sub == '0' else None
    owners = []
    nodes, world, local, tris, missing, parent = G.build(b, scale, hands, decal=0.0, owners=owners, merge_twopass=True)
    if not tris: return None
    nodes2, order, _ = G.M.parse_model(b)
    labels, info = part_labels(nodes, world, parent, hands, tris, owners)
    parts, mats, warn = prepare(tris, owners, labels, tex)
    os.makedirs(os.path.join(outdir, 'textures'), exist_ok=True)
    texfiles = {}; over_total = 0
    for key, m in mats.items():
        if m['tex'] and m['tex'] not in texfiles:
            slot, row, semi = m['tex']
            fn = f'textures/{name}_s{slot}_p{row}' + ('_semi' if semi else '') + '.png'
            open(os.path.join(outdir, fn), 'wb').write(png_bytes(tim_rgba(tex[slot], row, semi)))
            texfiles[m['tex']] = fn
    for pname, groups in parts.items():
        for key, trl in groups.items():
            if mats[key].get('size'): over_total += corner_arrays(trl, mats[key]['size'])[5]
    write_dae(os.path.join(outdir, name + '.dae'), name, nodes, world, parent, parts, mats, texfiles)
    anims, anote = G.build_anims(R, p, nodes, order, scale, fps, None, 'LINEAR', hands)
    hidden = set(G.hand_tracks(nodes, hands, [], fps)[0]) if hands else set()
    write_gltf(os.path.join(outdir, name + '.gltf'), name, nodes, world, parent, parts, mats, texfiles, anims, hidden,
               labels, info)
    ntri = sum(len(t) for g in parts.values() for t in g.values())
    rec = {'model': p, 'file': name, 'joints': len(nodes), 'triangles': ntri, 'parts': sorted(parts),
           'part_info': info, 'materials': len(mats), 'textures': len(texfiles), 'animations': len(anims),
           'uv_outside_texture': over_total, 'skipped_primitives': missing, 'warnings': warn}
    log.append(rec)
    return rec


def main():
    a = sys.argv[1:]
    if len(a) < 2: print(__doc__); return
    scale = 25000.0; fps = 30.0; only = None
    if '--scale' in a: i = a.index('--scale'); scale = float(a[i + 1]); del a[i:i + 2]
    if '--fps' in a: i = a.index('--fps'); fps = float(a[i + 1]); del a[i:i + 2]
    if '--only' in a: i = a.index('--only'); only = {int(x) for x in a[i + 1].split(',')}; del a[i:i + 2]
    binpath, outdir = a[0], a[1]
    rows = []; G.inv.walk(open(binpath, 'rb').read(), '', rows)
    R = {p: (k, b) for p, k, s, b in rows}
    char_hashes = {hashlib.md5(b).hexdigest() for p, (k, b) in R.items()
                   if p.count('/') == 2 and 123 <= int(p.split('/')[1]) <= 230 and k.startswith('raw:')}
    def models_of(e):
        out = []
        for s in range(16):
            p = f'/{e}/{s}'
            if p not in R or not R[p][0].startswith('raw:'): continue
            try:
                if G.M.parse_model(R[p][1])[2] == len(R[p][1]): out.append(p)
            except Exception: pass
        return out
    groups = []
    for e in range(123, 158, 2):
        nm = NAMES.get(e, f'char_{e}')
        groups.append((f'characters/{e}_{nm}', [e, e + 72]))
    seen = set(); others = []
    for p, (k, b) in sorted(R.items(), key=lambda x: [int(t) if t.isdigit() else 0 for t in x[0].strip('/').split('/')]):
        if p.count('/') != 2 or not k.startswith('raw:'): continue
        e = int(p.split('/')[1])
        if e <= 230: continue
        try:
            if G.M.parse_model(b)[2] != len(b): continue
        except Exception: continue
        others.append(p)
    log = []
    for folder, ents in groups:
        if only and not (set(ents) & only): continue
        for e in ents:
            for p in models_of(e):
                tex, why = G.find_textures(R, p, R[p][1], char_hashes)
                if tex is None: print(p, 'skipped:', why); continue
                rec = export_model(R, p, R[p][1], tex, os.path.join(outdir, folder), scale, fps, log)
                if rec: rec['texture_source'] = why; rec['folder'] = folder; print(p, '->', folder, rec['parts'], rec['warnings'] or '')
    if not only:
        for p in others:
            b = R[p][1]
            tex, why = G.find_textures(R, p, b, char_hashes)
            if tex is None: continue
            key = hashlib.md5(b + b''.join(t['idx'].tobytes() + (t['clut'].tobytes() if t['clut'] is not None else b'')
                                           for t in tex if t is not None)).hexdigest()
            if key in seen: continue
            seen.add(key)
            e = int(p.split('/')[1])
            folder = f'stages/{e}' if e <= 245 else f'ending/{e}'
            rec = export_model(R, p, b, tex, os.path.join(outdir, folder), scale, fps, log)
            if rec: rec['texture_source'] = why; rec['folder'] = folder; print(p, '->', folder)
    json.dump(log, open(os.path.join(outdir, 'archive_log.json'), 'w'), indent=1)
    print('models:', len(log))


if __name__ == '__main__':
    main()
