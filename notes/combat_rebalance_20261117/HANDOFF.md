# Combat rebalance: Phase 0 handoff (2026-11-18)

Executes `docs/BAG2CE_COMBAT_REBALANCE_IMPLEMENTATION_PLAN.md` section 17, Phase 0 ("enable"). Phases 1 to 5 are
not started; see "Stopped at" below.

| | |
| --- | --- |
| Branch | `claude/combat-rebalance-20261117` (desktop worktree `.claude/worktrees/readme-execution-905386`), from `4290822` |
| Plan branch | `experiment/combat-rebalance` (worktree `C:/workspace/combat-rebalance-20261117`) is untouched at `4290822`; this branch is its continuation and can be fast-forwarded onto it |
| Test image | `<worktree>/BAG2_build/tests/combat-rebalance/BAG2CE_USA.bin`, SHA-256 `f4a82dc8dd273eacd93fcd6dbe1b0c0d4209d2c6871f6aca555db2e5a77d8d04`, profile `community`, Studio export digest `663e8d62837ca27a739d7d6cc2cecf12ed0e01878af7d46eb818d976bcb2b1e0`, port gate 842 tests OK (`logs/build_phase0.log`) |
| Baseline | candidate `F46DFB83...` from `cf3d5c4` ([BASELINE.md](BASELINE.md)) |
| Emulator | own DuckStation `C:/workspace/ds_combat_20261117`, PID 57256, MCP `127.0.0.1:2433`, private card `memcards/Bust A Groove 2 (USA)_1.mcd`; cold boots only, no save states |
| Studio | canonical `BAG2CE_Studio` NOT written (see "Studio reconciliation") |
| Published / pushed | nothing |

## What changed

**Retail component:** Game Flow (BUST2.BIN entry 4), `Match_UpdateFrame` (`8009A058`) section D6,
`8009AD30..8009C5FB`: bar judgement, CPU decisions, attack resolution, launches, streaks, voices, score.

| File | Change | Kind |
| --- | --- | --- |
| `decomp/game_flow/match_judge/match_judge.c` NEW | `Match_JudgeBar(human0, human1)`: D6 as compiled C | original logic, reconstructed; CE CPU LEVEL reads kept as marked CE adaptations |
| `decomp/game_flow/match_judge/README.md` NEW | component record | |
| `tools/timing_display.py` | second translation unit (`SOURCES`), D6 room slot `8009AD44` (6,328 bytes), five-word entry stub at `8009AD30`, two-stage packing (HUD bytes unchanged), `D6_ADOPTED_SHA256` guard, `--offline`, the `8009C5EC` CALLS hook retired (the C calls `CE_TimingNext`) | CE tooling |
| `tools/options_menus/cpu_level.py` | the two D6 blocks (`8009AD94`, `8009AFB4`) retired; D5 and `Match_ResetState` blocks kept | CE tooling |
| `patches/ghidra/edits.json`, `decomp/timing_display/imported.json` | written offline by `timing_display.py --offline`; Game Flow runs inside `8009AD30..8009C5FC` only | export |
| `tools/test_match_judge_decomp.py` NEW | differential and mutation test, prelink and relinked | test |
| `decomp/game_flow/BATTLE.md`, `coverage.md`, `annotations.json` | evidence level and location of D6 | docs |
| `notes/combat_rebalance_20261117/` NEW | baseline, space, liveness tool, CRLF mirror tool, runtime script, harness fork, logs | notes |

**Plan deviation:** the plan put the source at `decomp/game_flow/c_build/match_judge.c`. `tools/ce_c_functions.py`
compiles every `.c` in that folder as its own input (and the ce_c receipt hashes them), so it lives in
`decomp/game_flow/match_judge/` instead.

## Evidence

