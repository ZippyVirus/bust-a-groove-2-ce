# WIDESCREEN beyond the 4:3 area: Strike (1G)'s prison and Heat's stage (2026-11-18)

User request (2026-11-18): "With widescreen on, ensure that Heat's 2nd groove stage and Strike's 1st groove stage
renders correctly beyond the intended pillbox." Heat's 2nd groove stage = BAG2 Heat's stage, stage id / kind 0.
Strike's 1st groove stage = Strike (1G)'s prison, stage id 18, an added BAG1 stage on host kind 0
(g_AddedStageTrack 17).

Branch `claude/ws-heat-strike-20261118` (worktree `.claude/worktrees/heat-strike-groove-rendering-665efa`), base
local `candidate-20261110` cf3d5c4 with `claude/ws-shorty-sky-20261116` (e332de1) merged in (c6ccbaa): that branch
limits the edge cull to Shorty's stage and the prison and turns Shorty's panorama with the wide view; it is not in
candidate yet. Not pushed, not in canonical Studio, not in candidate.

## Baselines

- Retail USA: Exe_FrameUpdateB (8002F1EC) admits a stage object when its ORIGIN projects within r = K / otz of the
  512 x 240 picture, K = g_StageCullScale[kind] (80052E1C: 0xC0000 for kind 0, 0x240000 for Shorty's kind 5), and
  rejects any origin whose projection sets a GTE error bit. Polygons are never clipped: one with a corner at the
  GTE's +-1024 clamp, or more than 1023 x 511 px, is dropped by the GPU.
- CE candidate cf3d5c4 (reference image for this task): the 2026-11-13 edge cull admits x-saturated objects within
  K/SZ3 on EVERY stage with WIDESCREEN on.
- ws-shorty-sky (e332de1, merged here): that admission only on Shorty's stage and the prison; Heat's stage retail.

## Diagnosis

Own emulator `C:/workspace/ds_ws_heat_strike_20261118` (MCP 2445, 16:9, private card); reference image = copy of the
cf3d5c4 candidate at `C:/workspace/ws-heat-strike-20261118/ref`; Debug Stage Select, P1 CPU 80, Heat vs Comet.
Scripts in `runtime/` (drivers `sboot.py` + `notes/gaso_port/runtime/drv.py`), shots/JSON in `runtime/shots/` (PNGs
are git-ignored; JSON kept). Same-moment A/B throughout: a state is saved in Game_Main after VSync and 6 frames are
drawn per arm from it. Bands = buffer x 0-63 | 64-447 | 448-511.

| Test (reference image) | Heat's stage (0) | Prison (18) |
|---|---|---|
| `diag.py`: every object admitted / mesh box cull off / both, vs built | 0 px at 10 moments | up to 16,306 band px at 3 of 10 |
| `ksweep.py`: K x 2/3/4/6 vs every object admitted | 0 px at 16 moments, every arm | x1 lost 1,500-30,000 px at 6 of 14; x2 left 1,513/3,489 at 2; x3, x4, x6: 0 at 14 |
| `rflag.py`: CE routine vs retail FLAG test | 0 px at 16 moments | - |
| `edge.py`: primitives ending exactly at x 64 / 448 | none from the stage | none |
| `wide.py`: same moment at x scale 0.8 (g_ViewAspectX store 80056674 nopped) | matches the 16:9 picture | - |
| `dropshots.py`: polygons the GPU drops covering >= 300 band px | 8 of 26 frames (2,016-22,554 px) | 0 band px at 10 (diag) |

- **Prison: culling.** Its cell-block objects reach far from their origins; with host stage 0's K the wide view drops
  walls, ceiling and lights in the bands (`shots/sheet_d18_forced.png`: left = built, right = every object).
- **Heat's stage: almost no culling loss on the candidate** (which still admitted saturated objects there): 0 px at
  42 moments. On the ws-shorty-sky rule (retail on Heat's stage) it lost a far right object once in 8 (559 px), so
  Heat's stage needs the saturated admission back. Its visible band defects are the H4 class of
  `notes/widescreen_edges_20261113/HANDOFF.md`: near floor/girder polygons with a corner at the GTE clamp that the GPU
  drops (`shots/sheet_drop0.png`, green outlines; e.g. the bottom corners in drop0_00/01). Retail drops the same
  polygons at 4:3, where they mostly lie outside the picture. The long full-width green lines in drop0_02..07 are
  effect quads ~1,850 px wide (packet buffer) that retail drops at 4:3 as well. No culling change can fix those.

## What changed

**CE_WsCullFlag** (NEW CE CODE, `tools/widescreen/resident.S`, 120 of its 120 bytes at 8004BD18; receipt
`decomp/widescreen/resident.json`; called at 8002F314, unchanged call site). With WIDESCREEN on:
- **Strike (1G)'s prison** (kind 0, g_AddedStageTrack 17): sets the caller's s1 (K: loaded once per frame at 8002F298,
  only read by the divu in the bltz delay slot, reassigned at 8002F42C) to 0x240000 for every object, three times
  0xC0000 and retail's own value for Shorty's stage, and rejects only a divide overflow (FLAG bit 17, origin at the
  camera); x/y-saturated origins go to the caller's range test with their clamped sx/sy and r = K/otz.
- **Heat's stage** (kind 0, track 0): Shorty's rules, K unchanged (x-saturated admitted within K/SZ3, y-saturated and
  divide overflow rejected), i.e. what the candidate already did there.
- Shorty's stage: as e332de1. Every other stage, and WIDESCREEN off everywhere: retail's sign, s1 untouched.
- Stage test: `track & 0xEE` is 0 for tracks 0 and 17 (host stage 0 only ever holds 0, 17, 24..27,
  `test_host_stage_0_tracks`); one `lui` serves both globals; a `sll v0,v0,14` exit gives the sign of bit 17 for the
  prison and for values whose bit 17 is known clear; `cull_shorty` doubles as a delay slot.
- Iterations, all built and gated: build 2 = prison K x 3 with the saturated bound (59 of 60 moments matched every
  object admitted; one near walkway wall, `shots/sheet_n18_5.png`, from a saturated origin); build 3 = prison rule
  above (30 of 30); build 4 = the prison's rule on Heat's stage too (30 of 30, but 1.3-1.9 % slow frames, mean CPU
  +6k: rejected); build 5 = final.

Readable C: `decomp/main_executable/readable/stage_visibility.c`; annotation of Exe_FrameUpdateB (K in s1) in
`decomp/main_executable/annotations.json`.

## Evidence

- `tools/test_widescreen.py`: 21 OK (5 new: s1 = 0x240000 only for the prison with WIDESCREEN on, 23 (kind, track)
  pairs x 8 FLAG values x both aspects, v1 kept; the prison rejects only bit 17 (11 FLAG values incl. x+y saturated);
  no-error values stay non-negative everywhere; the shared high half; the track mask admits only 0 and 17 of the
  registered tracks). Heat's and Shorty's x-saturated (GTE) path is not runnable in unicorn.
- Build 5 (`build5.log`): gate 842 OK, BAG1 compatibility passed (12 ports), test image
  `BAG2_build/tests/ws-heat-strike`; every resident slot in the built SLUS equals the receipt, 8002F314 = jal
  CE_WsCullFlag, nop, bltz.
- Runtime, build 5 / 3 (same routine for the prison): prison `diag.py m18` every object admitted = built at 30 of 30
  moments (0 px); Heat's stage `diag.py f0` 30 of 30 (0 px). `kcheck.py`: s1 after the call = 0xC0000 off /
  0x240000 on (prison, track 17), 0xC0000 both (Heat's, track 0), 0x240000 both (Shorty's, retail value).
- Smoke, cold boots, WIDESCREEN on (`modes.py`): VS on stage 0 ALL PASS (g_AddedStageTrack 0); VS on stage 18 runs in
  the prison (`shots/vs_18.png`, track 17; the script's "stage == 18" check fails by design: the prison's stage
  record kind is its host 0); ONE PLAYER campaign first match ALL PASS.
- Frame cost (`perf.py`, accurate CPU, WIDESCREEN on, 100 s; ticks, budget 141,500):
  | | CPU mean | p95 | slow frames |
  |---|---|---|---|
  | Prison, reference | 104,055 / 104,540 | 110,035 / 110,131 | 0 / 0 |
  | Prison, build 3/4/5 | 107,445 / 107,077 / 106,935 / 105,972 | 112.4k-113.2k | 0 |
  | Heat's, reference | 113,713 / 116,185 / 114,504 | 125.9k-127.7k | 0 / 0 / 0 |
  | Heat's, build 4 (rejected) | 120,553 / 121,034 | 131.7k-132.5k | 19 / 28 |
  | Heat's, build 5 | 116,325 / 113,593 / 115,710 | 125.5k-128.9k | 6 / 0 / 2 |
  On Heat's stage build 5 applies the same rule as the reference image; free-running runs see different moments
  (see notes/ws_shorty_20261116 "Measurements": a paired test there showed such differences are noise). Not paired here.

## Part 2: near-plane clipping on Heat's stage (user: "Yes, try it", 2026-11-18)

The corner wedges on Heat's stage are polygons near the camera that the PS1 cannot draw: a corner projected beyond the
GTE's +-1024 range (clamped) or a triangle over 1023 x 511 px (dropped by the GPU). Retail never clips polygons.

### What it is (NEW CE CODE)

- `tools/stage_speed/near_clip.c`: CE_HeatClip_Post (hooked into Heat's post-draw callback; runs the stage's own effect
  pass first) and CE_NearClip_Stage, generic over FT3/FT4/GT3/GT4 meshes (types 10/11/26/27, no seam vertices). With
  WIDESCREEN on, per drawn root stage object: a bounding-box pre-test (8 RTPS; quiet when wholly in front and small
  enough for the GPU, or off the picture), then every vertex once into a cache (view position + SXY), then per packet:
  written this frame? (its corners equal the cached SXY, else not linked: skip), clamped corner or GPU-dropped
  triangle? -> clip in view space against the near plane and a 992 x 480 guard band (Sutherland-Hodgman, UV and colour
  interpolated), project by RTPS with an identity matrix (unclipped corners land on the renderer's exact pixels), cull
  back faces, emit a fan of FT3/GT3 packets linked right after the original, neutralise the original (corners 1/2 2047
  lines apart). Frame-time guard: no object is started once the frame is 56,000 ticks old (Game_Main's frame start
  8005E68C, Timer_Get32 800227EC): measured, the hook runs 25-37k ticks in and the rest of the frame takes up to 82k
  (`runtime/frame_phases.py`, `shots/ph8.json`), budget 141,500. Design follows the unfinished Shorty tunnel clipper
  (uncommitted, `C:/workspace/ws-shorty-20261116/tools/stage_speed/tunnel_clip.c`); that one could move onto this
  source with its own object list.
- Where it lives: Heat's overlay has no unreachable code (`runtime/overlay_reach.py`: everything reached but a 1.8 KB
  data tail) and RAM right after its BSS holds other data during a match. `tools/heat_near_clip.py` grows BUST2.BIN
  entry 234's overlay item: retail 0xAC86 bytes, the 0x1364-byte BSS as zeros (header BSS 0, as the ports' packages),
  then the code at 801E71A8..801E8B74 (6,604 bytes), below PACKAGE_LIMIT 801E9DA4 (Gas-O's package end, proven safe in
  VS loading; docs/PORTING_BAG1.md). Hook (guarded, written by the generator like tools/hiro_jp.py's overlay calls):
  801E51F4 `jal 801DC2D4` -> `jal CE_HeatClip_Post`. Runs in tools/build.py after the Ghidra edits, before the relink;
  the relink retargets the clipper's six executable globals (checked: `runtime/live_clip.py check`, fixups equal the
  build). Receipt: `decomp/stage_overlays/heat_near_clip.json`.
- Decompiled (project rule): Heat's post-draw callback 801E51EC and effect pass 801DC2D4 (+ 801DCFBC fade quad),
  `decomp/stage_overlays/readable/heat_post_draw.c`, annotations in `decomp/stage_overlays/annotations.json`.
- `tools/gte_model.py` now models RTPS (UNR divide); cross-checked against `test_mesh_draw_skip.rtps` (2,000 cases).

### Evidence

- `tools/test_heat_near_clip.py` (9 tests, run by ce_build before every community build): the installed code in unicorn
  with the retail exe and Heat's retail overlay, random scenes (near cameras, all four types, stale packets, garbage and
  true boxes, wrong tags, meshes over 96 vertices, seams, other types), every changed byte equals a Python port of the
  algorithm; pieces never dropped by the GPU (818 pieces, guard band overshoot <= 6 px of the 15 px margin); WIDESCREEN
  off and far scenes change nothing; a short packet buffer keeps retail; a late frame stops the clipper; with true
  boxes the box test only skips meshes with nothing to redraw or only off-picture pieces; the hook and grown overlay.
