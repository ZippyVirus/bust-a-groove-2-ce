# Gas-O port log (native id 22, Bi-O template)

Started 2026-10-29. Labels: **Confirmed** (checked), **Likely**, **Unknown**. Shared rules belong in
docs/PORTING_BAG1.md (section "Second native-id port"); this is the per-port handoff.

## User decisions (2026-10-29)

- Port Gas-O and his stage; native id 22 (the id after Pinky's 21).
- Template Bi-O (BAG2 id 9), with no Bi-O remnants left in Gas-O.
- Select cell: the cell after Pinky's (object 21, screen position 22; its atlas tile at UV 132,112 is
  the gas-mask G icon), unlocked from the start.
- Select portrait: Bi-O's. Profile: male, age 15, 160 cm, 56 kg, 82/66/82.
- Select name label: user-supplied `tools/assets/gaso/select_name.tim` (176x34 4bpp, no CLUT).
- Song: USA version.

## Sources (BAG1 USA, read-only)

| File | Use |
|---|---|
| `PLAYER1E/P_GAS_A1.DFS` (8 children) | children 4, 5 model TIMs; 6 SFX bank 0x1800..0x180A; 7 name calls 0x2090/0x2091 (0x20F0 = "vs"); 3 DBI overlay (10184 B at 801DA778, bss 4180). Children 0-2 = BAG1 2D art, never used |
| `PLAYER2/P_GAS_A2.DFS` | model (62544 B), 84 clips, **prop model** (child 2, 1460 B) |
| `PLAYER3E/P_GAS_A3.DFS` | as A1, only child 4 differs (costume-2 TIM) |
| `PLAYER4/P_GAS_A4.DFS` | costume-2 model (different geometry); clips and prop identical to A2 |
| `STAGEE/ST_GAS.DFS` | stage (tools/gaso_stage.py, notes/gaso_port/STAGE.md) |
| `XA/DANCEXA2.XA` ch 1 | song, 2867 sectors (USA). Chart USA 800513DC[9] = 80051260: first beat 612, 8204 frames, 320 beats |

BAG1 tables at index 9: actor scale 800558FC = 116 (Heat 128); winner voice 80054E3C = 0x1804.
Overlay entries: node map 801DA7BC, hand 801DA8B0, init 801DB078, attack 801DAAA4, per-frame
801DAF54. His clips carry hand codes 0..6 and 0x76C..0x76E (gas effect) and one attack event
(type 0x10, value 1, frame 20 of clip 63). Fever = clips 82/83 (32 beats). **Confirmed** (tables, files).

## Layout (all Confirmed by construction; see the tools)

