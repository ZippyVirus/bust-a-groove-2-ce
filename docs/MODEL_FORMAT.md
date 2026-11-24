# MODEL_FORMAT.md: Bust a Groove 2 3D model format

Status tags as in RESEARCH.md. All addresses are USA `SLUS_011.59`. Tools: `tools\bag2model.py` (parser),
`tools\bag2gltf.py` (exporter), `tools\bag2_primtable.json` (per-type record layouts), `tools\derive\` (how
the table was produced from the code).

## Summary
- The models are **not encrypted**. No block in BUST2.BIN has the ~8.0 bits/byte entropy of encrypted data
  (max 7.36). They are a custom format (not Sony TMD) inside `DFS_` sub-archives. **Confirmed**
- 219 model blocks in USA BUST2.BIN parse to their exact last byte; all 193,085 primitives validate. **Confirmed**
- Layout taken from the game's own code, not guessed: loader `0x80022170`/`0x80022290`, mesh fixup
  `0x80021E24`, packet builder `0x8001FF34`, draw dispatcher `0x80029588`, 32 renderers `0x80036230`-`0x8003804C`.

## Where the models are (USA BUST2.BIN top-level entries)
| Entries | Content | Textures |
|---|---|---|
| 123-158 | characters, main costume. Even/odd pairs are byte-identical copies. Known (user): 123 = Bi-O (/2 = his head), 125 = Capoeira (/0 and /2 = the two; /3 = spaceship), 127 = Comet, 129 = Heat | entry - 36 (87-122): DBI_ overlay + TIMs |
| 195-230 | characters, second costume | entry - 36 (159-194) |
| 231-245 | stages: DBI_, SEDT, TIMs, model, animation in one DFS | TIMs in the same entry, in order |
| 253-486 | cut ending show: host + per-character props; also copies of character meshes | nearest preceding entry with a DBI_ + TIMs (heuristic) |

Inside a character entry: `/0` = dancer model, `/1` = animation clip list (see Animation below),
`/2`, `/3` = small extra models (props/effects).

## Model block
```
u32 N                                node count
N x { s32 parent, next_sibling, first_child, next_root }    -1 = none   (runtime node +0x90/+0x94/+0x98/+0x9C)
node records, in load order: node, then its next_sibling subtree, then its first_child subtree;
roots chained through next_root (a character has 2-3 roots: body, props, type-4 meshes)
```
Node record = `u32 type`, type-specific data, then **40-byte transform** (copied to node +0x00):
```
s16 rot[3], pad      4096 = 360 degrees; R = Rz*Ry*Rx (X first)   Confirmed (0x8001EEF8)
s32 scale[3], pad    4096 = 1.0; pose scales child offsets; render also scales mesh columns by accumulated own scale
s32 trans[3], pad    game units; Y up (root ~26401 = hip height, feet ~0); multiplied by the accumulated parent scale
```
Node types (jump table `0x80010380`): 0 = no mesh (4 bytes), 1 = full mesh, 2 = reuse the mesh of the node
`idx` entries after this one (`u32 idx`, relative: `80022304` stores this node + idx*0xB0 at +0x8C; drawn by
`8002A00C`, **not** by the stage path `80029DBC`, which only draws type 1), 3 = small mesh (`+8` count, data `+0xC`, count x 8), 4 = small mesh (`+0x10`,`+0x14`,`+0x16`
counts, data `+0x4C`). Types 3/4 are drawn by `0x8002A2E4` (simple flat lists). **Confirmed** (layout), purpose **Unknown**.

## Type-1 mesh (fixup `0x80021E24`)
```
+0x00 u32 type (1)
+0x04..+0x93   runtime pointers (zero in the file): +0x04 verts, +0x08 normal groups, +0x0C copy-out,
               +0x10 copy-in, +0x14 + 4k = primitive list k (k = 0..31)
