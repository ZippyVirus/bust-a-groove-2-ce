# WIDESCREEN on Shorty's stage: edge cull on two stages only, panorama that turns with the view (2026-11-16)

User request (2026-11-16): "With the widescreen fixes to Shorty's stage, it seemed to just hinder performance with
minimal difference in appearance beyond the pillarbox. [...] the complete rendering beyond the pillarbox fix would
only be notable on Shorty's stage and Strike stage, so revert changes made to Comet's stage as that continues to
hinder performance. In Shorty's stage, trees follow the camera and textures do not render correctly beyond the
pillarbox especially inside the tunnel." Clarified: "its only strikes first groove stage, not 2nd groove" (Strike
(1G)'s prison, stage id 18, not BAG2 Strike's stage 1).

Branch `claude/ws-shorty-sky-20261116`, worktree `C:/workspace/ws-shorty-20261116`, base `candidate-20261110`
f861399. Test image `BAG2_build/tests/ws-shorty` (this worktree). Reference ("before") = a copy of the f861399
candidate, `BAG2_build/tests/ws-shorty-ref`. Not in candidate or canonical Studio, not pushed.

## Baselines

- Retail USA: Exe_FrameUpdateB rejects every stage object whose origin projection sets any GTE error bit;
  ShortySky_Draw scrolls its panorama one pixel per yaw unit (the 4:3 view's rate), window +-256.
- CE before this task (candidate f861399): the 2026-11-13 edge cull (CE_WsCullFlag) admits x-saturated objects
  within K/(4 otz) of the picture on EVERY stage with WIDESCREEN on; the panorama is retail.

## What changed

1. **Edge cull only on Shorty's stage and Strike (1G)'s prison** (`tools/widescreen/resident.S` CE_WsCullFlag,
   receipt `decomp/widescreen/resident.json`). The test: stage kind 5, or host kind 0 with g_AddedStageTrack
   (80052684) = 17. The prison is an added BAG1 stage on host kind 0 (its stage record says kind 0, read at runtime);
   the added-stage loader leaves its song there (17; Hamm 27, Pinky 26, Gas-O 25, Heat (1G) 24, every other stage 0;
   read live in the prison match: 0x11). Everywhere else, and with WIDESCREEN off, the result has retail's sign
   (the caller reads only the sign). The routine grew from 116 to 120 bytes (its whole dead PsyQ slot) and its
   x-saturated tail moved to the free 36 bytes of `.ws_poly` (CE_WsCullSaturated, 8004F518). Readable C:
   `decomp/main_executable/readable/stage_visibility.c`. Comet's stage (kind 2) is retail again.
2. **Shorty's panorama turns with the wide view** (NEW CE CODE, `tools/stage_speed/shorty_sky_window.S` at
   801E1494-801E14A7 and `shorty_sky_sprite.S` replacing ShortySky_AddSprite 801E17D8-801E1963, receipt
   `decomp/stage_overlays/stage_speed.json`, installed by `tools/draw_speed_studio.py`). With WIDESCREEN on the
   window is +-342 and both sprite x edges map to 256 + (x - 342) * 3 / 4: the mountains and trees behind the fence
   move 3/4 as many pixels per turn, like the 3D scenery, and reach both edge bands. This was "the trees follow the
   camera": at the retail rate the panorama ran 4/3 ahead of the scenery. The WIDESCREEN bit is read from
   g_Save + 0x91 (Studio 8004F6E1; the save-block relink maps it to 8005495D): overlay code cannot name
   g_ViewAspectX (800527D4 lies in a character table the relinker moves; first build failed "no common upper half").
   Retail ShortySky_AddSprite and the item loop are now written out in `decomp/stage_overlays/readable/shorty_sky.c`
   (annotations: ShortySky_Draw Likely -> Confirmed, ShortySky_AddSprite added).

## Evidence

