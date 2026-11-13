# Handoff: widescreen edge rendering (written 2026-11-13)

For a fresh session. This is a plan, not a finished change: nothing was built, patched or tested at
runtime. Section 2 is static analysis done for this plan; section 3 lists what is still unknown.

## 1. Goal

**User request (2026-11-13).** With Options > TWEAKS > WIDESCREEN on and the picture shown at 16:9 (a
console's TV stretch or DuckStation's aspect setting), everything drawn outside the usual 4:3 pillarbox
area must render correctly. Test case: Shorty's 2nd Groove stage, which "does not render completely beyond
the pillarbox when inside the tunnel".

**What "beyond the pillarbox" means in the frame buffer.** Console and emulator show the same 512x240
buffer; only the stretch differs, so one fix serves both. With WIDESCREEN on, a 3D frame's camera x scale is
1.2 instead of 1.6 (`g_ViewAspectX` 0x199A -> 0x1334, `Camera_BuildView` 80017A50). The central 4:3 of the
stretched picture is buffer x 64..447. The **edge bands are buffer x 0..63 and 448..511**: world space that
a 4:3 player never saw. Half field of view: tan = 256 / (scale x 384), so 22.6 degrees at 4:3 and 29.1
degrees widescreen, i.e. 1.333x wider at every depth.

**Consequence.** Every test done after projection against 0..511 stays correct, because the buffer is
still 512 wide. What can break is anything that reasons in view or world space, or that the artists and
scripters tuned to what a 4:3 camera could see.

**Done means.**
- Shorty's stage (stage 5), whole tunnel phase, WIDESCREEN on: no missing scenery in the edge bands, in
  every camera shot of that phase. The user reviews a contact sheet of 16:9-stretched frames.
- The same audit run on every other stage and 3D screen, with each finding fixed or listed as a limit.
- WIDESCREEN off draws exactly what it draws today.
- No stage loses frame rate against today's widescreen build.

## 2. What the code does today (static, Studio/retail addresses)

BSS globals move by +0x14A0 at the final link; code addresses do not. Resolve globals through the tools
rather than hardcoding the relinked value. Helper scripts used for this section are in `static/`.

### 2.1 Stage object visibility: `Exe_FrameUpdateB` 8002F1EC  [Confirmed, listing]

Listing: `notes/context_packs/8002F1EC.md`. Per frame, after the stage's pre-draw callback:

```
K = g_StageCullScale[stage kind]            80052E1C, u32 per stage
for i in 0 .. stage[1]-1:                    stage = *g_StageObject (8008A2C8)
    vis[i] = 0
    p = translation of MATRIX stage[0x28] + i*0x20      (low halves of +0x14/+0x18/+0x1C)
    otz = RotTransPers(p, &sxy, &dummy, &flag)          with g_CameraView loaded
    if (unsigned)(otz - 0x60) >= 0x1000: continue       8002F300  view z under 384 or over ~16,760
    if flag < 0: continue                               8002F318  GTE error bit (see below)
    r = K / otz                                         8002F320  (break at 8002F330 if otz == 0)
    if -r < sx < r + 0x200 and -r < sy < r + 0xF0: vis[i] = 1
stage kind 5:  if *(s8 *)0x801E67D8 != 0: vis[4..7] = 1         8002F3D8
stage kind 6:  if *(u8 *)0x801E53C7 != 0: vis[1] = vis[2] = 1   8002F3F4
stage kind 12: vis[0] = 1                                       8002F414
for each root object (stage[0x20], next at +0x9C), index i:
    stage[0xC][i] = vis[i]                              the result is readable here at runtime
    if vis[i]: FUN_80013430(object, stage[0x28] + i*0x20, stage[0x30] + i*0x10)
               n += Stage_DrawNodeList(object, stage[0x10] + n*2, stage[0x14] + n)
    else:      n += stage[8][i]
```

- `g_StageCullScale`: 0xC0000 for every stage except **stage 5 (Shorty) = 0x240000**, three times larger.
  The developers already had to loosen this stage.
- The tested point is the object's **origin**, not a bounding centre.
- The x and y range tests get more lenient under widescreen (projected x shrinks toward the centre, r does
  not). They are not the suspect.
- The depth tests do not use the radius at all. An object whose origin is nearer than view z 384, beside
  or behind the camera, is dropped however large it is. `flag < 0` is the GTE error bit: it includes the
  divide overflow (z under H/2 = 192) and x/y saturation at +/-1024.
