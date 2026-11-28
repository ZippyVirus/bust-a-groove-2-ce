# Robo-Z end-of-match camera (Discord beta 2026-11-27): handoff

Task from the beta-fix session (`notes/beta_fixes_20261127/HANDOFF.md`, open items; branch claude/beta-fixes-20261127):
the result-pose camera when Robo-Z is involved. Branch `claude/robo-end-camera-20261128` (worktree
`.claude/worktrees/interesting-allen-fa8843`), base `ef40d393` (disc-size branch = origin/candidate-20261110 39f0b73c +
the 71:00 layout; the beta fixes' base too). The beta fixes are NOT on this branch; robo1_stage.c is not touched there.

Baselines: retail = USA SLUS_011.59 / BUST2.BIN (`extracted/USA`, disc `roms/Bust A Groove 2 (USA).cue`); CE base =
the shared `BAG2_build/candidate` (BIN sha256 ee2b113b…, the beta session's base; a copy sits in this worktree's
isolated `BAG2_build/candidate`). Test images (this worktree's isolated BAG2_build/tests): robocam1 (1/8, no hold),
robocam2 (1/4 + hold + result-flag rise guard), robocam3 (landed latch), robocam4 (+ 640 minimum distance),
**robocam5 (final: + boss shots for a giant focus)**. Own DuckStation `C:/workspace/ds_robocam_20261128` (MCP 2753,
completed card `memcards/Bust A Groove 2 (USA)_1.mcd`; `CE_completed.mcd.keep` = the same card, kept aside for
card-less retail runs).

## 1. Stage 25 (Robo-Z (1G)'s BAG1 city)

### Reproduced (base candidate; beta run `bdog_gold_25`, again in `out/base_s25_tiny_wins`)
VS Burger Dog (tiny, rooftop -1462, 990, -1506) v Robo-Z Gold (giant at the origin), Burger Dog wins:
- result shot 1 = BAG1 common path from 4,377 above to 224 *under* his roof, ~2,600 units away (walls, roof edges);
- from ~7..8 s a static shot 2,800 units away, target 230 under his roof (walls) = BAG2's native result pose;
- the giant jumps back to Y +4096 (above the city) during the result and his landing replays.
Sheet: `sheets/before_base_s25_bdog_gold.jpg`.

### Decompiled
- BAG1 USA 80018CB4..800190DC, the director's flag-0x100 handler (CE: `camera.c` Bag1Camera_Event for the result):
  side = the record with bit 0x200; winner CPU giant and loser not → focus the loser, common bank 3+rand%3; else
  focus the winner; on stage 11 common bank rand%3 (other stages: per-character attack-clip offsets 80015E24).
  Focus = 80016B80 (spawn; CE anchor +0x1524); flags 1/2 add the focus to eye and target (8001728C..800173A8);
  stage 11 skips the +0x43DC height override; 8001705C: a1 > 0 = path stretched over a1 ticks, a1 <= 0 = speed -a1
  (-0x800: half a path frame per tick). Common paths 1..6: 110..120 frames (~3.8 s).
  BAG1's solo pick 800189CC..80018CAC: a tiny stage-11 dancer gets ST_ROBO paths 7..11 (stage+0x68 [+0x1C], flags 1
  side 0 / 5 = mirrored side 1), the giant ST_ROBO 2..6 (boss shots [+0x08], flags 1).
  So BAG1 itself frames a 1/8 dancer with the full-size common shots on its stage 11; its giant (always the CPU) is
  never the focus of a result shot.
- BAG2 Camera_StartResultShot 8001525C, kind 11 (80015328 / 80015424 / 800154F0): rider winner → stage-11 paths
  7+rand%3 absolute in the rider's frame (Camera_BuildView 80017B74..), quarter speed; CPU giant winner over a human →
  the rider loser, paths 4+rand%3; only a giant winner gets the generic framing (80014068, flags |= 0x7E, slot 11).
  Recorded in `decomp/main_executable/annotations.json` (Camera_StartResultShot comment/evidence; Ghidra not edited).
- The ported director copies its pose to BAG2 only while a path plays (frida_camera.py: its 80016C1C call); BAG1
  rebuilds the view from 80061418 every frame. Probe (`END_PROBE`): path 0 and 80061408 = 0 from ~3.8 s, BAG1's pose
  frozen, BAG2's native result pose on screen. Same gap on every BAG1-camera stage (PORTING_BAG1.md).
- The XA clock restarts at the song's end (flow step 4) and with the result / Fever music; Robo1_Rise read "before the
  rise tick" again. g_ResultPosesStarted 8005FBCA comes too late (robocam2: the giant was up at step 4).
- GTE H = 0x180 (384) in matches; a dancer nearer than that is not drawn (1/8 shots ~300 away and a held pose 370
  away both lost him: `sheets/robocam1_eighth_scale_not_drawn.jpg`, `sheets/robocam3_s25_no_giant_too_close.jpg`).

### Fix (decomp/robo1/stage/robo1_stage.c, NEW CE; stage-25 package only, no Studio edit)
- Landed latch: a giant who landed stays down (ROBO_LANDED) until g_MatchTimer 8006EE78 goes back (Retry / restart;
  camera.c's own restart test, its last-frame copy EXTRA+0xF8 read before FridaCamera_Update); the crowd's giant Y too.
- `Robo1_HoldResultPose`: result event (EXTRA & 0x300 == 0x100) with no BAG1 path playing → FridaCamera_Angle +
  Camera_BuildMatrix: BAG1's last pose stays, as in BAG1.
- `Robo1_FrameTinyResult`, while the director's pose is on screen in the result event:
  - focus = a giant's anchor (±0x100): a common result path (list 1..6) is swapped for BAG1's boss shot
    2 + (k-1) % 5 (only reachable with two giants: BAG1's rule frames the tiny loser when a giant wins);
  - otherwise (tiny focus): eye and target at 1/4 of BAG1's offsets from the focus, eye at least a quarter of its
    horizontal distance above his feet, and at least 640 (= H + 256) from him along its own ray.
- Package: private code ends 801E1778 (limit 801E1780, the bonus callback): **8 bytes left**.
- Tests (`tools/test_robo1_stage.py`, 42 OK): test_landed_giant_stays_down, test_landing_crash_and_shake (restart by
  g_MatchTimer), test_tiny_result_framing, test_giant_result_uses_the_boss_shots.

### Runtime (cold boots, VS CPU 80, scores held from 20 s; `runtime/end_rec.py`, `series*.sh`)
Final image robocam5 (BIN sha256 8c906934…), stage 25, all four layouts (sheets `sheets/final_s25_*.jpg`,
data `runtime/out/fix5_s25_*/*.json` (git-ignored, in this worktree only), logs `runtime/series_fix5.log` / `runtime/out_*.log`):
- one giant, tiny winner (Burger Dog v Robo-Z Gold): both result shots and the held pose frame him on his roof at
  640..900 units, then Fever; the giant stays on the street (Y 0) throughout.
- one giant, giant winner: BAG1's rule frames the tiny loser (lying on his roof, visible in every frame); the giant
  stays on the street through the results and Fever (before: back at +4096).
- two giants (Robo-Z (1G) v Robo-Z Gold): BAG1 boss shots on the winner (both giants wide, then BAG1's low leg crane,
  the held last frame on his legs; before: common shots showing only his shins).
- no giant (Kelly v Comet): Kelly framed in every result frame, the held pose pushed out to 640.
Earlier images: robocam1 1/8 (dancer not drawn), robocam2 (giant up at flow step 4: guard too late), robocam3 (held
pose 370 away: not drawn), robocam4 (two giants: shins). Stage 11 (unchanged code) on robocam3: see section 2.
Base for comparison (`sheets/before_base_s25_bdog_gold.jpg`, `sheets/base_s25_tiny_wins_fever.jpg`).

## 2. Stage 11 (BAG2 Robo-Z Gold's stage): "feet cam", "horizontally squished"

Screenshots (beta zip images 1575941880355749898 / 1575942223277596813): camera at the water line between Robo-Z
Gold's legs, splash rings, HUD Columbo 38130 v 6870 ("at the end of Korean Robo-Z Gold's stage"); a small dancer that
looks narrow.
- CE runs (VS CPU 80, scores 38130 / 6870): native Columbo (`sheets/robocam3_s11_columbo.jpg`) and Columbo (1G)
  (`sheets/robocam1_s11_columbo1g.jpg`) v Robo-Z Gold: result shots inside the helicopter cabin (stage paths in the
  rider's frame), then Robo-Z Gold's defeat (FEVER TIME; he sinks, Y -96 → -774). The defeat crane starts with the
  eye at y -368, under the water surface, rising to 668: the closest match to the tester's frame. Riders drawn with
  normal proportions (native Columbo scale 5, Columbo (1G) 4). Two giants (Robo-Z (1G) + Gold): full-size result
  shots (`sheets/robocam3_s11_two_giants.jpg`).
- Static comparison with retail (robocam1 prelink vs extracted/USA): Camera_StartResultShot, Camera_FeverShots,
  80014068..80014600 (Camera_PlaySlot area), Camera_BuildView, Camera_UpdateAttackTarget and Exe_FrameUpdateA's camera
  part equal retail except the three two-giant thunks (80015640, 80015890, 800165C0). Stage 11 row 241: children 1..9
  (models, camera paths) byte-identical; child 0 differs only in the robo-giant ranges 801DB2D4.., 801DB3FC..,
  801DB58C.., 801DB7E4.., 801DBB54.., 801E6078, whose one-giant behaviour the gate checks against retail
  (test_robo1_studio test_vs_matches_retail_for_robo_z_gold / test_thunks / test_exe_sites).
- **Conclusion: not a CE defect as far as can be shown; no change made.** Retail runtime not achieved: on a card-less
  retail boot Robo-Z Gold and Columbo are locked; writing the select cursors shows their names but Cross does not
  confirm; retail g_Save 8004F650 +0x46 is a high-score name (CE's save layout differs). Next step if needed: a
  retail card with the game cleared.
- To ask the tester: 1P or VS, TWEAKS > WIDESCREEN on (anamorphic 3D shown at 4:3 looks horizontally squished),
  BAG2 Columbo or Columbo (1G).

## Gate, build

- `ce_build.py build --experiment community --out BAG2_build/tests/robocamN` (N = 1..5), each: port gate 1020 tests OK
  (skipped 1), BAG1 compatibility checks passed for all 13 ports. robocam5: 1021 tests OK (skipped 1; the new boss-shot test is the extra one), 13 BAG1 checks passed.
- `tools/lzb.py`: the batch list uses bare names and the host tool runs in its temp folder; the tool split its list on
  the spaces in "Bust a Groove 2 CE", so builds from `.claude/worktrees` failed at BUST2.BIN compression.

## Remaining binary dependencies / not done

- BAG1's director stays relocated BAG1 machine code (frida_camera.py); the handler logic is decompiled in comments.
- The "path ended → native result pose" gap remains on every other BAG1-camera stage (PORTING_BAG1.md).
- Pre-existing, not changed (same on the base image, `sheets/base_s25_tiny_wins_fever.jpg`): in stage 25's Fever Time
  the tiny winner travels from his roof toward the city centre at rooftop height (x/z -1459 → -797) and back, i.e.
  he walks off the roof into the air. The Heat (and Tsutomu, Columbo, Shorty, Doi) Jammer freeze on stage 25 is the
  beta branch's fix #1 (two of this task's runs froze on it).
- Not run: 1P campaign against Robo-Z on stage 25 (the change is the stage's per-frame camera/rise only; Retry is
  covered by the unit test), Debug Stage Select, retail stage-11 runtime.
- Integration: merge this branch with the beta fixes into candidate-20261110 and rebuild the shared candidate (the
  robo1 stage is generated; no Studio import).

## Pitfalls

- 8 bytes left before 801E1780 in the stage-25 package: the next change there needs room (another code area).
- `runtime/end_rec.py` (CE or retail) holds the scores from 20 s; `END_PATCH=ADDR=WORD,...` writes RAM words once the
  match runs (used to try 1/4 by patching the two `sra 3`); `END_PROBE=state,extras` logs BAG1's camera state
  (robo1 build: 801DE99C, 801DF2D4); `END_P1_KEYS=L1` picks the 1G variant.
- Avoid Heat/Tsutomu/Columbo/Shorty/Doi on stage 25 for camera tests on images without the beta Jammer fix.
- Stopping a background bash does not kill its python child (kill end_rec.py by command line).
- Retail VS needs the save's unlock bits before the select loads; cursor writes alone do not confirm.
- Robo1Stage_Frame inlines every static helper; find constants with objdump of
  `BAG2_build/generated/robo1/stage/c/robo1.elf`.
