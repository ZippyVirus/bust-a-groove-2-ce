"""clip_ground.py: lowest posed vertex of a dancer model per animation key (NEW CE tool, 2026-11-14).

Poses a BAG2-layout model block with a BAG2-layout clip the way the game does (docs/MODEL_FORMAT.md):
  - node local = rotation (the clip's angles for an animated node, else the rest rotation) | rest translation x the
    accumulated parent scale (world-matrix builder 0x80012D34);
  - root translation = (root value >> 1) x 32 (character scale 4096 / 128), replacing the rest translation;
  - animated nodes = slots (nodes of the first two roots, in load order, 0x80022578) mapped to tracks through the
    character's slot -> track map (char+0x7CC).
Every vertex follows its owning node (bag2gltf.build: copy-in vertices are bound to the node that owns them).
Only root 0's subtree counts (the body that the root translation moves; other roots hold props and small meshes).

Model units: Y up, feet at about 0 on a grounded pose. The actor's scale multiplies everything afterwards, so a
height h here appears as h x actor scale / 4096 in the world (a grounded pose stays grounded at any scale).

    python tools/clip_ground.py <BUST2.BIN> <model row> [clip index ...]
"""
import struct, sys
from pathlib import Path
import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parent))
import bag2anim as anim
import bag2gltf as G
import bag2model as M

ROOT_UNIT = 32          # (v >> 1) x 4096 / 128 at the character's normal scale


def archive(path):
    rows = []
    G.inv.walk(Path(path).read_bytes(), '', rows)
    return {p: b for p, k, s, b in rows}


class Rig:
    """A model block, its rest pose and the vertices bound to each animated-body node."""

    def __init__(self, model, track_map=None):
        self.nodes, self.order, end = M.parse_model(model)
        assert end == len(model)
        owners = []
        nodes, world, local, tris, _, _ = G.build(model, 1.0, None, owners=owners)
        self.rest_world = world
        self.rest_local = local
        roots = []; r = 0
        while r >= 0:
            roots.append(r); r = self.nodes[r]['d']
        body = set()

        def subtree(i):
            while i >= 0:
                body.add(i); subtree(self.nodes[i]['c']); i = self.nodes[i]['b']
        for r in roots[:2]:
            body.add(r); subtree(self.nodes[r]['c'])
        slots = [i for i in self.order if i in body]
        # Only root 0's subtree follows the root translation; a second root can hold a static mesh (Shorty (BAG1)'s
        # at 23,958) that would read as the lowest vertex while the dancer is high in the air.
        body = {0}
        subtree(self.nodes[0]['c'])
        self.body = body
        tmap = track_map if track_map is not None else list(range(len(slots)))
        self.track_node = {t: slots[s] for s, t in enumerate(tmap) if t != 0xFF and s < len(slots)}
        # rest-space vertex positions per owning node (homogeneous, in that node's local frame)
        per = {}
        for (key, corners), node in zip(tris, owners):
            if node not in body:
                continue
            for c in corners:
                per.setdefault(node, []).append(c[0])
        self.local_verts = {}
        for node, pts in per.items():
            P = np.unique(np.array(pts, float), axis=0)
            inv = np.linalg.inv(world[node])
            H = np.c_[P, np.ones(len(P))] @ inv.T
            self.local_verts[node] = H
        self.root_node = 0

    def pose_min_y(self, tracks, key):
        """Lowest vertex Y (model units) at one key of a decoded clip."""
        n = len(self.nodes)
        world = [None] * n
        acc = [None] * n
        node_track = {v: t for t, v in self.track_node.items()}
        for i in self.order:
            p = self.nodes[i]['a']
            pw = world[p] if p >= 0 else np.eye(4)
            pacc = acc[p] if p >= 0 else np.ones(3)
            xf = self.nodes[i]['xform']
            m, R, _, T, a = G.node_local(xf, 1.0, pacc)
            t = node_track.get(i)
            if t is not None and t in tracks:
                k = min(key, len(tracks[t]) - 1)
                R = G.rot_matrix(*tracks[t][k])
            if i == self.root_node and -1 in tracks:
                k = min(key, len(tracks[-1]) - 1)
                T = np.array([(v >> 1) * ROOT_UNIT for v in tracks[-1][k]], float)
            L = np.eye(4); L[:3, :3] = R; L[:3, 3] = T
            world[i] = pw @ L
            acc[i] = a
        low = None
        for node, H in self.local_verts.items():
            y = (H @ world[node].T)[:, 1].min()
            low = y if low is None or y < low else low
        return low

    def clip_profile(self, clip):
        """[(key, root y, lowest vertex y)] for every key of a clip (None for an empty clip)."""
        d = anim.decode_clip(clip)
        if not d:
            return None
        tracks = d['tracks']
        keys = min(len(v) for v in tracks.values())
        return [(k, (tracks[-1][k][1] >> 1) * ROOT_UNIT, self.pose_min_y(tracks, k)) for k in range(keys)]


def floor_level(rig, step_clip):
    """A dancer's floor in model units: the median lowest vertex over its basic step (clip 0), the pose its own
    clips are drawn grounded in."""
    return float(np.median([p[2] for p in rig.clip_profile(step_clip)]))


def main():
    a = sys.argv[1:]
    R = archive(a[0])
    row = int(a[1])
    rig = Rig(R[f'/{row}/0'])
    clips, _ = anim.clip_list(R[f'/{row}/1'])
    want = [int(x) for x in a[2:]] or range(len(clips))
    for i in want:
        prof = rig.clip_profile(clips[i])
        if not prof:
            print(f'clip {i:3d}: empty'); continue
        lows = [p[2] for p in prof]
        print(f'clip {i:3d}: keys {len(prof):3d}  lowest vertex min {min(lows):8.0f}  max {max(lows):8.0f}  '
              f'median {float(np.median(lows)):8.0f}')


if __name__ == '__main__':
    main()