- The retail fix for such cases was a hand-written forced list (stages 5, 6, 12). For stage 5 it is tied
  to the overlay flag 801E67D8 (section 2.3).
- `Stage_DrawNodeList` also reads one visibility byte per node from `stage[0x14]`
  (`decomp/main_executable/readable/model_nodes.c`). Who writes those bytes is not traced.

### 2.2 Dancer test: FUN_8002BEB4, 8002C37C..8002C420  [Confirmed, listing]

Same shape: point = actor +0x810/+0x814/+0x818, same depth and flag tests, r = 0x24000 / otz, same
0x200 / 0xF0 bounds. `static/scan_screen_tests.py` finds only these two tests of this form in the executable.

### 2.3 Polygons  [Confirmed for the first renderer only]

Vertex transform 80035F60 (RTPT; stores screen xy and z, never reads the flag). Primitive renderer
80036230 rejects back faces only (NCLIP, MAC0 <= 0) and sorts by the mean of two z values. There is no
per-polygon screen or near-plane test, so the only limits are the GTE's x/y saturation and the GPU's
1023x511 maximum primitive size. The other 31 renderers (to 8003804C) were not read.

### 2.4 Shorty's stage: stage 5, BUST2.BIN entry 242  [Confirmed static; meaning of the flag Likely]

Overlay = `/242/0` (DBI_, 12-byte header, base 801DB1B8); Studio component `/CE Workspace/Stages/Shorty`.
Model `/242/10` (45 nodes), camera/animation block `/242/11`.

- Stage tables, index 5: update 80052F10 -> 801E2DAC (calls 801DB388); pre-draw 80052F44 -> 801E2DCC
  (calls 801DB430, then exe 80022D48); post-draw 80052F78 -> 801E2DF4 (empty); init 80055F98 -> 801E2E14.
- 801DB430 is the stage's step dispatcher. Step = byte 801E4AA4 (+1 when 801E6643 == 1), stored at
  801E4365; steps 5..15 go through the jump table at 801DB1BC.
  **Step 11 (801DB5B0) sets 801E67D8 = 1; step 15 (801DB610) clears it** and resets other phase flags.
- While 801E67D8 == 0 the pre-draw runs 801DC90C, 801DCB28, 801DF464, 801E0D70(1). While it is 1 it
  skips those, runs a counter at 801E4366 and sets exe 8005E6B4 = 1 and byte 8005E4C4 = 1 (the flag that
  makes `Camera_BuildView` use a quarter of the camera height term).
- So 801E67D8 marks one scripted phase, in which the executable forces objects 4..7 visible. That this
  phase is the tunnel is **Likely, not confirmed**: confirm it at runtime first.
- The overlay draws a lot itself: 11 `SetPolyFT4` sites, 7 billboard calls (8002DB48 x2, 8002DDE4 x4,
  8002E2E4 x1), 3 `RotTransPers` sites. 801E1394 has its own 0x100 / 0x200 / 0xF0 screen test.
  `static/ovl_funcs.py` lists which routine does what.

### 2.5 Widescreen pieces that matter here

- Billboards are narrowed under widescreen (`g_BillboardMagic`, 6.4 -> 4.8) so they keep their shape. A
  billboard the stage uses as a screen-filling backdrop would then stop exactly at buffer x 64 and 448.
- Resident widescreen code is hand-written MIPS in vacated table slots (`tools/widescreen/resident.S`,
  `tools/widescreen.py`, receipt `decomp/widescreen/resident.json`); the executable has no free code
  space. Read `decomp/widescreen/README.md` before adding resident code.
- The earlier stage sweep called Shorty's stage clean ("mountain panorama"). It sampled moments, not the
  tunnel phase, and ran before the full-width rule. Treat no stage as cleared by it.

## 3. Unknown: why the tunnel is incomplete

Not reproduced for this plan. Candidates, most likely first:

| # | Cause | Why it fits | Decided by |
|---|---|---|---|
| H1 | Objects outside the forced set 4..7 are dropped by the origin depth test while part of them is inside the wider view | Tunnel walls sit beside the camera; the forced list was tuned for 4:3 | E1 |
| H2 | Something the overlay draws or gates itself: its quads, a billboard used as a backdrop, per-node visibility bytes in `stage[0x14]` | Lots of stage-drawn geometry; a billboard backdrop would end exactly at x 64 / 448 | E2, gap position |
| H3 | The tunnel model ends there: the set was only built as wide as a 4:3 camera sees | Common for scripted PS1 sets | E3 |
| H4 | Polygons near the camera lost to GTE saturation or the GPU size limit | No per-polygon clipping exists (2.3) | E2 |
| H5 | The hole also exists with WIDESCREEN off, just out of frame | Baseline check | E0 |

