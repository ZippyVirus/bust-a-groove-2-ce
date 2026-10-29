# BAG2 CE character-model constraints: technical evidence

2026-10-28. Investigation only: no original assets, ROM, candidate, memory card, Studio bytes or exported edits changed. New files are this report, the modeler specification and reproducible research outputs. Ghidra was used read-only, apart from selecting Main Executable in the existing Studio window.

## Conclusion and evidence levels

The native engine has an eight-bit vertex address per mesh and fixed character working-memory allocations in the original layout. It has no demonstrated single whole-character polygon ceiling. The existing importer implements a narrower costume-replacement workflow, not a general model/rig/animation importer. Most important practical restrictions are target-specific memory, unchanged rig/overlay contracts, fixed texture layouts, incomplete packet-size coverage, and the current Studio profile guard.

“Measured” below means recomputed from local original bytes in this investigation. “Code-confirmed” means supported by the cited instructions/source. “Prior runtime measurement” means a measurement recorded by the existing project, not repeated here. Recommendations are intentionally distinct from those facts. A test build or runtime capacity stress test was not performed.

## Inputs and reproducibility

- `extracted/USA/BUST2.BIN`: 80,300,032 bytes; SHA256 `e2d32cf59ea7b911d18ec945000f58378b01852ba89b90745dab34aeb1be0cf5`.
- `extracted/USA/SLUS_011.59`: SHA256 `9b30dfd0b3a9c1caf30397d83ea718b2638931004dd12c1518aeaea68a5d22ab`.
- `BAG2_decoded/BAG2_archive/characters/`: all 18 ZIPs CRC-checked. All 68 archived glTF model joint/triangle counts match native data; all 364 archived character PNGs match the native TIM palette decode pixel for pixel. This checks counts and images, not every archived position, animation or Collada field.
- `BAG2_ghidra/BAG2CE_Studio.gpr`, `/CE Workspace/Main Executable`: selected and identity checked. Read-only decompiler snapshots are in `code/`. These represent Studio analysis and may include CE byte edits. Original instruction references are independently available in `notes/context_packs/<ADDRESS>.md`, generated from the retail executable. They were used where Studio has no recognized function, including `8002FF80`.
- Original character names are resolved through the executable table at `0x80056850` and the project roster order (`tools/ce_ghidra.py:162`). Archive folders still use numeric names for some characters.

Run from the project root:

```powershell
python notes/model_limits_20261028/audit.py
python notes/model_limits_20261028/probe_importer.py
python -m unittest discover -s tools -p test_bag2_model_edit.py
```

`audit.py` writes only beside itself. Outputs: `characters.csv` (72 player/costume entries), `meshes.csv` (every type-1/2 mesh in their dancer `/0` blocks, with file offsets), `textures.csv` (every importer-mapped texture slot and TIM offset), `rigs.json` (every node link and recovered slot/track map), `extra_meshes.csv` (separate character companion/prop meshes), `all_model_blocks.csv` (219 model blocks), `archives.json`, `archive_checks.json`, and `summary.json`. All 219 models parsed to their exact ends; all 193,085 primitive records had valid local vertex references. This audit did not rerun full normal-index or animation-stream validation.

## Measured geometry

These counts include all stored type-1 geometry in each dancer block, including hidden/unused hand and prop alternatives. They exclude type-3/4 secondary lists and separate `/2`, `/3` companions. “P” is native triangles plus quads; “T” is triangles after splitting each quad into two. Decals count as one native polygon here although they generate two GPU polygons. Vertices are stored local vertices summed across meshes, before borrowed seam slots. These are not Blender corner counts or the count visible on a particular frame.

