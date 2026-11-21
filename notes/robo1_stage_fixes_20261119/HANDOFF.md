# Robo-Z (1G) stage fixes (2026-11-19): handoff

User report (2026-11-19), Robo-Z's 1st Groove stage (BAG1 port, roster stage 25):
1. Facing the giant Robo-Z on his 1st groove stage, Retry turns him back small and he goes to the other tower.
2. When the giant lands on this stage, the crash sound and screen shake of his landing are missing.
3. The camera on this stage must be higher when two small (non-giant) players fight.
4. (relayed later the same day) STAGE SKIP from the Robo-Z (1G) stage into the final Pander match of the 1P campaign:
   the stage loads and the song plays, but the screen stays black and the pause menu does not appear.

Branch `claude/robo1-stage-fixes-20261119` (worktree `.claude/worktrees/great-bassi-85f3ae`), base local
`candidate-20261110` 920ca92 (BIN f3e095b1, copied to `BAG2_build/tests/base` for the baseline runs). Not merged,
not pushed, not in Studio (nothing here needs a Studio import: every edit is a build-time install or the stage C).
Emulator: own portable copy `C:/workspace/ds_robo1_fixes_20261119` (MCP 2519, private card). Harness:
`runtime/robo_rt.py` (copied from `notes/robo_giant_20261114/runtime`; Debug Stage Select row fixed for the
2026-11-18 PAGE row) + `runtime/fix_modes.py` (NEW modes gcampretry, gdebugretry, gland, gshake, gskip).

## Causes and fixes