| Piece | Where |
|---|---|
| Archive rows | `native_tables.GASO_ROWS`: tex 196/198, model 200, alt tex 202/204, alt model 206, Fever 208, stage 210, preview 212 (P2 costume-2 model copies, aliased) |
| Assets | `decomp/gaso/assets/*.c` (C), `tools/gaso_assets.py` (packages on Bi-O rows 87/88, 123, 15) |
| Overlay | `decomp/gaso/overlay/*.c`, `tools/gaso_overlay.py` (subagent; notes/gaso_port/OVERLAY.md) |
| Tables | `native_tables`: TEMPLATES 22 -> 9; rows; WinnerVoice 0x2404; Fever row 208; VsNames "GAS-O" (80052800); HUD label record (0,248,65,7,1,0); CharDrawParam 77 (85*116/128; Bi-O's 98 drew him too tall) |
| HUD label | GAS-O from BAG2 HUD glyphs (G built from COMET's C, A PANDER, S STRIKE, -O BI-O) at (0,248) of his TIM 1, checked free of texels and UVs |
| Song | BUST2_04.XA channel 1 = XA track 25 (a filler Fever copy), duration 153 s (`tools/build_gaso.py`, `tools/gaso_studio.py`) |
| Stage | stage id 16, ring slot 15 (RANDOM 16), marker 0x90, added-stage list entry {0x90, 0x16, 210, 25} |
| Select | object 21 -> id 22 (800A8B30, tested before Pinky's 20 -> 21), clamp 0x17 (800A2128/44), unlock mask 0x7C07FF, profile/colour/label tables (C), setup 800A8260 (label upload, Bi-O portrait copy, preview row load to 800C7800), sheet 800A2E40, NameLabel_Draw object 21 |
| Campaign | route 22: remap to host stage 0; map record 117 (800485E4), G icon at sheet x 72..106 |
| Rivals pool | object 21 -> value 22 (select_pool.c) |
| Gate | `tools/test_gaso_port.py`, `test_port_identity` (PORTS/INHERITED), `bag1_ports.json` |

## Open / not done

- Stage preview `tools/assets/gaso/stage_preview.png`: the user's 500x320 picture of his stage
  (2026-10-30), resized to the 186x60 panel by `pinky_select.stage_preview_tim`.
- Dance View excludes him (as Pinky): `select_grid.c` ORs only 18/19/22 for game type 4.
- Endings, two-player VS input: not tested (as Pinky).
- Runtime evidence: see below.

## Runtime evidence (2026-10-29, candidate, cold boots, live card unchanged ef9334a2...)

Gate: `ce_c.py build` passed the mandatory port gate (92 tests; ports Frida, Hamm, Gas-O).
Harnesses: `runtime/select_load.py` (ONE PLAYER by real input), `runtime/ds.py` (manual menu
driving), `runtime/moves/gaso_moves.py` (anchor log; `--cpu 80` or `--observe` with DEBUG > P1 CPU
LEVEL 80 set in the menu, no RAM writes in the observe runs).

- **Select (ONE PLAYER):** cell 22 shows the G tile, Bi-O's portrait, the supplied GAS-O label and
  AGE 15 / HGT 160 / WGT 56 / 82 / 66 / 82 / MALE (`runtime/gaso_1p_select.png`). Cross stores
  packed 0x16 (native id 22). Confirmed.
- **Campaign match 1 (vs Kelly, Kelly's stage), P1 CPU 80:** his BAG1 model, HUD label GAS-O
  (`gaso_1p.png`); match to the result (LOSE), CONTINUE? with Gas-O, back to the title. 25 clips
  used; anchor dx -273..282, dz -661..451. Confirmed.
- **Debug Stage Select, Gas-O vs Heat on his stage (ring slot 15, stage 16):** preview panel shows
  the placeholder and the name GAS-O; the match runs all 320 beats of his chart; g_AddedStageTrack
  = 25 (his USA song); hype 2 reached (scores above 15000) without a crash; his attack (clip 74):
  the glass gas jar drops over Heat (`moves/gaso_stage_cpu80_attack_242/246.png`); he won
  35140-23630 and Fever Time ran (his clips 96 -> 102), then back to Options. Confirmed.
- **Debug, Heat vs Gas-O costume 2 on P2 (Circle), Heat's stage:** packed P2 0x36, alternate model
  and HUD label on the right (`moves/gaso_p2alt_heatstage_attack_121.png`), match to the result.
  Confirmed.
- **Anchors (observation):** in long finishers (clips 65/66) his permanent anchor drifts up to dz
  -826, and -1164 once at beat 270, while his rendered position stays within z -9..473 of the
  floor centre; the BAG1 soft clamp pulls it back (radius scales with his base 77). Hamm's
  largest was 584. Not a visual problem in these runs; watch it.

Not yet tested: campaign CPU route to Gas-O (rival on his stage, static gate only); the gas jar
being dodged/countered; his attack by human input (R1); P2 side on his own stage; floor
spotlight colour and smoke textures at hype changes (agent notes STAGE.md / OVERLAY.md s9);
Practice; Ending Viewer; two-player VS input. Dance View excludes him (as Pinky).

## 2026-10-29 follow-ups (user reports after commit ad1a5f8)

Candidate built with `python tools/ce_c.py build` (gate: 93 tests plus the new attack check; ports
Frida, Hamm, Gas-O). Runtime: cold boots, live card unchanged (ef9334a2...), no save states.
Scripts and evidence: `runtime/drv.py` (driver, one MCP session), `runtime/pool_check.py`,
`runtime/cam_check.py`, `runtime/cam_log.py`, `runtime/jar_check.py`; results in `runtime/fixes/`,
pre-fix logs in `runtime/fixes/before/`.

- **Character Pool: "Bi-O can't be selected".** Bi-O (object 9) toggled normally before the fix
  (`fixes/pool_bio_toggled.png` is the post-fix run). The cell that could not be added was Gas-O's
  (object 21, drawn with Bi-O's portrait): his pool bit had no save home. Fixed in select_pool.c
  (expanded-save +91 bit 6). Post-fix, all 21 unlocked cells toggle on and back by real input
  (`fixes/pool_check.json`). Confirmed.
- **Character Pool: Robo-Z and Pander.** Locked in the editor and drawn nowhere (no tile):
  `fixes/pool_end.png`; pool_load masks them so an old pool cannot pick them. Confirmed.
- **Camera jitter after "Go" (all ported stages, shared camera.c).** Pre-fix log
  `fixes/before/go_gaso_before.json`: at the first beat the pose jumped from (0,752,4000) to
  (-91,731,3897) and eased back over ~28 frames (the director was seeded from the pose BAG2's own
  director had already moved). Post-fix the largest per-frame change over the 40 frames after Go is
  1 unit (`fixes/cam_go.json`). Confirmed on his stage.
- **Retry restarts without the fly-in.** Post-fix, pause > RETRY replays the fly-in along the same
  path as the first play (240 logged frames, none on the home shot) on his stage and on Frida's
  (ring slot 12): `fixes/cam_retry.json`, `fixes/cam_retry_slot12.json`. Confirmed.
- **Practice moved the camera.** Native stages in Practice fly in, then hold one shot
  (`fixes/before/practice_heat_native*.json`). Post-fix, on his stage the BAG1 director entry
  (801E769C, breakpoint) never ran during 12 s of input after the first beat (it does run in a
  normal match: `director_runs_in_match`), and the pose stayed (0,752,4000)->(0,752,0)
  (`fixes/cam_practice.json`); on Frida's stage with P1 scoring 300 the pose held the same shot
  (`fixes/cam_practice_slot12.json`). Confirmed. Hamm's and Pinky's stages share the code (gate
  checks the bytes); not separately run.
- **Jar victim dropped to the floor (BAG1 traps it standing).** Post-fix, Debug match on his stage,
  Gas-O P1 at DEBUG CPU 80 vs Comet (game level), breakpoint on his `gas_attack` (801CE914, value 1):
  - beat 97: Comet dodged (`g_hit` 3, her dodge clip 76); the jar went at once and no hold was
    applied (`fixes/jar_comet.json`). Confirmed.
  - beat 177: landed (`fixes/jar_land.json`, `.log`, `jar_land_*.png`). Comet's reaction is clip 71
    (the still stance; never 85..93), hips at standing height (819..928, as while dancing); the
    hold set her clip speed to 0 eight frames after the hit and kept frame 1 for ~200 frames,
    with the jar, gas and smoke on her (`jar_land_120.png`, `jar_land_200.png`). At recover_bars 0
    the jar went and the speed came back (44433408); she danced again from the next bar.
    Confirmed.
  - At P2 DEBUG CPU 0 he never attacked in two whole matches (observation only).
  - Not run: a pair victim (Capoeira / Chichi & Sally: the second object gets the stance but no
    hold), Gas-O on P2 (same C at the P2 overlay base), costume 2.
- Live card unchanged after all runs (ef9334a2...).

## 2026-10-30: the jar victim's animation is BAG1's choking pose (user report)

User: the victim frozen in the jar does not play what BAG1 shows; play BAG1 and look. Runtime on
a separate DuckStation (port 2347, its own empty cards; cold boots only, no save states). Scripts
and evidence: `notes/gaso_port/runtime/bag1_jar/`; details `OVERLAY.md` section 7.
- **BAG1 seen.** 2PLAYER GAME, Gas-O vs Heat (P2 pad idle, so no dodge). BAG1's attack is the
  Triangle command, matched once per bar at the downbeat (80021D50.., command lists
  80056CA0[mode][7] -> 110); `bag1_jar_watch.py` frame-steps to the downbeat and presses it. First
  landed jar: breakpoint 80022578 (victim side 1, attacker id 9), log `heat1/log.json`, shots
  `heat1/f*.png`. Heat plays clip 70: a static choking pose (right arm up over the head, left hand
  at the mouth, knees bent in; f032/f128/f260), blended in from his dance step (weight 0x500 ->
  0x1000), held until the knock-down timer reached 0 (2 bars after the re-request), then the basic
  step (blend 0x200 +0x40) on the frame the jar went. Confirmed.
- **Not in BAG2.** Clip 70's joint angles are identical in 12 of BAG1's 14 clip sets; BAG2 Heat's
  101 clips have nothing within ~20 degrees (`pose_match.py`); the previous port's still stance
  (clip 71) is ~34 degrees off. So no BAG2 state/clip is "the equivalent".
- **Fix.** HitReactionClip[22][0] 0x6A -> 0x6C (slot 70, a pre-song stance); gaso_attack.c lends
  that slot BAG1's clip 70 with the victim's own root from his attack until the jar goes
  (pose_lend / pose_watch / pose_return), `victim_hold` removed; the jar now stays until the
  victim leaves the pose (BAG2 releases the victim a bar after recover_bars reaches 0).
- **Prototype on the ff36e10 candidate** (RAM writes doing what pose_lend does, `bag2_lend_proto.py`):
  Comet took the pose in the jar (`proto1/proto1_130.png`), slot 70 played for exactly 3 bars,
  dancing resumed after.
- **The compiled C injected into that candidate** (`bag2_inject_test.py`, `inj1/`; written at the
  DBI loader's return before his code first ran): lent at his attack, Comet choked in the jar for 3
  bars, danced again at i=379 and the jar went and the slot came back one frame later. Confirmed
  for the code; the rebuilt candidate still needs its own cold-boot check.
- Static: overlay compiles (effect 8362/8428 bytes, P2 state end +0x3EA4 < +0x3EA7),
  test_gaso_overlay 24/24. test_gaso_port's victim test and check_attacks need the rebuild.

## 2026-10-30: built and checked (merges 4c6982c Retry camera, 7d3900d jar pose)

- **Build.** Test image `BAG2_build/tests/gaso_jar` (`ce_c.py sync`, `ce_build.py build --experiment
  community --out ...`; the candidate was open in the user's emulator): gate 94 tests OK, BAG1
  checks Frida, Hamm, Gas-O passed (test_victim_chokes_in_bag1_pose, check_attacks,
  test_restarted_match_replays_the_intro).
- **Jar, built code, no RAM writes** (`runtime/jar_check.py built_choke`, DEBUG P1 CPU 80, Comet):
  at beat 297 the jar landed, the victim's clip was 70 from i=73 to 378 (3 bars, recover 2 -> 0),
  clip 2 at i=379; `fixes/built_choke_200.png` choking in the jar, `built_choke_450.png` jar gone,
  dancing. Two earlier matches: jars dodged or none thrown.
- **Retry** (`runtime/retry/retry_log.py` on the candidate rebuilt with 4c6982c by another session):
  Retry during Ready/Go (`--early 200`) on Gas-O, Frida, Pinky, during the fly-in on Hamm, mid-song
  on Gas-O, and a 1P campaign match on Gas-O's stage all replay the fly-in; the pose differs from
  the first opening only on the 2-4 frames around the Retry press (`runs/built_*.json`).
- **Stage preview.** The user's 500x320 picture shows in the Debug Stage Select panel at slot 15
  (`runtime/fixes/stage_preview_gaso.png`). `tools/assets/gaso/*` is git-ignored: add it with -f.
- Not run: Gas-O on P2, costume 2, pair victims (Capoeira, Chichi & Sally), Practice RETRY.
