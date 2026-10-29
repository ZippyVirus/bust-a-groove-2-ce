# BAG2 CE character model specification

Measured 2026-10-28 against USA retail SLUS-01159 and the current CE tools. Full evidence, all character/mesh counts and limitations: [technical report](../notes/model_limits_20261028/REPORT.md).

**Choose the replacement character and costume before final modeling. Use a fresh editable GLB from `tools/bag2_model_edit.py export`, and retain its rig and materials.** The archived DAE/glTF files are accurate references, but are not the supported importer starting files. A completely new rig or new character slot requires programming work.

## Geometry and rig

- **Hard format limit: 256 vertex slots per mesh/body part, including seam vertices borrowed from other parts.** Stay at or below the target part's existing count when possible. UV/normal splits in Blender can inflate its vertex count; the native count after conversion is what matters.
- Triangles and quads. The importer accepts triangulated GLB and attempts to recover suitable quads. Quads usually save memory. Do not assume every pair will recombine.
- Rigid skinning: each vertex has exactly one bone with weight 1.0. No blended weights. Preserve joint seams and alternate hands/props. Do not weld vertices belonging to different bones.
- Keep all existing bones, names, hierarchy, rest transforms and armature transforms. Do not put new geometry on shadow/non-mesh nodes. Hair and clothing can move rigidly with an existing part. Custom deformers, cloth and hair simulation are not imported.
- Local coordinates are signed 16-bit. The importer allows -32,767 through +32,767 on each axis relative to the part's bone, about +/-1.31 exported units. Export scale is 25,000 game units per unit; Y is up.
- Existing dancer blocks contain **173-1,191 stored vertices, 271-1,880 native polygons, or 342-2,318 triangles after splitting quads**. These include hidden hand/prop variants, exclude separate companion blocks, and are observed ranges, not engine-wide caps. Original rigs contain 22-49 total nodes; the ordinary animation application uses 30 mapping slots. Do not interpret either 19 original rotation tracks or 30 mapping slots as a total-bone limit.

## Textures and materials

- Preserve the target's texture slots, palette rows and material names. Editable images are 256x256 RGBA views of the existing pages. The actual TIM backing can be smaller; keep UVs inside its original dimensions. A cropped modeler texture package must be restored with its supplied mapping before checking.
- The original character texture slots measured here are **4-bit indexed, 16 colours per CLUT row**. Several rows can recolour the same index image. They are not independent full-colour textures. Painting overlapping areas differently in different palette views may be impossible to reproduce exactly.
- Native backing sizes measured: 256x256, 256x128, 132x56 and 128x96. Each page has 1-16 palette rows in the measured packages. Keep the chosen target's sizes and row count. No arbitrary new atlas, extra page, 8-bit upgrade or larger image through the current importer.
- UVs resolve to integer texels, 0-255 per axis. Avoid tiling and out-of-range UVs; the importer clamps them. Use the existing `tex_sS_pR`, `dtex_sS_pR`, `col` materials and existing `_semi` variants.
- No PBR maps, normal maps or arbitrary shader graph. Vertex colours and native lighting are used. `dtex` is a texture layer over a coloured polygon; newly created decal faces currently become single-pass textured faces.
- Transparency is palette colour `0x0000`, not necessarily palette index 0. Semitransparency needs the polygon flag plus the palette STP bit. Original textured blending measured in project research is 50/50. Arbitrary smooth alpha is unavailable. New semitransparent work needs separate validation.

## Safe budget and delivery

**The safe budget is the chosen target's verified combined memory footprint, not a universal polygon number.** Preserve or reduce its mesh/vertex/normal/face counts and material mix initially. Even reducing face count is not a guarantee if quads become triangles or cheaper primitives become decals. Bi-O has only 672 bytes spare in P1's current importer budget; Heat main has 912. A blank cheque of “2,000 triangles” would be misleading.

Deliver the editable GLB with embedded images, unchanged rig, rigid weights and target materials. Leave animations untouched; this importer preserves the native animations and ignores GLB animation edits. Check early with:

```powershell
python tools/bag2_model_edit.py check 195 path/to/edited.glb
```

Use the actual target entry number. Standalone no-op checks passed for Bi-O entries 123/195 and Heat main 129. The current importer fails even unchanged Capoeira, Comet and Hiro main because packet-size coverage is incomplete. Other costumes need measured runtime budgets.

**Current CE integration blocker:** exported Studio edits make the build-profile guard reject `--costume`, even with `--experiment community`. The historical build command in `MODEL_EDITING.md` is therefore not presently usable in this workspace. Preserve Studio edits; a developer must integrate the asset replacement with the guarded build workflow. A passing standalone check is not a tested CE import. No new model was built or tested in-game for this investigation.