- Build 9 (`build9.log`, gate 842 OK, BAG1 compatibility passed), BIN sha256
  `a62321f5e95ec126680f96502767c1a56afe686e745ab75a7b73e22187aae56c`; build 10 (`build10.log`) = the same sources with ce_build running
  test_heat_near_clip.py first: 9 tests OK, gate 842 OK, the same BIN sha256 (deterministic).
- Same-moment A/B on build 9 (`runtime/clip_ab.py`, Game_Main's rand() nopped in both arms so they replay alike;
  `shots/e9.json`): 20 moments, the clipped arm has **0 dropped stage polygons** in every band; retail lost 27-2,458
  band px at 5 of them. Differences only where retail dropped polygons (`shots/sheet_e9_clip.png`,
  `shots/zoom_e9_corners.png`: the near girder corner and floor plate now drawn). Still dropped in both arms, as in
  retail at 4:3: full-width effect quads ~1,850 px wide (moments 11, 15, 18).
- WIDESCREEN off (`shots/off9.json`): 0 px different at 10 moments, identical polygon counts.
- Code intact in RAM after 60 s of a match. Smoke on build 9: VS stage 0 ALL PASS, VS prison runs (track 17), campaign
  first match ALL PASS.
- Frame cost, Heat's stage, accurate CPU, 100 s (ticks; budget 141,500):
  | | CPU mean | p95 | max | slow frames |
  |---|---|---|---|---|
  | reference (no clipper) | 113.7k / 116.2k / 114.5k | 125.9k-127.7k | 134-135k | 0 / 0 / 0 |
  | build 5 (no clipper, this branch) | 116.3k / 113.6k / 115.7k | 125.5k-128.9k | 131-149k | 6 / 0 / 2 |
  | build 6 (first clipper) | 144.8k / 139.8k | 169-181k | | 864 / 717 (58 / 48 %) |
  | build 8 (box test, inline scan) | 125.5k | 150.2k | 162.5k | 168 (11 %) |
  | **build 9 (vertex cache, specialised walk, guard)** | **120.8k / 119.4k** | **130.8k / 130.7k** | 147.8k / 147.3k | **8 / 6 (0.5 / 0.4 %)** |
  Profile on 40 real frames (`runtime/clip_profile.py`, `clip_classes.py`): ~117 packets walked a frame, ~6 redraws,
  redraws spread over ~20 objects (no short object list would help); build 9 ~37k instructions a frame.