## 4. Plan

### Step 0: set up

Section 6 has the working rules. Base: local branch `candidate-20261110` (dcc840b when this was written;
check it is still the head). Read `AGENTS.md`, `docs/BUILD_WORKFLOW.md`, `docs/MULTI_LLM_WORKFLOW.md`,
`docs/GHIDRA_WORKFLOW.md`, `decomp/widescreen/README.md` and
`notes/integration_widescreen_20261101/HANDOFF.md`.

### Step 1: reproduce and measure (no code change)

- **E0 capture.** Cold boot, WIDESCREEN on, a match on stage 5 (Debug Stage Select, or VS with BAG2
  Shorty's stage). Poll the stage step byte and 801E67D8; record at which song section the flag phase
  starts and ends, and whether that is the tunnel. Capture the buffer through the phase. Mark columns 64
  and 448 on each frame and note which columns are wrong. Take the same moments with WIDESCREEN off
  (same-moment pairs: `notes/integration_widescreen_20261101/ws_bio_ab.py`). Use the 16:9 stretch in
  `ws_common.py` `snap` for sheets the user will look at.
- **E1 visibility.** During the phase, log `stage[0xC][0..stage[1])` each frame: which objects are off
  while the hole shows. Then force every object visible and capture again. For a quick look, a live patch
  must NOP the six reject branches 8002F308, 8002F318, 8002F340, 8002F34C, 8002F360, 8002F36C **and the
  `break` at 8002F330** (otz is 0 behind the camera; leaving the break in crashes the game). A wrong live
  patch has crashed the emulator before, so take the evidence from a test image with the same edit.
  Holes gone means H1. Also log the per-node bytes at `stage[0x14]` and find their writer.
- **E2 primitives.** If holes remain with everything forced on: capture the ordering table
  (`notes/widescreen_20261101/ot_capture.py`, `ot_walk.py`) or a GPU dump and check whether primitives
  covering the hole were queued. Queued but not drawn means H4. Not queued means H2 or H3. If the gap
  edges sit exactly at x 64 / 448, look at the stage's billboards first.
- **E3 model.** Export entry 242 (`tools/bag2archive.py`, folder `stages/242`), take the captured
  `g_CameraView`, and project the mesh offline at scale 1.2: do any triangles land in the edge bands
  where the hole is? None means H3.

Write the result of each experiment into the task notes before choosing a fix.

### Step 2: decompile what the fix touches (project rule)

Readable C checked against current bytes, annotations with evidence, Ghidra renames, in the same task:
- `Exe_FrameUpdateB` 8002F1EC in full (today only a comment in `battle_support.c`), the table 80052E1C,
  the forced lists, the dancer test in FUN_8002BEB4, and FUN_80013430.
- In `Stages/Shorty`: the step dispatcher 801DB430, the flag 801E67D8 and whichever draw routine step 1
  implicates.
- Refresh the context packs (`python tools/context_pack.py`).

### Step 3: fix, by cause

Keep it native in style (user rule: features as if the developers added them; re-layout over hooks) and
make WIDESCREEN off take the unchanged path.

- **H1.** Leave the x/y range tests alone; they are already safe. Options, smallest first:
  1. A widescreen forced-visible mask per stage and phase, generalising the retail lists for stages 5, 6
     and 12. Small, data-driven, but each stage needs its mask found by the audit.
  2. A depth test that respects the object's size (accept when view z + radius is in range), used by
     both the stage and the dancer test. General, needs new resident code and space for it.
  3. Draw every object when WIDESCREEN is on. Simplest, costs frame time.
  Measure 3 first as an upper bound (`tools/frame_profile.py`; Comet's stage is already at 30 fps), then
  prefer 2 if it fits and holds frame rate, else 1.
- **H2.** Fix the specific routine in the stage overlay through Studio: a backdrop billboard keeps the
  4:3 magic for that call; a 4:3 constant in a stage quad gets the widescreen value; a visibility script
  gets a widescreen case.
- **H3 / H4.** Code cannot show geometry that does not exist or that the hardware drops. Stop and bring
  the user the frames and the options (extend the stage mesh at build time, a camera mitigation for that
  phase, or accept and document). Do not pick one silently.

### Step 4: make it general (the audit)

Build one harness that, per stage, runs a match with WIDESCREEN on and captures frames across the whole
song twice: the normal build, and a diagnostic build with every stage object and dancer forced visible.
Any difference between the two is a culling hole, found without eyes. Then make 16:9 contact sheets with
the 64 / 448 columns marked for the things only eyes can find (H2, H3).

Cover: the 13 native stages (Pander's three variants), every ported stage (they draw through
`Model_DrawTreeTyped` 8002A00C and their own overlay draw; check those paths for their own tests), Fever
Time, win/lose shots, solo and attack camera shots, Dance View and the endings. Run
`static/scan_screen_tests.py`-style scans over the stage and character overlays to list every
projected-point screen test up front.

### Step 5: verify

- Stage 5 tunnel phase, before/after sheets, WIDESCREEN on. The user reviews them.
- WIDESCREEN off: same-moment frames identical to the base build, and the `stage[0xC]` log unchanged.
- Frame rate per stage against the current widescreen build; packet-buffer and ordering-table headroom
  when more objects draw (packet halves are 0x4B80 bytes; the HUD converter already depends on that room).
- `tools/test_widescreen.py`, the Options style tests and the port gate
  (`tools/check_port_compatibility.py` through `ce_build.py`) pass. Add a regression test that executes
  the new visibility code on recorded tunnel inputs.
- Ordinary one-player campaign load of stage 5 as well as Debug Stage Select and VS.
- Cold boot of the test image. Record evidence and limits in this folder's notes.

## 5. Decisions that belong to the user

- H3 or H4 outcomes (step 3).
- Whether a per-stage mask (option 1) is acceptable if the general test (option 2) does not fit or costs
  frame rate.
- Promotion to candidate, main or a release.

## 6. Working rules and pitfalls

- Own worktree and branch from `candidate-20261110`. Own DuckStation instance on a free MCP port with a
  private memory-card copy; never the shared 2346, which serves one session at a time. Cold boots only.
- MCP `set_setting` cannot change aspect. Either use a portable runtime with `settings.ini`
  `[Display] AspectRatio = 16:9`, or work in buffer space and stretch captures. Never turn on DuckStation's
  own Widescreen Rendering hack: it is a different feature and would mask the result.
- Test images under `BAG2_build/tests/<task>` (`ce_build.py build --experiment community --out ...`).
  Do not rebuild `BAG2_build/candidate`, push or publish. Never skip or weaken the port gate.
- The canonical Studio may hold another task's uncommitted edits (the song-title HUD work of 2026-11-12
  was in live Studio and untested). Export and check before importing; only one session holds the
  Studio lock.
- Worktree setup: `BAG2_build` and `extracted` junctions with PowerShell `New-Item -ItemType Junction`;
  copy the git-ignored `tools/assets` and `mkpsxiso.exe`; set `BAG2CE_MAIN` to the worktree and
  `BAG2_MIPS_BIN` to `C:/Bust a Groove 2 CE/tools/toolchains/psn00bsdk-0.24/bin`; mirror the main
  checkout's line endings (`notes/widescreen_20261101/lf_normalize.py`).
- A build fails with "Cannot open output image" while an emulator has that image mounted. Never let a
  test continue after a failed build; check the hash changed.
- Python in a Bash heredoc eats backslashes in Windows paths.
- `notes/widescreen_20261101/HANDOFF.md` is stale; use the README and the integration handoff.

## 7. Files

- `static/extract_stage242.py <repo> <outdir>`: writes entry 242's sub-items.
- `static/ovl_dis.py <e242_0.bin> dis <addr> <count>` / `refs <lo> <hi>` / `jals`: overlay disassembly,
  references to an address, calls into the executable.
- `static/ovl_funcs.py <e242_0.bin>`: per routine, which draw calls and screen constants it uses.
- `static/scan_screen_tests.py <SLUS_011.59>`: routines that project a point and compare with 0x200 / 0xF0.

## 8. Results of the 2026-11-13 execution session (read this first)

Task branch `claude/epic-hopper-5838e9`, base `candidate-20261110` (dcc840b). Test images (under `BAG2_build/tests/`, not
candidate): `ws-edges-ref` = copy of the existing candidate (before), `ws-edges-base` = fresh build of the branch (same code),
`ws-edges-fix` = with the fix. Emulator: own portable DuckStation, MCP 2348, private card copy, cold boots only.
Scripts: `runtime/` (e0_boot, e0_monitor, e1_force, e1_perobject, e2_ot, ot_scan, audit, audit_all.sh, fps).

### Measurement pitfall that invalidated the first experiments
A frame built at the 8002F418 breakpoint is on screen only after **4 `frame_step`s**, not 1 or 2 (a hide-all control
showed no change at steps 1-3 and a full change at 4-5). Compare arms that both stop at the breakpoint and differ only in
the write. Results before this was found (forced visible "changes nothing", polygon-patch tests) are void.

### E0: reproduced, WIDESCREEN on, stage 5 (Debug Stage Select, P1 CPU 80)
The tunnel is stage steps 11..14 and `801E67D8` = 1 there (confirmed: step 11 sets it, 15 clears it; the log of
33 objects per frame is `runtime/*_log`, the printed samples are in the session). Edge-band hole: in a left-wall shot
(`runtime/shots/e1_ab_onoff.png`, `e1_09_ab.png`) a flat lime wedge replaces the wall at buffer x 0..~63. The wedge is
the outside ground showing where wall scenery is missing. (The WS-off picture is complete there.) Note: the first "off"
runs of this session were actually on (the copied card had the option set); `start()` now sets the bit both ways.

### E1: cause = H1, but through the GTE error flag, not the depth test
Per-object forcing from one saved state (`e1_perobject.py`): of the 13 culled objects only **object 14** changed the picture,
8,643 pixels, all in the left band. Its test values (breakpoint 8002F300): otz 234 (passes the depth test), sx = -1024,
FLAG 0x80005000 = bit 31 | SX2 saturated | IR0 saturated. The reject is `bltz` at **8002F318**: any error bit drops the
object, including x/y saturation of the origin, although the later range test (r = K/otz = 10,082 for stage 5) would accept
it. An object whose origin is more than 1024 px off-screen but whose mesh reaches in is dropped. At 4:3 nobody saw the
edge it fills; the wider view does. Forcing ALL objects is not a valid reference (objects behind the camera, otz < 0x60,
draw near-plane garbage: `runtime/shots/fix5_cmp_16.png`); `audit.py` forces only objects with otz in 0x60..0x1060.

### E2: primitives (H4 not the cause here)
Ordering table captured at DrawOTagEnv (`e2_ot.py`, `ot_scan.py`): 11 of 1608 polygons exceed the GPU's 1023x511 limit
and 20 have saturated vertices, but these are near-plane polygons also present without the edge hole, and the audit shows
the hole disappears with the visibility fix alone. They remain a latent limit (not investigated further).

### E3: model extent: not run (the fix made it unnecessary for the tunnel; H3 is not needed to explain the observed hole).

### Fix (native style, WIDESCREEN-gated)
`CE_WsCullFlag` (resident, 8004F518, 32 bytes of the 36 free in `.ws_poly`; `tools/widescreen/resident.S`) is called from
8002F314 (`tools/widescreen.py` `exe_edits`; the `bltz` moved to 8002F31C, its delay slot is the divu that followed). With
WIDESCREEN on (g_ViewAspectX 0x1334) only divide overflow (bit 17) rejects; saturated x/y reach the range tests, where a
clamped value orders correctly against r. Off: v0 unchanged = retail. Readable C + evidence:
`decomp/main_executable/readable/stage_visibility.c`. Not changed: the dancer test in FUN_8002BEB4 (same `flag < 0` at
8002C3C4 but a different layout; dancers sit near the camera; not observed failing).

### Verification
- Culling audit (`audit.py`, stage 5, 30 samples every 4 s, normal vs forced-in-front-of-camera): before 2 of 30 samples
  differ (step 4: 7,903 left-band px; step 13: 281), after the fix 0 of 30 (`audit_base5b.json`, `audit_fix5b.json`).
  Coarse: it samples moments, so rare shots can still be missed.
- WS off: `tools/test_widescreen.py` `StageCullFlag` executes the installed routine: off returns every recorded FLAG
  unchanged; on rejects only divide overflow. Runtime: fix image, WS off, ran the tunnel phase with g_ViewAspectX 0x199A.
- `tools/test_widescreen.py`: 15 tests pass. Port gate passed in both builds (`ce_build.py`).
- Frame cost (game timers, debug interpreter, 90 s, WS on, `fps.py`): stage 5 CPU mean 116.2-117.5k (before) vs
  120.4-121.8k (after) ticks, about +3.5 %; frames over the 2-vblank budget: before 15, 19, 45; after 52, 66, 70 of 1077.
  **Stage 5 may lose some frames in heavy shots.** Cause: its cull scale K is 3x the others, so objects with a saturated
  origin now always pass the range test and are drawn even when nothing of them is on screen. Stage 1 (Comet): +2 % CPU,
  0 frames over budget in all runs. Options for the user: accept, or tighten stage 5's K under WIDESCREEN (needs a second
  small edit), or a bounding-radius test (needs object sizes that the stage record does not hold).
