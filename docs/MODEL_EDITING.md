# Editing a character costume in Blender (BAG2 CE)

Tool: `tools/bag2_model_edit.py`. Format background: `MODEL_FORMAT.md`. First target: **Bi-O's second costume**
(model entry 195, its P2 copy 196, textures 159/160). Tested with **Blender 5.2.2 LTS**.

## Workflow

1. Export the costume (this is the only valid starting file):
   ```
   python tools/bag2_model_edit.py export 195 BAG2_build/model_edit/bio_alt_costume_195.glb
   ```
2. The modeller opens it in Blender (File > Import > glTF 2.0), joins the faces (Edit Mode, select all,
   Mesh > Clean Up > Merge by Distance, default distance), edits, and exports it back as a `.glb` (see "Exporting
   from Blender").
   glTF stores a separate vertex wherever UV, normal or material change, so after import many faces are loose along
   UV seams. Merging is safe when no two bones have vertices in the same place; `export` checks this and says so
   (true for Bi-O: 3138 -> 1087 vertices, the game's own count). If it warns, merge per bone instead
   (`tools/blender/bag2_merge_by_bone.py`). Blender's import option "Merge Vertices" is also safe but only joins
   part of the seams (1512 vertices on Bi-O).
3. Check it. This writes nothing; it reports what changed and the memory budget, or why it was refused:
   ```
   python tools/bag2_model_edit.py check 195 path/to/edited.glb
   ```
4. Build a test disc with the edit (it goes on top of any experiment, e.g. Frida):
   ```
   python tools/ce_build.py build --experiment community --costume "195=path/to/edited.glb"
   ```
   In character select, **Circle** picks the second costume. A candidate with a costume edit cannot be published
   yet (`ce_build.py publish` refuses it, like experiments).

## Rules for the modeller

**Skeleton: leave the armature exactly as it is.**
- Do not add, delete, rename or re-parent bones, move them, or change the rest pose. Do not apply transforms to the
  armature. The bones are named `nodeNN_mesh` (body parts), `nodeNN_shadow` (the shadow, never put geometry on these).
- Bi-O's head is `node14_mesh`. An afro, hat or hair must be weighted to it; there are no new bones and no hair
  physics, so it moves rigidly with the head.
- Animations are not exported or imported. Edits to them are ignored.

**Skinning: rigid only.**
- Every vertex has weight 1.0 on exactly one bone (one vertex group). Blended weights are not possible in the game;
  the import uses the strongest bone and warns.
- At the joints (neck, shoulders, wrists, waist) a face may use vertices of two neighbouring bones: that is how the
  game stitches body parts. Keep those seam vertices where they are and welded; never weld a vertex of one bone to
  a vertex of another.

**Per body part.**
- At most **256 vertices per bone**, counting the seam vertices it borrows from its neighbours. Bi-O's head has 151
  today; the hand prop `node27_mesh` has 231.
- Triangles and quads only. Quads are cheaper in the game: the import pairs two triangles back into one quad when
  they share an edge, have the same material and lie in about one plane.
- Keep geometry within about **1.3 Blender units of its bone** (16-bit game coordinates; 1 unit = 25,000).

**Memory budget (the hardest limit).**
- Each player has a fixed memory slot for the model, its animations and its draw buffers. Bi-O's second costume
  leaves only **672 bytes** free (P1).
- A new textured quad costs about 128 bytes, a textured triangle about 100, an untextured quad about 84. In practice
  **every face added must be paid for by deleting faces elsewhere.** Moving or reshaping existing faces is free.
- `check` prints the exact figure and refuses a model that does not fit.

**Materials and textures.**
- Keep the exported materials and their names; give new faces one of them. Bi-O's second costume uses:
  - `tex_s0_p0` .. `tex_s0_p12`: texture page 0 with palette 0-12 (one 16-colour palette per material);
  - `dtex_s0_p9`: a decal (texture over a base colour; transparent pixels show the colour);
  - `col`: untextured, coloured by vertex colour.
  New faces with a `dtex_` material are drawn as plain textured faces.
- The page is **256 x 256**, 4-bit: one index (0-15) per pixel, and each palette (CLUT) gives those 16 indices
  its own colours. All `tex_s0_pN` images are that one page shown through palette N.
- **Edit the image of the palette you are working on and leave the others alone.** The import only looks at the
  pixels each palette's faces actually show: pixels nobody shows are ignored, pixels you did not change keep their
  index and colour in every palette, and changed pixels get an index that is free (or already the right colour) in
  every palette showing them. Each palette can show **at most 16 colours**; beyond that the import uses the nearest
  existing colour and warns with the number of pixels.
- On Bi-O no pixel is shown by two palettes, so each palette's area can be repainted independently. If two
  palettes did share pixels, those pixels would have to keep matching index positions in both.
- No new images, no resizing, no UVs outside 0-1, no tiling. Pixels are opaque or fully transparent (alpha below
  25% = transparent).
- Vertex colours: on `col` faces they are the face colour; on textured faces they tint the texture (white = none).

**Normals and shading.**
- The game lights every vertex with its normal. The export carries the game's own normals, and faces point
  outward, so the model shades in Blender as it does in the game. New parts may use Blender's normals (smooth,
  flat, Recalculate Outside, Shade Auto Smooth): they are converted the same way. Keep faces pointing outward
  (Overlays > Face Orientation: blue outside).
- Faces that are not changed keep the game's normals even if the normals were recalculated in Blender; moved and
  new faces take the normals from Blender.

**Not covered.** The shadow (`nodeNN_shadow`) keeps the original shape; the select-screen and VS portraits are 2D
art; the main costume (entry 123) is separate.

**Exporting from Blender.** File > Export > glTF 2.0, Format **glTF Binary (.glb)**. Include: selected or all
objects, UVs, normals, vertex colours, materials; Data > Armature, Skinning on; Mesh > Apply Modifiers on; images
embedded (PNG / Automatic). Animation export can be off.

## How the import works
- Winding: the game's corner order is clockwise seen from outside (its normals point outward, against the
  counter-clockwise glTF front: 1633 of Bi-O's 1663 faces). The export reverses every triangle and the import reverses
  it back, so Blender shows faces and normals outward and Blender-made normals mean the same as the game's. (The
  viewer export `bag2gltf.py` still writes game order, so its faces appear inside out; noticed by the modeller.)