+0x94 s32 nverts   +0x98 s32 normal base (index of this mesh's first normal in the model-wide table)
+0x9C s32 ngroupsA +0xA0 s32 ngroupsB   +0xA4 s32 ncopyout   +0xA8 s32 ncopyin
+0xAC s16 count[32]   +0xEC runtime   +0xF0 6 x SVECTOR bounding box (min, max, 4 corners)
+0x120 data, in this order:
   vertices        nverts x {s16 x,y,z,pad}
   normal groups   (A+B) x { u8 r,g,b,pad; u32 n; n x {s16 x,y,z,pad} }   unit = 4096; colour = material colour
   copy-out        u32: low byte = local vertex, high 16 = slot in model-wide shared-vertex table
   copy-in         u32: low 16 = shared slot, high 16 = local index   (stitches seams between body parts)
                   Processed in draw order: each mesh writes its copy-outs, then reads its copy-ins. Shared slots
                   are REUSED (Bi-O: 18 slots written by nodes 2 and 12), so order matters.  Confirmed
   primitive lists k = 0..31, record sizes:
     8 8 16 16 20 24 12 12 24 32 16 20 20 24 16 20 8 8 8 8 12 16 8 8 16 20 24 32 24 32 16 20
```

**The bounding box is read by the stage draw since 2026-11-15 (CE).** `+0xF0` = minimum, `+0xF8` = maximum of the
mesh's vertices (retail files: the box is at most 1 unit smaller than the vertices on any axis, a truncation; checked for
all 205 model blocks of the candidate with `notes/widescreen_perf_20261115/scan_bounds.py`), `+0x100..+0x11F` = one
corner of an oriented box and its three neighbours. Retail never reads any of it. `CE_MeshBoxCull`
(`decomp/main_executable/readable/mesh_draw.c`) projects the eight min/max corners for every stage mesh and skips the
mesh's primitive renderers when the box is off the picture by more than 16 pixels. **A tool that writes or edits a
stage model must keep `+0xF0/+0xF8` enclosing every vertex** (within those 16 pixels); a box that is too small makes
scenery vanish near the screen edge. Dancers and anything drawn through `Model_DrawTree`/`Model_DrawTreeTyped` do not
use it.
Primitive record (`bag2_primtable.json` has every type):
- word 0 = four 8-bit local vertex indices (bits 0, 8, 16, 24); triangles use bits 8/16/24.
- lit types: 16-bit normal indices into the model-wide table (lit colour per normal); pre-lit types: RGB words.
- textured types end with `[u0 v0 u1 v1 u2 v2 (u3 v3)] [flags] [clut row]`:
  flags low 5 bits = texture slot, high 3 bits = semi-transparency (0/1 seen); clut row is added to the slot's CLUT
  (`clut += row << 6`, i.e. one palette row per step).
- The renderers do not read UVs: UVs, CLUT, tpage are written once into double-buffered GPU packets by the
  builder; per frame only screen XY, colours and OT links change. Type 8 builds G3+GT3 and slides the GT3 down
  4 bytes (`0x8001F038`) to merge them into one 15-word packet.
- **Two-pass types (8, 9, 12-15, 28, 29) are decals:** an untextured lit polygon is drawn first, the textured one on
  top; texels with colour 0x0000 are not drawn, so the base colour shows through. Their palettes have 0x0000 as entry 0
  (Heat: ~62 % of the page), single-pass palettes do not. **Confirmed** (all of Heat's see-through materials come only
  from two-pass types). 12/13 also call SetShadeTex (texture drawn unlit). Export: both layers, the textured one pushed
  out 16 game units (`DECAL_OFFSET`) to avoid z-fighting. Table fields: `twopass`, `col` = base, `ocol` = top layer.
- **Semi-transparency is per texel:** on a semi-transparent polygon only texels whose colour has the STP bit (bit 15)
  set are blended; the rest are opaque (standard PS1 GPU rule). Comet's eye palette (slot 0 row 11) has STP on 3 of
  16 colours; opaque palettes have none. Export: alpha 128 for STP texels, 255 otherwise, alpha mode BLEND.
- **Vertex colours are display (sRGB) values in the game; glTF COLOR_0 is linear.** The exporter converts them
  (untextured: c/255; textured multiplier: c/128, clamped to 1) with the sRGB transfer curve. Without it viewers
  show untextured parts washed out (Heat's skin 230,156,102, hair, hat are untextured vertex colour).

| k | GPU prims | k | GPU prims | k | GPU prims |
|---|---|---|---|---|---|
| 0,16,18,22 | F3 | 1,17,19,23 | F4 | 6,20,24,30 | G3 |
| 7,21,25,31 | G4 | 2,10 | FT3 | 3,11 | FT4 |
| 4,26 | GT3 | 5,27 | GT4 | 8,28 | G3+GT3 |
| 9,29 | G4+GT4 | 12 / 13 | G3+FT3 / G4+FT4 | 14 / 15 | F3+FT3 / F4+FT4 |
18-23, 30, 31 add a draw-mode packet (semi-transparent). 10/11/16/17/22-31 carry baked RGB (unlit).

## Lighting and culling (USA, read 2026-11-15)
- **Back faces are culled.** Renderer type 0 (`0x80036230`): `0x80036298` `NCLIP`, `0x800362A0` `mfc2 v1,MAC0`,
  `0x800362A8` `blez v1` skips the primitive. A model must be closed or carry both sides. **Confirmed** for type 0
  (Ghidra, Main Executable); `LEARNING.md` records one `NCLIP` in each of the 32 renderers.
- **Lit colours per normal** are computed before the renderers by `0x8003602C(groups, out, nA, nB)`, called from the
  draw dispatcher `0x80029588` with `out = table + normal base * 4`. Group kind A: `RGBC` = the group's colour, normals
  three at a time through `NCDT` (`cop2 0xF80416`), remainder through `NCDS` (`0xE80413`): colour = material x (back
  colour + light colours x max(0, L.n)), depth cue with IR0. Group kind B: `MVMVA`, then `SQR` repeated (count = the
  top byte of the group's first word), then `CDP`: the light term raised to a power (highlights). **Confirmed** (ops);
  what the modellers used kind B for: **Likely**.
- Values in the retail demo match (Shorty vs Kitty-N, DuckStation, breakpoint `0x8003604C`, a P1 mesh, one frame):
  back colour 0xAF0/0x970/0xC50 (0.68, 0.59, 0.77); light matrix rows 1 and 2 are opposite unit vectors, row 3 a
  third direction; light colour matrix: light 1 (0.70, 1.00, 1.88), light 2 **negative** (-0.50, -0.63, -0.31), light 3
  zero. Group colours seen: (128,128,128) on a textured group, (168,134,99) skin. Per stage and probably animated:
  not a constant. **Confirmed** for that frame.

## Textures
- Slot table: static per character at `0x800548CC` (2 players x 19 characters, entries of 0x30 bytes, filled at
  run time when TIMs are uploaded: `+0x0E/+0x0F` UV offset, `+0x14` CLUT, `+0x16` tpage). **Confirmed** (code)
- Characters: slot i = i-th TIM in entry (model - 36), skipping the 64x56 TIM at VRAM (960,200). Fits every
  palette row and UV of all 72 character models, and looks right. **Confirmed** (visual + consistency)
- TIM header VRAM coordinates are placeholders (many at 0,0); the game places textures itself.

## Export (bag2gltf.py)
glTF 2.0 .glb: one joint per node (rest pose), one skinned mesh (each vertex 100 % on its node; copy-in vertices
on the node that owns them), PNG per (slot, palette row), vertex colours (textured: 128 = 1.0), normals.
Scale 1/25000, Y up, facing +Z. Not mirrored (stage sign text reads correctly from the front). **Likely**
Dancers (`/0`) also get every clip as a glTF animation (clipNNN = index in the list). Hand swaps follow the game
(next section): parts the game does not draw are scaled to 0, swaps are STEP scale keys at the event frames.
Models without a hand table keep the old seam/rest-position re-parenting.

Archive export (bag2archive.py): see BAG2_archive\ARCHIVE_README.txt. Semi-transparent textured polygons: the flags
byte's top 3 bits = semi; builder 0x8001FFEC sets the semi bit and tpage ABR = semi - 1. Every model uses semi = 1 ->
ABR 0 (average). **Confirmed**. Untextured semi polygons: mode not read (Unknown).

Why standard tools miss these models (2026-10-13): PSXPrev's model scanners look for Sony TMD (0x41), PMD (0x42) and
HMD (0x50) headers, plus a few other games' formats. Re-running its header checks (from its source) over BUST2.BIN and every
unpacked block: 2 TMD-like and 4 HMD-like hits, all in stage data and all failing its limits; 0 PMD hits pass; none in the
character entries. A BAG2 model starts with a node count followed by -1 links, which fails even its headerless-TMD mode.
The models are stored uncompressed, so the format is the barrier, not packing. TIMs (801) would be found. **Likely**
(the checks were re-implemented, PSXPrev itself was not run).

## Character skeleton layout (all 36 dancers)
- Root 1: body (about 19 nodes: hips, legs, spine, head, shoulders, upper arms, forearms).
- Root 2: **alternate hands and held props** (see Hand swaps below). The file stores them as a chain laid out
  side by side for the modeller; their file transforms are not wrist positions. The default hand of each side is
  the forearm's own child in root 1.
- Root 3: type-4 meshes, a simplified copy of the body (probably the shadow). Drawn by `0x8002A46C` with its own
  slot list at char+0x7EA. **Likely**

## Hand swaps (USA)  **Confirmed** unless noted
Tools: `tools\derive\handemu.py` (MIPS interpreter over the overlay code), `tools\derive\genhands.py` ->
`tools\bag2_handtable.json`; `tools\bag2events.py` reads the clip events.
1. Loader `0x80022170` copies the file links into each runtime node (0xB0 bytes): +0x90 parent, +0x94 next sibling,
   +0x98 first child, +0x9C next root. Draw (`0x80029C6C`, and the list variant `0x80029DBC`) and the matrix code
   walk +0x94/+0x98 from node 0 only, so only nodes reachable from root 1 are drawn.
2. Character set-up (`0x80030FC8`) calls the overlay's set-up function (table `0x800549FC`, index = char id), then
   `0x80030FF0` clears +0x98 along root 2's child chain: alternate hands hang free (not drawn).
3. The set-up copies the 40-byte transform (+0x00..0x27, and the word at +0x28) of each default hand into its
   alternates, so an alternate sits exactly where the default hand sits (found for every overlay that has swaps).
   Alternates are not animated; only the default hand has an animation track.
4. Each clip has an event list after its streams: pointer = clip + off + u32(clip + off) (`0x80012490`); record
   = u16 ?, u16 N, N u16 marks, then 6-byte events {u16 type, u16 frame, u16 value}, type 0 ends. Type 1 sends
   `value` to the character's event handler (`0x80030600` -> table `0x800565DC`, P1, 19 words, index = char id)
   when the frame counter passes `frame` (`0x8002ACB8`). Types 2, 3, 0x10: handled in main, not decoded.
5. Handler codes relink: node[f]+0x98 = &node[h] (or 0 = detach). Usual codes: 1/2/3 = left hand A/B/C, 4/5/6 =
   right hand A/B/C (the meaning of each side is per character). Extra per-character codes link props (Comet
   1200/1201 food and wand hands, 143's 1100-1104 microphone, 145's 1300-1303, 133's 1400/1401, ...).
6. At every clip start main sends 1, 4, 301 and a few per-character codes (`0x8002B03C`) -> default hands back.
   **Likely** (an unknown flag at +0xD of a struct gates it).
7. char+6 = costume flag: variant 0 node numbers fit every main costume, variant 1 every second costume (5
   characters have different node layouts for the second costume). **Likely**; same flag picks the slot map.
- Overlay base: the whole overlay file (including its first word) loads at 0x801CC510 (jal targets confirm).
- No swaps: 141, 147, 149, 153 (and their second costumes): their single root-2 node is never linked, so not drawn.
- Bi-O's node 27 gets a transform copy but no code links it (Unknown use). 153's codes 2600/2601 go elsewhere.
- Export limits: a prop linked under several hand variants (143) is placed under the forearm with the rest hand
  transform, so it ignores the default hand's wrist rotation. Blending between clips is not reproduced.

## Animation (USA)  **Confirmed** unless noted
Code: clip list `0x800123E8`, clip init `0x800124E4`, decode `0x800126B8` (reset `0x80012654`), angles to
matrices `0x800129DC`, copy `0x800135AC`, blend between clips `0x80012140`, root placement `0x80012AE0`,
world matrices `0x80012D34`. Tool: `tools\bag2anim.py`.
```
/<entry>/1 = clip list: { u32 size; size bytes } ..., ended by size 0   (Bi-O: 101 clips; 4-byte stubs = empty)
clip +0 u32  stream area offset - 4      +4 u16 frame count      +6 u8 step (2, 3 or 4: one key per step frames)
     +7 u8   N bone tracks               +8 u8[N] track numbers (decoder track = number + 1)
streams: root x/y/z, then x/y/z per listed track; each { u16 size incl. header, s16 start, deltas }
  root delta: s8, or 0x80 + big-endian s16          bone delta: byte - 0x78, or 0xF? + byte = 12-bit signed
  value += delta per key (16-bit wrap). Bone values = angles (4096 = 360 deg).
```
- All ~217,000 streams of the 72 character clip lists decode to exactly their declared size.
- Key count = ceil(frames/step), sometimes one more: streams are simply read to their end.
- Node mapping: per-character overlay code writes char+0x7CC[slot] = track (30 slots; 0xFF = not animated).
  Slots = nodes of the first two roots in load order (`0x80022578`). Recovered for all 36 overlays by emulating
  that code (`tools\bag2ovlmap.py`). Five characters (overlays 91/93/97/105/107 and their second-costume copies)
  pick one of two lists on the byte at char+6 = costume flag (**Likely**, see Hand swaps 7); exporter uses 0 for main
  and 1 for second costumes (before 2026-10-12 it used 0 for both, which mis-mapped those five second costumes).
- Per frame: animated nodes get rotation = decoded angles (replacing the rest rotation); translation = rest
  translation x accumulated parent scale. Root: translation = (root value >> 1) x character scale / 128
  (= x32 at normal scale), replacing the rest translation (Bi-O clip 0: 1541/2 x 32 = 24,656 vs rest 26,401).
- The game shows only every step-th frame (no interpolation inside a clip); it blends between clips.
- **How the dances were made: motion capture.** Stated by the user (2026-10-12) from several developer interviews;
  interview links not yet recorded here. Consistent with the data (dense per-joint keys every 2-4 frames, baked
  angles, no control-rig data), though the data alone can't tell mocap from hand keys.
- Playback rate (what drives the frame counter): **Unknown**. Export assumes 30 frames per second.

## Open questions
- What drives the animation frame counter (frames per second, or music beats)?
- Character-specific extras (Bi-O's head arm); event types 2, 3, 0x10; the flag gating the clip-start reset.
- Node types 3/4: confirm they are the shadow (list at char+0x7EA).
- Texture sources for ending models 321/0 (slot 3) and 275/2.
- Interview sources for the motion-capture statement (add links).

## Corrected extraction pipeline, 2026-11-15

Use `tools/model_resource_export.py` and the ordered reproduction instructions
in `notes/model_resource_20261115/CORRECTED_HANDOFF.md` for the corrected retail
assets. Several older statements above describe the legacy exporter.

- Setup copies the 40-byte transform **and the local-matrix pointer at +0x28**.
  Alternate hands share their source hand's animated rotation. Original RAM
  captures confirm the existing copy map for both costumes of all 12 main
  characters. The corrected exporter shares these rotation channels.
- Runtime reparenting requires recomputing descendants, including their setup
  transform copies. `model_resource_pose.py` does that. Strike's multiparent
  microphone nodes stay under a common forearm in glTF, with active-hand
  transforms baked by `model_resource_attachments.py`.
- The old "never its mesh" scale claim was incorrect. `80012E7C` accumulates
  node scale and calls `8001337C`, which multiplies the mesh matrix columns.
  Stage `80013430` does the same. The corrected pipeline uses
  `build(mesh_scale=True)` to bake this scale into vertices while keeping
  visibility scales independent. Normals follow the game's unscaled lighting
  basis. Fixed-point rounding remains a renderer precision limit.
- Ending host setup and all 258 host clips are now included. Runtime source
  captures and native event checks underpin `tools/bag2_host_handtable.json`.
- Comet stage `/233/10` and Strike stage `/243/13` contain skeletal clip lists.
  Their constant-store map routines map tracks to the first 30 stage matrix
  slots. Stage root offsets use decoded translation divided by two, added to
  object placement, rather than the actor root's factor of 32. Native stage
  applier tests are recorded separately from natural stage triggering.

These repairs do not establish complete procedural stage/ending rendering,
tempo scheduling, actor anchors, or scene-dependent blending equivalence.
