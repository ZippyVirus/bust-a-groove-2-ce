# Two giants on BAG2 Robo-Z Gold's stage (stage 11), 2026-11-15

User: "Perhaps in 2nd groove stage, both can be giant" (2026-11-14), then "continue working until the still not done
tasks are done" (2026-11-15). Code: `tools/robo1_studio.py` section 1d (`dispatch2_words`, `view_words`,
`place_words`), tests `tools/test_robo1_studio.py` (Stage11Giants, Stage11Both). **C** = Confirmed (listing / unicorn /
runtime), **L** = Likely.

## Why a stage-kind switch

Every rider rule compares a dancer's side with g_Stage11Side under a stage-kind test (`STAGE11_SIDE.md`,
`STAGE11_SITES.md`): 43 executable, 7 Game Flow and 2 x 109 dancer-overlay kind-11 tests. No side value makes both
dancers "giant" (they test `side == g_Stage11Side`), and patching every site is the cost `STAGE11_SIDE.md` rejected.
With two Robo-Zs the INIT instead sets g_Stage11Side = -1 and turns the kind byte (stage object +0) from 11 into 2, and
the rider view +3 into 0, so every test takes the normal-stage arm at full size **C** (code).

Kind 2 (Comet's stage) is the one BAG2 kind with no special code (scan: every `lw g_StageObject` -> `lbu 0(p)` ->
compare in the executable, Game Flow and the 36 dancer overlays, `scan_stage11_sites.kind_compare`'s "other" arm plus
the executable's range tests) **C**:

| Kind | Tested in |
|---|---|
| 0 | executable (camera 80013ECC, 80014364, 8001446C, 80016FBC; 8002BFDC stage matrix +0x34; 8002F750) |
| 1 | Game Flow |
| 3, 4, 7, 10, 12 | executable (and Game Flow for 3, 10) |
| 5, 6 | executable, Game Flow, dancer overlays (rows 87/88, 99/100, 119/120) |
| 7..8 | executable 80016E94 (`kind - 7 < 2`, solo shots) |
| 9 | Game Flow |
| 2 | nowhere; range tests (80014354/800143F4 `< 4`, 80016FB0 `< 4`, 80015940 `!= 5`) put it in the generic arm |

Per-kind tables (BAG2 has kinds 0..11): Actor_BindData's byte table 80052C90[kind] is 130 for 2 and 11 (86 only for 5);
the camera flags 8004F2EC[kind*3] are {1,1,1} for every kind 0..11 **C**.

What the switch drops (the stage-11 arms, all built around one giant and the helicopter): the giant solo shots and the
Fever / result / attack framing, the 1/14 rider, the dancer overlays' calls into the stage's helicopter events
(801E3C1C / 801E3C78; Kitty-N's claw hand-off then behaves as on any stage), Robo-Z Gold's giant defeat event 0x852.

## The stage overlay

It never reads the kind byte; it keys on g_Stage11Side **C** (`STAGE11_SIDE.md`):
- INIT view block (801DB440..): side < 0 -> kind 2, view 0, a0 = 3 so the retail types-3/4 code that follows hides the
  helicopter nodes 0, 5, 1 **C** (unicorn).
- Stage11_Place 801DB7CC rewritten in place (113 words): side < 0 skips the helicopter controller 801DC22C (it would
  index actor[-1] at 801DC754) and gives both dancers the giant matrix (identity, y -0x1B8) at x -BOTH_X (P1) and
  +BOTH_X (P2). For sides 0 / 1 the rewrite makes the same Actor_SetBaseMatrix calls with the same matrices as retail
  in every game type 0..5 **C** (unicorn, `test_placement`).
- Readers safe with -1 (no edit): light presets (side-1 layout / preset B), the giant effect 801DBB2C and the
  footsteps 801E559C (side 0's actor only: P2's steps are silent), stage event 1 **C** (listing).

## Runtime: not shipped (2026-11-15)

The attempt is kept in `both_attempt/` (robo1_studio_1d.py, test_robo1_studio_1d.py: 15 unicorn tests OK, gate 830 /
831 OK); `tools/robo1_studio.py` is back at the committed one-giant rule (two Robo-Zs: P2 is the giant).
Cold boots of the test image (VS Robo-Z Gold v Robo-Z (1G) on stage 11; `runtime/run_gvs_11_gold_robo1.log`):
1. First build: both dancers full size, side -1, kind 2, then the VS loading screen hung: Chart_Load 8009999C hit
   `break 7` (zero divisor) at 80099A44. The scene loaders call `Chart_Load(kind)` right after Actor_BindData, and
   g_ChartTable 8004F280[k] points into stage k's own overlay (0x801E4348 for kind 2) **C**.
2. Second build (INIT also sets g_ChartTable[2] = g_ChartTable[11]): past the chart, then a black screen with
   Match_UpdateFrame in phase 1 and the CPU in the CD library (80043338); g_ChartTable[2] was never restored, i.e. the
   placement never ran **C**. Cause **L** (strong): the kind byte also indexes the per-stage callback tables, so the
   engine called Comet's update / draw entries inside stage 11's overlay. The kind-0 entries of these tables are what
   the ports install (build_frida_stage.SLOTS, robo1_stage.py `slots`): update 80052F10, pre-draw 80052F44,
   post-draw 80052F78, init 80055F98, chart 8004F280, clip groups 80052E50, timelines 80052E80 / 80052EB0 / 80052EE0
   (stride 4).

## What a working version needs (not done)

- INIT, two giants: copy entry [11] -> [2] in all nine tables before the kind byte becomes 2 (about 19 words; room:
  write the 15-byte clear as 3 `sw` + `sh` + `sb` and compact the types-3/4 hide block 801DB48C..801DB4C4, then
  rewrite 801DB3FC..801DB4C7 as one block, about 50 of 51 words).
- Restore Comet's nine retail entries on every later stage load, before the loader calls init[kind]: the CE stage-load
  path (the native arm that already restores the host kind-0 slots, build_frida_stage helper / the port stage hook).
  This is shared code on every stage load and every port, so it needs its own regression pass (every native stage
  and every port, campaign / VS / Debug Stage Select).
- Then the runtime matrix again: spacing BOTH_X, the camera on stage 11's paths under the generic code, Fever,
  results, Retry, and P2's silent footsteps (801E559C picks side 0 only).
