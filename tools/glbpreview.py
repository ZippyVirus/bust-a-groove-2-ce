"""glbpreview.py: render a .glb written by bag2gltf.py to a PNG (front / side / back views, textured, z-buffered).
Reads the file back through its own JSON + binary chunks, so it also checks the export is self-consistent.
Usage: python tools\\glbpreview.py model.glb out.png [--size 400]"""
import sys, json, struct, io
import numpy as np
from PIL import Image


def to_display(c):
    """glTF vertex colours are linear; convert to display (sRGB) values for this simple renderer."""
    c = np.array(c, np.float32); x = np.clip(c[:, :3], 0, 1)
    c[:, :3] = np.where(x <= 0.0031308, x * 12.92, 1.055 * np.power(x, 1 / 2.4) - 0.055)
    return c


def load_bind(path):
    return load(path, bind=True)


def load(path, bind=False):
    d = open(path, 'rb').read()
    jl = struct.unpack_from('<I', d, 12)[0]; js = json.loads(d[20:20 + jl])
    bo = 20 + jl + 8; binc = d[bo:]
    def acc(i):
        a = js['accessors'][i]; v = js['bufferViews'][a['bufferView']]
        dt = {5126: np.float32, 5123: np.uint16, 5125: np.uint32}[a['componentType']]
        n = {'SCALAR': 1, 'VEC2': 2, 'VEC3': 3, 'VEC4': 4, 'MAT4': 16}[a['type']]
        return np.frombuffer(binc, dt, a['count'] * n, v['byteOffset']).reshape(a['count'], n)
    texs = []
    for t in js.get('textures', []):
        v = js['bufferViews'][js['images'][t['source']]['bufferView']]
        texs.append(np.array(Image.open(io.BytesIO(binc[v['byteOffset']:v['byteOffset'] + v['byteLength']])).convert('RGBA')))
    jm = None
    if not bind and js.get('skins') and any('scale' in n for n in js['nodes']):
        # rest pose with node scales (hand swaps: parts the game does not draw have scale 0 -> collapse)
        jm = _joint_mats(js, acc, {}, {}, {})
    prims = []
    for p in js['meshes'][0]['primitives']:
        at = p['attributes']; m = js['materials'][p['material']]
        ti = m['pbrMetallicRoughness'].get('baseColorTexture', {}).get('index')
        P = acc(at['POSITION'])
        if jm is not None:
            J = acc(at['JOINTS_0'])[:, 0]
            P = np.einsum('nij,nj->ni', jm[J], np.c_[P, np.ones(len(P))])[:, :3].astype(np.float32)
        prims.append((P, to_display(acc(at['COLOR_0'])), acc(at['TEXCOORD_0']) if 'TEXCOORD_0' in at else None,
                      texs[ti] if ti is not None else None, acc(at['NORMAL'])))
    return prims


def _joint_mats(js, acc, T, Q, S):
    """Skin joint matrices for node TRS overrides T/Q/S (defaults from the nodes)."""
    nodes = js['nodes']
    parent = {c: i for i, n in enumerate(nodes) for c in n.get('children', [])}
    W = {}
    def world(i):
        if i not in W:
            n = nodes[i]
            m = np.eye(4); m[:3, :3] = _q2m(Q.get(i, n.get('rotation', [0, 0, 0, 1]))) * np.array(S.get(i, n.get('scale', [1, 1, 1])))
            m[:3, 3] = T.get(i, n.get('translation', [0, 0, 0]))
            W[i] = (world(parent[i]) if i in parent else np.eye(4)) @ m
        return W[i]
    skin = js['skins'][0]; ibm = acc(skin['inverseBindMatrices']).reshape(-1, 4, 4).transpose(0, 2, 1)
    return np.array([world(j) @ ibm[k] for k, j in enumerate(skin['joints'])])


