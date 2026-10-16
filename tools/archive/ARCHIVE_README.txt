Bust a Groove 2 (USA, SLUS-01159) - archive-grade model export
==================================================================
Made by the Bust a Groove 2 CE project with tools/bag2archive.py, read straight from BUST2.BIN.
The format was worked out from the game's own loader, renderer and animation code; nothing is hand-edited.

FILES (per model, e.g. bag2_129_0 = archive entry 129, block 0)
  bag2_NNN_K.dae     Collada 1.4.1: skeleton, skinned mesh, two vertex colour sets, materials, textures by file name
  bag2_NNN_K.gltf    glTF 2.0 (+ .bin): the same mesh and skeleton, plus every dance clip and the hand swaps
  textures/*.png     one PNG per texture + palette row, at the texture's real size (never resized or repainted)
  blender_bag2_materials.py   optional: rebuilds the materials in Blender so the colours match the game exactly
  Entry numbers: 123-157 = main costumes, 195-229 = second costumes, _0 = the dancer, _2/_3 = props stored with it.

WHAT IS EXACT (checked; see VERIFICATION)
  - Vertex positions, triangles, UVs: the game's numbers. UV = texture byte / texture width or height.
    Scale: game units / 25000 (a dancer is about 1.9 m). Y up, facing +Z.
  - Textures: every pixel is the game's 15-bit colour expanded to 8 bits by bit replication.
    Colour 0x0000 = transparent (the PS1 never draws it).
  - Skeleton: one joint per game node, rest pose from the node's transform. Each vertex is bound 100 % to one joint.
    Vertices shared across a joint (seams) are bound to the joint that owns them, as the game stitches them.
  - Vertex colours: never clamped. .dae stores byte/255 (a display value). .gltf stores the same display value
    converted to linear, as glTF requires; an 8-bit sRGB round trip gives the game byte back exactly.

HOW THE GAME COLOURS A POLYGON (needed to reproduce it)
  untextured:        colour = vertex colour
  textured:          colour = clamp(texel x vertex colour / 128)   (128 = texture unchanged, up to 2x brighter)
  decal_* materials: the game draws a coloured base polygon, then the textured one on top. Here they are ONE
                     polygon: COLOR set 0 = texture colour, COLOR set 1 = base colour. Where a texel is transparent
                     the base colour shows; a semi-transparent texel averages the two 50/50.
  *_semi materials:  semi-transparent polygons, blend mode 0 (50 % background + 50 % polygon) - read from the
                     game's packet builder. Only texels with the STP bit blend; in the PNG they have alpha 128.
                     col_semi (untextured): blend mode not confirmed, stored as 50 %.
  All maths is on display (gamma-encoded) values, as on the PS1.
  Plain importers multiply texture by vertex colour without the x2, so textured parts look darker, and decal
  polygons show holes where the base colour belongs. Run blender_bag2_materials.py, or build the rule above in
  your own shader.

PARTS
  Dancers are split into named parts that share one skeleton:
    body, hand_left_A/B/C, hand_right_A/B/C   hand variants; the game shows one per wrist (A = default)
    prop_codeNNNN                             a hand holding a prop, shown by event code NNNN
    unused_nodeNN                             in the model but never attached by the game code
  "left"/"right" = the character's own side (facing +Z, left = +X).
  In the .dae every part is visible in its game position (hide the ones you don't want).
  In the .gltf the parts the game is not drawing are scaled to 0, and every clip switches hands at the frames
  the game's clip events say.

ANIMATION (.gltf only)
  clipNNN = position in the game's clip list. 30 frames per second is an assumption (the game's real rate is
  not decoded yet). The game blends between clips; that is not reproduced. Second costumes use the game's second
  node map.

NOT EXACT / NOT INCLUDED
  - Lighting: some vertex colours come from a table tied to the normals; the game may light the dancers at run
    time, so in-game screenshots can differ. The files hold the stored (unlit) colours.
  - The PS1 draws into a 15-bit frame buffer with dithering; these files keep the full 8-bit result.
  - A hidden default hand (A) leaves a few zero-size triangles at the wrist in the .gltf (its seam vertices
    follow the forearm), always inside the visible hand.
  - Node types 3/4 (a simplified shadow body) are not exported.
  - bag2_321_0: texture slot 3 was not found; those polygons have vertex colour only.

VERIFICATION (done before release)
  - All 106 models imported into Blender 4.5 from both .dae and .gltf. Every corner's position, UV and both vertex
    colour sets compared with the exporter's data: 0 differences.
  - All 782 PNGs compared pixel by pixel with the game's texture and palette data: 0 differences.
  - The Blender material script rendered against the colour rule above: within 1/255 (the PS1's own output is
    15-bit, about 8/255 per step).
  - Posed vertices in Blender equal the file's own animation maths (clip074, Heat).
