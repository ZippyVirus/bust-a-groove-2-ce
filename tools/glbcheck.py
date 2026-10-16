"""glbcheck.py: structural checks on .glb files (a subset of the Khronos glTF validator rules).
Usage: python tools\\glbcheck.py file.glb [...]"""
import sys, json, struct
import numpy as np


def check(path):
    d = open(path, 'rb').read(); errs = []
    magic, ver, total = struct.unpack_from('<III', d, 0)
    if magic != 0x46546C67 or ver != 2 or total != len(d): errs.append('bad GLB header')
    jl, jt = struct.unpack_from('<II', d, 12); js = json.loads(d[20:20 + jl])
    bl, bt = struct.unpack_from('<II', d, 20 + jl); binc = d[28 + jl:28 + jl + bl]
    if jt != 0x4E4F534A or bt != 0x004E4942: errs.append('bad chunk types')
    if js['buffers'][0]['byteLength'] > len(binc): errs.append('buffer longer than BIN chunk')
    for i, v in enumerate(js['bufferViews']):
        if v['byteOffset'] + v['byteLength'] > len(binc): errs.append(f'bufferView {i} out of range')
    size = {5126: 4, 5123: 2, 5125: 4, 5121: 1}; ncomp = {'SCALAR': 1, 'VEC2': 2, 'VEC3': 3, 'VEC4': 4, 'MAT4': 16}
    arrs = {}
    for i, a in enumerate(js['accessors']):
        v = js['bufferViews'][a['bufferView']]
        n = a['count'] * ncomp[a['type']]
        if n * size[a['componentType']] > v['byteLength']: errs.append(f'accessor {i} overruns view')
        if v['byteOffset'] % size[a['componentType']]: errs.append(f'accessor {i} misaligned')
        dt = {5126: np.float32, 5123: np.uint16, 5125: np.uint32, 5121: np.uint8}[a['componentType']]
        arr = np.frombuffer(binc, dt, n, v['byteOffset']).reshape(a['count'], ncomp[a['type']])
        if dt == np.float32 and not np.isfinite(arr).all(): errs.append(f'accessor {i} has NaN/inf')
        if 'min' in a and (np.abs(arr.min(0) - a['min']).max() > 1e-5 or np.abs(arr.max(0) - a['max']).max() > 1e-5):
            errs.append(f'accessor {i} min/max wrong')
        arrs[i] = arr
    nj = len(js['skins'][0]['joints']) if 'skins' in js else 0
    for p in js['meshes'][0]['primitives']:
        at = p['attributes']; cnt = {arrs[x].shape[0] for x in at.values()}
        if len(cnt) != 1: errs.append('attribute counts differ')
        if list(cnt)[0] % 3: errs.append('triangle list not multiple of 3')
        nl = np.linalg.norm(arrs[at['NORMAL']], axis=1)
        if np.abs(nl - 1).max() > 1e-3: errs.append('non-unit normals')
        if 'JOINTS_0' in at and arrs[at['JOINTS_0']].max() >= nj: errs.append('joint index out of range')
        if 'WEIGHTS_0' in at and np.abs(arrs[at['WEIGHTS_0']].sum(1) - 1).max() > 1e-3: errs.append('weights not normalised')
    # node graph: every node at most one parent, no cycles
    parent = {}
    for i, nd in enumerate(js['nodes']):
        for c in nd.get('children', []):
            if c in parent: errs.append(f'node {c} has two parents')
            parent[c] = i
    for i in range(len(js['nodes'])):
        seen = set(); x = i
        while x in parent:
            if x in seen: errs.append('cycle'); break
            seen.add(x); x = parent[x]
    for r in js['scenes'][0]['nodes']:
        if r in parent: errs.append(f'scene root {r} has a parent')
    for m in js['materials']:
        t = m['pbrMetallicRoughness'].get('baseColorTexture')
        if t and t['index'] >= len(js.get('textures', [])): errs.append('bad texture index')
    return errs


if __name__ == '__main__':
    bad = 0
    for f in sys.argv[1:]:
        e = check(f)
        if e: bad += 1; print(f, sorted(set(e)))
    print(f'{len(sys.argv) - 1 - bad}/{len(sys.argv) - 1} files pass')