| Check | Result |
| --- | --- |
| Liveness of `Match_UpdateFrame` around D6 (`tools/liveness.py`) | live in: `s2`, `s3` (human flags), `s6` (native `g_XaClock` base), `sp`; live after: only `v1 = 0x80060000` (and the epilogue's saved registers) |
| References into `8009AD44..8009C5FB` from elsewhere in Game Flow | none (branches, jumps, data words) |
| Prelink differential (`test_match_judge_decomp.py`, 20,000 states, seed 20261117) | equal: all RAM except stack and the D6 code, ordered calls with arguments, `v1`, `sp` (`logs/test_match_judge_decomp.log`) |
| Native instruction coverage by the random states | 1,579 of 1,587; the 8 not run are three divide-by-zero `break`s, one dead fall-through and the Pander-boss CPU-attack corner (`8009B294..8009B2A0`) |
| Mutation checks (7 deliberate errors in a copy of the C) | all 7 detected |
| Relinked differential (candidate F46DFB83 native D6 against this image's compiled D6, after the CE relink, 20,000 states) | equal (`logs/test_relinked.log`); Game Flow differs only in `8009AD30..8009C5FB`, main executables identical |
| Build + mandatory port gate | 842 tests OK, archive layout identical to the candidate (44,213 sectors) |
| Existing suites | test_timing_display 53 OK, test_ported_stage_guards 13 OK, test_pad_judge_decomp 6 OK, test_ce_c 13 OK, test_ce_c_functions 18 OK |

**Runtime (cold boots of the test image, `runtime/phase0.py`):**

| Mode | Result |
| --- | --- |
| Attract demo from the title idle timer | PASS: state 11, game type 0, both CPU sides judged (1 -> 16 bars each), scores advanced, a launch occurred; Start returns to the title |
| Options > DEBUG > STAGE SELECT, P1 CPU 80 vs CPU, stage slot 0, whole song | PASS: song end reached, 46/48 bars judged, a launch and a hit, scores 21,800 / 20,170; the route returns to Options afterwards (designed exit; the first version of the check wrongly expected the result state to persist and was re-evaluated) |
| 2P VS Heat vs Comet, both sides pressing R1 only, whole song | PASS: 46/50 bars judged, 3 launches, 3 hits, scores floor at 0 |
| PRACTICE | PASS: 42 bars judged, stock stays (2, 2) in the match (re-evaluated on in-match records; the first check counted the zeroed stock from before match reset) |
| ONE PLAYER as Heat (no P1 input) to the song end | PASS: 52/48 bars judged, CPU 19,020 |
| Balance harness fork, one scripted match (Accurate Heat vs Good Kitty-N, stage 0, seed 101) | completed, 9,793 frames, 29,790 / 23,610; all 61 score changes verified against the dance-award table, card unchanged (`harness/phase0_run.json`) |

Not run: WIDESCREEN, retry/CONTINUE, a ported character in a match, interpreter vs recompiler, real hardware.
The runtime checks show the game plays normally; they cannot show bit-equality with the baseline because the
CPU's `rand()` stream depends on timing. Bit-equality is what the two differential tests establish.

## Space (step 7), updated 2026-11-18

Phase 0 alone left 484 bytes free. On the user's request ("do as much as you can to optimize space") further
native Game Flow code was rebuilt as compact C, each routine differential-tested the same way as D6:

| Routine | Native | Saved | File |
| --- | --- | --- | --- |
| D6 (base-pointer globals, -fschedule-insns) | 6,348 | 1,028 | match_judge.c |
| Command_SelectNext | 1,224 | 464 | command_select.c |
| LampMeter_Update + LampMeter_UpdateMatchFinale | 5,228 | 1,396 | lamp_meter.c |
| Practice_DrawHud + PracticeResult_DrawAndInput | 1,812 | 576 | practice_screens.c |
| HudPopup_JitterGlyph | 824 | 332 | hud_popup.c |
| LampMeter_Init | 472 | 88 | lamp_meter.c |
| two dead switch tables | 128 | 128 | rooms in timing_display.SLOTS |

**Free now: 4,160 bytes** (pool 32,180, used 28,020). Phases 1 to 3 are estimated at 3,700 to 4,900; the
5,000 target is not yet met. Remaining candidates and estimates: [SPACE.md](SPACE.md).

Evidence for this step: `logs/test_space2_all.log` (15 tests: every routine on 20,000 prelink states with
mutation checks, and on the built image 6ce3f6ab after the relink against candidate F46DFB83, all equal);
build `logs/build_space2.log` (port gate 842 OK); cold boots of image 6ce3f6ab: a full Debug Stage Select
match through Fever Time back to Options (`logs/run_space2_debug.log`), the attract demo, and a full PRACTICE
run to the rebuilt result screen and QUIT (`logs/run_space2_practice_full.log`, screenshots checked).

**Latest image (2026-11-18): `40e5dc40...`** (`BAG2_build/tests/combat-rebalance`), port gate 842 OK
(`logs/build_space3.log`); lamp-meter and relinked tests on it, 20,000 states each (`logs/test_space3.log`); a
full Debug Stage Select match through Fever Time back to Options, lamps drawn in their colours
(`logs/run_space3_debug.log`, screenshot `runtime/shots/space3_debug_end.png`).

**Regression found and fixed:** commit 109954d drew the lamp meter's lamps dark. lamp_meter.c's local sprite
record was 24 bytes but the real TimSprite element is 48, so `g_HudSprites[1].clut` read the wrong word. The
differential test missed it because the sprite table was zero in both test images; the lamp state now
randomizes `g_HudSprites`, and the old struct is detected by it. Found by comparing match screenshots.

Pitfalls found: the relink cannot follow a register into an indirect jump, so rebuilt units use
`-fno-jump-tables`; retail indexes run past small arrays (LampMeter's relight writes `lit[3]`), so they use
`-fno-aggressive-loop-optimizations` and plain pointer arithmetic there.

## Studio reconciliation (integration owner)

The D6 import exists only in this checkout's `patches/ghidra/edits.json` and `decomp/timing_display/imported.json`.
Importing it into canonical Studio would remove the `8009C5EC` hook that every other checkout's timing receipt
pins, so it must wait until this branch is integrated. Then: `python tools/timing_display.py --apply` under the
Studio lock (its guard accepts exactly the pinned pre-import D6 bytes), export, and name `Match_JudgeBar`
(`8009AD44` in this placement) in Ghidra.

## Remaining binary dependencies

The rest of `Match_UpdateFrame`, `Command_SelectNext`, `Cpu_AdvanceCommandInput`, `Score_UpdateTier`, the lamp meter,
pop-ups, the pad judge (readable, differential-tested, not source-built), the animation system and every character
overlay.

## Environment notes for the next session

- Build from this worktree with `BAG2CE_MAIN=<worktree>` (else `tools/pinky_env.py` writes Pinky's rows into the
  primary checkout's generated archive; one such build here appended to the primary's
  `BAG2_build/generated/frida_model/BUST2.BIN` and `BUST2_04.XA` at 23:35 on 2026-11-17; `build_frida_model.py`
  rewrites that archive from scratch on the next build).
- `BAG2_build/tests` must be a real folder; `generated` was copied from `C:/workspace/robo-giant-20261114` (at
  `cf3d5c4`); `candidate` and `memorycards` are junctions to the primary.
- Receipt-hashed sources need the temporary CRLF mirror for a build
  (`python notes/combat_rebalance_20261117/tools/crlf_mirror.py apply`, then `restore` before committing).
- Next verifiable step: the space decision, then Phase 1 step 10 (`combat_tuning.json`).