## Part 3: tighter frame-time guard (user: "Tighten the guard", 2026-11-18)

FRAME_LIMIT 56,000 -> **48,000** (`tools/stage_speed/near_clip.c`; the constant is the `li a1, limit + 1` at 801E7300,
so each limit was tried by RAM patch on the build-9 image before rebuilding).

- Free-running 100 s runs (`runtime/perf_guard.py`, accurate CPU) were dominated by run-to-run noise: with the clipper
  off the same image had 13 and 2 slow frames; 56k 10 / 9, 48k 0 / 0, 40k 0 / 1.
- Paired (`runtime/paired_guard.py`, `shots/paired_pg1.json`): 5 moments from the opening on, 200 frames each, the
  same saved state replayed per setting with Game_Main's rand() removed, accurate CPU:
  | guard | slow frames | CPU mean | CPU max |
  |---|---|---|---|
  | clipper off | 2 | 117,080 | 142,538 |
  | 56,000 | 7 | 122,573 | 145,646 |
  | **48,000** | **2** | **119,389** | 142,607 |
  | 40,000 | 2 | 118,032 | 142,607 |
  All slow frames are in the opening sample (beat 39); the 2 with the clipper off are the game's own.
- What 48k gives up (`runtime/guard_trips.py`, 60 sampled frames each): the guard stops the walk before its last object
  in 19 of 60 frames at 56k and 34 of 60 at 48k (objects later in the stage list stay retail in those frames). Same-
  moment A/B at 48k (`shots/g48.json`, 20 moments): moment 2 and most of 18 still clipped; moment 0 (beat 44, the
  opening, the heaviest stretch) no longer is (2,416 + 1,638 band px stay dropped, as in retail). So the corner wedges
  can still appear during the opening shots, where frames are already near the budget.
