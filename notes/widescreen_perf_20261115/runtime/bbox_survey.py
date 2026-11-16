"""How much stage scenery is drawn while entirely outside the picture? At the end of the stage draw loop (breakpoint
8002F4E0) walk every drawn object's nodes and record, per drawn type-1 mesh: its object, primitive count, seam tables,
bounding box (mesh +0xF0 min, +0xF8 max) and the node's screen matrix (node +0x6C). rules.py evaluates cull rules on the
saved data with the GTE model from tools/test_mesh_draw_skip.py.
usage: bbox_survey.py <stage> <tag> <ws 0|1> <samples> <gap s>"""
import sys, json, struct
from boot import *
stage, tag, ws, samples, gap = int(sys.argv[1]), sys.argv[2], int(sys.argv[3]), int(sys.argv[4]), float(sys.argv[5])
BP = 0x8002F4E0
u32 = lambda b, o=0: struct.unpack_from('<I', b, o)[0]


def wait_paused(t=10):
    end = time.monotonic() + t
    while call('wait_for_pause').get('status') != 'paused':
        assert time.monotonic() < end; time.sleep(.005)


def node_tree(root):
    """(address, 0xB0 bytes) of a root object and its subtree in Stage_DrawNode's order: node, sibling subtree, child subtree."""
    out = []

    def walk(a):
        if not a: return
        b = rt(a, 0xB0); out.append((a, b))
        walk(u32(b, 0x94)); walk(u32(b, 0x98))
    b = rt(root, 0xB0); out.append((root, b))       # the root's siblings are other objects' business
    walk(u32(b, 0x98))
    return out


start(stage, ws=bool(ws)); call('set_speed', speed=1)
sp = int.from_bytes(raw(0x8008A2C8, 4), 'little')
n = rt(sp + 1, 1)[0]
roots = []; a = u32(rt(sp + 0x20, 4))
while a:
    roots.append(a); a = u32(rt(a + 0x9C, 4))
meshinfo = {}
frames = []
for k in range(samples):
    time.sleep(gap); call('pause')
    call('breakpoint', action='add', type='execute', address=hex(BP)); call('continue'); wait_paused()
    call('breakpoint', action='remove', type='execute', address=hex(BP))
    g = call('read_registers', group='gte')
    vis = rt(u32(rt(sp + 0xC, 4)), n)
    nodevis = u32(rt(sp + 0x14, 4)); ni = 0
    counts = rt(u32(rt(sp + 8, 4)), n)
    meshes = []
    for i, root in enumerate(roots):
        if not vis[i]:
            ni += counts[i]; continue
        tree = node_tree(root)
        assert len(tree) == counts[i], (i, len(tree), counts[i])
        nv = rt(nodevis + ni, len(tree)); ni += counts[i]
        for (addr, b), v in zip(tree, nv):
            if not v or u32(b, 0xA0) != 1: continue
            mesh = u32(b, 0x8C)
            if mesh not in meshinfo:
                m = rt(mesh + 0x94, 0x8C)       # +0x94 .. +0x120
                meshinfo[mesh] = dict(prims=sum(struct.unpack_from('<32h', m, 0xAC - 0x94)),
                                      seams=list(struct.unpack_from('<2i', m, 0xA4 - 0x94)),
                                      lo=list(struct.unpack_from('<3h', m, 0xF0 - 0x94)), hi=list(struct.unpack_from('<3h', m, 0xF8 - 0x94)))
            meshes.append(dict(obj=i, mesh=mesh, rot=list(struct.unpack_from('<9h', b, 0x6C)), tr=list(struct.unpack_from('<3i', b, 0x80)), **meshinfo[mesh]))
    frames.append(dict(sample=k, H=int(g['H'], 16), OFX=int(g['OFX'], 16), OFY=int(g['OFY'], 16), objects=sum(vis), meshes=meshes))
    print(k, 'objects', sum(vis), 'meshes', len(meshes), 'prims', sum(m['prims'] for m in meshes), flush=True)
    call('continue')
json.dump(frames, open(MY / f'bbox_{tag}.json', 'w'))