- Not run: ordinary one-player campaign load of stage 5 (the change is per-frame culling only, loading untouched), Fever
  Time/win/lose shots, endings, Dance View. The all-stage audit table is in section 9 if it finished.

## 9. All-stage audit (fix image, WIDESCREEN on, 8 samples x 7 s per stage, `runtime/audit_all.sh`)
Stage ids 0-4, 6-11, 13-18, 20, 21: 0 differing samples, except **stage 16: 1 of 8 samples, 760 px at the right edge**
(`runtime/shots/all16_cmp.png`: a wall sliver is dropped; left as a limit, same family of cause not examined). Stage 5: 30
samples, 0 (section 8). **Not covered:** ids 12 and 19 (the Debug picker never previews them; the ring walk landed on 21), Fever
Time, win/lose shots, solo/attack camera shots (only what the sampled songs showed), Dance View, endings, and any 3D screen
that is not a stage. Eight samples per stage is coarse; a stage with rare edge shots can still hide holes.

## 10. Remaining limits and decisions for the user
- Frame cost on stage 5 (section 8): possibly some more frames over budget; user decides (accept, tighten stage 5's K under
  WIDESCREEN, or object radii).
- Small green slivers still float at the left/right edge in a few tunnel frames (`sheet_tunnel_after.png`, e.g. row 2); they
  also exist before the fix and were not traced (loose scenery pieces or the outside ground, not the culling bug).