- `tools/test_widescreen.py` 16 OK: StageCullFlag runs the installed routine for 23 (kind, track) pairs x 8 FLAG
  values (retail sign everywhere except kinds 5 / 0+17 with WIDESCREEN on; on those, retail rejects for divide
  overflow and y saturation, accept without x saturation). The GTE path (x saturated) is not runnable in unicorn
  (unchanged arithmetic, now signed: -X <= IR1*H <= X).
- `tools/test_stage_speed.py` 40 OK, new ShortySkyWidescreen (5 tests): WIDESCREEN off = the same RAM, scratchpad,
  calls and saved registers as today's code (80 random worlds, > 100 sprites); the retail loop equals the Python
  model sky_model() (40 worlds); WIDESCREEN on, every sprite's four x values equal the model through the mapping (80
  worlds); the backdrop TILE unchanged; neighbouring items still meet.
- Build `build7.log`: gate 833 OK (4 skipped), BAG1 compatibility checks passed (12 ports), BIN sha256
  `820ca5a24d92c0cb2cdaa0ed3d45fe11026609a8eb9d094b60480161f3c3b949`. Every resident slot in the built executable
  equals the receipt; 8002F314 = jal CE_WsCullFlag, nop, bltz.
- Runtime (own emulator `C:/workspace/ds_ws_shorty_20261116`, MCP 2430, private card, cold boots, Debug Stage
  Select, P1 CPU 80): `runtime/shots/sheet_ref5_out.png` (before) vs `sheet_new5_out.png` (after): the panorama
  fills both edge bands, squeezed about the centre. Prison match: kind byte 0, g_AddedStageTrack 0x11.
- Smoke on the built image (`runtime/modes_*.json`): campaign as Shorty, VS on stages 5 and 2: ALL PASS.

## Measurements (accurate CPU, WIDESCREEN on)

- Paired, Comet's stage (`runtime/paired_cull.py 2`, `shots/paired_s2.json`): one saved state, the same 240 frames
  with this branch's routine and with f861399's written back, 3 samples. The old every-stage routine admitted no
  extra object in any of the 720 frames (23 drawn in both arms); this branch saves 48-50 ticks a frame (median,
  0.04 %), frames over 137k ticks 0/20/23 vs 0/21/23. **The edge cull was not what slows Comet's stage**: its
  remaining slow frames are the dancers' clip-change frames (`notes/widescreen_perf_20261115/HANDOFF.md`, joint
  blend) and the WIDESCREEN HUD squeeze (~3.2k ticks a frame); neither is touched here.
- Paired, Shorty's stage (`paired_cull.py 5`, `shots/paired_s5.json`, 3 x 240 frames): identical in both arms
  (same objects drawn, same CPU ticks to the tick, 0 frames over 137k): Shorty keeps the edge cull unchanged.
- Free-running, 100 s x 2 (`runtime/perf_all.log`; before = ws-shorty-ref, after = ws-shorty): Shorty slow frames
  0.0 % in all four runs (CPU mean 112.7k/113.6k before, 113.0k/113.0k after); Comet 0.5 / 0.0 % before,
  2.0 / 0.7 % after: match-to-match noise (different moments; the paired test above shows no difference).

## Inside the tunnel: what is still wrong, and why (measured, not fixed)

`runtime/shots/sheet_ref5_tunnel.png`: flat green wedges in the LEFT edge band during steps 11..14 (the outside
ground showing where tunnel wall should be).
- Not culling: `runtime/force_ab.py` (same saved moment, built vs every object in front of the camera admitted;
  7 samples, steps 11..14): 0 differing pixels, wedge present in both (`sheet_fref.png`, fref_4).
- `runtime/tunnel_prims.py` (list walked at DrawOTagEnv, 30 frames, `shots/pref.json`): 9-28 polygons a frame
  exceed the PS1 GPU's limits (more than 1023 px across or 511 px down) and are dropped by the hardware; in 13 of
  30 frames they would have covered 171-30,114 px of the left band. 11 of the 15 band-covering ones are
  Gouraud-textured quads (code 3C) taller than 511 px with no clamped vertex, e.g. y 370 -> -215: near tunnel walls.
  At 4:3 the same quads lay outside the picture (x scale 1.6); the wider view brings them into the band.