| # | Cause (evidence) | Fix |
|---|---|---|
| 1 | Pause > RETRY re-enters Match_Prepare (Game Flow 800962F4) with g_FlowSubStep 0: 80096374..800963D0 re-picks the opponent from the route table, writing the roster character's **raw id 38** into g_PlayerCharacter[cpu], and the CPU costume helper (Main 800187E8) zeroes its costume; step 0 then skips Scene_LoadStep (g_RetryRequested), so Roster_Bind never maps 38 back to slot 26, and step 3 re-runs Actor_BindData (the stage sees a fresh bind). Robo1_GiantMask() requires slot 25+side, so the giant became a tiny dancer on node-12 point [1] (the right rooftop). Runtime on the base image: players [0, 26] before Retry, [0, 38] after, P2 scale 132 -> 16 at (1462, 1000, -1506) (`run_gcampretry_base.log`). Affects every roster CPU in a retried 1P match (any per-id reader saw id 38), not only this stage. Debug Stage Select Retry passed before because the roster character was the human side, which is never re-picked. | `tools/roster.py` retry_cpu_hook: the helper's `jr ra` (800187EC, a frida_hamm_ids edit) becomes `j RETRY_CPU`, 21 words of asm in Frida's retired CPU costume helper 800449EC..80044A4F (guarded by its exact 25 words; only reference was the retired Hamm helper's tail). On a retry, when the re-picked id equals g_RosterBound[cpu] and the loaded packed byte is the slot, it restores the slot id and the loaded costume (packed >> 5; Roster_Bind's mirror flip kept). Otherwise the retail result. (A C version in roster.c did not fit: 1200 of 1232 bytes used.) Decompiled description: `hud_score_and_match_setup.c` Match_Prepare comment, `frida_hamm_ids.py` docstring. |
| 2 | CE stands a linear 4-beat descent (Y is up in actor coordinates: hidden at anchor + 0x1000) in for BAG1 clip 84, whose frame-44 events (`robo1_rise.c`: sound 0x2D04, hand code 2100 = 0x18 frames of shake) were therefore never fired. Also: BAG2's shake (Camera_ApplyShake 8001510C, decompiled, called by Exe_FrameUpdateA at 80013DF8) runs just before the 80013E18 call a ported stage takes over, whose BAG1 director copies its pose over eye/target, so **no shake ever showed on this stage** (nor on the other camera.c stages). Base image: g_CameraShake stayed 0 through the intro; his intro clip's own 0x2D04 (BAG2 clip 72 = BAG1 62, frame 15) plays mid-descent (giant Y 2009). | `robo1_stage.c`: Robo1_Rise fires Robo1_Land once per descent (flag ROBO_LANDED = STATE+3, cleared while the clock is before the landing, so Retry replays it): CAMERA_SHAKE = 0x18 and Sfx_Play(0x2D04) for a Robo-Z (1G) giant (Robo-Z Gold's bank has no such id: shake only). Robo1_ReapplyShake re-applies BAG2's shake offsets (same formula, n = count + g_FrameStep when the count moved since this stage frame last ran; ROBO_SHAKE_SEEN = BASE+0x72C) on the final pose when the director's pose is on screen (BAG2 target == the BAG1 state's target), then Camera_LookAt + Camera_BuildMatrix. |
| 3 | With no giant the BAG1 director's dancer and stage shots sit near rooftop height (eye Y 1443..1979 v dancers at 1000), the wide shot behind the street-side building (`shots/sheet_small_base_vs_fix.png`, top row). | `robo1_stage.c` Robo1_LiftSmallCamera: no giant, song started, not Fever/results, director's pose: eye Y += horizontal eye-target distance / 4 (about 14 degrees more elevation at every distance), applied to the rendered pose only. |
| 4 | Scene_LoadStep (80033324) state 4 reads stage 6 (Pander, random row 238..240) with a direct Archive_StartRead at **80034198**; only the other branch (800341C0) goes through the Dance View wrapper 80038EBC -> AddedStage_Load -> Roster_StageLoad -> Frida_StageLoad, which zeroes g_AddedStageTrack and restores native stage 0's 13 host words (80018824..80018870), among them the per-frame `jal` at 80013E18. After Robo-Z (1G)'s stage, Pander's stage kept `jal Robo1Stage_Frame` (now Pander's overlay bytes) and track 198: base image after the skip: node 16, P2 id 6, g_AddedStageTrack 198, match flag 0, PC looping in 801DFxxx, no pause (`run_gskip_base.log`). **Not specific to Robo-Z or to STAGE SKIP**: any added/roster stage followed by Pander's stage (VS, Debug Stage Select) has the same state; in the campaign only Robo-Z (1G) at node 15 can precede Pander's node 16. | `tools/added_stages.py` install (PANDER_READ): 80034198 `jal 8001F5E8` -> `jal 80038EBC` (guarded: retail word, and 800341C0 already calling the wrapper). a0/a1 are set the same way as on the other branch; no added stage or roster record matches Pander's identity 6 or a 0x86 marker, so the native path reads the same row after restoring the host words. |

## Tests

- Gate (`ce_build.py build --experiment community --out BAG2_build/tests/fix2`, BAG2CE_MAIN = this worktree):
  **944 tests OK**, BAG1 compatibility checks passed for all 12 ports (`build2.log`). BIN sha256
  `45D4E80C620847B99F30263892AF5E4B10F1239CCD010A28D14F680ADAD653CC`, 751,758,000 B.
- New unit tests: `test_robo1_stage` landing (once per descent, Retry replays, Gold shake only, two giants),
  shake re-application (count change, unchanged count, native pose left), small-camera lift (cases: giant, before
  song, native pose, Fever) - 39 OK; `test_frida_hamm_ids.test_cpu_retry_keeps_the_roster_slot` (unicorn on the built
  exe: retry restores slot + costume 0/1 both sides; first attempt, native CPU, stale binding, other character, slot
  not loaded keep retail) and `test_edits_applied` aware of the hook; `test_pinky_stage.test_pander_stage_read_takes_
  the_added_stage_loader`.