| Character | Main entry | Main V / P / T | Alt entry | Alt V / P / T | Nodes main / alt |
|---|---:|---:|---:|---:|---:|
| Bi-O |123|1087 / 1663 / 2174|195|1087 / 1663 / 2174|42 / 42|
| Capoeira |125|493 / 852 / 998|197|493 / 852 / 998|37 / 37|
| Comet |127|1126 / 1663 / 2184|199|1106 / 1757 / 2246|41 / 45|
| Heat |129|906 / 1371 / 1820|201|911 / 1397 / 1826|38 / 37|
| Hiro |131|1068 / 1663 / 2156|203|1143 / 1880 / 2314|40 / 40|
| Kelly |133|1021 / 1616 / 2056|205|1010 / 1582 / 2034|49 / 45|
| Kitty-N |135|889 / 1438 / 1794|207|889 / 1438 / 1794|47 / 47|
| Pander |137|645 / 1065 / 1290|209|659 / 1080 / 1318|34 / 34|
| Robo-Z Gold |139|1191 / 1648 / 2318|211|1191 / 1648 / 2318|40 / 40|
| Shorty |141|763 / 1242 / 1522|213|776 / 1287 / 1540|38 / 39|
| Strike |143|1086 / 1583 / 2132|215|1021 / 1481 / 2014|44 / 42|
| Tsutomu |145|979 / 1494 / 1958|217|979 / 1494 / 1958|43 / 43|
| Chichi and Sally |147|340 / 430 / 666|219|340 / 430 / 666|22 / 22|
| Columbo |149|173 / 271 / 342|221|173 / 271 / 342|26 / 26|
| Hustle Kong |151|785 / 1377 / 1582|223|785 / 1377 / 1582|37 / 37|
| McLoad |153|671 / 1146 / 1330|225|671 / 1146 / 1330|44 / 44|
| Michael Doi |155|803 / 1313 / 1618|227|803 / 1313 / 1618|40 / 40|
| Sushi Boy |157|639 / 851 / 1206|229|639 / 851 / 1206|34 / 34|

P2 is the next entry. All pairs have matching geometry counts. Contrary to the blanket statement in `MODEL_FORMAT.md`, complete P1/P2 DFS bytes are not identical for Tsutomu 145/146 and 217/218. The current replacement writer asserts whole-entry equality, so those pairs require explicit investigation before importing.

Largest examples and exact offsets within original `BUST2.BIN`:

- Largest dancer by vertices and triangulated geometry: Robo-Z main `/139/0`, 1,191 vertices, 2,318 T, 70,656 model bytes, at `0x1699020`. This is also the largest dancer model block by bytes. The alternate has the same geometry totals, but different model byte size.
- Largest dancer by native polygons: Hiro alternate `/203/0`, 1,880 P, 2,314 T. These are observed maxima, not an engine cap.
- Largest mesh vertex address range: Bi-O node 27, 231 stored plus 6 seam inputs = 237 slots, largest index 236; 355 P / 466 T. Main mesh record begins at model offset `0xD094`, archive offset `0x11B20B4`; alternate at `0x24888B4`.
- Largest mesh polygon count: Comet alternate node 14, 364 P / 389 T, 191 stored plus 9 seam vertices. Example P2 `/200/0` mesh at `0x26043DC`, model offset `0x5BC4`. P1 `/199/0` has the same counts.
- A single dancer block is not always the complete character. Capoeira also has `/125/2` with another 493 V / 852 P / 998 T, plus `/125/3` with 49 V / 57 P / 94 T. Summing distinct model blocks in a package gives a maximum of 1,276 stored vertices for Bi-O and 2,002 native polygons for Hiro alternate. Those sums still do not establish simultaneous visibility or GPU cost.

`meshes.csv` and `extra_meshes.csv` supply the requested per-mesh counts rather than an ambiguous global triangle budget.

## Geometry hard limits and rendering

**Code-confirmed:** each primitive corner has an unsigned eight-bit local vertex index, hence only 0..255 are addressable. Triangle indices occupy bits 8/16/24 of word 0; quads use all four bytes. See `tools/bag2_primtable.json`, `tools/bag2model.py:parse_mesh1`, renderer `0x80036230` (`code/80036230.c`) and the other renderers through `0x8003804C`.

The draw dispatcher at `0x80029588` transforms vertices into scratchpad starting `0x1F800000`, four bytes of projected XY per vertex. `0x800295BC..800295FC` selects a separate depth buffer for meshes above 128 vertices; **128 is a buffer-path threshold, not the mesh limit**. `0x80035F60` writes the projected records. Copy-out/in at `0x80029628..8002973C` supplies seam vertices in the same index space. The importer enforces owned + borrowed <=256 at `tools/bag2_model_edit.py:820`. No 257th addressable vertex can be represented by these primitives without a format/renderer change or mesh split.

Coordinates and normals use signed 16-bit triples with a pad halfword (8 bytes). The file range is -32768..32767; the importer rejects absolute coordinate values above 32767, including -32768. Rotation uses 4096 units per revolution and scale 4096 = unity. Export scale and Y-up convention are tool conventions, not a new engine metric. Imported geometry is converted back to integer local coordinates.

Primitive counts are signed 16-bit per each of 32 lists (`mesh+0xAC..0xEB`); a positive list cannot encode more than 32,767 records. This is a representational ceiling, grossly above any verified useful memory/performance budget. No safe whole-character face count, normal count or frame-time ceiling was established. Normals have model-wide 16-bit record references; actual working-space allocation also matters. Do not use that field width as a 65,536-normal allowance.

