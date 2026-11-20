# Hamm's stage: floor and scenery despawning; WIDESCREEN edge fixes removed (2026-11-19)

User requests (2026-11-19):
1. "Fix the when the camera goes below the player in Hamm's stage, that the floor despawns the floor piece by piece
   rather than all together. and the fact that the burger that jumps up and down despawns at certain angles"
   ("the jumping burger is the 3d jumping burger that appears to the left of the stage").
2. "Remove all widescreen "fixes" in candidate, as they still produce miniscule benefits while just making the game
   perform worse".

Branch `claude/hamm-despawn-20261119` (worktree `.claude/worktrees/hamms-stage-despawn-fix-e660b8`), base local
`candidate-20261110` = 920ca92. Edits are offline (`patches/ghidra/edits.json` of this checkout), NOT imported into live
Studio. Not pushed, not in candidate.

Other requests from the same conversation went to their own sessions (Hiro stage TV strips; Robo-Z (1G) giant
restart / landing / camera, plus the STAGE SKIP black screen into Pander). "Heat's 2nd groove attack fails to draw":
see section 4.

## Baselines

- Retail BAG1 USA: Hamm's floor is a 20 x 20 grid of POLY_FT4 tiles drawn by the stage overlay (801E1928), with a
  one-corner depth test (SZ/4 in 96..4191, the corner whose depth is in scratch buffer 0: alternately a near and a far
  corner) and an x-only screen test. Stage objects use the exe's origin test (BAG1 80037A40.., K = 0xC0000 on every
  stage, table 80056D4C): reject on any GTE error bit or an origin more than K/otz outside the picture.
- Retail BAG2 USA: the same object test (Exe_FrameUpdateB 8002F1EC, decomp/main_executable/readable/stage_visibility.c).
- CE candidate 920ca92 (reference image copy `C:/workspace/hamm-despawn-20261119/ref`, BIN f3e095b1): Hamm's stage as
  ported (BAG1 floor code unchanged, BAG2 cameras), plus the WIDESCREEN edge fixes listed in section 3.

## 1. Diagnosis (own emulator `C:/workspace/ds_hamm_despawn_20261119`, MCP 2503, private card)