- Every imported face is matched to an original polygon by material and the (position, UV) of its corners. Exact
  matches are unchanged; faces whose corners kept their UVs but moved keep the original primitive type and colours
  (normals are taken from the edit). Parts with no change are copied byte for byte.
- A changed part is rebuilt: own vertices, then seam vertices (copy-in) from parts drawn earlier, which get a
  copy-out entry if they did not have one (slots up to 5398, Bi-O's own range). A new face belongs to the part drawn
  last among its vertices' bones. New faces: GT3/GT4 (textured) or G3/G4 (`col`), lit; triangles are paired into
  quads (normals within about 14 degrees). Normal groups are rebuilt per (colour, normal); the model-wide normal
  indices of every later part are shifted to match. The bounding box of a rebuilt part is the axis-aligned box of its
  own and seam vertices.
- Textures: only pages whose images changed are re-encoded (`assign_indices`). For every pixel a face shows, the
  wanted colour per palette comes from that palette's image. Pixels showing what they show today keep their index;
  the others take an index whose entries are either already their colours or unused by those palettes (their old
  index first), and those palette entries are set. Without such an index the nearest is used and counted. Pixels no
  face shows keep their index. (A first version clustered with k-means and scrambled unedited palettes while
  reporting no error; found 2026-10-18 by checking every palette pixel by pixel.)
- Output: the new model entry is appended to BUST2.BIN and both players' TOC rows (195, 196) point at it; the
  texture pages are rewritten in place in 159 and 160 (P2's entry has no 64x56 TIM, so slots are found per entry).

## Memory budget (measured)
- P1 loads its model entry at `0x800DDF98` (`0x80032AC0`); `0x80030A4C` puts the character struct, nodes, clip tables
  and packets right after it and returns their size. P2's entry loads at the fixed `0x80155234` (overlay #4), so P1's
  slot is 488,092 bytes; P2's ends at the character overlays `0x801CC510` (488,156).
- The retail models fill it: run-time data ends at `0x80154F94` for Bi-O (672 bytes spare), `0x80154EA4` for Heat and
  exactly `0x80155234` for Capoeira.
- GPU packet bytes per primitive (per frame buffer, double-buffered), solved with zero residual from the sizes the
  game stores in each run-time node (+0xA4): F3 20, F4 24, FT3 32, FT4 40, GT3 40, GT4 52, G3 28, G4 36, G3+GT3 64,
  G4+GT4 88. Budget = aligned entry + measured run-time - 2 x retail packets + 2 x new packets (`RUNTIME` in the tool;
  measure an entry before editing another character).

## Validation (2026-10-18)
- Serialiser: all 72 costume model blocks re-serialise byte for byte (`test_bag2_model_edit.py`).
- Export -> import with no edit, directly and through Blender 5.2.2 (headless import + default .glb export): all
  1663 polygons matched, no part rebuilt, textures pixel-identical.
- Simulated edit in Blender 5.2.2 (script): upper head pushed out 35% (99 vertices), a 4-triangle spike on the head,
  a quarter of the texture page tinted. Import: 58 polygons moved, 4 new triangles, node 14 rebuilt, page 0
  re-encoded, 528 bytes spare. In DuckStation (cold boot, `--experiment community --costume`):
  - P1 Bi-O second costume vs Hiro: run-time measured 187,356 bytes, exactly the predicted value; data ends at
    `0x80155024` (528 bytes spare, as reported). The dome and spike render and animate.
  - Mirror match (P1 Bi-O main vs CPU Bi-O second costume): P2 copy (196/160) renders with the edit.
- After the winding fix: Blender 5.2.2 shows all 294 head faces with the imported normals agreeing with the face
  orientation (274 facing away from the head centre; the rest are concave spots). Round trip still a no-op; the
  edited head renders lit in game.
- Merge by Distance on the whole mesh (Blender 5.2.2, default 0.0001): 3138 -> 1087 vertices, every vertex in one
  bone, still a no-op import. Merge script: 3138 -> 1087 vertices (= the game's vertex count), all 2174 faces keep material,
  UVs and bone; normals within 1e-4; merged file still a no-op import.
- Palette edits (palette 1, all 12,873 shown pixels repainted): with 3 or 8 new colours every palette is exact;
  with 20, 752 pixels of palette 1 get the nearest colour (reported) and the other palettes stay exact.
- Tests: `python -m unittest discover -s tools -p test_bag2_model_edit.py` (serialiser, no-op round trip, scripted
  head dome, palette edit exact / over 16, budget refusal).

Not yet covered: semi-transparent materials and node types 3 (none on Bi-O), editing the shadow, other characters
(add their measured run-time to `RUNTIME`), costumes whose P1/P2 texture pages differ.