Copy-out's local index is eight-bit and its shared slot occupies the high 16 bits. Copy-in uses 16-bit shared slot and local destination fields, but primitive access still uses eight bits. Shared slots are addresses in allocated tables, not independently owned skin weights. The importer's `MAX_SLOT=5398` is a conservative project choice based on Bi-O, not an engine-wide seam count limit. It must preserve writer-before-reader order.

## Texture layout, colours and transparency

Measured all 72 costume/player packages using the existing slot-selection rule: TIM children in entry `model-36`, omitting the UI TIM positioned at `(960,200)`. There are 2-3 such slots per package, all 4-bit indexed with 16-entry-wide CLUT rows. Some slots serve separate props/effects; these are not all free body atlases. The dancer records collectively reference slots 0, 1 and 2. TIM dimensions are 256x256, 256x128, 132x56 or 128x96; CLUT row counts range 1..16. Full per-target dimensions and byte offsets are in `textures.csv`.

Example Bi-O alternate texture entry 159 child 2 / slot 0: TIM at `0x1CF4A78`, 256x256, 13 palettes, 33,216 bytes = 32,768 index bytes + 416 palette bytes + 32 header bytes. Child 3 / slot 1 is another 256x256 TIM with two palette rows, 32,864 bytes. Do not offer that second page to a modeler without preserving the separate model's use of it.

The engine uses a per-character texture-descriptor list. The table at retail `0x800548CC` holds pointers for two players x19 identities; each **pointed-to slot descriptor**, not each pointer entry, is 0x30 bytes. Descriptor +0x0E/+0x0F stores UV offsets, +0x14 CLUT, +0x16 tpage. `0x8002FF80` parses TIM headers, optionally BPE-decompresses when descriptor +4 is 1, overrides upload coordinates, calls LoadImage/GetClut and computes tpage. Thus stored TIM coordinates alone do not establish safe VRAM placement. `0x8003235C` selects the character list.

Packet builder `0x8001FF34` takes a five-bit slot from the primitive flags, looks up `slot*0x30`, adds byte UV offsets, adds `palette_row<<6` to CLUT, and stores the packet's tpage. UVs and palette row are bytes. Thirty-two slots and 256 row values are field encodings, **not proof that that many descriptors/palettes are allocated**. A larger texture or new slot requires loader/VRAM allocation changes; merely editing a header is unsafe. The native GPU's page address window is 256x256 texels. Existing character 4-bit pages need 32 KiB of pixel VRAM when full-size, plus palettes; VRAM is shared with the other dancer, stage and UI.

Palette words store 5 bits each R/G/B and a bit-15 STP flag. `0x0000` skips drawing. Other palette indices can hold that value, so “index zero is transparent” is not a general native rule. A semitransparent textured polygon blends only STP-marked texels; the others remain opaque. The GPU offers four blend modes; project research observed the model flag's semi value 1, mapped by the builder to ABR 0 (half foreground plus half background). This investigation did not stress-test additional modes. Hardware details are supported by the reverse-engineered [PSX-SPX GPU specification](https://psx-spx.consoledev.net/graphicsprocessingunitgpu/); BAG2-specific mappings come from the code above.

Two-pass types 8/9/12-15/28/29 draw a coloured base then a textured layer. Transparent texels reveal the base rather than a hole. Lit/unlit, flat/Gouraud, triangle/quad and semitransparent cases have distinct record and packet costs. Vertex-colour modulation for textured polygons has neutral value 128. There is no supported import of PBR roughness/metalness, normal maps, multiple UV sets or arbitrary Blender shader graphs.

Importer-specific limits (`bag2_model_edit.py:515`, `:1003`, `:1015`, `:1118`): editable images must be 256x256, even when backing TIMs are smaller. The write preserves original TIM dimensions and CLUT allocation, uses only four-bit TIMs, quantizes RGB to five bits, maps alpha <64 to transparent and, for `_semi`, alpha 64..191 to STP. Palette views share ONE index image, so 16 colours in each view may still be mutually incompatible where multiple palettes cover the same texels. Nearest-colour substitutions are reported. UV input maps to `round(uv*256-0.5)` then clamps to 0..255; tiling is not retained. `bag2_modeler_textures.py` can present cropped images, but the restore step and mapping are required before native import.

## Rig and animation compatibility