- 11 oversized / 20 saturated polygons per frame (H4) remain a hardware limit; no per-polygon clipping exists.
- Dancer visibility test (FUN_8002BEB4) untouched.
- Contact sheets: `runtime/shots/sheet_tunnel_before.png` (ws-edges-ref) and `sheet_tunnel_after.png` (ws-edges-fix), 16:9
  stretch, magenta lines at buffer x 64 and 448.
- Nothing promoted, pushed or published; candidate not rebuilt. DuckStation instance PID 32192 (port 2348) still running; the
  private card copy is in the session scratchpad.

## 11. Follow-up: stage 16 right-edge sliver (second session turn, same day)
Reproduced on the fix image (`audit.py 16 s16 40 5 --stop`, hole at sample 10: 2,945 px right band, 492 mid). Stage kind 0,
33 objects, K = 0xC0000. Origins at the saved moment (breakpoint 8002F300): objects 21..32 (identical origin, otz 1139,
sx 520, sy -703, FLAG 0x1000) are rejected by the retail **y range test** (-r < sy needs -690 < -703, r = K/otz = 690), not by the
flag test; forcing object 23 added ~1,000 right-band pixels (the other per-object counts in `e1_perobject_s16.json` are
void: that run's base frame differed from every forced frame by the same amount, i.e. timing noise). Objects 18/19 (otz 19/38)
are depth-rejected (below 0x60) and nearer than the camera; not examined.
Reading: the origin-plus-fixed-radius test is too tight for an object whose mesh extends well past its origin; the wide view
exposes it more often. A fix would scale r for WIDESCREEN (the `mflo a0` at 8002F324 is where r appears; it cannot be hooked the
way 8002F314 was because its delay slot is the following `bnez`), or a per-stage mask. Left open: a few hundred pixels on one
stage, and it costs frame time on every stage. User decision.

## 12. Option 1 built: exact projection for saturated objects, bounded cost (2026-11-13, later)
Request: use the true projected position for saturated objects, keep widescreen performance consistent.

**What the survey showed** (`runtime/sat_survey.py`, `sat_need.py`; data `sat_s5.json`, `need_s5.json`). Saturated-origin
objects are common on stage 5: about 3.7 per frame. For each one the fix newly admitted, hiding it alone changed the picture
in 2 of 104 cases (object 14, true sx -1251, 1,266 px; object 21, sx +2296, 598 px). Their world-space gap beyond the picture
(pixels outside x otz) was 258,680 and 325,260; the 104 span 106k..1.1M. So an exact range test alone (r = K/otz, up to 20,000
px on stage 5) would still admit nearly all of them: the cost comes from K, not from the clamp.

**Rule installed.** x-saturated object (FLAG bit 14), WIDESCREEN on: admit only if |sx-256| < 256 + R with R = K/(4 otz), i.e.
|IR1| * H < 256 * SZ3 + K (division-free; SZ3 = 4 otz). A quarter of the allowance retail gives unsaturated objects. Both needed
objects pass with 1.8x and 2.5x margin; 70 % of the other admitted objects are rejected (`audit` data: cap 600,000 on stage 5
= K/4 keeps 34 of 104). y saturation (bit 13) and divide overflow (bit 17) still reject, as retail. K scales per stage, so
the rule scales with each stage's own allowance. WIDESCREEN off: v0 unchanged (retail). Code: `CE_WsCullFlag`, 116 bytes,
`tools/widescreen/resident.S`; call site 8002F314 (`tools/widescreen.py`). Reconstructed C and the derivation:
`decomp/main_executable/readable/stage_visibility.c`.

**Where it lives.** All vacated slots are taken (the stage list owns 8004F460..F4C8, the save loader 8004F18C..F24C), so the
routine sits in the unreferenced PsyQ routine `FUN_8004BD18` (8004BD18..8004BD90, 120 bytes; an event/handler setup that nothing
calls; `dead_scan.py` reports it unreferenced; breakpoints on it and its neighbours never fired in a cold boot to the title
and demo at 4x, nor in 100 s of a stage 5 match). The installer (`DEAD_SLOTS` in `tools/widescreen.py`) refuses to write unless
the retail bytes there hash to b35bde42... . Its two handlers (8004BD90, 8004BDF8) are now unreferenced too. Risk: a dynamic
call path never exercised. Memory-card save/load and the ending/Dance View screens were not run under those breakpoints.

**Measured** (test image `BAG2_build/archive/tests/ws-edges-fix2`; the wrapper put it under `archive/tests` because the build
ran from `tools/`; images `ws-edges-ref` = before, `ws-edges-fix` = first fix):
- Stage 5 culling audit, 30 samples: 0 differences.
- All-stage audit (8 samples x 7 s; ids 0-4, 6-11, 13-18, 20, 21): clean except stage 14 (1 px) and **stage 18: one sample, 685
  px at the right edge** (clean in the first fix's run; a different moment, cause not examined: the bounded rule may drop an
  object there, or it is a y-range case like stage 16's). Stage 16 was clean this time (it varies by moment).
- Frame cost, game timers, debug interpreter, 80 s, WS on, 3 runs each, stage 5 CPU mean: before 115.9-117.8k (117.1k),
  first fix 118.1-122.0k (120.7k, +3.0 %), this fix 118.3-118.9k (118.7k, +1.4 %). Frames over the 2-vblank budget are too
  noisy to rank (before: 25, 0, 12; first fix: 34, 48, 56; this fix: 26, 29, 56 of 958). Comet's stage: before 104.1-107.8k,
  this fix 107.2-107.2k, no frame over budget in any run (+~1 %).
- `tools/test_widescreen.py`: 15 pass. The GTE paths cannot run in unicorn; the saturated path was exercised by the stage 5
  audit and the sat_need survey only (not by a unit test).
- Port gate passed in the build.

**Remaining.** The residual +1.4 % on stage 5 is the objects that are admitted and needed or marginal; the next step would be per-object
radii. Stage 18's sliver and stage 16's y-range case are open. Dancer test, campaign load of stage 5, Fever/win/lose, endings,
Dance View: not run.

**Build environment note.** Another session rebuilt the shared `BAG2_build/generated/c_source/applied.json` from an uncommitted
candidate (a locally modified `tools/ce_c_functions.py` in `C:/workspace/candidate-build-20261112`), so this branch was
returned to dcc840b and built with a private `BAG2_build` (own `generated/` with the receipt restored from the earlier test
build's BUILD.json, own `tests/`; the other folders are junctions to the shared ones).