- (`build1.log` = fix1, built before item 4's edit: only the new Pander test failed there.)

## Runtime (cold boots, own DuckStation, no save states; logs in `runtime/`, screenshots `runtime/shots/` git-ignored)

| Check | Base 920ca92 | Fix |
|---|---|---|
| ONE PLAYER Heat v CPU Robo-Z (1G) on stage 25 (route written at select), Pause > RETRY twice | FAIL: P2 id 38, scale 16 at the right rooftop | PASS (fix1, fix2): P2 stays slot 26, scale 132 at the origin, boss 1, mask 2 after both retries |
| VS Heat v Robo-Z (1G) on stage 25: landing, frame-stepped (`gshake`) | no shake (count 0 throughout) | PASS (fix1, fix2): giant Y 40 -> 0 at XA 422, count 24 -> 4 by 2 per frame, rendered eye/target jitter up to ~50 around the home shot (0,752,4000); a new 0x2D04 starts in a free voice slot at the landing (`gland`, XA 434) |
| Debug Stage Select Heat v CPU Comet on stage 25 (both tiny), 40 s + RETRY | low camera (eye Y 1443..1979) | PASS (fix1, fix2): eye Y up to 2727 on the wide shot, the street and both rooftops in view (`sheet_small_base_vs_fix.png`) |
| ONE PLAYER, route D node 15 v CPU Robo-Z (1G), STAGE SKIP (g_StageSkipEnabled forced, L2 + Start) into Pander node 16 | FAIL: black screen, song plays, track 198, no pause | PASS (fix2): track 0, match running, Pander's room drawn, pause menu opens (`sheet_skip_fix2.png`) |
| Stage 11 landing probe (VS Heat v Robo-Z Gold / Robo-Z (1G)), base only | no shake there either (BAG2's stage 11 has no landing crash; the user's "first landing" is BAG1's clip-84 event) | not changed |

Small-vs-small on fix2 (Debug Stage Select Heat v CPU Comet, stage 25, 40 s + RETRY): ALL PASS, eye Y 1254..2734
(base 1443..1979), `run_gdebug_small_fix2.log`.

## Retail / CE baselines, evidence, remaining binary dependencies

- Retail logic decompiled for this task: Match_Prepare's retry path (opponent re-pick, step 0 retry skip, step 3
  rebind), Camera_ApplyShake 8001510C (formula in `robo1_stage.c`, `annotations.json` Camera_ApplyShake +
  g_CameraShake), Exe_FrameUpdateA 80013DE4..80013E18, Scene_LoadStep state 4 stage-row reads (in `added_stages.py`),
  Frida_StageLoad's host-word restore loop 80018824..80018870 (CE).
- Remaining binary dependencies: RETRY_CPU and PANDER_READ are hand-placed words in the final executable (guarded);
  Studio keeps the old words (like frida_hamm_ids / vs_first_groove).

## Not done / open

- The shake re-application lives in `robo1_stage.c` only; the other ported stages (shared `camera.c`, receipt-hashed)
  still drop every BAG2 camera shake. Moving Robo1_ReapplyShake into camera.c needs a Studio C import.
- Debug Stage Select Retry re-picks the CPU P2 from the debug route (Comet's id read 1 once on the base image while
  Comet's model stayed; retail-shaped, not roster-specific, not changed).
- His intro clip still plays its own 0x2D04 mid-descent (BAG1's giant plays clip 84 instead of the intro); playing
  clip 84 itself needs a clip slot (STAGE.md section 8).
- Not run: two giants landing in a live match (unit-tested), VS/Debug Stage Select into Pander's stage after another
  ported stage (same code path as the campaign case), Robo-Z Gold giant's landing on stage 25 at runtime (unit-tested),
  widescreen, the whole campaign to the ending.
- Test-build staging (not committed): CRLF mirror of 4 receipt-hashed files (`tools/crlf_mirror.py apply|restore`,
  restored before the commit), `BAG2_build/generated` copied from the 920ca92 Hamm-despawn worktree, ignored assets
  copied in.