Every measured `/0` dancer has three roots. There are 22-49 total nodes and 15-33 nodes in the first two root traversals. Root 1 is the body/default hands; root 2 includes alternate hands/props; root 3 contains type-4 secondary geometry, historically interpreted as shadow data but its complete purpose is not established here. `rigs.json` gives every exact hierarchy. The general loader `0x80022170` reads a 32-bit count and allocates/converts links with 0xB0-byte runtime nodes. It does not impose a “30 nodes total” check.

**Thirty is a confirmed animation mapping/application count.** Character initialization fills `char+0x7CC..+0x7E9` with 0xFF (`0x80030BF8..80030C10`), then a per-character overlay supplies the map. Animation application `0x800129DC..80012ADC` processes exactly 30 slots. The measured 33-node first-two-root case demonstrates why node total and animated slots must be separated. Original clips have at most 19 listed rotation tracks; 19 is an observed maximum, not a proved engine ceiling. Larger arbitrary rigs have not been made safe by this analysis.

The exporter's rigid joint binding reproduces native per-node transforms and seam copying. There is no native floating skin-weight array in this format. Per-character overlay setup/event handlers relink hands and props by numeric node index and copy rest transforms. Character selection, costume variant maps and events therefore form part of the rig contract. Five costume families have different native layout maps. Skeleton changes require consistent changes to those handlers, mappings, rest transforms, shadow data and animation data, not just renaming a bone in Blender.

Native animations are custom clip lists, not glTF: `{u32 byte_size, clip_bytes}` repeated with zero terminator. Header has u16 frame count, byte step and track count, then track IDs. Streams store initial s16 values and compact deltas: root s8 or escape+big-endian s16, rotations biased byte or escaped signed 12-bit. Measured dancer lists contain 101-118 entries, including empty stubs, with step values 2/3/4. Code: `0x800123E8`, `0x800124E4`, `0x800126B8`, `0x800129DC`; decoder `tools/bag2anim.py`, maps `tools/bag2ovlmap.py`, events `tools/bag2events.py`, hand table `tools/bag2_handtable.json`.

GLB costume export/import does not import animation edits or rebuild the skeleton. It preserves native non-model children. Archived exports have animations but assume 30 fps and do not reproduce all clip blending. Actual animation clock rate is still unknown in the existing format research; do not use exported fps as confirmed engine timing. No supported FBX/custom-rig retargeter or custom-animation encoder was established.

## Native format, compression and memory

Models are custom BAG2 node/mesh records, not Sony TMD/HMD and not encrypted. A top-level `DF2_` archive has u32 count then `{u32 offset,size}` rows at `8+8*entry`; character entries are `DFS_` containers with the same table layout and relative offsets. `/0` is dancer model, `/1` clip list, later children optional models. Model header is u32 node count then four signed link indices per node; -1 means absent. Node type 0 has no mesh, 1 full mesh, 2 references another node's mesh, 3/4 compact secondary lists. Each node ends with a 40-byte rest transform. Type-1 header is 0x120 bytes, then vertices, normal groups, seam tables and 32 primitive lists. Counts/offsets are documented in `docs/MODEL_FORMAT.md` and read by `tools/bag2model.py`.

These original character model containers and TIMs are stored directly, without a BPE wrapper. Animation streams use their native delta encoding. BPE exists elsewhere in BUST2.BIN and the texture loader can support it conditionally; compression is not how the current importer obtains additional runtime space. ZIP/PNG/GLB are archive/editing representations, not disc-native model formats.

Dancer blocks range 14,876-70,656 bytes; complete model+animation DFS entries range 299,756-358,316 bytes. Animation children alone range 219,032-322,104. Largest DFS is Sushi Boy alternate `/229`, at `0x2F15800`; it is not the largest geometry model. Texture/overlay packages are separate from these entry sizes. `characters.csv` preserves every individual size and offset.

The existing importer uses original-layout P1 slot `0x800DDF98..0x80155234` (488,092 bytes), P2 `0x80155234..0x801CC510` (488,156 bytes). P1/P2 scene-load assignments are recorded in `MODEL_EDITING.md`; `0x80032AC0` aligns the entry end and calls `0x80030A4C`. The latter allocates a character structure (nodes start at aligned struct+0x172B), N*0xB0 runtime nodes, clip tables, both packet buffers and optional extra objects. Consequently model-file bytes alone are insufficient.

Prior runtime measurements in `bag2_model_edit.py:RUNTIME`:

| P1 entry | DFS bytes | Additional runtime bytes | Total | Spare in 488,092 |
|---:|---:|---:|---:|---:|
|123 / 195 Bi-O|300384|187036|487420|672|
|129 Heat main|340816|146364|487180|912|
|125 Capoeira main|329372|158720|488092|0|
|127 Comet main|321272|151252|472524|15568|
|131 Hiro main|305376|139788|445164|42928|