- Build 11 (`build11.log`): FRAME_LIMIT 48,000 in the source, test_heat_near_clip 9 OK, gate 842 OK, BAG1 compatibility
  passed, BIN sha256 `01c6447a98bb9c3bb3085bbf1934456d6a12d8ed9ca80002c8ecaa225658bc1c`; installed guard word
  `3405BB81` (li a1, 48001), relink fixups equal. Free-running on build 11 (`perf_guard.py`, 2,990 frames each):
  clipper off 2 and 11 slow frames, 48k 0 and 0; one `perf.py` run (it samples every other frame) had 23 slow frames
  (1.5 %), an outlier among the free-running runs, which differ in the CPU dancers' random moves. VS stage 0 ALL PASS.

## Not done / limits

- With the 48k guard Heat's stage costs ~2.3k CPU ticks a frame on average and no slow frame beyond the game's own in
  the paired test; in the heaviest stretch (the opening) the clipper often stops early, so wedges can show there. Not
  measured on real hardware (the guard reads the real timer, so it adapts; the 82k "rest of frame" bound may not).
- The full-width effect quads (~1,850 px) stay dropped, as at 4:3 in retail.
- Shorty's tunnel and the prison are not clipped by this (the prison showed no dropped band polygons at 10 moments).
- Not in canonical Studio: `patches/ghidra/edits.json` in this worktree holds the two Shorty sky edits staged offline
  (`draw_speed_studio.py --offline`), uncommitted as on ws-shorty-sky. Integration: under the Studio lock
  `python tools/draw_speed_studio.py --apply`, export, candidate build. The CE_WsCullFlag change needs no Studio
  edit (installed at final link).
