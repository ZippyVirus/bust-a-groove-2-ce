# Shorty's tunnel with WIDESCREEN: near and guard-band clipping, 2026-11-26 (handoff)

Branch `claude/vanilla-stage-render-20261125` (worktree `C:/workspace/vanilla-render-20261125`, base
`candidate-20261110` bccd0a5). Local only: nothing pushed, no candidate rebuilt, canonical Studio not touched
(offline edits in this checkout's `patches/ghidra/edits.json`). NEW CE CODE.

## Baselines (rule from instruction commit 760826b)

| | Commit / hash | What it covers |
|---|---|---|
| Retail baseline | **3c5e69f3** (render path), ca4665e (tunnel trace) | `decomp/main_executable/readable/stage_render_retail.c`: Exe_FrameUpdateB with the stage pre/post-draw callbacks, Stage_DrawNode(List), Mesh_Draw, all 32 renderers incl. Render_GT3rgb 80037C68 / Render_GT4rgb 80037D1C, lighting, matrices; differential-tested against the pinned retail exe (`tools/test_stage_render_retail.py`, 10 tests) |
| Retail bytes this change replaces | pinned retail exe sha256 `9b30dfd0…2ab`, Shorty overlay entry 242/0 sha256 `4f911a04…4854` | hook sites 801E2DDC / 801E2DFC are the retail `jal 80022D48` / `jal 801DB8EC` (gated: `test_hook_sites_are_retail`); the CE wrappers 801E2DAC..801E2E10 are byte-identical to retail |
| CE baseline | candidate bccd0a5, image `BAG2_build/candidate` 4CCF5294 (copy sha256 `2e15296f…`) | the pieces go into zero tails of earlier CE rewrites: `tools/stage_speed.py` (Shorty strip/sprite/panel) and `tools/mesh_draw_skip.py` (after CE_MeshBoxCull); their retail logic is decompiled in `decomp/stage_overlays/readable/` and the mesh-draw baseline above |

## Problem (measured before the fix)

CE candidate, WIDESCREEN on (aspect 0x1334), 8 tunnel frames (`notes/vanilla_stage_render_20261125/runtime/out/
ce_ws_on`, analysis `out_ce_ws_on_analysis.txt`): tunnel-wall polygons of objects 5/6 dropped by the GPU in the edge
bands (3 of 4 with a vertex on the GTE clamp), a green wedge at the left edge at frame 120, plus distortion and wrong
NCLIP culling from clamped vertices. Cause, from the retail baseline: no near plane in retail; the kind-5 override
draws objects 4..7 whatever their origin; vertices beside/behind the camera land on the GTE clamp or a saturated
divide. At 4:3 those polygons are off screen; WIDESCREEN shows that space.

## Fix

`decomp/stage_overlays/ce/shorty_tunnel_clip.S` (installed, hand-scheduled) and its readable reference
`shorty_tunnel_clip.c` (the design is in its header). Between Shorty's pre-draw (801E2DCC) and post-draw (801E2DF4)
callbacks, and only with WIDESCREEN on, CE's renderer-table entries for types 26/27 (800299F4/F8) point at the clip
renderers. Primitives retail draws correctly go to the retail renderer in runs (identical output, classification below); the rest are clipped in view space against z >= H/2 + 16 and the guard planes (480 / 232 px),
interpolating model position, UV and colour, projected with RTPS of the model position (corners left whole get
exactly the retail point), back-face tested with retail's sign, and queued as GT3 fans in the primitive buffer,
linked into retail's ordering-table slot. WIDESCREEN off: no swap, retail drawing.

Pieces (claims recorded in the owners: `stage_speed.TAILS`, `mesh_draw_skip.FREE_TAIL`; zero in 48 CE RAM dumps,
nothing refers into them, `static/gaps.py`):

| Section | Component | Range | Size |
|---|---|---|---|
| .text.a render (entry, classification, retail runs, corners, clip loop) | Shorty | 801E37E0..801E3AFB | 796 / 796 |
| .text.b projection, orientation, buffer room, clip | Shorty | 801E3158..801E33F7 | 628 / 672 |
| .text.c hooks, table entries, epilogue, dist | Shorty | 801DFBBC..801DFC7B | 192 / 192 |
| .text.d GT3 fan | Main Executable | 80029B18..80029C3F | 280 / 296 |

Build: `python tools/shorty_tunnel_clip.py [--offline|--apply]` (receipt `decomp/stage_overlays/ce/
shorty_tunnel_clip.json`). Gate: `tools/test_shorty_tunnel_clip.py` (in `ce_build.py`): asm vs compiled C on 60
random worlds + 6 buffer-full cases + the real tunnel meshes of the CE dumps, fast path vs the retail renderers, hooks,
receipt, the WIDESCREEN byte's address, Studio export. 10 tests OK; neighbouring gates `test_draw_speed`, `test_mesh_draw_skip`, `test_stage_speed` OK.

Classification per primitive (corners' GTE points, retail's own transform): a seam corner, or every corner beyond H/2
inside +-511 / +-255 px (no GTE clamp, no triangle the GPU drops), or every corner beyond H/2 off the same side of the
picture (invisible) -> retail renderer; every corner within H/2 -> nothing drawn; otherwise -> clip. On the real
tunnel meshes of the CE dumps this sends 171 of 1,884 primitives to the clipper (the first version, which clipped
everything outside the 480/232 band, sent 1,118 and ran the tunnel at 20 fps).

The WIDESCREEN byte: the hook reads g_Save + 0x91 at its final address 8005495D, built from a lui the relink does not
follow (`WS_HALF` in the .S, gated against `save_block`). The documented Studio alias 8004F6E1 is NOT retargeted by the
relink (it lies past the old 0x84-byte struct): the first test build read 8004F6E1, which is 0 at run time, and never
swapped. In Studio space 8005495D is CharTexSlots' old slot, which the relink would retarget, so a plain lui pair to it
is wrong too.

## Runtime (test image)

Test image `BAG2_build/tests/ws-tunnel-20261126` (worktree build, `ce_build.py build --experiment community --out`,
BAG2CE_MAIN = worktree, isolated BAG2_build, CRLF mirror applied for the build and restored): BIN sha256
`ae8af684afc57cbc…`, 1,156 gate tests OK, BAG1 port compatibility gate passed. Task-owned DuckStation
(`C:/workspace/ds_vanilla_render_20261125`, port 2525), cold boots, the replay procedure of the vanilla tunnel trace
(`trace_tunnel.py <tag> --replay --ws=on|off`, Heat vs Shorty, frames 0..240 after the tunnel flag).

| Run | Band drops (8 frames) | Clipped GT3 linked per frame | Table during the stage draw | CPU, game timer (mean / max, % of 30 fps) |
|---|---|---|---|---|
| candidate, WS on (`ce_ws_on`, before) | 4 (frames 60, 90, 120; objects 5/6, types 26/27) | - | retail | 103,324 / 113,717 (73.0 %), no frame over 2 vblanks |
| fix, WS on (`ce_fix_ws_on`) | **0** (series A and B identical) | 0..13, none GPU-dropped, none outside the guard band | clip renderers (801DFC0C / 801DFC14), retail again after post-draw | 123,514 / 134,948 (87.3 %), no frame over 2 vblanks |
| fix, WS off (`ce_fix_ws_off`) | 1/2/1 at 4:3 (the retail picture edge, as before) | none | retail | 103,847 / 112,660 (73.4 %) |

Timers come from the A dumps (`runtime/frame_cost.py`, DuckStation with breakpoints set, not hardware timing); the
camera director picks shots per boot, so frame N is not the same shot in two runs and the CPU delta is approximate.
The remaining cost is mostly classifying every type-26/27 primitive of the stage (~50 instructions per corner) and the
retail calls broken up by skipped primitives.

The green sliver at the left edge in frame 120 (seen before the fix too) is object 14, a flat 10-triangle floor strip
(local y -7, about 18,000 units long): its triangle projects without clamping, the retail renderer draws it unchanged,
and the clipper's own piece of the same strip continues it to the guard edge. It is world space that 4:3 cropped, not
a clamp artifact; worth a human look on a TV-aspect screen.

## Open / follow-ups

- **Pre-existing CE bug found here:** Shorty's sky WIDESCREEN code (`tools/stage_speed/shorty_sky_sprite.S`,
  CE_ShortySky_Window 801E192C and the sprite squeeze at 801E17D8) reads 8004F6E1, which the relink leaves alone, so in
  the built candidate it always reads 0: the panorama window and the 3/4 squeeze never switch on. Fix either there
  (final address as in this change) or once in `tools/save_block.py` / `relayout.linked` (map Studio g_Save+0x84..0x93
  to the new struct; 8004F6D4's u16 table has one reader, 80018D88, indexed by side, so nothing names 8004F6E1
  directly). That changes the sky's look with WIDESCREEN on, so it needs its own runtime check.
- Canonical Studio: apply with `python tools/shorty_tunnel_clip.py --apply` under the Studio lock at integration
  (also pick up the tail claims in `stage_speed.py` / `mesh_draw_skip.py` / `draw_speed_studio.py`).
- Hamm's floor clipper (`decomp/hamm/hamm_floor.c`) solves the same problem with its own clipper; a shared
  implementation is a candidate follow-up (one-implementation rule).
- Ghidra names for the new Shorty symbols are in the receipt; ApplyAnnotations at integration.