Only the input sizes/arithmetic were rechecked here. The runtime constants are prior measurements, not newly measured live CE reservations. The current relayout moves lower BSS addresses and does not by itself grant a larger character slot. A new rig, changed companion usage or different loader configuration invalidates blindly reusing the constants.

For a costume with unchanged node/clip/extra structure, importer budget is `align4(new_DFS_size) + RUNTIME[target] - 2*old_mesh_packet_bytes + 2*new_mesh_packet_bytes`, tested against BOTH slots. Bi-O has 69,484 packet bytes per frame buffer. Measured packet costs for types 0..9 are respectively 20,24,32,40,40,52,28,36,64,88 bytes per polygon PER buffer. Adding normals, vertices and seam records also grows the model file. A new lit textured quad is roughly 128 bytes including its native record, normals and two packets before extra vertices/seams; this is an estimate, not an invariant. Rendering/performance can become unacceptable before memory is exhausted.

## Current importer/build restrictions and tests

Fresh non-destructive probes are recorded verbatim in `importer_probe.json`:

- No-op standalone export/import passed for 123, 195 and 129, byte-identical DFS and no texture changes. These are the only three entries with both a runtime constant and compatible existing packet types in the six-entry map.
- Capoeira 125 fails on primitive type 12; Comet 127 and Hiro 131 fail on type 10. `mesh_packets()` only knows types 0..9, despite the presence of runtime constants. A constant alone does not establish importer support. The other entries lack runtime constants; Heat alternate 201 is not covered by Heat main 129's constant.
- Existing unit suite: **6 tests passed**. This includes all 72 dancer block serializer identities, Bi-O no-op, geometry edit, palette behaviour and budget rejection. ResourceWarning messages about existing unclosed file handles were emitted; there were no test failures. These are offline tests, not in-game validation.
- `tools/ce_ghidra.py:401 validate_profile()` rejects ANY non-empty costume list when exported edits are present. The actual current `patches/ghidra/edits.json` is non-empty and uses community. A direct call with `['community']` and a sample costume spec reproduced rejection before any build. Therefore the old `MODEL_EDITING.md` build command is blocked in today's Studio workspace. Do not erase edits, bypass the guard or weaken baseline invariants. Integrating asset overrides requires developer work preserving the existing guarded workflow.

Other source restrictions: GLB only; skin and JOINTS_0/WEIGHTS_0 required; strongest weight selected with warning if blended; new faces only on existing type-1 mesh nodes; triangle input mode; normals/colours/UVs reduced to native representations; new triangles/quads use lit GT3/GT4 or G3/G4. New decal faces lose the separate base layer; new semitransparent untextured cases are not established safe. Existing geometry records are preserved where matching succeeds. Skeleton transform preservation is a workflow requirement, not a comprehensive independent armature-equivalence validator in `read_edit()`.

`write_bin()` appends rebuilt DFS at a sector boundary and redirects the P1/P2 TOC rows to it; TIMs must fit their existing byte lengths and matching palette/index data in both texture copies. DFS children align to four bytes. It changes `/0`, preserving animation/extras children. This means duplicate-character edits affect both player sides and cannot assume P2 layout equality without checking. Main/alternate costumes remain separate targets.

Future work must use `python tools/ce_build.py build`, the one candidate output, guarded Studio integration, and the mandatory compatibility gate when applicable. Costume receipt publication is also blocked by current publication policy. No build or emulator test was needed for this read-only investigation. Any actual import needs cold-boot native DuckStation tests for campaign loading, Debug Stage Select, VS as applicable, both sides/costumes, hands/props, attacks, long moves, transitions and both dancers' anchors, per project instructions.

## Safe specification and remaining unknowns

The modeler-facing deliverable is `docs/CHARACTER_MODELER_SPEC.md`. A safe initial budget means preserving or reducing the chosen target's proven footprint and retaining its rig, pages and primitive/material mix, followed by a check. Neither 1,191 vertices nor 1,880 polygons nor 2,318 triangles is a universal allowance. Companion geometry and invisible variants must be budgeted too.

Unresolved: a general safe memory estimator for all characters/modes; complete packet-type support; safe additional rig/track capacity beyond current mappings; actual animation clock; full secondary type-3/4 semantics; untextured semitransparency behaviour for new geometry; arbitrary new texture/CLUT allocation in crowded VRAM; a performance ceiling independent of stage, overdraw and effects; current Studio integration of costume overrides. Addressing these requires code changes or controlled runtime measurement. Successful serialization or compilation would not resolve them.