- This is the H4 case of `notes/widescreen_edges_20261113/HANDOFF.md`: no code path draws them today. A fix needs
  new drawing work (split oversized polygons into pieces the GPU accepts), which is a decision for the user (frame
  cost, code space). Proposal in "Next".

## Not done / limits

- Not in canonical Studio: the two Shorty edits are staged offline only (`patches/ghidra/edits.json` here,
  `draw_speed_studio.py --offline`). Integration: under the Studio lock `python tools/draw_speed_studio.py --apply`,
  export, candidate build.
- 31 C sources and 4 remapping sources were CRLF-mirrored to match the shared receipts
  (`crlf_mirrored.txt`, `git update-index --assume-unchanged`); undo with `--no-assume-unchanged` before reusing.
- Not run: Strike (1G) prison culling audit, campaign load, Fever/win/lose shots, Dance View, real hardware.

## Polygon split: measured before building, stopped (2026-11-17)

The user said yes to "build polygon splitting for the tunnel gaps". Measuring before writing the final code showed a
screen-space split cannot remove the wedges, so nothing was built or installed.
- `runtime/ot_depth.py` (70 frames, whole match, `shots/ot5.json`): 1,500-2,400 polygons a frame, 2-24 dropped
  (per GPU triangle, DuckStation's rule dx >= 1024 / dy >= 512), in every phase, not only the tunnel; OT index 400-1100.
  Packet buffer headroom ~10 KB a frame (g_PrimNext at DrawOTagEnv: ~8.4 KB of 0x4B80 used). The OT built when the
  post-draw hook runs is drawn with g_DrawEnv[parity ^ 1] (`runtime/probe_env.py`).
- Some dropped polygons outside the tunnel cover nearly the whole picture (e.g. a sprite FT4 from the packet buffer,
  91,537 px of the 4:3 area): retail drops them in the 4:3 view as well. Drawing them would change the 4:3 picture, and
  drawing only their band parts would leave a seam at x 64 / 448. So any split must be restricted to the tunnel.
- **`runtime/obj_map.py` (24 tunnel frames, steps 11-14, `shots/om5.json`): of the band pixels lost to dropped
  polygons, ~94,000 come from polygons with a vertex at the GTE's +-1024 clamp (stage objects 4 and 5, the nearest tunnel
  walls; every full-band wedge, 15,057 px, is one of these), only ~10,700 from unclamped ones (objects 4-7, the packet
  buffer).** A clamped vertex's true screen position is lost at projection, so splitting the projected polygon would draw
  a wrongly shaped wall. (tunnel_prims.py's "no clamped vertex" for 11 of 15 was wrong: it subtracted the draw offset,
  which is not in the packet.)
- Cost: any pass over the whole list to find dropped polygons costs ~45-65 instructions per polygon, about 10-14k
  timer ticks a frame (~10 %), more than Shorty's p95 headroom (~11k).
- Draft (not built, not registered in tools/stage_speed.py): `poly_split_draft.c`, band-clipped split of unclamped
  dropped triangles. -Os 2.5 KB; Shorty's overlay has 800 + 676 + 196 bytes free.

What would fix the wedges: clip the tunnel walls in 3D against the near plane before projection, i.e. in the mesh
renderers (GT4/GT3, types 5/4, 80036230..) for stage objects 4 and 5 only, on Shorty's stage with WIDESCREEN on. That is
a main-executable change in shared code. Needs the user's decision.

## Next

- Tunnel wedges (user decision): split polygons that exceed the GPU limits on Shorty's stage (and the prison, if
  the same is measured there), WIDESCREEN on only. Shorty's overlay has room from the perf rewrites (strip routine
  800 bytes, sprite routine 676 bytes free); its post-draw callback 801E2DF4 is empty. Cost estimate: one pass over
  the stage's packets (~1,500 a frame), a few thousand CPU ticks.
