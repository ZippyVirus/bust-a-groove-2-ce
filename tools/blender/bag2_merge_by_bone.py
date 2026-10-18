"""Blender script: join the faces of an imported BAG2 costume (.glb from tools/bag2_model_edit.py export).

glTF stores a separate vertex wherever the UV, normal, colour or material differs, so the import shows many faces
disconnected along UV seams. This merges co-located vertices **only within the same bone (vertex group)**, so parts
that overlap but belong to different bones (alternate hands, props) stay separate. UVs, materials and the imported
(game) normals are kept: they are stored per face corner.

Use: Scripting workspace > Open this file > select the costume mesh > Run Script. Or headless:
    blender -b file.blend --python tools/blender/bag2_merge_by_bone.py
Safe to run again. The importer (bag2_model_edit.py) accepts merged and unmerged meshes alike.
"""
import bmesh
import bpy

DIST = 1e-5          # Blender units; the game's grid is 1/25000 = 4e-5


def bone_of(v, deform):
    best, w = None, 0.0
    for g in v[deform].items():
        if g[1] > w:
            best, w = g
    return best


def merge(obj):
    me = obj.data
    normals = [tuple(c.vector) for c in me.corner_normals]       # the game's normals, per face corner
    bm = bmesh.new()
    bm.from_mesh(me)
    deform = bm.verts.layers.deform.verify()
    groups = {}
    for v in bm.verts:
        groups.setdefault(bone_of(v, deform), []).append(v)
    before = len(bm.verts)
    # remember each corner's normal by (face, corner order) before merging; faces survive remove_doubles
    face_normals = {f.index: [normals[lp.index] for lp in f.loops] for f in bm.faces}
    for g, verts in groups.items():
        bmesh.ops.remove_doubles(bm, verts=verts, dist=DIST)
    after = len(bm.verts)
    bm.faces.ensure_lookup_table()
    order = [face_normals[f.index] for f in bm.faces]
    bm.to_mesh(me)
    bm.free()
    flat = [n for f in order for n in f]
    if len(flat) == len(me.loops):
        me.normals_split_custom_set(flat)
    me.update()
    return before, after


def main():
    objs = [o for o in (bpy.context.selected_objects or bpy.data.objects) if o.type == 'MESH']
    if not objs:
        objs = [o for o in bpy.data.objects if o.type == 'MESH']
    for obj in objs:
        b, a = merge(obj)
        print(f'bag2_merge_by_bone: {obj.name}: {b} -> {a} vertices (merged within each bone only)')


if __name__ == '__main__':
    main()