- Not run: real hardware, Dance View, Fever/win/lose shots on these stages, a campaign match on Heat's stage itself
  (VS and Debug Stage Select only), a paired frame-cost test.
- Isolated build environment: `BAG2CE_MAIN` = this worktree; `BAG2_build/generated` copied from
  `C:/workspace/robo-giant-20261114` (cf3d5c4); `candidate`, `ghidra`, `memorycards` junctions to the primary;
  `extracted`, `roms` and `tools/toolchains` junctions; ignored `tools/assets` files copied; `BAG2_MIPS_BIN` set.
  Receipt-hashed sources were CRLF-mirrored for the builds (`crlf_mirror.py apply`, 37 files) and restored before
  commit; generator CRLF-only rewrites of tracked patches were checked out. `build_retry.ps1` retries while another
  session holds the shared Studio lock (build 3 waited 9 attempts).

## Candidate integration (2026-11-18, user: "Integrate it into candidate and build")

- Attribution (user rule of 2026-11-18, ZippyVirus only): the branch's own four commits were reworded without the
  Co-Authored-By line before merging (messages only, trees identical): c6ccbaa, 49401e4, ad2e284, 5e7af1a. The
  claude/ws-shorty-sky-20261116 commits are unchanged.
- Merge b9d0317 into `candidate-20261110` (was 493682a; worktree C:/workspace/candidate-build-20261112): no conflict.
- Live Studio (`studio_import_shorty_sky.py`, under the ghidra lock, BAG2CE_SCRIPT_ROOT = primary checkout): export
  equal to 493682a in all 94 components; draw_speed_studio plan = exactly the two Shorty edits (panorama window and
  sprite routine), applied and saved; re-export differs from 493682a only in Shorty, byte-equal to the offline-staged
  image the branch's test builds used. patches/ghidra/edits.json committed with that Shorty component (CRLF kept).
  The clipper (generator) and CE_WsCullFlag (final link) need no Studio edit.
- Receipts in this checkout: the shared C receipt (BAG2_build/generated/c_source/applied.json, 2026-11-17) predated
  the select-screen C of today's candidate; re-synced with `studio_c_sync.py` (C sync under the lock, Studio export
  unchanged in every component). The timing receipt wants the committed LF game-flow headers; this checkout had CRLF
  copies, rewritten to the committed bytes before the sync.
- Build `ce_build.py build --experiment community --out BAG2_build/tests/candidate-20261118d` (`candidate-20261118d.log`,
  `build_candidate.ps1`): pre-build tests incl. test_heat_near_clip 9 OK, gate 863 tests OK, BAG1 compatibility checks
  passed for all 12 ports. BIN sha256 `832ABF669CDAAFE8434D8453A76CC963F0BA1ED543A8C948C4EF825AC4678C3F`. Resident
  slots equal the receipt; Heat's overlay item 0xD9BC bytes, BSS 0, hook jal CE_HeatClip_Post, guard li a1,48001, the
  appended code equal to the relinked receipt. Mirrored into C:/Bust a Groove 2 CE/BAG2_build/candidate (robocopy
  /MIR; was A557C281) and copied to OneDrive by sync-rom.ps1 (SHA256 verified).
- Cold boots of BAG2_build/candidate (own DuckStation, MCP 2445; this checkout's runtime copy, whose sboot.py now picks
  STAGE SELECT on DEBUG row 1 after the PAGE row): Heat's stage clipper A/B (`shots/cand0.json`, 8 moments): moment 3
  clipped (retail lost 309 + 245 band px), the opening moment 0 left to retail by the 48k guard, no other difference;
  prison every object admitted = built at 8 of 8 moments; VS stage 0 ALL PASS (track 0), VS prison runs (track 17;
  the stage-id check fails by design), VS Shorty's stage ALL PASS, ONE PLAYER first match ALL PASS.
- Not pushed; primary checkout's main not changed. Not run on the candidate: Fever/win/lose shots, Dance View,
  endings, hardware.