Scripts in `runtime/` (driver `sboot.py` = Debug Stage Select by stage id, P1 CPU 80; Hamm's stage = stage 14).

- `eye.py`: the camera goes below the floor at the end of the song (beats ~176-182, eye y -80 looking up) and sits at
  y 128..300 in some solo shots. `low.py` saves that moment (slot 8).
- `force.py` (forced camera at Exe_FrameUpdateB entry; eye moved straight down): the floor shrinks row by row from
  ~250 units down (BAG1's near test drops every tile with its reference corner nearer than view z 384), and from below
  the floor the tiles are drawn from beneath (no back-face test). Shots `shots/sheet_fy.png` (before).
- `orbit.py` / `elev.py` / `pan.py` / `abobj.py` (same moment drawn as built and with Exe_FrameUpdateB's flag/range
  rejects removed): whole walls, the counter front and the back wall vanish at many camera angles (`shots/sheet_el.png`
  vs `shots/sheet_ela.png`, `shots/pair_17.png`, `pair_18.png`). The burger stack left of the stage is objects 1..7
  (origins x -4000, z -3000, y 1..1774); the same test drops its layers.
  `burgerlog.py` (a whole match, 552 samples): the layers were culled while near the camera only with their origins
  just behind it (20 moments); no in-game moment showed a layer culled while its origin was in view.

## 2. Fixes (NEW CE CODE)

### 2a. Stage objects on Hamm's stage: `CE_HammStageCull`

`notes/hamm_despawn_20261119/stage_cull_edit.py` (Main Executable edits, `--offline` into edits.json):
8002F314 `jal CE_HammStageCull`, bltz moved to 8002F31C; routine in the unreferenced PsyQ routine FUN_8004BD18
(120 bytes, freed by the widescreen removal). On kind 0 with g_StagePreDraw[0] = 801DB6B8 (the BAG1 ports' draw
wrapper) and *(801DB704) = jal 801E2164 (Hamm's DRAW; unique among the 231 overlays): flag accepted, K = 0x10000000,
so every object whose origin is in the depth window is drawn (CE_MeshBoxCull still skips meshes off the picture).
Readable: `decomp/main_executable/readable/stage_visibility.c`; annotation of Exe_FrameUpdateB updated.

### 2b. Hamm's floor: `tools/hamm_floor.py`, `decomp/hamm/hamm_floor.c`, `hamm_floor_glue.S`

Readable BAG1 floor: `decomp/hamm/readable/hamm_stage_floor.c`. Hamm - Stage edits (offline):
- DRAW 801E2838 `jal 801E1920` -> `jal CE_HammFloorEntry`: no floor while the eye is at or below y = 0
  (CE_HammEyeAboveFloor: eye = -R^-1 t with the aspect-scaled row 0), so it goes away all together.
- 801E1A74 `lw; nop` -> `j CE_HammFloorDepth`: all four corners in BAG1's window -> BAG1's own x test and packet;
  otherwise CE_HammFloorNear: the tile in view space, clipped at z = 4 and a 960 x 464 guard band, projected (corners
  left whole beyond H/2 keep BAG1's GTE point, so no cracks against BAG1-drawn tiles), clamped to 1000 x 500, queued as
  POLY_FT3 fans in g_PrimNext with the tile's colour/texture and OT entry.
- Space: 801DBCB0 (eye test, 156 B; 801DBCA8 is the delay-slot nop of the shared framing code before it -- a first build overwrote it and test_ported_presentation caught it), 801DBFD0 (entries, plane distance, corner table, 348 B), 801E10D0 (clipper,
  1700 of 1712 B). All three were zero in the package, zero at run time in two match states, and unreferenced.
- Test `tools/test_hamm_floor.py` (in the build gate after test_stage_speed): receipt == edits.json; eye test for
  aspect 1.6/1.2 at y 1500..-900 (incl. +-3); 300 random near tiles (eye 4..600 above the floor) -> every triangle
  inside the GPU's 1023 x 511 and +-1024.

Pre-build runtime (code injected into RAM at relinked addresses, `runtime/inject.py`, slot 6):
`shots/sheet_fx.png`: floor whole at eye heights 250, 100, 60, 30, 15, 8, 3; gone at -3 and -20. A 1035-px fan
triangle was dropped by the GPU before the clamp was added (Python port of the clipper, rounding at z = 16 amplified
~40 px). `shots/sheet_lowfix.png`: the end-of-song camera move plays normally.

## 3. WIDESCREEN fixes removed (request 2)

Removed (they cost frame time):
- **Edge cull CE_WsCullFlag** (Shorty's stage, Heat's stage, Strike (1G)'s prison; WIDESCREEN on): `.ws_cull` slot and
  CE_WsCullSaturated deleted from `tools/widescreen/resident.S`, the 8002F314 edit and DEAD_SLOTS entry from
  `tools/widescreen.py`; receipt `decomp/widescreen/resident.json` recompiled; `StageCullFlag` tests replaced by one
  that checks the retail test is back. Those three stages are retail again with WIDESCREEN on.
- **Heat's stage near-plane clipper**: `tools/heat_near_clip.py`, `tools/test_heat_near_clip.py`,
  `tools/stage_speed/near_clip.c`, `decomp/stage_overlays/heat_near_clip.json` deleted; its build step and MANIFEST line
  in `tools/build.py` and its gate test in `tools/ce_build.py` removed. BUST2.BIN entry 234 is retail size again.

Kept, deliberately (decision for the user, see the closing question):
- Shorty's sky panorama turning with the wide view (stage_speed ShortySky routines): no measurable frame cost.
- Black bars beside the ending CG pictures (`tools/ending_ws_bars.py`, requested 2026-11-19): no frame cost.
- The speed-ups that came with the widescreen work (CE_MeshBoxCull, GTE busy-wait removal, stage overlay rewrites):
  they run on every stage and make frames faster; removing them would make the game slower.

## 4. Build and runtime evidence

Final test build `BAG2_build/tests/hamm-despawn` (build 5, `build/build5.log`): BIN sha256 `970011de4131789f...`,
port gate 939 tests OK (12 ports), test_widescreen / test_hamm_floor / test_draw_speed OK. Built with `ce_build.py build
--experiment community --out ...`, BAG2CE_MAIN = worktree, CRLF mirror applied for the receipts and restored; the
generators' CR-only rewrites of tracked files were reverted. Relinked bytes checked: 8002F314 `jal 8004BD18`,
CE_HammStageCull's g_StageObject load `lw -0x4898` (relinked), the floor code's g_CameraView `lui 8006 / addiu -0x690`
(8005F970), DRAW 801E2838 `jal CE_HammFloorEntry`, 801E1A74 `j CE_HammFloorDepth`, 801DBCA8 still `nop`.
Build 3 failed test_ported_presentation: the first layout put code on 801DBCA8, the delay-slot nop of the shared
framing code (fixed: the eye block starts at 801DBCB0).

Runtime on the built image (own emulator):
- Floor sweep (`force.py`, `shots/sheet_fnew.png`, `final_b5.png`): whole at eye heights 600, 250, 150, 100, 60, 30, 20,
  15, 8, 3; gone at once at -3 and -20.
- Walls / counter (`elev.py`, `shots/sheet_elnew.png`, `final_b5.png`): present from all 12 / 6 forced angles that lost
  them before (`shots/sheet_el.png`). Burger stack orbit (`orbit.py bnew`): built picture == every object admitted at
  12 of 12 angles.
- Normal match play and the end-of-song camera (`low.py`, `shots/sheet_new.png`, `sheet_lowfix.png`): no glitches.
- WIDESCREEN smoke (`wssmoke.py`, `shots/sheet_ws.png`): Shorty's (5), Heat's (0), the prison (18) and Hamm's (14)
  stages run with WIDESCREEN on.
- Frame cost, Hamm's stage, WIDESCREEN off, accurate CPU, 90 s free-running (`perf.py`; ticks, budget 141,500):

  | image | CPU mean | p95 | max | slow frames | objects drawn |
  |---|---|---|---|---|---|
  | reference 920ca92 | 115,010 | 122,300 | 125,958 | 0 | 25.1 |
  | first build (floor clipper on every failing tile) | 131,477 | 149,150 | 160,070 | 267 (19.9 %) | 28.7 |
  | + behind/far rejects in the glue | 129,300 | 144,810 | 155,818 | 160 (11.9 %) | 28.4 |
  | + trivial reject before clipping | 124,356 | 132,455 | 143,984 | 3 (0.2 %) | 28.0 |
  | + quick skip on BAG1's screen points (final) | 122,611 / 123,335 | 130,068 / 129,924 | 147,103 / 145,399 | 8 / 8 (0.6 %) | 28.1 / 28.4 |
  | object hook only reverted (floor kept, build 1) | 129,855 | | | | 24.6 |
  | floor only reverted (objects kept, build 1) | 118,600 | 125,857 | 129,229 | | 28.2 |
  | final with the prison's K x 3 instead of "all" | 121,779 | 129,068 | 146,141 | 5 (0.4 %) | 28.5 |

  The object fix draws ~3 more objects a frame (the walls that were missing): ~+3.6k ticks; the K x 3 rule admits the
  same objects. The floor clipper costs ~+4k on ordinary shots (19..27 tiles a frame reached it before the quick
  skips). Free-running runs see different moments (+-2k noise).
- Heat's 2nd groove attack (user report): not reproduced here; no attack happened in two 170-260 s Debug matches
  (both CPU 80). Proposed as its own task (notes the removed Heat clipper as a suspect).

## Remaining binary dependencies / limitations

- Live Studio does not have these edits (offline edits.json only, like the arcade-songs round): import before the
  next Studio-side build (`stage_cull_edit.py` and `hamm_floor.py` write guarded byte runs; a `--apply` path is not
  written yet).
- Objects whose origin is behind the camera stay culled (retail near test). If the burger still vanishes from very
  close cameras, the next step is a radius-aware near test for Hamm's stage.
- Near floor triangles show the PS1's usual affine texture shear (large near polygons); no subdivision (no room).
