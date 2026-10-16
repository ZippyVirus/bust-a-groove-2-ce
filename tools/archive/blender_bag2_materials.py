"""Bust a Groove 2 CE: make imported BAG2 archive models (.dae or .gltf) look exactly like the game's colours.

Run in Blender (Scripting tab > Open > Run Script) after importing one or more bag2_*.dae / bag2_*.gltf files.
Tested with Blender 4.5 (glTF and Collada importers).

What it rebuilds for every BAG2 material (names tex_s*_p* / col / col_semi):
  textured:    colour = clamp(texture x vertex colour x 2)     on display values, like the PS1 GPU
  decal_*:     the same, laid over the polygon's base colour (2nd colour set) where the texture is transparent
  untextured:  colour = vertex colour
  then the display value is converted to linear (exact sRGB curve) and fed to an Emission shader (unlit),
  alpha = texture alpha (0 = transparent texel, 0.5 = semi-transparent texel, blended 50/50 like the game).
The vertex colours in the files are the game's raw bytes / 255; the textures are read as raw (Non-Color) values.
Lighting: the game may light characters at run time; this shows the unlit colours stored in the model.
"""
import bpy

NODE_X = 300


def _srgb_to_linear(nt, sock, x, y):
    """Exact sRGB EOTF per channel: c <= 0.04045 ? c/12.92 : ((c+0.055)/1.055)^2.4"""
    sep = nt.nodes.new('ShaderNodeSeparateColor'); sep.location = (x, y)
    nt.links.new(sock, sep.inputs[0])
    comb = nt.nodes.new('ShaderNodeCombineColor'); comb.location = (x + 5 * NODE_X // 2, y)
    for k in range(3):
        c = sep.outputs[k]; yy = y - 220 * k
        lo = nt.nodes.new('ShaderNodeMath'); lo.operation = 'DIVIDE'; lo.inputs[1].default_value = 12.92
        lo.location = (x + 200, yy); nt.links.new(c, lo.inputs[0])
        a = nt.nodes.new('ShaderNodeMath'); a.operation = 'ADD'; a.inputs[1].default_value = 0.055
        a.location = (x + 200, yy - 60); nt.links.new(c, a.inputs[0])
        d = nt.nodes.new('ShaderNodeMath'); d.operation = 'DIVIDE'; d.inputs[1].default_value = 1.055
        d.location = (x + 340, yy - 60); nt.links.new(a.outputs[0], d.inputs[0])
        pw = nt.nodes.new('ShaderNodeMath'); pw.operation = 'POWER'; pw.inputs[1].default_value = 2.4
        pw.location = (x + 480, yy - 60); nt.links.new(d.outputs[0], pw.inputs[0])
        gt = nt.nodes.new('ShaderNodeMath'); gt.operation = 'GREATER_THAN'; gt.inputs[1].default_value = 0.04045
        gt.location = (x + 340, yy + 40); nt.links.new(c, gt.inputs[0])
        mx = nt.nodes.new('ShaderNodeMix'); mx.data_type = 'FLOAT'; mx.location = (x + 620, yy)
        nt.links.new(gt.outputs[0], mx.inputs['Factor'])
        nt.links.new(lo.outputs[0], mx.inputs[2]); nt.links.new(pw.outputs[0], mx.inputs[3])
        nt.links.new(mx.outputs[0], comb.inputs[k])
    return comb.outputs[0]


def _linear_to_srgb(nt, sock, x, y):
    """Exact sRGB encode per channel: c <= 0.0031308 ? c*12.92 : 1.055*c^(1/2.4) - 0.055"""
    sep = nt.nodes.new('ShaderNodeSeparateColor'); sep.location = (x, y)
    nt.links.new(sock, sep.inputs[0])
    comb = nt.nodes.new('ShaderNodeCombineColor'); comb.location = (x + 5 * NODE_X // 2, y)
    for k in range(3):
        c = sep.outputs[k]; yy = y - 220 * k
        lo = nt.nodes.new('ShaderNodeMath'); lo.operation = 'MULTIPLY'; lo.inputs[1].default_value = 12.92
        lo.location = (x + 200, yy); nt.links.new(c, lo.inputs[0])
        pw = nt.nodes.new('ShaderNodeMath'); pw.operation = 'POWER'; pw.inputs[1].default_value = 1 / 2.4
        pw.location = (x + 200, yy - 60); nt.links.new(c, pw.inputs[0])
        ml = nt.nodes.new('ShaderNodeMath'); ml.operation = 'MULTIPLY_ADD'
        ml.inputs[1].default_value = 1.055; ml.inputs[2].default_value = -0.055
        ml.location = (x + 340, yy - 60); nt.links.new(pw.outputs[0], ml.inputs[0])
        gt = nt.nodes.new('ShaderNodeMath'); gt.operation = 'GREATER_THAN'; gt.inputs[1].default_value = 0.0031308
        gt.location = (x + 340, yy + 40); nt.links.new(c, gt.inputs[0])
        mx = nt.nodes.new('ShaderNodeMix'); mx.data_type = 'FLOAT'; mx.location = (x + 620, yy)
        nt.links.new(gt.outputs[0], mx.inputs['Factor'])
        nt.links.new(lo.outputs[0], mx.inputs[2]); nt.links.new(ml.outputs[0], mx.inputs[3])
        nt.links.new(mx.outputs[0], comb.inputs[k])
    return comb.outputs[0]


def _vcol_raw(nt, attr_name, x, y):
    """Vertex colour as the game's display value (byte/255). Both importers store it as an sRGB colour, and the
    Color Attribute node returns it linearised, so encode it back exactly."""
    at = nt.nodes.new('ShaderNodeVertexColor'); at.layer_name = attr_name; at.location = (x, y)
    return _linear_to_srgb(nt, at.outputs['Color'], x + 200, y)


def setup_material(mat, attr_name):
    name = mat.name
    decal = name.startswith('decal_')
    textured = name.startswith('tex_') or decal
    semi = name.endswith('_semi') or '_semi.' in name
    img = None
    if mat.node_tree:
        for nd in mat.node_tree.nodes:
            if nd.type == 'TEX_IMAGE' and nd.image: img = nd.image; break
    mat.use_nodes = True
    nt = mat.node_tree; nt.nodes.clear()
    out = nt.nodes.new('ShaderNodeOutputMaterial'); out.location = (2600, 0)
    vc = _vcol_raw(nt, attr_name, -1700, 600)
    alpha = None
    if textured and img is not None:
        img.colorspace_settings.name = 'Non-Color'; img.alpha_mode = 'STRAIGHT'
        tx = nt.nodes.new('ShaderNodeTexImage'); tx.image = img; tx.interpolation = 'Closest'; tx.location = (-900, -200)
        m1 = nt.nodes.new('ShaderNodeMix'); m1.data_type = 'RGBA'; m1.blend_type = 'MULTIPLY'; m1.location = (-500, 0)
        m1.inputs['Factor'].default_value = 1.0
        nt.links.new(tx.outputs['Color'], m1.inputs[6]); nt.links.new(vc, m1.inputs[7])
        m2 = nt.nodes.new('ShaderNodeMix'); m2.data_type = 'RGBA'; m2.blend_type = 'MULTIPLY'; m2.location = (-300, 0)
        m2.inputs['Factor'].default_value = 1.0; m2.clamp_result = True
        nt.links.new(m1.outputs[2], m2.inputs[6]); m2.inputs[7].default_value = (2, 2, 2, 1)
        disp = m2.outputs[2]; alpha = tx.outputs['Alpha']
        if decal:
            # two-pass polygon: the base colour shows through transparent texels, semi texels average 50/50
            base = _vcol_raw(nt, 'BAG2_Col1', -1700, -900)
            m3 = nt.nodes.new('ShaderNodeMix'); m3.data_type = 'RGBA'; m3.location = (-150, -300)
            nt.links.new(alpha, m3.inputs['Factor']); nt.links.new(base, m3.inputs[6]); nt.links.new(disp, m3.inputs[7])
            disp = m3.outputs[2]; alpha = None; semi = False
    else:
        disp = vc
    lin = _srgb_to_linear(nt, disp, -100, 0)
    em = nt.nodes.new('ShaderNodeEmission'); em.location = (1800, 100); nt.links.new(lin, em.inputs['Color'])
    if alpha is not None or semi:
        tr = nt.nodes.new('ShaderNodeBsdfTransparent'); tr.location = (1800, -100)
        mix = nt.nodes.new('ShaderNodeMixShader'); mix.location = (2200, 0)
        if alpha is not None: nt.links.new(alpha, mix.inputs['Fac'])
        else: mix.inputs['Fac'].default_value = 0.5
        nt.links.new(tr.outputs[0], mix.inputs[1]); nt.links.new(em.outputs[0], mix.inputs[2])
        nt.links.new(mix.outputs[0], out.inputs['Surface'])
        try: mat.surface_render_method = 'BLENDED' if semi else 'DITHERED'
        except AttributeError: mat.blend_method = 'BLEND' if semi else 'CLIP'
    else:
        nt.links.new(em.outputs[0], out.inputs['Surface'])
    mat.use_backface_culling = False


def main():
    done = 0
    # materials are shared between the parts, so give every part's colour attribute the same name
    for ob in bpy.data.objects:
        if ob.type == 'MESH' and ob.data.color_attributes:
            cas = list(ob.data.color_attributes)
            # first set = vertex colour, second set = base colour of decal (two-pass) polygons
            for k, ca in enumerate(cas[:2]): ca.name = 'BAG2_Col' if k == 0 else 'BAG2_Col1'
    for ob in bpy.data.objects:
        if ob.type != 'MESH' or not ob.data.color_attributes: continue
        ca = ob.data.color_attributes['BAG2_Col']
        for slot in ob.material_slots:
            m = slot.material
            if m is None or m.get('bag2_done'): continue
            if not (m.name.startswith(('tex_', 'decal_', 'col'))): continue
            setup_material(m, ca.name); m['bag2_done'] = 1; done += 1
    print('BAG2: materials set up:', done)


if __name__ == '__main__':
    main()