def render(prims, yaw, size):
    allp = np.concatenate([p[0] for p in prims])
    c, s = np.cos(yaw), np.sin(yaw)
    Rm = np.array([[c, 0, s], [0, 1, 0], [-s, 0, c]])
    P_all = allp @ Rm.T
    lo, hi = P_all.min(0), P_all.max(0)
    sc = (size - 20) / max(hi[0] - lo[0], hi[1] - lo[1])
    img = np.full((size, size, 3), 40, np.float32); zb = np.full((size, size), -1e9)
    L = np.array([0.4, 0.6, 0.7]); L /= np.linalg.norm(L)
    for P, C, UV, tex, N in prims:
        Q = P @ Rm.T
        X = (Q[:, 0] - (lo[0] + hi[0]) / 2) * sc + size / 2
        Y = size / 2 - (Q[:, 1] - (lo[1] + hi[1]) / 2) * sc
        Z = Q[:, 2]
        Nn = N @ Rm.T
        for t in range(0, len(P), 3):
            xs, ys, zs = X[t:t + 3], Y[t:t + 3], Z[t:t + 3]
            x0, x1 = int(max(0, xs.min())), int(min(size - 1, xs.max() + 1))
            y0, y1 = int(max(0, ys.min())), int(min(size - 1, ys.max() + 1))
            if x1 < x0 or y1 < y0: continue
            gx, gy = np.meshgrid(np.arange(x0, x1 + 1) + .5, np.arange(y0, y1 + 1) + .5)
            d = (ys[1] - ys[2]) * (xs[0] - xs[2]) + (xs[2] - xs[1]) * (ys[0] - ys[2])
            if abs(d) < 1e-9: continue
            w0 = ((ys[1] - ys[2]) * (gx - xs[2]) + (xs[2] - xs[1]) * (gy - ys[2])) / d
            w1 = ((ys[2] - ys[0]) * (gx - xs[2]) + (xs[0] - xs[2]) * (gy - ys[2])) / d
            w2 = 1 - w0 - w1
            m = (w0 >= -1e-6) & (w1 >= -1e-6) & (w2 >= -1e-6)
            if not m.any(): continue
            z = w0 * zs[0] + w1 * zs[1] + w2 * zs[2]
            sub = zb[y0:y1 + 1, x0:x1 + 1]
            m &= z > sub
            col = (w0[..., None] * C[t, :3] + w1[..., None] * C[t + 1, :3] + w2[..., None] * C[t + 2, :3])
            if tex is not None:
                u = w0 * UV[t, 0] + w1 * UV[t + 1, 0] + w2 * UV[t + 2, 0]
                v = w0 * UV[t, 1] + w1 * UV[t + 1, 1] + w2 * UV[t + 2, 1]
                tx = tex[np.clip((v * 256).astype(int), 0, 255), np.clip((u * 256).astype(int), 0, 255)]
                m &= tx[..., 3] > 0
                col = col * tx[..., :3] / 255.0
            n = Nn[t:t + 3].mean(0); n /= (np.linalg.norm(n) or 1)
            shade = 0.55 + 0.45 * abs(n @ L)
            img[y0:y1 + 1, x0:x1 + 1][m] = np.clip(col[m] * shade * 255, 0, 255)
            sub[m] = z[m]
    return img.astype(np.uint8)


# ---------------------------------------------------------------- posed rendering (skin + animation)
def load_full(path):
    d = open(path, 'rb').read()
    jl = struct.unpack_from('<I', d, 12)[0]; js = json.loads(d[20:20 + jl]); binc = d[28 + jl:]
    def acc(i):
        a = js['accessors'][i]; v = js['bufferViews'][a['bufferView']]
        dt = {5126: np.float32, 5123: np.uint16}[a['componentType']]
        n = {'SCALAR': 1, 'VEC2': 2, 'VEC3': 3, 'VEC4': 4, 'MAT4': 16}[a['type']]
        return np.frombuffer(binc, dt, a['count'] * n, v['byteOffset']).reshape(a['count'], n)
    return js, acc


def _q2m(q):
    x, y, z, w = q
    return np.array([[1 - 2 * (y * y + z * z), 2 * (x * y - z * w), 2 * (x * z + y * w)],
                     [2 * (x * y + z * w), 1 - 2 * (x * x + z * z), 2 * (y * z - x * w)],
                     [2 * (x * z - y * w), 2 * (y * z + x * w), 1 - 2 * (x * x + y * y)]])


def posed_prims(path, anim_index, t):
    """Primitives (same shape as load()) with vertices moved to the pose of animation anim_index at time t."""
    js, acc = load_full(path)
    nodes = js['nodes']
    T = {}; Q = {}; S = {}
    an = js['animations'][anim_index]
    for ch in an['channels']:
        s = an['samplers'][ch['sampler']]; ti = acc(s['input'])[:, 0]; vo = acc(s['output'])
        k = int(np.clip(np.searchsorted(ti, t, side='right') - 1, 0, len(ti) - 1))
        val = vo[k].tolist()
        {'translation': T, 'rotation': Q, 'scale': S}[ch['target']['path']][ch['target']['node']] = val
    jm = _joint_mats(js, acc, T, Q, S)
    base = load_bind(path)
    out = []
    for (P, C, UV, tex, N), p in zip(base, js['meshes'][0]['primitives']):
        J = acc(p['attributes']['JOINTS_0'])[:, 0]
        Ph = np.c_[P, np.ones(len(P))]
        P2 = np.einsum('nij,nj->ni', jm[J], Ph)[:, :3]
        N2 = np.einsum('nij,nj->ni', jm[J][:, :3, :3], N)
        out.append((P2.astype(np.float32), C, UV, tex, N2))
    return out


if __name__ == '__main__':
    size = 400
    if '--size' in sys.argv: size = int(sys.argv[sys.argv.index('--size') + 1])
    prims = load(sys.argv[1])
    views = [render(prims, a, size) for a in (0, np.pi / 2, np.pi)]
    Image.fromarray(np.concatenate(views, 1)).save(sys.argv[2])
    print('wrote', sys.argv[2])
