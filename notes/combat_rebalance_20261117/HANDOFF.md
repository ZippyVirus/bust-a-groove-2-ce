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

## Space, second round (2026-11-18, "continue shrinking")

Three more units, each original logic reconstructed and differential-tested like the first round
(`tools/test_match_judge_decomp.py`: HudPopupsDifferential, MatchFlowDifferential, RetryMenuDifferential):

| Unit | Native routines | Native | Saved |
| --- | --- | --- | --- |
| `hud_popups.c` | the 11 judgement-word pop-up routines, Hud_ResetMatchState, Hud_DrawMatchOverlay, Hud_DrawBothSides, table 8008F72C | 5,620 | 1,440 |
| `match_flow.c` | GameFlow_Update, Match_Update, MatchEnd_DecideWinner, MatchEnd_WaitIdleAndBranch, FeverTime_Update, Practice_Update, PracticeResult_Update, LoopSfx_UpdateFade, table 8008F7A4 | 5,816 | about 1,160 |
| `retry_menu.c` (+ `practice_screens.c`) | Pad_ReadPressedCheckConnected, Pause_CheckOpen, Pause_UpdateMenu; NEW CE helpers Menu_Choose / Menu_Confirm now also serve PracticeResult_DrawAndInput | 808 | 180 |

**Free now: 7,000 bytes** (pool 44,484, used 37,484). The plan's estimate through Phase 3, raised on 2026-11-18
for the liquid fill, orbs, shake, aura and blue Block (plan 4.6, 5.7, 5.8), is 5,150 to 7,050 (with a procedural aura on the collecting dancer).

Native coverage of the random states (unicorn code hook on the native image): pop-ups 1,397 of 1,399
instructions (the 2 not run are an unreachable state test), flow 1,454 of 1,463 (not run: 7 divide-by-zero
`break`s and a negative flow phase), pause 202 of 202.

Test-harness changes: GTE calls (RotMatrix, SetRotMatrix, ApplyRotMatrixLV) are stubbed and record the data they
read; stubs can return values from per-state lists (`RET_SLOTS`: Actor_GetAnimStatus, Fever_LoadStep,
Font_TextWidth); Font_TextWidth records its string up to the terminator.

Gate finding: the first build failed the port gate (842 tests, 1 failure: `test_ported_end_shots.FeverTheme.test_feverbegin_stays_retail`). The BAG1 Fever port (tools/bag1_fever.py) keeps FeverTime_Begin byte-for-byte retail and decides only in its Xa_Play stub; the C version made the same calls in the same order, but the invariant stands, so FeverTime_Begin stays native (logs/build_space4.log of the rebuild).

The first full 20,000-state run found three more things the short runs missed, all fixed: the native passes
the CONTINUE digit to Continue_DrawCountdown with `lbu` (the C passed it sign-extended; only a negative count
differs, which play does not reach, but it now matches); the test's native image is the export's HUD plus
retail late rooms, so once the HUD unit called the C body of Pad_ReadPressedCheckConnected directly the native
image jumped into retail bytes of another routine. Pad_ReadPressedCheckConnected now keeps its native entry
(a veneer, 8 bytes) and the HUD binds that entry, the pause routines call the body Pad_PressedConnected. The
test images come from this checkout's export: re-import (`timing_display.py --offline`) before running the
differentials after a source change. Five flow mutations sat on paths too rare for 3,000 uniform states; the
flow generator now adds focused scenarios (CONTINUE reaching zero, a decided winner around the Fever lines,
the Practice announcer thresholds, a due Practice replay entry), and the `dur >> 1` mutation, equivalent for
the non-negative durations play uses, was replaced. Free space after these: 6,992 bytes.

**Evidence for this round (image `e5cb5051888effde...`, `BAG2_build/tests/combat-rebalance`):**

| Check | Result |
| --- | --- |
| Build + mandatory port gate | 842 tests OK (`logs/build_space4.log`; attempt 7, the shared Studio lock was held by another session) |
| Prelink differentials, 20,000 states + mutation checks | HudPopups, MatchFlow (with focused scenarios), RetryMenu, PracticeScreens: OK (`logs/test_space4_prelink.log`); the other classes passed the same full run before these fixes |
| Relinked differentials against the baseline image `f46dfb83...` | D6, Command_SelectNext, and every rebuilt routine (lamp meter, Practice screens, jitter, pop-ups/HUD dispatcher, pause, flow): OK (`logs/test_space4_relinked.log`). The shared candidate had been rebuilt by another session, so the baseline copy in `BAG2_build/tests/base-robopool-20261117` of the primary checkout was used (BASELINE.md) |
| Cold boots, image `a866a4de...` (before the last fixes) | Debug Stage Select match to Options (pop-up words and letter fly-out on screen); 1P loss -> CONTINUE -> Start replays; pause menu cursor and RETRY; SECOND SHAKER banner -> VS; Practice to the result screen and QUIT; VS; attract demo; Fever Time forced by a RAM score write -> plays -> Options (`logs/run_space4_*.log`, `runtime/shots/space4_*`) |
| Cold boots, image `e5cb5051...` | 1P loss -> CONTINUE -> replay; pause menu and RETRY; SECOND SHAKER banner (`logs/run_space5_*.log`) |

Not run: WIDESCREEN, ported characters in a match, real hardware, interpreter vs recompiler.

Pitfalls found: the native passes the pause choice to RetryMenu_Draw with `lbu` (a `s8` prototype draws a
choice of 0xFF differently); the Practice replay falls back to the idle clip when a recorded clip id is negative
even though it advances the replay index; a function stubbed by address in the test is bypassed when the
compiled side calls the C symbol directly, so a routine that becomes C must leave the stub list.

Design decisions recorded in the plan the same day (no code yet): start with one circle and a liquid fill;
orbs with the motion of the user's Meta Knightmare Ultra clip in the stock circles' own blue glow, shaking the
circles on arrival (5.7); Block tinted blue like Rebel's Guard through the dancer's colour matrix and back
colour at `char + 0x157C / 0x159C` (5.8); decisions 11 to 13 in 16.2.

## Phase 1 (2026-11-18): shared meter, display, Classic switch

Branch `experiment/combat-rebalance-phase1-20261118` (from `claude/combat-rebalance-20261117` 504c6bf; the user
asked for a new experimental branch). Plan section 17 steps 10 to 16.

| Step | Done | Where |
| --- | --- | --- |
| 10 tuning data | every default of sections 5 to 10; generator range-checks, `--check` in the tests | `tools/combat/combat_tuning.json`, `gen_tuning.py`, `match_judge/combat_tuning.h` |
| 11 combat state | `CE_Combat[2]` (16 bytes per side), reset, spend, award (Good 12 / Just 18, two-bar x2, streak 6..8 +4/+6/+8, comeback to 1.40x at 10,000 x N/256, solo half), profile row 0 for every identity | `match_judge/combat.c`, `combat.h` |
| 12 hooks | D6d launch pays through `Combat_Spend`; D6e `Combat_OnAward`; `Match_ResetState`'s call 80099958 -> `Combat_ResetThenSelect` | `match_judge.c`, `timing_display.py` CALLS |
| 13 HUD | gain branch in the stock animation; the user's 5.7 display: displayed level, liquid in the filling circle (darker, no glow), orbs on a curve from the projected chest, 1 px shake per arrival, Sfx 0x0F at two full circles, procedural blue flame aura on the collecting dancer | `match_judge/meter_hud.c` (the stock circles moved there from the HUD unit, entries kept at 80095004/800951F0) |
| 14 Classic switch | DEBUG row 4 COMBAT RULES (shown REVISED / CLASSIC), RAM-only byte 800527FE (`native_tables.STRINGS` installs 0) | `tools/options_menus/cpu_level.c`, `.py` |
| 15 tests, simulator | `test_combat_rules.py` (7: start, gain model, 8.1 comeback table, award matrix, spend, header current, simulator reproduces 8.2 within 1); `combat_sim.py` | `tools/` |

Classic equals retail: the D6 differential runs with COMBAT RULES = CLASSIC and stays equal to the native D6;
`test_timing_display.py` (53) compares the moved stock circles' packets with retail under Classic.

**Space.** Phase 1 cost about 4,800 bytes (rules about 1,100, display about 3,700) against the plan's 700 to 900
plus the 5.7 additions; paid for by rebuilding a second batch of flow routines (`match_flow.c`, 2,564 native
bytes) and folding PolyFT4_DrawRotScaledCentered into the lamp code. **Free: 2,660 bytes.** Phase 2 is estimated
at about 2,900 to 3,900 bytes, so more space is needed first (candidates: the rest of Match_UpdateFrame,
Match_ResetState / Chart_Load / setup routines with their CE words, TimingGauge_*; or the lighter aura, the
user's option 2). Decision recorded with the user: keep the chosen display, free more space, revisit the aura
only if Phase 2 runs short.

**Options chain finding.** `cpu_level.py`'s repeat-import path would have re-pointed the Options chain head
(800A0000/10) to itself, cutting out the later wrappers (soundtrack pages -> widescreen -> CPU LEVEL -> remapping).
It now keeps the head when a later wrapper owns it, reads its own chain targets from its code (800A2360 /
800A2C70), keeps `CE_CpuLevelUpdate`/`Dispatch` at 800A7800/800A7970 (widescreen chains to them by address), and
puts its strings in the free 800A7410..800A74FF. Options tests (widescreen, options style, ported-stage guards,
soundtrack pages): 46 OK.

**Test-harness changes.** New CE state (`CE_Combat`, `Orbs`, `View`) is masked from the RAM comparison;
routines rebuilt into C are no longer stubbed (both images run their own version); `CE_TimingNext` is stubbed at
its current address (the HUD unit's packing moved it); the stock draws are stubbed for the pop-up test (they are
tested by `test_timing_display.py`); `test_timing_display.py` sets COMBAT RULES = CLASSIC and stubs
`Command_SelectNext` at its compiled address (six of its tests had failed since commit 4298a14 because it still
looked the native binding up; fixed).

**Evidence (image `81a5dc414551ef9a...`, `BAG2_build/tests/combat-rebalance`, port gate 842 OK, `logs/build_phase1.log`):**

| Check | Result |
| --- | --- |
| DEBUG page | COMBAT RULES row shows REVISED / CLASSIC, Right/Left toggle byte 800527FE, P1 CPU LEVEL still steps (`logs/run_phase1_menu.log`, `runtime/shots/phase1b_menu_*`); "REBALANCE" ran past the panel edge in the first build and became "REVISED" |
| Rebalance match (Debug Stage Select, P1 CPU 80 vs CPU, normal speed, 548 samples) | start meter 25,600 and stock 1 on both sides; gains; never above 51,200; reaches two circles; 2 launches spend one circle each; stock = meter / circle (one sample read across an award, allowed) (`logs/run_phase1_meter.log`) |
| Display on screen (`runtime/shots/phase1b_meter_gain*`, crops `phase1_circles_zoom.png`, `phase1b_aura_zoom.png`) | orbs pop off the dancer and fly to the circles; the second circle fills from the bottom as a darker blue liquid with a wavy surface on both sides (P2 mirrored); full circles glow; aura visible around the collecting dancer after raising its peak from 0x60 (too faint in the first build) to 0xA0 and widening the oval |
| Classic match | start meter 51,200, stock 2; no gain; stock follows (the CPU sides did not attack in that match) (`logs/run_phase1_classic.log`) |
| VS, both humans pressing R1 | a launch takes P1 from one circle to none; a hit lands (`logs/run_phase1_vs.log`) |
| Regression boots | 1P loss -> CONTINUE -> replay; pause menu and RETRY; SECOND SHAKER banner; Practice to the result screen and QUIT: all pass |

**Lock scope (user request).** The first Phase 1 build sat on another session's shared `ghidra` lock although it
never opens canonical Studio. `ce_build.py` now takes checkout-scoped locks for an isolated worktree build
(`tools/multi_llm.py isolated_build_scope`, documented in `docs/MULTI_LLM_WORKFLOW.md`); candidate builds, publish
and Studio transactions keep the shared locks.

**Not done in Phase 1:** CPU launch chance by circles (7.3 lists it with the Phase 2 CPU policy); T22 ten demo
boots; T26 interpreter/30 fps comparison; T27 hardware; the meter display has no unicorn test of its own under
Rebalance (its arithmetic is small; it is checked on screen).


## Space, third round (2026-11-18, "Free space, then Phase 2")

All of `Match_UpdateFrame` is now compiled C (`decomp/game_flow/match_judge/match_frame.c`, body `Match_Frame` at
the native entry 8009A058, D6 still `match_judge.c`), and so are `Match_ResetState`, `Chart_Load` and
`Cpu_AdvanceCommandInput` (`match_setup.c`: `Match_Reset`, `Chart_Read`, `Cpu_StepInput`). Two switch tables became
room (8008F7BC, 8008F7D4; merged with 8008F7A4 into one 88-byte room). The CE edits those ranges carried are made by
the C and retired where they lived: the four input `CALLS` hooks, the `CE_IntroHud` block, the D6 stub, the
80099958 and 80099B20 hooks, and both remaining `cpu_level.py GAME_FLOW` blocks (now empty). `timing_display.ABSORBED`
records each range's pre-import CE bytes; the importer takes the first import only over exactly retail plus those.

Pool: capacity 56,632, used 52,004, **free 4,628** (from 2,660); largest pieces 2,932 / 816 / 596 (`SPACE.md`).

Tests (`tools/test_match_judge_decomp.py`): `MatchFrameDifferential` (whole routine, native with its CE words vs
C; 11 mutations, focused READY-threshold and turn-steal-merge scenarios), `MatchSetupDifferential` and
`ChartLoadDifferential` (10 mutations), `RelinkedFrameAndSetup` (built images, each image's own CE call targets
stubbed). Harness changes: per-machine stub sets; the D6-only tests enter through an off-image trampoline that
continues at an off-image address (0x8009C69C is compiled code now); late-packed CE callees are parked off-image in
the native image (their fresh address can fall inside a restored native range). `test_song_title.py` runs the old
four-word intro block from a trampoline. One documented difference: for a command longer than 7 buttons the native
CPU input compared with an uninitialised register; no such command exists and the C does not advance there.

Evidence (image CRC32 `96B864A4`, `BAG2_build/tests/combat-rebalance`, port gate 842 OK):

| Check | Result |
| --- | --- |
| Relinked vs `base-robopool-20261117` | D6, Command_SelectNext, lamp/Practice/pop-up/pause/flow routines, the whole frame and the three setup routines: equal (6,000 states each) |
| Cold boots (`runtime/*_space2_results.json`) | Rebalance meter (start 1 circle, gains, cap, stock = meter/circle; no CPU launch happened in that song, a 1-in-32 roll per shared bar), Classic (start 2, no gain, one launch), VS (a launch spends a circle, a hit lands), 1P loss -> CONTINUE -> replay, pause/RETRY/challenger, Practice to its result screen and QUIT, attract demo and Start, a full Debug song with 4 CPU launches through Fever Time back to Options: all pass |

## Phase 2 step 17: which miss clip is the one-foot stagger (done: 0x7C)

`runtime/phase0.py misses [slot] [object]`: P1 human and idle; right after each bar is judged P1 gets the next miss
clip exactly as D6 plays one (`next_clip`, one-bar `clip_param`, mode 1). Sheets: `miss_chain_heat_pass1.png`,
`miss_chain_heat_pass2.png` (Heat, id 0), `miss_chain_second_character.png` (Shorty, id 5); per-clip GIFs
`miss_heat_7C.gif` .. `miss_second_81.gif`. Two earlier attempts are not usable: `force_clip` (mode 5) and forcing
while both sides were CPU (the live dancing and a finisher camera overlaid the clips); pressing only Square as P1 gave
no judged bars on this route. Reading of the frames (0.18 s apart): 0x7C a wobble that ends off balance (Shorty
balances on one foot mid-clip), 0x7D a short upright recovery, 0x7E a lean onto one leg with the other raised,
0x7F hops, 0x80 a tumble or flip, 0x81 a fall flat to the floor (also a two-bar id in D6). Candidates for the
one-foot stagger were 0x7C or 0x7E. **The user picked 0x7C** (2026-11-18, frame 0 of `miss_heat_7C.gif`).

## Phase 2 step 18 (2026-11-18): strengths, costs, defence matrix, knockdown, pose guard, blue Block

`combat.c` (NEW CE, Rebalance only; Classic still runs the vanilla code in `match_judge.c` and stays equal to
the native D6 in the differential tests):

- `Combat_Intent` (D6b): a Jammer asks for a heavy when the side holds two circles and entered every arrow of
  the offered command before R1 (commands of 3+ buttons; the pad judge already recognises R1 after arrows as
  Jammer and keeps `steps_entered`, `pad_input.c` 80011A04); a CPU side picks heavy with probability level/128.
- `Combat_Spend(side, intent)` (D6d): light one circle, heavy two (a heavy with one circle is a light), finisher
  flash Sfx 0x0F as the heavy's telegraph, Just launch refunds 15. No launch while the opponent is down.
- `Combat_Resolve` (D6c): plan 7.2 matrix. Block (R2 Good: clip 0xAB, blue guard, sender +25 meter, heavy moves
  200), Dodge (R2 Just: +10 meter, up to 1.5x for the leader), Counter (R1 Good vs light: -250 / -150 removed,
  +20 meter, clash effect 0x15, clip 0xAC; vs heavy it fails into a full hit), Reflect (R1 Just: returns 0 and
  `match_judge.c` runs the vanilla send-back, strength and owner kept), whiff on a downed side or on a light
  into a two-bar pose, guard break on a heavy into a pose (half transfer, no knockdown). A hit uses the
  attacker's profile row: transfer (+100 per reflect), knockdown turns T (bars = recover = sit-out = kd = T+1),
  T = 0 plays the victim's stagger clip 0x7C with vibration (miss chain untouched), T >= 1 the attacker's
  reaction clip time-fitted to T+1 bars; `hit_flag_b` (solo steal) only when the row arms it (heavy, generic).
  The vanilla autohit quirk (ids 6, 7, 15) is gone under Rebalance (decision 8).
- `Combat_EndBar` (D6f): knockdown countdown. `Combat_Tint` (every frame, between the light update in
  `Exe_FrameUpdateB` and the dancer draw in the flush loop; order logged with `runtime/tint_order.py`): the blue
  guard, colour matrix red row 1/4, green 1/2, blue 5/4, blue back colour with a shimmer. The game rebuilds that
  matrix every frame (light update 80022D48 copies it at 800233F0), so no restore is needed.

Tests: `tools/test_combat_rules.py` `Phase2Rules` (every matrix cell against a model of the plan, costs, intent,
tint, countdown; 12 tests OK); Classic differentials still equal. Live (`runtime/phase0.py matrix`, image built
2026-11-18, gate 842 OK, `matrix_p2n_results.json`): forced attacks on a CPU-vs-CPU match reached hit (light and
heavy), Block (light and heavy, blue), Dodge, Counter and whiff; all checks pass; captures in
`phase2_matrix_sheet.png` (local, png ignored). Pool free about 2,400 bytes after this step.

## Phase 2 steps 19 to 21 (2026-11-18): profiles, statuses, CPU policy, cues

- Identity (`profile_for` in `Combat_Reset`, plan 4.4): Hiro 8, Pander 6, Pinky 21, Hamm = Heat (id 0) in costume
  4/5 (`g_PlayerCostume` 8005FB58); everything else, roster slots 25/26 and every alternate version, generic.
- Statuses (`apply_status` on a hit, `Combat_Points` in D6e after bonus doubling, plan 6 and 8.4): Siphon (Hiro,
  heavy only), Curse (Pinky; purify by Justs on completed moves), Gravity (Pander; counts one command per bar
  once the victim is up). One status per side; a weaker one is ignored while a stronger is active.
- Gravity on screen: the HUD unit cannot grow (its first-stage packing is fixed and full), so `match_frame.c`
  hands the unchanged row drawer a transformed copy of the command (mirrored; or reversed with each arrow its
  opposite) and suppresses the progress shading and, for the heavy, the timing feedback row during that draw.
  Checked on the real frame with a known command (`test_combat_rules.Phase2Statuses.test_gravity_row`). Not
  done: the plan's tinted, pulsing command frame before the first affected command (HUD unit).
- CPU (plan 7.3, `cpu_judge` + `Combat_CpuLaunch`): (1 + full circles) in 32, doubled when trailing by more than
  half the comeback deficit, never at a downed opponent; heavy with probability level/128; against a heavy a
  non-Just Jammer becomes a Dodge with probability level/128; Gravity adds a per-frame slip chance to a CPU
  victim (`Cpu_StepInput`, about 35% / 60% per bar).
- Cues: the JAMMER hint hides while the opponent is down (`hud_popups.c hints()` shows the hint a zero stock);
  a pulsing status diamond by the circles (gold Siphon, violet Curse, green Gravity; `meter_hud.c status_mark`).
  Not done: the heavy telegraph tint on the defender's PARRY/DODGE hint, and dropping PARRY from the hint against
  a heavy (both inside the HUD unit's `hint_word`); the heavy's finisher flash is the telegraph for now.
- Space: pool free 456 bytes. The two items above, any further cue, and Phase 3 need another space round first
  (candidates: Match_Prepare 944 and GameFlow_FinishMatch 880, both with CE edits to absorb).
- Crash found live and fixed (2026-11-18, Pinky run): the Counter started effect 0x15 (the clash spark) without
  setting its duration at char+0x1726; that effect divides by half of it (exe 80019064, `break 7` at 80019078),
  so on a dancer that had never reflected the game trapped into the BIOS exception loop (music clock frozen at
  beat 152). Vanilla sets 0x1726 just before 0x15 on a Reflect; the Counter now does the same, and the unit test
  checks it. `runtime/phase0.py matrix` now fails a run whose judgements stop while the song still plays.
- Build: `-fno-zero-initialized-in-bss` for the rebuilt units and explicit zero initialisers in `meter_hud.c`:
  a NOBITS section that opens a slot fails the link ("type changed to PROGBITS").

Live (`runtime/phase0.py matrix [slot] [object]`, forced attacks on CPU-vs-CPU, image of this step, gate 842 OK):
Hiro (object 8): profile 1, light 450, heavy 500 + Siphon (6 awards, 1,200). Pander (object 6): profile 4,
kd 1/2, 200/500, Gravity 2/3 commands, a weaker Gravity kept out by a stronger one. Gas-O (object 21): generic
row. Pinky (object 20): profile 3, light 150 + Curse 1 (8 bars, 600), heavy 400 + Curse 2 (16 bars, 1,500), a
weaker Curse kept out by a stronger one, a Counter without the old crash. Hamm (object 19): profile 2, kd 1/2,
200/600, no status. A run can reach fewer than four matrix cells by chance (the CPU picks its defence at random);
every rule check and the liveness check passed in the final runs.

Final evidence (image CRC32 `B2C7706A`, `BAG2_build/tests/combat-rebalance`, port gate 842 OK): full prelink
suite 108 OK (4 relinked skipped there); relinked against `base-robopool-20261117` 7 OK (D6, command select,
routines, frame and setup; mutation checks skipped there by design); `test_combat_rules.py` 17 OK; cold boots
`*_p2final_results.json`: 1P loss -> CONTINUE -> replay, VS, pause / RETRY / challenger, Practice to its result
screen, attract demo, Classic (start 2, no gain): all pass. Not run in Phase 2: T11 solo-steal timing, T12
status into a solo, T17 high-tempo input offsets, T19 a pass per port, T20 campaign stages, T26/T27; the four
profile matches above are Debug Stage Select with forced attacks, not natural play.

## Space round 4 and the remaining cues (2026-11-18, "Yes, free space")

- `match_load.c`: VsMatch_LoadScene (80099B5C) and Practice_LoadScene (8009D824) are one compiled body with two
  8-byte entries (they differ only in Practice's single-dancer packing, stage remap and record buffer). Their
  song-title call sites (80099C14, 8009D8D4) are made by the C (ABSORBED). Two relink details: Practice's
  remap is the CE range 12..18 (`native_tables` range fix, moved to `RETIRED_RANGE_FIXES`, which the
  differential test applies to the native image), and the alias table is addressed from 80052E14 with
  stage - 12 as the native did (an address below 80052E10 lies in CharOverlay_HandlerB, which the relink
  relocates). `SceneLoadDifferential` (5 mutations) and `RelinkedFrameAndSetup.test_scene_load`.
  Match_Prepare and GameFlow_FinishMatch were not taken: the first calls three exe CE helpers with custom
  register conventions, the second is already mostly a CE rewrite.
- Cues (no HUD-unit change; the HUD unit's packing cannot grow): PARRY hid against a heavy until 2026-11-19
  (see below); an orange band pulses where DODGE shows while a heavy flies at that side; a green band lies over a Gravity
  victim's command row (pulsing while it waits, steady while active). Half-blended: additive vanished on
  bright stages. Checked in the running game (`runtime/cue_probe.py`, the packets in the frame's buffer, and
  `cue_zoom_2.png`); `test_combat_rules.Phase2Statuses.test_heavy_incoming`.
- Pool free after both: 504 bytes. The cues are visible but modest in size; tune in Phase 5 if wanted.
- Evidence (image CRC32 `DB656286`, `BAG2_build/tests/combat-rebalance`, port gate 842 OK): prelink suite
  (`test_match_judge_decomp`, `test_combat_rules`, `test_song_title`, `test_timing_display`) 111 OK, 4 skipped;
  relinked suite 8 OK, 2 skipped; cold boots `*_p2load_results.json` (VS, Practice to its result screen, 1P,
  pause, attract demo, Classic) and `matrix_p2cues*_results.json` all pass.

## PARRY against a heavy (2026-11-19, user decision 17)

"heavy's should not work against a normal parry, but should against a just parry": the matrix is unchanged
(Good R1 against a heavy = full hit, Just R1 = Reflect), but the PARRY hint stays shown against a heavy,
since a Just parry beats it (`hud_popups.c hints()` no longer hides it; pool free 508 bytes). Found on the way: the
Counter's leader bonus was computed after the Counter removed both sides' points, the model (and plan 7.2)
before; `combat.c` now rewards first.

## Phase 3 step 23: command level from groove points (2026-11-19, "move to phase 3")

- Rules (plan 10.2): `combat.c Combat_OnAward` adds groove points to `CombatSide.progress` for every completed
  move (Good 2, Just 3, a two-bar move 4 more) and takes 1 for a miss (0x7C..0x81, not below 0); attacks,
  defences and stolen points give none. `match_flow.c Tier_Update` (the native `Score_UpdateTier` entry, called
  only from D6) runs its native loop over the score under Classic and in Practice, and over the groove points
  against `{16, 32, 48, 64} x N / 256` otherwise, never lowering the level. Score still decides the winner,
  Fever, hype and the panel colours.
- Thresholds measured (balance harness, image E3F5F681, `{19, 38, 57, 76}` as planned): scripted Accurate reached
  level 4 at 54% / 57% of the song on stage 0 (Accurate vs Accurate, no attacks), 70% on stage 2 (Accurate vs
  Good, both attacking), 55% on stage 4 (vs Beginner, attacking); the Beginner stayed at level 1. Interpolating
  those arrivals gave `{16, 32, 48, 64}` (about 48 to 50% without attacks); now in `combat_tuning.json`.
- Space: Tier_Update grew from the native-sized loop to 244 bytes and Combat_OnAward by about 60. The pool had
  room in total but not in one piece (the exact packer proved no arrangement fits); combat.c is now compiled with
  `-fno-inline-functions-called-once` and meter_hud.c with `-fno-inline-small-functions` (measured 36 bytes
  smaller, and smaller pieces fill the gaps); the rule byte is read inline (`combat.h combat_classic()`) so
  Tier_Update needs no stack frame. `timing_display.pack()` takes a step budget for the late units and then
  falls back to seeded best fit (the exact search ran over 20 minutes on a near-full pool; the HUD unit keeps
  the exact search). Pool free: 256 bytes.
- Tests: `test_combat_rules.Phase3Progress` (groove points per command and rule set; the level at the native
  entry under Rebalance, Classic and Practice). `MatchFlowDifferential` still compares Tier_Update with the
  native under Classic. `runtime/level_report.py` reads harness traces for acceptance rows 1 and 2.
- Evidence (image CRC32 `8BEF5F9E`, `BAG2_build/tests/combat-rebalance`, port gate 842 OK): prelink suite 120 OK,
  4 skipped (run on the code with the planned thresholds; only the constants changed after); `test_combat_rules`
  27 OK on the final tuning; relinked suite 8 OK, 2 skipped on the final image. Harness, final thresholds
  (`runtime/level_p3_results.json`): the level never fell in any of the 4 matches (row 1 PASS). Scripted Accurate
  reached level 4 at 50% / 51% (stage 0), 44% / 49% (stage 2), 37% / 34% (stage 4), and 66% on stage 2 with both
  sides attacking: row 2 passes on stages 0 and 2, stage 4 is early (its song puts more commands per scoring
  beat; the native score table scales the same way, by N). Cold boots on 8BEF5F9E (`*_p3final_results.json`):
  1P to CONTINUE and replay, attract demo, Practice to QUIT; on E3F5F681 (same code, planned thresholds,
  `*_p3*_results.json`): VS, Practice, Classic (second run; the first had no CPU launch, a 1-in-32 roll),
  1P, demo, pause/RETRY/challenger, the attack matrix: all pass.
- Steps 24 and 25 (2026-11-19, "Continue"): `tools/bag2_moves.py` reads the relinked build again (moved command
  tables 8005E970/8005ECD0, overlay rows 8005F210, several DBI_ children per entry, roster ports on their
  template's tables) and writes the audit (`--audit`): `mix_audit.csv` (6,789 rows, 31 characters x 3 modes x 73
  ids, tempo from each song's chart) and `mix_audit_summary.csv`. `tools/combat/mix_proposal.py` writes
  `mix_proposal.csv` (212 Mix commands, old -> new). Findings and the proposal: `MIX_PROPOSAL.md`. Waiting for
  the user's approval (step 25); no list has changed. `test_bag2_moves.py` 8 OK (Frida's NORMAL 1-42 now
  checked against her BAG1 tree, the shipped lists since 2026-10-28; the test could not run on relinked builds
  before).

## Mix command rebalance (2026-11-19, Phase 3 steps 25 and 26)

The user asked to balance every character's Mix commands toward Robo-Z and Pander, keep each character's
personality, make up Mix lists for Frida, Hamm, Pinky and Gas-O, and have the 1st Groove versions inherit. The
lists are applied to the image (`17E3B0DE`, gate 842 OK).

- **Full record:** `MIX_REBALANCE.md`. It covers the method, the before/after table, how the lists are applied,
  the reviewed gate changes and the evidence.
- **Chart:** `mix_chart.html` (artifact WNAP8NhQY3J5U1A948dyGn).
- **Source of the lists:** `tools/combat/mix_lists.json`, from `tools/combat/mix_rebalance.py`. Applied by
  `tools/combat/mix_lists.py --offline` (edits.json for the Studio programs, the ports' C tables).
- **Studio reconciliation:** the character-program edits exist only in this checkout's `patches/ghidra/edits.json`;
  apply them to canonical Studio when integrating.
- **Follow-up, same day (user):** the rebalanced lists replace the originals completely; BAG1 ports keep no
  original Mix data (checked); 1st Groove versions now vary 15 commands by one step from their counterpart
  (`mix_rebalance.vary`, gate rule 1b relaxed to "same length and final, at most one step changed"). Keeping the
  originals as an option fits only past the end of each overlay, not in its list space; not built, waiting
  for the user's choice (`MIX_REBALANCE.md`).
- **Pitfalls:**
  - Runtime scripts must read game globals through the relink: `drv.read`/`drv.raw`, or the harness's `val`/`raw`.
    `drv.rt` is a literal runtime address, only for table and list pointers read from RAM.
  - The harness select grid no longer matches the roster: ids 21 and 22 pick Gas-O and Burger Dog.
  - Debug Stage Select always confirms Normal; set the mode bytes 8005FBBC/BD through `drv.write` while the scene
    loads.

## Groove bar: owned lamps and a weighted draw (2026-11-19, plan step "lamp meter")

The user: the harder Mix commands make FREEZE rarer, and the lottery was already too luck-based ("both players
influence the bars"), but it should keep a bit of luck. Decisions: owned lamps + weighted draw; words worth 1 / 2 /
3 lamps; once per song, never super early; a landed heavy knocks a lamp. Rules: BATTLE.md section 11 ("Groove
bar"); retail lottery traced and written up in section 9 (only 4 of 11 scripted Accurate matches matched, at 64 to
90% of the song).

- **Code:** `lamp_meter.c`, a NEW CE block: `groove_frame` (words, drawing, opening the draw), `groove_light`,
  `draw_bar`, `groove_draw` (the roulette in finale states 1 and 2), `Groove_Knock` (called from `combat.c` CB_HIT
  when heavy). `lamp()` takes its colour from `lamp_rgb` (0x808080 = the retail grey, byte for byte). State: a
  21-byte `G` (owners, ages, counter, newest, pop clock), cleared by `LampMeter_Init` under REBALANCE only (an
  unconditional clear added a `memset` to Classic's call log, which `HudPopupsDifferential` caught). The draw reuses the retail
  fields (`pulse_count` = steps, `pulse_limit` = 18 + rand() % 9, the landing lamp is `pulse_limit % 9`), hands
  the owner's bit to `g_LampMatchPlayers` / `g_LampMatchLatched` like retail, waits for the stage's −1, then lets
  the retail fly-off (states 3 and 4) clear the bar. Classic never reaches any of it (`combat_classic()`), and
  Practice never runs the meter.
- **Deadline (user, 2026-11-19: "ensure that changes regarding being less likely to encounter freeze combos until
  end of stages are taken into account"):** the first scripted matches (image 3444DC42) opened the draw at 40 to 56%
  without attacks but at 97 to 100% when both sides attacked (too late for the native payout). From `deadline_q8`
  (166, 65%) a bar of `deadline_lamps` (3) or more opens the draw; the roulette redraws `rand() % 9` until it lands
  on a lit lamp (`groove_draw`), so every lit lamp is one ticket. `Phase4Groove` covers both.
- **Tuning:** `combat_tuning.json` `groove`: values [1, 2, 3], earliest_q8 102 (40%), deadline_q8 166 (65%),
  deadline_lamps 3, heavy_knocks 1, owner palette P1 1 (purple) with tint (176, 96, 96), P2 0 (green) with no
  tint -> `CB_GROOVE_*` (gen_tuning.py packs the tint as 0xBBGGRR). The first version kept the column palettes and
  only tinted them; on screen the owner was hard to tell (screenshots 2026-11-19), so the palette follows the
  owner now.
- **Space:** the first version was about 1,600 bytes over. Made room with: helpers kept out of line (`noinline`),
  byte arrays, a separate draw path instead of threading the colour through the retail lamp states,
  `-mno-check-zero-division` on every rebuilt unit (−532: the `break 7` traps; the native code had none on these
  paths), per-file `-fno-*` options in `timing_display.SOURCES` where each measured smaller (about −880), and the
  OnePlayer_Load slot (`800962F4`, 944 bytes, called Match_Prepare in SPACE.md) as compiled C. Pool: 58,632 of
  58,924, 292 free (SPACE.md).
- **OnePlayer_Load in C (`match_load.c`):** one body for VS, Practice and 1P scene loading (`load_scene(mode)`),
  plus `pick_opponent()`, which reproduces the CE helpers that were in the native bytes: the route remap
  (`(u32)(v - 19) < 109` -> 0; `v >= 12` -> `g_StageAliasTable[v - 12]`), the visual-identity mirror rule (Heat
  in costume 2+ counts as none, id 12 counts as id 5), and Frida / Hamm on BAG2 ids 19 / 20 (char 0,
  costume 2 / 4, plus 1 against the same costume). The song-title hook (`800964EC`, CE_SongTitle_Load) is now a
  plain C call (CALLS is empty); the ABSORBED guard pins the four CE words that were in the slot.
  `SceneLoadDifferential` compares all three entries with the native bytes on random states (route tables planted
  at `800526AC + route * 17 + node`), with mutations for the route remap and the Hamm rule.
  The port gate's `test_visual_identity` checked that the 1P load calls exe `8002DB10`; with the slot compiled it
  now runs the candidate's compiled `pick_opponent` (unicorn, from the receipt) over every character, costume,
  opponent and side and asserts the same rule (a wrong "costume >= 3" rule fails it). The native call-site check
  still applies to images without the compiled slot. `docs/PORTING_BAG1.md` says so.
- **Tests:** `test_combat_rules.Phase4Groove` (6 tests: words light lamps; a full bar repaints the opponent's oldest;
  the draw opens only when full, settled and past `earliest`; roulette odds equal the lamp shares, checked over
  all 9 rand results; a heavy knocks the newest lamp, nothing after the draw; Classic leaves the retail path and
  Init clears G under REBALANCE only). `LampMeterDifferential` and `HudPopupsDifferential` still compare the
  retail lottery and its Init under Classic with the native bytes.
- **Runtime tools:** the harness snapshot now records `groove` (G) and `pulse`; `runtime/groove_report.py` reads
  harness runs: fill times, when the draw opened (checked against earliest), the share at the draw, the landing
  lamp vs the winner, who got the 8 double bars, knocks.
- **Pitfalls:**
  - An extern's `/* @0x... */` address comment must not contain `*`, or the BINDINGS regex misses it and ld
    reports the symbol undefined.
  - `memset` is stubbed in the unicorn tests: assert the call log (`('memset', G, 0, 21)`), not the memory.
  - Forcing `add_lamp` inline or calling `Combat_Classic()` from lamp_meter.c made the pool larger; keep the
    inline byte read `combat_classic()`.
  - The per-file `-fno-*` options trade a little speed for size; frame time not yet re-measured.
  - `lamp_state` (test_match_judge_decomp) did not set COMBAT RULES; the prelink check passed only because its
    executable holds a nonzero byte there. On a built image (byte 0 = REBALANCE) RelinkedRoutines compared the
    groove bar with the retail lottery. It now sets CLASSIC explicitly, like the D6 and pop-up states.
- **Evidence (2026-11-19, final image CRC32 `96E57B64`, `BAG2_build/tests/combat-rebalance`, port gate 842 OK on
  each of the four builds):**
  - `test_combat_rules` 41 OK; prelink suite (`test_match_judge_decomp`, `test_song_title`, `test_timing_display`)
    93 OK, 4 skipped (the relinked classes; the owner-palette change landed during that run and touches only the
    REBALANCE drawing, `LampMeterDifferential` rerun on the final code OK); relinked against
    `base-robopool-20261117` 6 OK, 2 skipped by design; `test_mix_lists` 9 OK and `test_visual_identity` on the image.
  - Harness (`runtime/groove_report.py`; `groove_bar_results.json`, `groove_deadline_results.json`,
    `groove_final_results.json`): every draw opened at or after its point, the roulette always stopped on a lamp of
    the winner, only the winner was paid.

    | Image | Matches | Draw opened | Paid |
    | --- | --- | --- | --- |
    | 3444DC42, full bar only | 4 without attacks (stages 0/2/4, Normal and Mix) | 40 to 56% | 4 of 4 |
    | 3444DC42, full bar only | 3 with both sides attacking | 97 to 100% | 0 of 3 (no shared section left) |
    | BA575FB7, with deadline | the same 3 attack seeds | 65% (3 to 5 lamps) | 3 of 3, at 67 to 88% |
    | BA575FB7, with deadline | no-attack control (stage 0) | 52%, full bar (unchanged) | yes |
    | 96E57B64 (final) | attack seed 204 | 65%, 4 lamps | yes, at 67.5% |

    Lamp counts follow the words exactly (each side's lamps = its COOL + 2 CHILLIN' + 3 FREEZE, plus repaints).
  - Cold boots (`*_groove`, `*_final`, `*_pander`, `*_robo`, `*_knock`, `*_final2`, `*_final3` results): 1P (the
    compiled 1P load) to CONTINUE and replay, VS, Practice to QUIT, pause / RETRY / challenger, attract demo, Classic
    (launch check passed on the second and third runs; zero launches in a song is a normal outcome of its 1-in-32
    roll), the attack matrix for Heat, Pander and Robo-Z Gold (every rule check passes; Robo-Z 350 / 900, Pander
    350 / 850, generic 250 / 700 measured). With lamps seeded (`GROOVE_SEED_LAMPS=1`), a heavy hit turned off the
    victim's newest lamp; blocks and hits after the draw took nothing. Screenshots `shots/groove_final_*`
    (`groove_final_lamps_zoom.png`: P1 red, P2 green, the roulette's lamp enlarged).
  - Open: the matrix's "several cells reached" failed in 4 of 5 runs today, missing Dodge and Reflect (Just
    defences 6 of 74 resolutions against 12 of 58 in earlier runs; the CPU defence code is unchanged and covered by
    the differentials, so probably chance, worth a larger sample). Streak words stay rare early in a song; the
    deadline values (65%, 3 lamps) are a first tuning. Frame time with the per-file options not measured.

## CPU, rubber band, roulette sound, groove look (2026-11-19, follow-up)

The user: "ensure that cpu player utilize these new changes. As well, double check to make sure that the 10,000
point rubber banding is set in place for meter fills. For the roulette and its sound effects, ensure it isn't a
distracting roulette sound, or make a custom one if a satisfying roulette sound doesn't already exist in game. As
well, ensure that all graphical and ui designs are appealing and match the games already established aesthetics."

- **CPU.** CPU sides already launched light and heavy attacks, chose defences and earned meter, groove points and
  lamps by the same code as players. New: a CPU side's heavy chance (level / 128) doubles while the opponent owns
  more lamps (`Groove_HeavyLevel`, from the per-owner counts `draw_bar` keeps), since a heavy knocks a lamp. Natural
  CPU-vs-CPU matches (level 80, `runtime/groove_shots.py`, `groove_shots_cpu_*.json`): Heat vs Kitty-N, P2 two
  heavies, one knocked a P1 lamp, deadline draw and payout; Robo-Z vs Pander (profile rows 5 and 4), lights,
  heavies, a Block and a knock on both sides, a draw and payout. CPU launch rate is the plan's (1 + circles) in 32
  per shared bar, about three times vanilla; one match had no launch from one side.
- **Rubber band.** In place as decided (plan 8.1, decision 5): meter gains x(1 + 0.40 x deficit / (10,000 x N /
  256)), capped at 1.40x. New `runtime/comeback_report.py` replays every meter gain in a harness trace through the
  formula (the harness now logs `CE_Combat` and N): Accurate vs Beginner, stage 4 (N = 292, full bonus at 11,406):
  38 of 38 dance-award gains exact, 13 of them while trailing, multiplier up to 1.398x; Accurate vs Good, stage 2
  (N = 288): 42 of 42, up to 1.184x. Attack and defence rewards (Block +25 to the sender, Dodge, Counter) are not
  scaled by it and are counted apart.
- **Roulette sound.** The common bank (BUST2.BIN entry 1, child 0) was decoded and measured (scratch
  `common_sfx.py`): mostly short percussive sounds; 0x10/0x18 is the game's menu cursor click (0.13 s, used by the
  title, menus and pause), 0x17 its decide sound. `Sfx_PlayInSlot` (exe 8002D050, disassembled) takes left and right
  volume 0..127 replacing the table's 120 (-1 keeps it). Each roulette step plays 0x18 at 56 (about half), the
  stop 0x17 at 110; steps start at 4 frames and slow to 10 and only visit lit lamps, so a partial bar ticks only
  on lamps that light up. No custom sound was needed. `groove.sfx` and `groove.step_frames` in the tuning.
- **Look.** Words fill their own column first (COOL left, CHILLIN' middle, FREEZE right), as on the retail meter;
  `draw_bar` keeps `col[c].count` as column c's lamps, so the retail letter flight (hud_popups.c, unchanged) lands
  on the lamp the word lights. The winner's lamp stays enlarged; after the prize the bar shrinks away in its own
  colours (finale state 3 under REBALANCE) instead of the retail fly-off, which drew all nine lamps in the column
  colours, lit or not (seen in the CPU-match screenshots). The full-bar blink is 1.0x / 1.125x.
- **Space.** Pool 58,864 of 58,924 (60 free). Paid for by a single-pass lamp search, the knock without its unused
  loop and Classic / Practice guards (only REBALANCE heavies call it), lamp counts kept while drawing, per-file
  `-fno-*` options (lamp_meter C+D, hud_popups C+D, combat adds C), a static winner lamp (a sine pulse did not fit).
  `pack_fallback` now tries up to 200,000 seeds (stops at the first fit; the build's placement is unchanged, a
  mutant build needed ~150,000). Little room is left for mutation tests that grow code.
- **Tests.** `test_combat_rules` 43: column-first lighting and column counts, the CPU heavy doubling, roulette
  sounds and lit-lamp steps that slow down, the shrink-out (no retail fly-off), the knock after the draw.
- **Evidence (final image CRC32 `0CA99DE6`, gate 842 OK):** `test_combat_rules` 43 OK; prelink suite 93 OK, 4
  skipped (relinked classes); relinked against `base-robopool-20261117` and `test_mix_lists` on the image (see the
  commit message). Harness seed 204 on the final image: deadline draw at 65%, paid. Natural CPU-vs-CPU on the
  final image (`groove_shots_cpu_*2.json`, `shots/groove_final_cpu_zoom.png`): Heat vs Kitty-N, a light and a heavy,
  deadline draw, P1 won, shrink-out, double bars; Robo-Z vs Pander, three heavies landed, draw, shrink-out, double
  bars. Cold boots (`*_final4_results.json`): 1P to CONTINUE and replay, VS, Practice, Classic (1 launch), demo,
  pause / RETRY / challenger, the matrix (every rule check; "several cells" again short by one, the known chance
  coverage). On image `864B40F1` (same combat code): the comeback runs above and the matrix passed in full with a
  natural heavy knock.

## Robo-Z and Pander hit harder (2026-11-19)

The user, during the groove work: "keep in mind that Robo-Z and Pander's commands can still be the most difficult,
their attack powers can just be stronger to account for that". Their Mix lists were already the untouched reference
(MIX_REBALANCE.md). `combat_tuning.json`: Pander rate 0.90 -> 1.00, transfers 200 / 500 -> 350 / 850 (kd 1 / 2 and
Gravity kept); new `robo` row for Robo-Z Gold (11) and Robo-Z (1G) (38): rate 1.00, kd 1 / 2, 350 / 900, no
status. `combat.c profile_for` maps 11 and 38; `test_combat_rules` covers both ids and the row's hits. Pool +20
bytes (58,652 of 58,924, 272 free). Not yet measured in play; values are a first pass for tuning.

Found on the way: `match_frame.c gravity_row`'s `static u16 row[9]` was zero-filled (.bss). When a packing put it
first in a slot with code, ld warned ("type changed to PROGBITS", fatal) - one `MatchSetupDifferential` mutant did.
It is now `= {0}` (kept in .data by `-fno-zero-initialized-in-bss`), and `timing_display.compile_code` refuses a
zero-filled static in any rebuilt unit with a clear message (the HUD unit keeps its fixed placement).

## Candidate merge and the 2026-11-20 round (merge, HUD fixes, Mix recalibration, Phase C)

The user, 2026-11-20: "merge all changes from candidate to this branch", the meter glow off centre, the spiky
triangles, the Gravity band staying after a parried Pander attack, P1 red / P2 blue lamps, effects behind the command
bar, a quieter meter-full sound; then the full spec "Complete Competitive Combat Rebalance" (Mix difficulty curve,
profile rebalance, remaining character effects, testing), and "fix Heat's 2nd groove attack not rendering".

**Merge (candidate-20261110 e6dc94d, 65 commits).** `patches/ghidra/edits.json` merged word by word against the merge
base (scratch `edits_merge2.py`: a word changed by one side takes that side; both changed: Game Flow / Main
Executable take this branch, since the timing import rewrites those ranges, everything else the candidate; CE Options
Menus / Pages taken from the candidate wholesale, then `debug_page.py --offline` adds COMBAT RULES). Every `old` byte
checked against the manifest baselines. Conflicts carried into this branch's C:
- Frida (19) and Hamm (20) native ids: `match_load.c` pick_opponent sets the other side's costume to 0; Hamm's profile
  is id 20 (was Heat in costume 4/5).
- EARLY/LATE miss text: `hud_popups.c` calls `HudPopup_DrawMissText` (compiled; the candidate's native one sat at
  800916F8, inside this branch's pool).
- Paged DEBUG menu: COMBAT RULES is page 2 row 2; its byte moved 800527FE -> 800527FF (STAGE SKIP took 800527FE).
  `cpu_level.c` retired (the page carries the CPU LEVEL rows); DebugSceneCall regions inside compiled slots skipped.
- A song's own chart (arcade songs): the candidate rewrote retail `Chart_Load`'s table read to call `ChartFor`
  (exe 80048F50); here Chart_Load is `match_setup.c Chart_Read`, which now calls ChartFor itself (inline asm, a0 =
  chart, v0 = table chart; every caller-saved register clobbered). `song_charts.patch_chart_load` accepts either form
  and refuses anything else (`compiled_chart_load_calls_chart_for`); `test_song_charts` and the new
  `ChartLoadCallsChartFor` check it.
- `select_variants.c`: git combined both sides' `name_image_draw` (an older 5-argument copy and the candidate's
  6-argument one): the older copy removed, the file equals the candidate's.
- `test_ending_ws_bars.test_nothing_enters_the_cave`: skips every overlay loaded into Stage Play's own slot (as it
  skipped Mode 1): the compiled Game Flow branch at 8009268C is Game Flow's own code, never resident with Stage Play.
- The C sync receipt (`BAG2_build/generated/c_source/applied.json`) was recorded from a plan with zero changes, with
  the user's approval ("Yes, record it", 2026-11-20); the previous receipt is in the scratchpad.
- Build inputs this worktree lacked: the arcade songs' encoded audio (copied from another worktree's
  `BAG2_build/generated/arcade_songs`, every file checked against `arcade_songs` pins).
First merged image BBD3AC33 (gate 944: OK once the Mix receipt matched, see below).

**HUD fixes.** Glow centred on the chest node across (head/foot midpoint down); flame wisps removed; Gravity band only
while its row shows; meter-full chime 0x04 at 64; P2 lamps blue. Effects behind the command bar: they first went to
top-OT slot 4, which does not exist (Frame_Begin: `ClearOTagR(top, 4)`, 16 bytes per frame buffer): slot 4 is the
other buffer's slot 0, and the first cold boots of BBD3AC33 hung as soon as a CPU dancer earned meter (1P, attract
demo, pause; VS with idle humans and Practice, which earn nothing, passed). Fixed: slot 3, linked after the command
row (reverse playback draws it first, behind the row, as timing_display.c's JUST burst); `_Static_assert` on the slot.

**Mix recalibration (spec Part III).** `mix_rebalance.py`: the 85%-of-reference target is retired; per-level curve
(L0 2.5, L1 3.3, L2 4.0, L3 4.7, L4 5.6, solos 3.8-4.5 inputs incl. the final button, at 120 BPM), tempo factor
(120/bpm)^0.35, identity offsets from L2, growth at most 1 step in L0/L1 and 2 later, the original command kept
exactly (no arrow/button swaps), no face band (shares never forced; arrows-only levels gain buttons only through
inserted steps), retail lists of all characters reserved so growth never copies another character's list, new-list
characters forced apart where their BAG1 moves coincide. Counting convention: the chart's and the spec's numbers
include the final on-beat button. Results: `MIX_REBALANCE`-style table in `notes/combat_rebalance_20261117/
MIX_DIFFICULTY.md` (new `tools/combat/mix_difficulty.py`: effort = inputs + turns + hand switches + face switches -
repeats, pressure at 100/120/140/160 BPM): Pander 9.15 and the two Robo-Z versions 8.9-9.0 lead; next Heat (1G) 8.0.
1,168 rebalanced commands, 243 differ from retail. `mix_lists.py` measured a retail character's region from the
current bytes, which shrink once shorter lists are packed: now from the baseline program. Chart (original / 11-19 /
now), PDF and the plain `MIX_MOVE_LIST.md` regenerate from `mix_lists.json` (`mix_chart.py`, `mix_move_list.py`).
The 2026-11-19 lists are archived as `mix_lists_20261119_aggressive.json`.

**CLASSIC and the Mix lists (audit).** COMBAT RULES = CLASSIC restores the battle rules only. The Mix lists live in
each character's program and are not switched at run time; the original lists plus a second pointer table do not fit
12 of the 16 retail characters' regions (Capoeira is 556 bytes short). Options: a disc-loaded list row read at match
setup in CLASSIC (as ChartRead), or a changed-commands table. Not built.

**Phase C (spec Part IX).** Hiro light 450 -> 250 plus a light Siphon (15%, 3 awards, cap 400); Hamm rate 0.95,
300/850; Pander rate 0.90, heavy Gravity 3 -> 2 commands; Robo-Z Gold 0.95, 300/950; Robo-Z (1G) its own row, 0.95,
400/850. CPU defence: the R1/R2 answer to a heavy is chosen without looking at the CPU's own timing roll (until now
the switch was made only after a Good roll; a Good R2 is a Block, a Dodge still needs Just timing). Pool 58,760 of
58,924 (164 free).

**Test changes.** `test_mix_lists` follows the new design (never easier than retail, early levels accessible, Pander
and Robo-Z hardest, shared lists only where retail shared them, originals kept exactly). Differential tests: a
pass-through `ChartFor` stub; Font_DrawText's text compared by content; `flow_state` sets COMBAT RULES = CLASSIC (it
relied on the old image default). `test_combat_rules`: per-strength Siphon, the Robo-Z (1G) row, Burger Dog generic.


**Options crashed on entry (merge, found 2026-11-20 in cold boots).** Entering Options jumped to address 0 (reserved
instruction, BIOS loop; breakpoint at 0 and single-stepping from the menu entry 800A66DC). The DEBUG page's update
entry 800A7800 called Controller Remap's update at 800A2338, its pre-candidate address (the candidate re-imported Remap:
800A2360 / 800A2C6C). `debug_page.py` took the chain from `BAG2_build/generated/controller_remapping/symbols.json`,
stale in a worktree whose generated folder was copied from an older checkout. It now reads Remap's committed receipt
(`decomp/controller_remapping/imported.json` symbols.menu) first; `test_debug_page.Chain` checks the receipt and the
entry's call. Verified live by patching the three call words (800A7810, 800A798C, 800A79A8) into image BBD3AC33's RAM:
Options, DEBUG and its rows work. (A RAM patch must use the relinked bytes: the plan's words carry pre-relink data
addresses, e.g. the pads 8005FD62 instead of 80061202.)

**Heat's 2nd Groove attack did not render (user report; present in the candidate too).** Heat's Jammer is a fire
column coiled around him (8 trail points on a circle: Heat_ProjectileSetup 801CCE3C, radius = stage scale * 400 / 256,
the scale being the stage object's +4 = 256 on every stage). `stage11_view.py` (2026-11-15) had moved that read to the
rider-view scale +6, which is 0 away from the Robo-Z stages: every point sat on the centre and Heat_DrawAttack's
helper 801CD150 emitted eight zero-width quads per frame (decoded GP0 packets). Retail evidence: the retail disc with
side 2 Heat made a CPU (game type 1 written mid-match; the 1-in-32 launch roll at 8009B21C patched to always, test
only) put the points on a radius-400 circle; a breakpoint at the radius load showed +4 = 256, +6 = 0 in both games.
Cause: sites.json filed the test at 801CCF2C under 801CCC10 (StepAttack), not the leaf setup routine, so the "scale read
reachable without a kind-11 decision" guard walked the wrong routine. Fix: the guard starts from the nearest call
target at or below the test; `edits()` restores any rider-view read the selection no longer picks: 32 words (Heat 6 x
4 programs, Columbo 2 x 4, whose attack had the same defect). Verified live (corrected words in RAM): the fire column
engulfs Heat (`runtime/shots/heat_fixed_*`). Trade-off: on Robo-Z (1G)'s stage with a tiny rider these pre-decision
reads use the host scale (the retail rule) instead of the rider scale. `test_stage11_view.ScaleReadsBeforeTheTest`.
Tools: `runtime/heat_attack_probe.py` (per-frame attack slots and screenshots), `runtime/heat_prims_probe.py`
(decoded draw packets).

**CPU defence test.** `test_combat_rules.CpuDefence` drives the compiled bar judge (side 2 CPU, level 100, P1's heavy
in flight) with one rand value: 30 Good -> R2, 72 Just -> R2 (Dodge), 110 -> R1. A mutant with the old `!S->perfect`
condition answers R1 at 72 (checked).

**Runtime driver.** DEBUG > STAGE SELECT was removed by the candidate; `drv.debug_stage` now sets the DEBUG CPU LEVEL
overrides (rows 2/3) and starts a VERSUS match with two pads (both sides CPU: VERSUS picks P2 and the stage itself).


**1P Retry and roster CPUs (found reviewing the merge's 1P differential, 2026-11-20).** match_load.c's pick_opponent
wrote "the other side's costume = 0" itself; the native Match_Prepare reaches that through Main 800187E8, which the
final link turns into `addu v0, a2, v0; j Roster_RetryCpu; sb zero, 0(v0)` (frida_hamm_ids site 1, roster.retry_cpu_hook):
on a Retry a roster CPU goes back to its bound slot id and loaded costume (the giant Robo-Z (1G) fix of 2026-11-19).
The compiled C skipped it. It now calls the helper with the registers it expects (a2 = other, v0 = &costumes[0],
t2 = &characters[0]; inline asm). The differential's native image gets the helper's final-link words, and the native
800916F8 jumps to the compiled HudPopup_DrawMissText (the candidate's EARLY/LATE routine); both differentials pass,
with a mutation on the helper's costume base. Image ED3DC2B5 (gate 945 OK); pool 58,804 of 58,924.

**Test evidence for the merged state.** Prelink suites (test_match_judge_decomp, test_song_title, test_combat_rules,
test_timing_display): 142 tests, the two failures above fixed and re-run (HudPopups, SceneLoad, test_visual_identity:
6 OK; SceneLoad mutations OK). Cold boots of image 6AF5360A (`*_final5_results.json`): 1P to CONTINUE and replay, VS,
Practice, CLASSIC, attract demo, pause / RETRY / challenger, the defence matrix: all pass; CPU-vs-CPU Heat vs
Kitty-N and Robo-Z Gold vs Pander: lights, heavies, Blocks, lamp knocks, the draw, roulette, winner, shrink-out and
double bars (`groove_shots_final_*.json`, shots `groove_final_*`): P1 red / P2 blue lamps and the centred glow on screen.
Image ED3DC2B5 (`*_final6*_results.json`): 1P, pause / RETRY / challenger, demo, VS pass; the matrix's first run
timed out in the VERSUS load (flow 1 after its 90 s wait, game running), the re-run passed with five outcomes and a
heavy lamp knock.


## Phase D, space, frame cost and open items (2026-11-21)

**Phase D group 1 (Gas-O drain, Heat drain + meter burn, Columbo copy; id -> profile byte table): written, not
built.** `notes/combat_rebalance_20261117/phase_d_group1.patch` (applies cleanly to be86ee2): new statuses CB_DRAIN /
CB_COPY set up once at apply time (purify = the cut in 1/256 from the sender's effect_arg, status_budget = the drain's
Just-exempt flag or the copy cap), burn in the profile flags, `combat_tuning.json` rows gaso (22) / heat (0) / columbo
(12). It does not fit: combat.c grows 4,398 -> 4,729 bytes (+331, +8 in meter_hud) against 120 free; the best per-file
option search (`flag_search.py` in the scratchpad) gains 24. Space options, in order of value:
1. Move GameFlow_FinishMatch (880 bytes, compiled in place by the character-select C pipeline at -Os) into the timing
   pool (-Oz, the match base pointer): an estimated +150..270 net. It changes the C pipeline's region set, so its
   receipt needs a sync with Studio open or a user decision (the 2026-11-20 approval covered a zero-change plan only).
2. Hud_DrawNameLabel (its Frida label hook rebuilt in C) and the TimingGauge trio (352 bytes, already compact).
3. Host per-character effect code in the attacker's own overlay: the recalibrated Mix lists leave 200..400 free bytes
   at the end of most retail characters' list regions (P1 / P2 copies, assembled per base); the pool would only need
   a dispatch. The larger families (forbidden inputs, command transformations, presentation, timing cues) need this
   or several space rounds: they cannot fit the pool as it stands.

**Frame cost (accurate mode, image ED3DC2B5, `runtime/frame_cost.py`, `frame_cost_*.csv`).** CPU-vs-CPU VERSUS,
1,800 frames each: REVISED cpu_end avg 106,288 / p90 118,411 / max 128,904 ticks (91% of the 141,500 budget), CLASSIC
107,702 / 111,009 / 117,460 (83%); every frame 2 vblanks (no 20 fps frame) in both. VERSUS chose stage and P2 itself,
so the runs are not paired; DuckStation is not hardware. `tools/frame_profile.py` now honours DUCKSTATION_MCP_URL.

**Balance table.** `BALANCE_TABLE.md` (generated, `tools/combat/balance_table.py`): every character and version with
category, rate, cost, knockdown, transfer, effects, counterplay, solo interaction and build state.

**Still open (not built):** the rest of Phase D (above); CLASSIC with the original Mix lists (they do not fit the list
regions; a disc-loaded list row needs a RAM buffer the match does not have, or second overlay copies on a nearly full
disc plus an exe loader hook with no cave left); special solo routes (Phase F), flippable character cards (Phase G);
roster-wide balance simulations (matchup win rates need many full-length matches per pair; the harness and the
CPU-vs-CPU scripts exist); hardware testing.

## Lottery tuning and the effects at runtime (2026-11-21, amendment s4 and P1)

**Effects (P1), image 327AF71C (`combat-rebalance-b`):** all six effect modules were seen working in cold-booted
matches (`runtime/fx_probe*.json`, `fx_probe.py` now also samples every 10 s):
- Heat drain, Pinky curse, Hiro siphon: seen earlier;
- Columbo copy: status 5;
- Pander gravity: light and heavy, each counting down;
- Gas-O drain: run `20261121T214244Z_74d1c82e`, Gas-O CPU 80 vs an idle P1. A heavy at beat 244 set P1 to status 4,
  level 2, 8 bars; they counted down once per bar after the knockdown and cleared at beat 280.

**Lottery (P3), [LOTTERY.md](LOTTERY.md):**
- Words light 2/3/4 lamps (were 1/2/3). The draw opens on 5+ lit lamps from 40% of the song, and only while 48+ beats
  are left (new `CB_GROOVE_LEFT_BEATS`, `lamp_meter.c` `groove_frame`). There is no late shortcut.
- Measured over 20 scenario pairs (trace + CLASSIC, cold boots; replayed with `runtime/lottery_sim.py`):
  - draws: 13 of 20 (65%), all with the whole 8-bar prize;
  - vanilla: 7 of 20 lottery matches, only 4 paid, 2 of them whole;
  - the points leader wins the draw 75% of the time.
- Tests: `test_combat_rules` 53 OK. The Phase4Groove layouts are for 2/3/4, plus exact open_lamps / one-below cases.
- Build `BAG2_build/tests/combat-rebalance-c`: SHA-256 `8f216ff7...3f401a63a9`, CRC32 32C4DED2, port gate 945 OK
  (1 skipped), pool 58,468 / 58,924 (unchanged). Log: `logs/build_lottery_20261121.log`.
- Runtime on that image (the harness `environment.json` now points at it):
  - `20261121T232424Z_18e99940` (expert vs expert, seed 1000): the draw opened at 45% with P1 2, P2 4 lamps (as the
    replay predicted); P2 won; 8 double bars paid from 46% to 57%;
  - `20261121T232913Z_097f6e98` (beginner vs CPU 40): at most 2 lamps, no draw, no bonus, as predicted;
  - card hash unchanged.
- Not checked on this image: the 1P campaign route after a draw, the attract demo, and Mix mode with the new values.

**Harness pitfalls:**
- `environment.json` fixes the disc; `BAG2CE_CANDIDATE` does not change it. Update it, with the SHA-256, for a new
  image.
- After about 20 back-to-back runs with the screen locked, DuckStation's window stopped responding and every
  `boot_game` timed out (120 s). Only my instance was restarted (PID 42784 -> 1800).
- `lottery_batch.py` now lists only runs that exited 0 and takes `--pick` to rerun scenarios. Stage 17 failed the
  harness's stage check (`0x80096F56`), so set 2's expert scenario uses stage 16.

## P4 group A: forbidden-input traps (2026-11-22, amendment s8)

**What was built.** A trap status (6, `CB_TRAP`) for Strike (1), Tsutomu (3), Shorty (5) and Burger Dog (32). Rules
and tuning: `decomp/game_flow/BATTLE.md` section 11 and `combat_fx_module.c` (`trap_button`, `row`, `spring`,
`draw`).
- **Pool.** One new hook, `Combat_Row` (match_frame.c section E, every frame the victim's row is drawn, before
  Gravity transforms it), and `identity()` in `Combat_Reset`. Pool 58,468 -> 58,672 of 58,924 bytes.
- **ABI.** `CombatFx` gained a fifth callback, `row` (36 bytes; `fx_modules.CALLBACKS`). Every module carries it (an
  empty one when not a trap).
- **Modules.** About 1.7 KB each, in each character's overlay window: Tsutomu P1 3,640 bytes left, Burger Dog
  2,864, Strike 9,496, Shorty 6,676. Address-marked externs in the source are bound by `fx_modules.externs()`.
- **Roster identity (found at runtime).** Burger Dog dances as roster slot 26 (P2) or 25 (P1), so the tag check
  against the actor id dropped his module, and his attacks were generic. `Combat_Reset` now reads the slot's bound
  roster character, `g_Roster[id - 25]`, at `RosterState` (a final-link address in freed RAM, passed to the pool
  compile as `-DROSTER_STATE` by `timing_display.roster_state()`, and part of the receipt's inputs). The pool reaches
  it from the unmoved `80052840` plus an offset the relink cannot see, as `combat_classic()` does.
- **Tsutomu's attack camera** (`tools/victim_framing.py`). Its `g_FramingH` follows the module when there is one
  (the DBI_ bss is explicit then, 0 -> 4). In P2 that is past `801D8000`, so the compacted `Tsutomu_GetActors` loads
  `hi(g_FramingH)` itself in one of its two spare words. With the halves equal, the code is the same as before.
- **Guards.** `test_strike1_port` and `test_shorty1_port` strip the install with `FX.unmodule`, as Heat's and Hiro's
  guards already did. `test_bdog_port`'s routine check uses the new `FX.unmodule_inferred`, which checks the stub, the
  moved words and the Setup jump exactly. Everything else in these guards still fails on any other change.
- **The slash.** It was two `LINE_F2` packets at first, which did not show in DuckStation (the frame and icon did);
  it is now a 3-pixel `POLY_F4`. The marker sat above the final button at first, where it covered the native
  JAMMER / DODGE hint; it is now left of the row's frame.

**Tests.**
- `test_combat_rules`: `Phase4Traps`, 6 tests:
  - the marked button is never a command button nor R1/R2, and always one the mode reads; the mirror rule;
  - the penalty only for presses inside the window (opening to beat 4 + Good, the next bar's beat 4 when the window
    opened late, as match_frame D5), once per command, not below 0, plus Shorty's meter;
  - the countdown counts trapped commands only; the module lets go at the end; a downed victim gets no hook;
  - CPU slip odds and the mid-bar spring; a CPU side's pad is ignored;
  - the hit skips the command already judged;
  - the icon's texture word equals the native `Hud_DrawCommandRow`'s for all 8 buttons, run natively.
- `test_roster_slot_identity`.
- Full `test_combat_rules` + `test_match_judge_decomp` (MatchFrameDifferential with the new call): 84 OK, 4 skipped,
  before the roster fix. The rerun with it is recorded below.
- `test_victim_framing` OK on the built image.

**Build** `BAG2_build/tests/combat-rebalance-d`: CRC32 B74291A7, SHA-256 `8c0a5279...3ce5f655`, port gate 945 OK
(1 skipped). Log: `logs/build_traps_20261122.log`. The harness `environment.json` points at it (the SHA-256 is the
.bin's).

**Runtime** (`runtime/trap_probe.py`, cold boots; `trap_probe_*.json`, `trap_*_*.png`):
- Strike CPU 80 vs CPU 40: Suppressing Fire knocked down 2 turns with no status (the profile row is live).
- Tsutomu heavy on a CPU P2: status 6, level 2, 2 commands. It armed on the first command after the knockdown; one
  press cost exactly 200 once; the next command, left alone, cost nothing; then it ended.
- Shorty heavy: 1 command; a press cost 200 points and 10 meter.
- Strike light: 2 commands; a press cost 120.
- CPU path: a slip armed the trap (`purify` 14) and sprang it at mid-bar (-120); presses on that CPU side's pad
  counted for nothing.
- Human path: the match harness set up a human P1 (`harness.Game.prepare`) against Tsutomu or Burger Dog at CPU 100.
  P1's trap armed without the CPU flag, and pressing the marked button sprang it (Cross, Tsutomu). P1's score stays
  0, because it presses nothing, so there the penalty shows only as the sprung flag.
- Burger Dog through slot 26: Grease Trap 2 commands, sprung by the human P1; Burger Slam, a 1-turn knockdown, then
  1 command.
- Screenshots: the marked icon in a red frame with the red slash, greyed when sprung, left of the row; the JAMMER
  hint is unaffected.

**Probe pitfalls.**
- One-pad VERSUS makes P2 a CPU (game type and active side), so a "human P2" is a CPU. Use the harness's `prepare()`,
  which picks both cursors before confirming, with P1 as the human.
- DuckStation's unpause tool is `continue`; `pause` only pauses.
- A press reaches the history about 13 ticks after the MCP call. Wait until the window has opened (key + 8) before
  pressing. Some presses in a quick burst of 8 never arrived.
- The match must be shut down (`shutdown_system`) before rebuilding into the same `--out`: mkpsxiso cannot write an
  image DuckStation holds open.

**Not done in this group.**
- The false 4th-beat cue half of Tsutomu's Pop Quiz (timing-cue family, group C).
- 1st Groove versions (Strike 24, Shorty 34) keep the generic row until their own designs (amendment s9).
- Balance of the trap values (P5).
- A sound when a trap springs: none yet; feedback is the score shake and the greyed marker.
- Not run on real hardware.

## P4 group B: command transformations (2026-11-22, amendment s8)

**What was built.** A transformation status (7, `CB_TRANSFORM`) for Frida (19), Comet (2), Sushi Boy (13),
Capoeira (10) and Chichi & Sally (14). Rules and values: `decomp/game_flow/BATTLE.md` section 11.
- **Pool.**
  - `Command_SelectNext` asks `Combat_Pick`, so a transformation offers another real command of the victim's own
    table where the game chooses one. The row, the pad judge and the CPU all see it from its first frame.
  - `Combat_Row` is now called right after the row's draw, with the row's first packet, for the presentation kinds
    and the marks.
  - The status diamond's colour table covers statuses 6 and 7. A trap (6) read past `hue[4]` until now: it was
    committed in 703c100 and is fixed here.
  - Pool 58,624 / 58,672 -> 58,856 of 58,924 bytes (68 left; group C needs a space round first).
- **ABI.** `CombatFx` gained `pick` (40 bytes, `fx_modules.CALLBACKS` = 6). `row` takes the row's first packet.
- **fx_modules.**
  - Frida's overlays are her own Studio rows (`studio_rows`: tex1/tex2, alt_tex1/alt_tex2), with Heat's Setup.
  - Capoeira's costume-2 overlay (rows 161/162) differs from costume 1, so each distinct copy gets its own module.
  - Modules are 1.7 to 2.1 KB. The smallest room left is Comet's window, 1,428 bytes.
- **Frida's paint rule was changed after measuring.**
  - The first rule (same final button, exactly 1 / 1..2 changed earlier steps) could change 0 to 30% of the Mix
    moves and 29 to 71% of the Normal ones (`runtime/xform_coverage.py`). An unchangeable command is not counted,
    so the status could wait most of a match.
  - Paint now takes the nearest command of the same length: fewest changed steps, and the final button kept when it
    can. The heavy may go one step further.
  - A light paint therefore changes as few steps as a real command allows. That is sometimes more than the one step
    the spec names; a single-step change would need a sequence that is not in the victim's table.

**Tests.**
- `test_combat_rules.Phase4Transforms` (4 tests):
  - picks against a model on synthetic tables: kinds, strengths, specials and two-bar moves unchanged and not
    counted, the countdown, the status ending at the pick after its count;
  - no pick on a downed or effect-less side;
  - wobble y within 3 px with x kept; shrink empties the SPRTs and adds 16 x 10 quads with the icon's UV, CLUT and
    page; the frames are spliced just before their icons;
  - CPU slip.
- The identity cases cover Frida, Comet and Capoeira.
- The unit modules are now 4 KB apart (`FX_AT` 0x80110000). At 0x800 apart the second side's module overwrote the
  first's tail once the modules passed 2 KB.
- Full `test_combat_rules` + `test_match_judge_decomp`: 89 OK, 4 skipped, both before the paint change and on the final
  code.

**Build** `BAG2_build/tests/combat-rebalance-e`: CRC32 5E0CEF09, SHA-256 `2ed43264...0f3ed2e31`, port gate 945 OK,
BAG1 compatibility checks passed. Log: `logs/build_transforms_20261122.log`.

**Runtime.**
- With the harness's scripted perfect P1 (Heat) against each character at CPU 100
  (`runtime/xform_trace.py RUN_ID`; the judgement of bar k is read with bar k + 4):
  - Comet `20261122T091449Z_b5ea3d2c`: 17 -> 18 and 25 -> 24, both judged as the new command, no miss.
  - Frida `20261122T102130Z_9272b987`: 23 -> 14, 21 -> 28, 23 -> 20, 27 -> 34, all judged as the new command.
    Specials 65..68 were offered unchanged and not counted.
  - Capoeira `20261122T094431Z_7647a0c9`: Shrink Ray on commands 65 and 66, judged as offered (input unchanged).
- Screenshots (`runtime/xform_shots.py`, test-only RAM writes: the status and 200 groove points on P1):
  - wobble and shrink: `xform_shot_10_*`;
  - Comet's violet cards: `xform_shot_2_*`;
  - Frida's orange cards on the changed arrows, the final button unmarked: `xform_shot_18_*`.

**Found, not caused by this work: Frida as a CPU opponent can freeze the game.**
- The animation clip-transition routine divides by a clip's frame count of 0 and executes `break` at `8002AB14`. The
  BIOS exception handler then holds the game. This is the empty clip-alias failure described in PORTING_BAG1.md
  step 4(c).
- Seen three times with Frida (CPU 100) against a perfect Heat:
  - image e: at beat 160 after her command 30, and at beat 280 after 32;
  - image d (group A only, no Frida module): at beat 64 after her command 4.
- A Frida run on image d with another seed finished.
- The trigger is likely one of her two-bar or late commands; not investigated further here.

**Harness and probe pitfalls (this round).**
- DuckStation stopped answering MCP after many runs (`initialize` timed out). I restarted only my instance:
  PID 1800 -> 45204.
- The first `boot` after a `shutdown_system` can take over 120 s (the harness's timeout); retrying works.
- The DEBUG CPU LEVEL menu cannot step to 1 (40 is the lowest used).

**Not done in this group.**
- Capoeira (1G) (37) keeps the generic row until its own design.
- Balance of the counts and slips (P5).
- Real hardware.

## Frida freeze, P4 group C, space round (2026-11-22, amendment s8)

**Frida freeze: found and fixed.**
- **Cause.** `match_judge.c` `end_pose` picks the end-of-section pose as `rand() % g_EndPoseCount[id] + 0x65` when a
  section ends on a two-bar move or a perfect final command. `g_EndPoseCount` (exe 80052B48, u8[20]) holds 0 for
  ids 18 and 19 (retail never used them), so for Frida the pool's division (built with `-mno-check-zero-division`)
  returned garbage. Caught with `runtime/clip_watch.py` (a write watchpoint on P2's `SideAnim.next_clip`): the
  writer at Game Flow 8009C488 stored 0x640A at beat 160 (`runtime/clip_watch_image_e.json`). `Actor_RequestClip`
  maps an id above 299 to clip -1, and the clip routine 8002AA5C read the word before Frida's clip table. That gave
  an address error at 8002AA90 (seed 2208: `next_clip` 0x26E0), or the `break` at 8002AB14 when that word's +2 was
  0. All earlier freezes match: commands 4, 30 and 36 are two-bar moves, and 32 was a perfect final command, each
  at a section end.
- **Fix.**
  - Frida's own entry, `g_EndPoseCount[19] = 2` (her template Heat's count), as a guarded data edit
    (`tools/frida_hamm_ids.py` edit 7, word 80052B58). Clips 0x65/0x66 are her table entries 67/68, which her
    role map fills.
  - `end_pose` gives the first pose for a count of 0 (NEW CE guard, +8 pool bytes).
- **Runtime, image f.**
  - Seed 2208 with the watchpoint: the end-pose writer stored 102, no out-of-range value, the match completed.
  - Seed 2209 (the run that caught the bad write on image e): completed, every write a valid clip (at most 125);
    this match did not reach the end-pose path.
  - Ids 20 and up read the bytes after the table (the old WinPoseCount slot, 3), so they never divide by 0; roster
    characters dance as slots 25/26 (3).

**P4 group C: what was built.** The interference family (status 8, `CB_INTERFERE`; BATTLE.md section 11):
- Kitty-N (7) / Michael Doi (15): Dazzle, pink afterimages; Claw Drop, a 2-turn knockdown with no status.
- Kelly (4) / McLoad (16): False Alarm / Sonic Shock, false 4th-beat pulses; the heavy also shakes the row.
- Bi-O (9): Blood Veil / Infection, translucent splats over earlier icons; every Just takes a command off.
- Tsutomu's Pop Quiz adds the false pulse to his light trap.

It is module code only: no pool hook was added; the pool got one status colour. Modules are 2,172 to 2,184 bytes;
the smallest windows left are Kelly (P1/P2) 1,276 bytes, Comet 1,456, Kitty-N P1 1,560 (`logs/build_groupc_20261122.log`).

**Space round.**
- Gravity's row rewrite and CPU slip moved into Pander's module (`row` hook, 1,028 bytes).
- The `steps_entered` save/restore in `match_frame.c` is gone. It had undone every module's CPU slip since group B,
  so a CPU victim of a transformation never slipped in play (only in the unit tests, which call `Combat_Row`
  directly).
- Per-unit option search (`tools/timing_display.py`).
- Pool: 58,860 at the start of this round (after group C), 58,472 / 58,924 at the end (452 free; SPACE.md).
- Pitfalls:
  - `-fno-optimize-sibling-calls` breaks the relink.
  - A tail-call-only routine packed before another one confused `Program.return_sites` (`load_step` now makes real
    calls). The relink's error message now lists every flagged lui of a group.
- **Found, not changed:** the current relink rewrites Pinky's overlay word 801CC79C (`addiu v0, v1, 0xBB0` ->
  `0x2050`) through a `lui v1, 0x8007` at 801D11F0 that reaches it only via a return-site path. `v1` there is loaded
  from memory just before, so this looks like a mislink in every current build. It needs its own check
  (SPACE.md).

**Tests.**
- `test_combat_rules.Phase4Interference` (8 tests): the count and the skipped judged command; afterimages under
  every icon with the icons unchanged; pulse rings only in the 8 ticks after a half-beat, never on a beat; the shake
  only in a pulse; blood never on the final button, its own blend mode and the icon's page restored; Justs shorten
  Bi-O's count only; CPU slip; the hit's status; Tsutomu's light-trap pulse.
- `Phase2Statuses.test_gravity_module` (the moved Gravity row: mirrored x, opposite arrows' own texture words,
  shading dropped, CPU slip).
- `test_gravity_row` now checks that the frame leaves `steps_entered` alone.
- Port gate: `test_kitty_claw_visibility` and `test_kelly1_port` undo the new modules exactly (`FX.unmodule*`) before
  comparing with retail.
- Full suites: see the commit message.

**Build** `BAG2_build/tests/combat-rebalance-f`: CRC32 89669A80, SHA-256 `f3dabf8f...19d83bcb0`, port gate 945 OK,
BAG1 compatibility checks passed. Log: `logs/build_groupc_20261122.log`.

**Runtime (image f).**
- Screenshots (`runtime/interfere_shots.py`, test-only status writes on P1):
  - Kitty-N's afterimages: `kitty_sheet_1.png`.
  - Bi-O's blood, light and heavy: `bio_sheet_*.png`; the final button is clean and the icons readable.
  - Gravity after the move, level 2 rotated: `gravity_sheet_2.png`, the same picture as before.
  - Kelly's false pulse, frame-exact (`runtime/pulse_shot.py 4 2`): `pulse_sheet_4_2.png`, a thin red outline around
    the 4th-beat box at the half-beat, distinct from the real cue's filled box (last frame of that sheet).
- Natural play, a scripted perfect P1 (Heat) against each character at CPU 100 (`runtime/jam_trace.py`):
  - Kelly `20261122T193807Z_40fa5a50`: 3 statuses, 8 bars shown, no miss.
  - Bi-O `20261122T194255Z_6e89658e`: 3 statuses, 9 bars, no miss; the heavy's count fell 4 -> 2 across one
    command (a Just).
  - Kitty-N `20261122T194742Z_fb2107b8`: 1 status, 4 bars, no miss.
  - The rows whose judged id differs are each status's last bar, where the trace pairing reads the next command.

**Not done or not verified.**
- Tsutomu's light-trap pulse was not runtime-checked (unit-tested only).
- The transformation CPU slip after the fix was not measured in play.
- Bi-O's optional "limited forbidden-command hazard" was not built (the spec says "may").
- 1G versions keep their generic rows.
- Balance (P5) and real hardware.

## 1st Groove versions (2026-11-22, amendment s9)

**Audit.** The 1G versions and how they load:
- Heat (1G) 23 and Strike (1G) 24 are native ids.
- Kelly 33, Shorty 34, Hiro 35, Kitty-N 36, Capoeira 37 and Robo-Z 38 (1G) are roster characters: they dance as
  slot 25/26, and `identity()` reads `g_Roster`.
- Each loads its own overlay rows, so its effect module goes there (`fx_modules.copies` via
  `port_registry.code_rows`).

**Assignments.** Rules are in BATTLE.md section 11 ("1st Groove versions").
- Shared with their BAG2 counterparts (same attack concept):
  - Strike (1G) 24: the strike profile;
  - Kelly (1G) 33: kelly (false 4th-beat cue);
  - Hiro (1G) 35: hiro (siphon).
- Own rows, where the 1G Jammer differs:
  - `heat1`: a bigger burn, a lighter drain;
  - `shorty1`: candy on both strengths;
  - `kitty1`: Dazzle on both strengths, a 1-turn heavy knockdown;
  - `capoeira1`: wobble on both strengths.
- Robo-Z (1G) keeps its Power row; Hustle Kong stays standard.

**Build** `BAG2_build/tests/combat-rebalance-g`: CRC32 F8B19408, port gate 945 OK, BAG1 compatibility checks passed.
Log: `logs/build_1g_20261122.log`.
- Windows left: Kelly (1G) 1,276, Kitty-N (1G) P1 1,560, Heat (1G) 4,148 bytes; every other 1G version has more.
- The port tests (`test_overlay_routines_are_*` of kelly1, shorty1, hiro1, kittyn1, capoeira1) now undo the module
  exactly (`FX.unmodule_inferred`) before comparing the port's own routines.

**Runtime (image g).** A scripted perfect P1 (Heat) against each 1G version at CPU 100
(`runtime/run_1g.py`: character 100 + base presses R1 twice on the cell). The status P1 received shows which row
acted:
- Kitty-N (1G) `20261122T210801Z_52d07f32`: interference level 2, 4 commands. Only `kitty1` has a heavy status
  (2G Kitty-N's heavy has none), so her module was registered through the roster slot.
- Heat (1G) `20261122T211251Z_2d0d5610`: drain level 2, 8 bars, cut 64/256 = 25% (Heat 2G: 35%).
- Shorty (1G) `20261122T211739Z_bbb020c2`: trap level 2 with 2 commands (Shorty 2G: 1), then a light trap.
- Capoeira (1G) `20261122T212228Z_c7dd9ece`: transformation level 2, 3 commands (Capoeira 2G: 2).
- Kelly (1G): `20261122T212716Z_855a31bb`: interference level 1, 2 commands (the shared kelly row, through her own module; without it a roster slot gets the generic row and no status).
- Not run: Strike (1G) and Hiro (1G), which share their counterparts' rows; their modules installed (build log).

## Glows and the candidate merge (2026-11-22)

**User request:**
- JAMMER R1 glows bright blue with a moving shine when a heavy is ready (both balls full).
- Forbidden inputs sit inside the command bar and glow bright red "like how the attack balls glow".
- Then merge candidate into this branch before building and committing.

**What the balls' glow is.** The stock circles step through four glowing palette rows: CE_StockTables steps
0,1,2,3,2,1, one about every 12 frames. A glyph sprite cannot use those palette rows, so both new glows use the same
6-step cycle as a colour pulse (one step every 8 XA ticks).

**JAMMER R1** (`meter_hud.c` `Meter_HintLabel`):
- While `attack_stock >= 2` the word and binding are drawn bright blue (4 pulse colours).
- An additive halo of the same glyphs at 1.125x sits under them. At 1.25x it read as a doubled outline at runtime.
- A 7-texel additive slice of the glyphs sweeps across the letters as a shine.
- The hint's drawing moved out of `timing_display.c` `action_label`, because the HUD unit's fixed slots were full;
  `action_label` keeps the binding choice and bounce.
- PARRY and DODGE are unchanged.

**Forbidden input** (`combat_fx_module.c` trap `draw`):
- The button's own icon sits inside the bar, left of the command (just left of the bar for a 7-button command).
- It is modulated bright red with the pulse, over two additive red halo rectangles; dark grey once sprung.
- It is spliced into the row's own packet list, so it draws over the bar.
- `splice()` now chains onto the icon's current link: until then several splices on one icon kept only the last.
  The existing single uses are unchanged.
- The slash-and-frame marker is gone.
- The spec's "do not rely on colour alone" is met by its place outside the command plus the glow and halo. This
  layout is the user's own request.

**Space** (pool 58,684 / 58,924, SPACE.md):
- Gravity's green band moved from `meter_hud.c` cues into Pander's module.
- To keep its pulse while the victim is down, `Combat_Row` now calls the hook while down too; every row hook
  checks `kd_bars` itself.

**Merge of local candidate-20261110 (c01f286, 8 commits: VERSUS against the CPU, select screen round 2, CPU
emblem):**
- `edits.json`:
  - merged per component: candidate's for the four components only it changed (Main Executable, Character Select,
    Select Extension, CE Select Assets and Hooks), this branch's for the rest;
  - Game Flow is this branch's: candidate's only Game Flow change was its in-place pad-check rewrite at 80097384.
    That routine is compiled C here (`retry_menu.c` `Pad_PressedConnected`), now with the same rule (VERSUS_CPU[0]
    = 2: controller 1 alone).
- `tools/versus_cpu_pad_check.py` now rewrites only the executable's copy.
- `test_versus_cpu_pad_check.CompiledGameFlowCopy` checks the C copy against the executable copy in every case.
- `test_ending_ws_bars`: both sides' exceptions kept.
- The C-source receipt was refreshed offline (`ce_c.py compile` + `notes/arcade_songs_20261118/c_import_offline.py`;
  0 regions, candidate's C bytes were already in its edits.json).

**Build** `BAG2_build/tests/combat-rebalance-h`: CRC32 0236FC89, SHA-256 `6e0fe3dd...2a50e5258`, port gate 945 OK,
BAG1 compatibility checks passed. Log: `logs/build_glow_merge2_20261122.log`; the first build log was overwritten by
a run that stopped early.

**Runtime (image h, cold boots; test-only RAM writes in `runtime/glow_shots.py`: meter and `attack_stock`, a trap
status):**
- `glow_jammer_sheet.png` / `glow_jammer_zoom.png`: bright blue JAMMER R1 with its pulse, halo and the shine on a
  different letter in each frame.
- `glow_trap_sheet.png`: Strike's marked arrow inside the bar, red and pulsing.
- `glow_before_sheet.png`: the look before.

**Not checked:**
- VERSUS with one controller on this merged image: the gate's unit tests cover the pad rule; no runtime run.
- The candidate's select-screen changes were not re-run here.

## Animated glows (2026-11-22, user: "make the glow animated in some way")

The first glows stepped through the stock circles' 0,1,2,3,2,1 pulse every 8 ticks, which read as still.
- JAMMER R1 (`meter_hud.c` `Meter_HintLabel`) breathes on a smooth sine of about 1.6 s. The letters brighten and dim
  (blue 0x50..0x90 / 0x98..0xD8 / 0xFF), and the additive halo grows from 1.0x to 1.25x and back, brightest at its
  widest. The shine sweep stays.
- The forbidden input (trap `draw`) breathes on a 64-tick triangle wave: the icon brightens, the halo brightens and
  its outer rectangle grows by up to 4 pixels each way. A white-hot shine, a 4-pixel bright slice of the icon, sweeps
  across it in 18 of every 32 ticks. Sprung: grey, still.
- Pool 58,720 / 58,924 (204 free).
- Tests: `test_marker_glows_inside_the_bar` covers the breath, the outer tile's size and the shine slice;
  `test_combat_rules` 74 OK.
- Build `BAG2_build/tests/combat-rebalance-i`: CRC32 2663D4F7, port gate 945 OK, BAG1 compatibility checks passed
  (`logs/build_glow_anim_20261122.log`).
- Runtime: frame-stepped GIFs `runtime/glow_jammer.gif` and `runtime/glow_trap.gif` (`runtime/glow_gif.py`,
  test-only meter / stock / status writes).

## Outline glow for the forbidden input (2026-11-22, user: "The red glow shouldn't be a giant square, it should be
## outlining the arrow itself")

- Shapes: `runtime/icon_masks.py` reads the 8 button icons from VRAM through their own CLUTs. Each row of each icon is
  one span: the first and last opaque column, stored in `runtime/icon_masks.json` and copied into the module's
  `Shape` table. `test_outline_shapes_are_the_measured_icons` keeps the two equal.
- Drawing (trap `draw`):
  - the silhouette is grown by a diamond of radius r and drawn as one additive red 1-pixel row per line, behind the
    icon;
  - an inner rim of 1 pixel and an outer rim that breathes from 2 to 5 pixels;
  - the shine and the icon's breath are unchanged.
  - The rectangles are gone.
- Up to about 40 rows of 4 words each per frame; trap modules 2,452 to 2,808 bytes (smallest window left: Burger Dog
  2,100 bytes).
- Look: modulation cannot redden a green or blue fill, so the Up arrow's fill shows olive and the shine on it green.
  The outline glow is red for every button.
- Build `BAG2_build/tests/combat-rebalance-j`: CRC32 5FF4D092, port gate 945 OK, BAG1 compatibility checks passed
  (`logs/build_glow_outline_20261122.log`). Runtime: `runtime/glow_trap.gif` (frame-stepped, Strike's trap).

## Block without blue, Counter with a Rebel's Guard aura (2026-11-22)

User request (with Joker's Rebel's Guard from Smash as the reference):
- "On a good block, the defending character should not turn blue."
- "On a good counter ... the character should do a blocking animation with the rebels guard aura surrounding them."

What changed:
- **Block (R2 Good):** clip 0xAB, no colour change. Combat_Tint, the colour-matrix tint of plan 5.8, is removed;
  `match_frame.c` no longer calls it.
- **Counter (R1 Good):** plays the block clip 0xAB, and `CombatSide.tint` now times a one-bar Rebel's Guard aura. The
  Reflect's clip 0xAC and the ring effect 0x15 are no longer used by it.
- **Reflect (R1 Just):** unchanged (the vanilla path).
- **The aura** (`meter_hud.c` Meter_DrawEffects, sharing the collecting aura's fan):
  - a crimson bubble, dim inside and bright at its rim, additive;
  - twice the aura oval's width and 1.125x its height, centred between the head and the chest;
  - it breathes (a sine of about 0.7 s) and fades over its last 8 frames.
  - At runtime, centring on the chest alone slid the bubble off the crouching block pose, and the aura's own width
    read too narrow.
- Pool: 58,776 / 58,924.

Tests:
- `test_defence_matrix` (Counter: clip 0xAB, no effect, guard timer one bar; Block: no timer).
- `test_block_tint` was removed with Combat_Tint.
- `test_combat_rules`: 74 OK.

Build `BAG2_build/tests/combat-rebalance-l`: CRC32 EAFB41DE, port gate 945 OK, BAG1 compatibility checks passed
(`logs/build_guard_20261122.log`).

Runtime: `runtime/defence_gif.py` on Heat, image l, cold boot. Dodge, Block (no blue), Counter (the block animation
in the crimson bubble) and Reflect; the GIF stays out of the repository.
- The Counter is staged by RAM writes (its clip and the guard timer), so its points and meter were not exercised at
  runtime; the unit tests cover them.

## Rebel's Guard as a blue floor swirl; no blue on any defender (2026-11-22, second pass)

User feedback on image l:
- "The aura is blue, not red, and the character still stays blue."
- "There's 0 red in rebels guard. It's the blue spiral on the bottom of Joker in the gif."
- With a still of Joker's guard: "It looks like this, no red capsule" (thin cyan arcs circling his feet).

Where the blue on the defender came from: not a tint (nothing writes the colour matrix since Combat_Tint went), but the
collecting aura. Meter earned in the defence bar (the command's own meter, a Dodge's or Counter's reward) flies to the
circles as orbs, and the earning dancer glowed blue meanwhile. A live run (`runtime/defence_live.py`, CPU Heat vs CPU
Kitty-N, image l, cold boot, no staged writes) showed it: after a real Block the dancer that earned meter glowed blue,
and a real Counter drew the crimson bubble.

What changed:
- **`CombatSide.tint`** now times a defence's bar: Combat_Resolve sets it for a Block, Dodge, Counter or Reflect to
  the bar's frames, capped at 127, with bit 7 set only for a Counter. While it runs, Meter_DrawEffects draws no
  collecting aura for that side. The orbs still fly and the circles still fill.
- **Rebel's Guard** (`tint` bit 7): cyan arcs circling on the floor round the dancer's feet (the foot node's height,
  the chest's x), after the user's still:
  - three strokes of four gouraud segments, each a third of a turn, spiralling out from 10/16 to 21/16 of 1.25x the
    aura oval's width, 3/16 wide;
  - half as bright at the trailing end as at the leading one, cyan, additive;
  - the ellipse is 5/16 as tall as it is wide, so it reads as lying on the floor;
  - it turns about once a second and fades over its last 8 frames. The crimson bubble is gone.
  - A first pass drew wide wedges from the middle out (a pinwheel); the still showed thin arcs round the feet. Image
    m's hairline arcs (2/16 wide, transparent trailing ends, centred on one foot) read too faint and off to one side.
- The collecting aura and the swirl share one fan loop; the aura's wedges run from the middle (r0 0) to the rim.
- **Centring under WIDESCREEN** (user: "The swirl, and the aura when gaining orbs is still not centered on the
  dancer, just the dancers starting pad"):
  - `runtime/dancer_pos_probe.py` showed the node translations do follow the dancer (the chest's x within a few units
    of the actor's +0x810), so the inputs were right.
  - The test card (and the user's) has TWEAKS > WIDESCREEN on: g_ViewAspectX (exe 800527D4) read 0x1334. The 3D is
    drawn with the narrower camera, and then the resident CE_WsSqueezeHud squeezes every top-table primitive by 3/4
    about x = 256. The aura, the swirl and the orbs' starting points are top-table primitives placed from a 3D
    projection, so they were squeezed a second time, a quarter of the way toward the screen centre.
  - `project()` now spreads the projected x by 4/3 about 256 when g_ViewAspectX is not 0x199A. The address is built
    from the unmoved 80052840 like `combat_classic`: the relink retargets lui/lo pairs aimed inside
    800527D0..8005283F.
  - Any future top-table effect placed from a 3D position needs the same correction.
- Space: see SPACE.md (the "Rebel's Guard swirl round" row); pool 58,836 / 58,924.

Tests: `test_defence_matrix` expects `tint` = 96 (the test's bar) after a Block or Dodge and 0x80 | 96 after a Counter.
`python -m unittest test_combat_rules` (from tools/) 74 OK; `test_match_judge_decomp.py` 25 OK, 4 skipped.
Run test_combat_rules as a module: as a script, its `unittest.main()` at line 956 runs before the Phase 4 constants
(PRIM, OT, ...) further down exist, and test_gravity_module errors with a NameError.

Pitfalls:
- `runtime/defence_gif.py` stages clips by RAM writes; it cannot show what the real path adds (meter, orbs, the
  aura). Use `runtime/defence_live.py` for real defences: both sides CPU 100, frames captured from each defence
  clip start, with the side's `tint` and MeterView `aura` per frame. MeterView is 12 bytes per side (aura at +9).

## Score popups and the JAMMER hint (2026-11-24)

- User requests: popup digits "as small as the scores in the box"; transfers "in an arc rather than horizontally
  straight"; "a lost score should be the same red as the Circle icon and a gained score should be the same blue, font
  size, and coloring as the score counter"; "the jammer controller indicator should be gone when no attacks are
  available".
- Built (image `BAG2_build/tests/combat-rebalance-x`, gate 945, `--gf-extension`, crc F97C6F40, BAG1 checks passed):
  every popup at the panel's own size (scale 4096, 15 px digits); Siphon / Copy travel along a 28 px arc; losses in
  the Circle icon's red (VRAM fill 255 82 49, `runtime/icon_colours.py`); gains through the counter's own green row,
  untinted (user, 2026-11-24: "Keep counter green", not the Cross icon's blue).
- JAMMER hint: `hint_word` (timing_display.c) also returns 0 while the opponent's `CombatSide.kd_bars` is set, where
  D6d refuses a launch. New test `test_jammer_hint_hides_while_the_opponent_is_knocked_down`.
- Seen on image x (Siphon, forced status, award from the game): red "-75" at Heat's score, arcs to Hiro's, lands as
  "+75" in the counter's green; the score totals moved by exactly 75 each way.
- JAMMER hint seen in DuckStation on image x (`runtime/jammer_kd_ram.py`, RAM read of CE_ActionHints[0]; P1 stock and
  P2 kd_bars FORCED): lit at 128; with P2's kd_bars held at 3 it fades (64 at frame 5, 0 by frame 10); released, it is
  back at 128 within 5 frames. Two earlier attempts were inconclusive and are not evidence: the song had ended (mode
  7), and with P1 as a CPU the forced stock made it launch, switching the hint to the response word.
- DuckStation screenshots on this run were unreliable (whole-black frames and the picture shifted inside the
  1278x1314 capture while the match ran normally); the RAM read replaced them. Check captures by eye before trusting them.
- After image x (unbuilt): popups reach full brightness 128 (were 120, about 6 % dimmer than the counter).
- test_timing_display: 9 action-hint tests had failed since Meter_HintLabel (2026-11-22 glow) began drawing the
  binding before the word and adding translucent glow layers; the test's `hints()` helper now keeps only the opaque
  letter layers and restores word-then-binding order, and the empty-stock test checks the glow's fade instead of grey.
  55 tests OK. A clean checkout of an older commit cannot run these tests (it lacks the untracked build inputs), so
  "since 2026-11-22" comes from `git log -S` on the draw order, not from a run.
- Mistake: build w failed ("fx_modules: the pool receipt is stale") because `timing_display.c` was edited while the
  build ran. Do not edit sources during a build.

## Candidate merge, Hamm stage, fewer long Mix commands (2026-11-24, afternoon)

- Merged `candidate-20261110` 2b33eb3 (17 commits: stage-overlay limit, VERSUS SOUNDTRACK layout, model-resource
  tools, Studio sync record). User: "merge candidate to this build. this build still contains hamm stage crashes".
  Disc x's build had warned Hamm's stage overlay /49/0 ends 801EC09C (8348 bytes past the 801EA000 draw work area).
  - Conflicts: `tools/build.py` (both added a step before the relink: kept both, the stage-overlay cut first, then the
    effect modules); `patches/ghidra/edits.json` (whole-file conflict from formatting: this branch writes indent 2 /
    LF, candidate indent 1 / CRLF; structurally only "Hamm - Stage" changed on candidate and never here, so the merge
    is this branch's file with candidate's Hamm - Stage component).
  - The 45 EOL-only files left by an earlier CRLF mirror were checked out before the merge (`git diff
    --ignore-cr-at-eol` empty).
  - Disc y (`BAG2_build/tests/combat-rebalance-y`, `--gf-extension`): gate 954, crc 85923E30; Hamm row 49 cut at
    801E95F0; 27 stage overlays at or below the limit. Tests: combat 79, timing 55, stage limit 8 OK.
  - `stage_probe.py` on disc y, VS Heat v Kitty-N, both CPU 80: stage 21 (Hamm) played to the end and left the match,
    0 code words changed, interrupts only.
    Stage 23 (Gas-O, row 210) the same: full song, left the match, 0 code words changed.
- Mix: user "the amount of 6 button commands (not counting the 4th beat input) is too many ... reduced slightly
  (besides Pander and Robo-Z)". `tools/combat/mix_middle.py` long_cut(): 30% of each character's 6-input + final
  commands switch to their 2026-11-20 or retail version (smallest effort drop first, never below retail's count,
  list-uniqueness kept). With the cut at 0 the generator reproduces the previous mix_lists.json exactly. Counts per
  character in DESIGN_CHANGES.md section 10; MIX_* docs and mix_chart.html regenerated; test_mix_lists and
  test_port_identity OK. Disc z builds it.
  - Mistake: the first disc-z build failed the port gate (6 "BAG2 X is untouched" guards: Heat, Strike, Kelly, Shorty,
    Hiro, Burger Dog's Heat) because only mix_lists.json had been rewritten. `python tools/combat/mix_lists.py
    --offline` must follow mix_middle.py: it writes the lists into edits.json (Studio characters) and the port C
    tables, then `timing_display.py --offline` refreshes the receipt. The gate was not touched.
- Disc z (`combat-rebalance-z`, --gf-extension): gate 954, crc E8A1E920; built-list test (BAG2_MIX_BUILD) OK. Harness
  Mix match (run 20261124T200945Z_76e913b0: `--mode 1` = MIX, the game's mode order is NORMAL 0 / MIX 1 / EASY 2;
  P1 Kelly perfect, P2 Heat CPU 80): `runtime/mix_run_check.py` found all 44 offered commands equal to mix_lists.json,
  three of them ids the cut shortened (32, 37, 38), eight 6-input + final commands still offered.
  - Mistake: an earlier run used `--mode 2` (EASY) and broke after 20 s because a second MCP connection (a RAM read
    from this session) invalidated the harness's session. Never connect to the emulator while a harness run uses it.
- Past builds: combat-rebalance and -b … -x deleted at the user's request (23 GB -> 1.9 GB); record files zipped in
  `BAG2_build/tests/archive/combat_rebalance_builds_20261124.zip`, index in BUILDS.md. Tool defaults that named
  `combat-rebalance` (fx_modules.py dry run, emu_shutdown.py) now name -y.
- BAG1 ports' P2 announcer lines and Hamm's repeating Fever SFX (user, same afternoon) were split into their own session
  on a branch from candidate; its branch is to be merged here for testing.

## Fix batch (2026-11-25)

User list: purple blotches (DEMONSTRATION, memory-card YES/NO and campaign save text, behind subtraction popups);
Pander's ending crash (check Robo-Z's); -9999 popups at 1P match start; 3-turn knockdown replays the fall; DODGE glows
with two full attacks; PIERCED text; later SHOW STEALER! graphic and Shorty's BAG2 stage lag / rendering.

- Merged `claude/bag1-p2-voices-20261124` c0210f7 (the voice session: own VS winner calls for all BAG1 ports, Frida /
  Hamm SFX moved out of native ranges, which ended Hamm's repeating Fever sound). Conflicts: `edits.json` (both sides
  changed Frida/Hamm components; theirs is one byte patch per component, applied onto ours by offset) and
  `annotations.json` (union by component/address, 199 entries).
- -9999: `meter_hud.c` losses() resyncs when both scores are 0 (the 1P start zeroes them after Meter_Reset's copy).
- DODGE glow removed (`Meter_HintLabel`: only JAMMER with two full attacks glows); `Combat_HeavyIncoming` deleted
  (no other user), its test replaced by test_timing_display `test_dodge_never_glows`.
- PIERCED: `combat.c` sets `CE_Pierced[side]` when a Just attack lands on a Guard (0xAA), Counter (0x6E) or combo
  finisher; `HudPopup_DrawMissText` says PIERCED for that miss (font 2 has every capital) and clears it.
- Knockdown: `bars[side] = t + 1` (was capped at 3). Reactions 200..204 are two-part clips at natural speed
  (Actor_RequestClip 80027B10 starts part 2 so it ends with `bars`); with 4 sit-out bars and 3 clip bars part 2 (the
  get-up, or Pander's drop from the sky, clip 93 loops) wrapped in the 4th. Falls 85/87/89 hold their lying last frame
  (trailer byte 5), so the extra bar lies still; Pander / Kitty-N lifts stay aloft a bar longer and fall once.
- Pander's ending: the effect-module stub stored `CE_FxMod[side]` (a Game Flow pool address) on every character
  overlay load, also under Stage Play (endings), where that word is Stage Play code: Pander's header address became
  `lb sp, 0xB7C(zero)` in the ending's slot-4 event handler (events at 11.0 s). Fix: pool word `CE_FxModTag`
  (0x47584D46) and a 13-word stub that stores only while it reads that value; `unmodule()` now compares the whole
  stub with `stub()`'s; `movable()` keeps the moved Setup words off v0/v1/t9. Robo-Z Gold / Robo-Z (1G) have no
  module. Runtime check pending.
- Purple blotches: reproduced only after a played match (cold boot -> demo is clean). VRAM diff: font sheet 1's
  palette entries 0-1 (x 944-945, rows 242-255; font palettes 16+) hold 0x66FF / 0x06FF etc. after play, so
  transparent texels draw pink. The writer is a 4bpp image about 34 words wide at x 912, rows ~243-254 (overlapping
  the HUD row-8 palettes at 912/928 and two words of the font's). VRAM write watch probe running to name it.
- SHOW STEALER!: made in the Lettering Studio (served by `.claude/launch.json` "lettering-studio", page functions
  render()/encodeTim(); texture posted to a scratch receiver, sha256 f55ab6ae... = the page's), palette options sent
  to the user; building waits for the choice (user rule: approve art first).
- Shorty BAG2 stage: research summary (agent): speed-ups f861399 and the panorama fix are on this branch; the edge
  cull and Heat clipper were removed 2026-11-19 (user, frame cost); tunnel wedges are GPU-dropped clamped polygons
  (fix needs a 3D near-plane clip for objects 4/5). Plan: measure first (tools/frame_profile.py, ab_stage.py).

## Fair lottery, level restart, light steal, select fixes, CPU Fever skip (2026-11-25, afternoon)

- Lottery (user: "way more even in terms of odds ... the rich shouldnt get richer, and the poor shouldnt get poorer",
  "tie into players reaching high level inputs faster"; decisions: prize = a level boost, level-ups restart the chain):
  - `groove_draw` draws the winner first at `Groove_OddsP1` (128 + 4 per lamp of difference + up to 64 toward the side
    behind, full at an 8,192-point deficit (`>> 5`), clamped 77..179) and stops on one of the winner's lamps (a winner
    without lamps lights one). Measured on unit tests only; LOTTERY.md had the leader at 75 % before.
  - Prize under REBALANCE (`Groove_Latch`): 4 double bars (was 8) and one command level (max L4) with `CE_LevelUp`;
    CLASSIC keeps retail's 8 bars per matched side.
  - `CE_LevelUp` (Tier_Update on a REBALANCE level rise, and the prize) makes Command_SelectNext's next shared command
    start from the new level (the level was read only at chain starts, so clean chains stayed low).
  - Pool space: `Groove_OddsP1` / `Groove_Latch` are compiled in timing_display.c (the match units were full); more
    one-switch options (combat.c -72, meter_hud.c -64, match_load / match_judge / match_frame / retry_menu);
    removed (user choice): `Groove_Knock` (a heavy knocked a lamp off) and `Groove_HeavyLevel` (CPU lamp preference).
    Pool after the batch: 124 bytes free.
- Solo steal: every profile `steal` [1, 1] (user: "ensure that light attacks can still steal solos").
- Select screens (research: command_keep already from 1fe86d0):
  - the command box's last difficulty now also for the RANDOM cell (command_keep runs before the RANDOM branch), and
    `vs_save` writes the card when any of tail bytes 52..55 changed (one word compare; the snapshot is word aligned);
  - VERSUS RANDOM rolls on the exit fade's black frame (fade_timer >= 16), and the identity/mirror block waits for it;
  - a chosen RANDOM stage: the preview sprite's height is 0 (versus_players.c stage_cover, gap t; no gap had room for a
    drawn cover); the border lines meet in one pulsing line. Not yet seen at runtime.
  - test_select_variants RegistryTests (3) and test_registry_table_in_package fail already (variant counts that
    predate the 1st Groove ports); not touched.
- VERSUS Fever: a CPU winner (CPU LEVEL override set) lets either pad's Start skip its Fever (match_flow.c
  VsMatch_Update); 1P already takes the player's Start whoever won.
- Runtime (disc ab): VS Heat v Kitty-N: CE_FxMod[0] = Heat's module (the guarded stub stores under Game Flow); after
  that VERSUS select + match the attract demo's DEMONSTRATION had 0 magenta pixels (the palette fix). 1P start: no
  "-9999". Pander's ending: not yet run at runtime (`runtime/ending_probe.py` launches via RAM do not take on these
  images: the CE state numbers differ, title = 7); use the DEBUG ending viewer.
- Workflow: a job's combined unittest call hit its 900 s limit (test_match_judge_decomp is slow): run it alone.
- OPEN: one hang on disc ac (combat-rebalance-ac, crc 6F5AC3FD), VERSUS Heat (a player who pressed nothing) v Kitty-N
  (CPU 100), stage 0, at beat 160 of 280: DuckStation's internal frame counter stopped while display frames ran; EPC
  80035F7C in Mesh_TransformVertices with a0 = 0x2280 (vertices in kernel RAM), a3 = 0x00A6385F (count), a1 =
  0x1F801140 (I/O space), output from 801EB740, sp 801EA5E0: a mesh record with garbage fields. Not reproduced in two
  more runs of the same pairing (runtime/hang_probe.py; one with the draw forced open on 1 lamp: the draw and the
  4-bar prize ran, P2 won, full song). Kitty-N did not attack in either repeat. Needs a soak (more runs, other
  pairings, a VRAM/RAM write watch on the mesh record) before the merge into candidate.

## Port-fix merge and disc ad (2026-11-25, evening)

- Merged `refs/heads/claude/bag1-p2-voices-20261124` at a0c0b8c (user: "Yes, merge them"): P2 VS portraits of the 1st
  Groove slots (Robo-Z (1G) faces left as P2), BAG1 win poses only (Hiro (1G) victory), no READY/GO under the pause
  menu, and 287d86a (g_EndPoseCount grown to every id: the VERSUS hang with Frida). Conflicts:
  - `patches/ghidra/edits.json`: 'Frida - Stage' and 'Hamm - Stage' were changed only on the port side (camera C,
    code moved from offset 16068): taken whole. No component was changed on both sides.
  - `decomp/main_executable/annotations.json`: merged by (component, address); 199 entries, no entry changed on both.
  - `tools/frida_hamm_ids.py` edit 7 (this branch's 2026-11-22 Frida freeze fix, g_EndPoseCount[19] = 2) retired: the
    port side's native_tables Table 'EndPoseCount' writes every id's template count (built word at 80052B58 =
    02020201: McLoad 1, Hustle Kong 2, id 18 2, Frida 2), and the edit's guard refused the new bytes.
- The gfx-studio merge (0db51c3) gave Game Flow's workspace locator `mapped_size` (63291 = its size); the committed
  `edits.json` lacked it, so the offline `ce_c.py compile` refused ("Exported mapping differs: Game Flow"). The
  record now carries the same locator, as a Studio export would. Then `ce_c.py compile` (0 guarded regions: the
  port side's Frida camera bytes equal the compiled camera.c) and
  `notes/arcade_songs_20261118/c_import_offline.py` refreshed this worktree's receipt.
- Disc `BAG2_build/tests/combat-rebalance-ad` (--gf-extension): gate 966 OK, BAG1 compatibility passed (12 ports),
  crc F3F7025E, sha256 a8d3eaab4801dd315515a24a5f49f2a6696303d1b427e0f3127ba54a8b2d0722; Game Flow Extension 7448 of
  16384 bytes. Before the build: combat rules 78, timing display 56, fx / mix / stage limit / select random / versus
  CPU / join / soundtrack OK except test_hamm_cut_keeps_the_studio_bytes (it compares against the previous image;
  passes on ad). On ad: test_port_voices, test_port_identity, test_vs_portraits, test_end_pose_count,
  test_port_registry, test_ported_presentation, test_stage_overlay_limit: 50 tests OK.
- Runtime on ad (cold boots): 1P as Heat: no "-9999" in the first 6 s (`fix_batch_onep_ad.json`; its red count is
  Shorty's outfit, the sheet shows no popup). VERSUS Heat (idle) v Kitty-N (CPU 100): HANG again at beat 140, EPC
  80035F7C (Mesh_TransformVertices), the same signature as disc ac (`hang_probe_ad.json`). The groove draw had opened
  at beat 134 and latched for P1 (the trailing side, no lamps of its own) and P1's command went 1 -> 5 (the level
  restart) just before. Not the cause on its own: with the draw forced open and P1 forced to win
  (`hang_probe.py 0 7 --force-draw --winner 1`, Groove_OddsP1 patched in RAM) the song ran to its end
  (`hang_probe_ad_p1wins.json`). So far 2 hangs in 6 runs of this pairing (ac, ad). OPEN, blocks the candidate merge.

## The mid-song hang: cause and fix (2026-11-25, evening)

- Soak on disc ad (`runtime/hang_probe.py`, new switches `--watch`, `--bp ADDR`, `--winner 1|2`, register / stack /
  caller capture on a hang; `hang_ram.py`, `gfx_damage.py`, `fault_dump.py` read a halted game): 4 hangs in 5 runs.
  - `--watch`: the extension code, its zero tail and the guard band stayed intact; the stage-arena words from
    8009F804 (a relocated mesh record when dancing began) were overwritten at beat 148 with sprite-like words
    (uv/CLUT 0x00A5, tpage 0x00A6), and Mesh_Draw then ran on that record (count 0x00A6385F; its screen-xy output
    from 801EB740 upward wiped high RAM, so post-mortem RAM is useless).
  - With a write breakpoint armed (`--bp 8009F808`, never hit), the same moment faulted instead: DBE at 800914F8 in
    hud_popups.c UpdateSide, the letter layout's `PopupSpacing[p->type][i]` load. The popup records
    (`fault_dump.json`): P2's new word has type 8, `last_streak` 11.
- Cause (Confirmed): HudPopup_Spawn sets `type = streak - 3` with no bound and indexes the six-word tables
  (PopupGlyphCount, PopupGlyphTables, PopupSpacing, PopupNextState; streaks 3..8). Retail chains never pass 8; the
  CPU 100's chain here ran past it (commands 17, 18, 19 ... 22, streak 11) in the sections after a groove draw. A type
  past the tables either faults in the layout or lays out / animates a garbage glyph count and writes glyphs past
  g_HudPopups (8009EF70, 2 x 0x226, ends 8009F3BC) into the stage arena (8009F3C0): the corrupt mesh record.
- Fix: hud_popups.c spawns `(streak > 8 ? 8 : streak) - 3`: a streak above 8 shows FREEZE. Identical to retail for
  every streak retail reaches. Actor_StartEffect(streak + 0x0F) for specials stays as retail (it bounds its own id:
  jump table over id - 1 < 21, other ids only store). Pool 58,816 of 58,924 bytes.
- Test: `test_match_judge_decomp.HudPopupsDifferential.test_long_streak_shows_freeze` (streaks 8, 9, 11, 40).
  HudPopupsDifferential.test_equal_on_random_states fails with and without this change (checked on the committed
  hud_popups.c): the native Studio image predates the CE HUD edits; pre-existing, not touched here.
- Why only after a P1 draw win was not settled; the clamp removes the out-of-range read whatever lengthens the chain.
- Disc `BAG2_build/tests/combat-rebalance-ae` (the fix on eb7dd1c): gate 966 OK, BAG1 compatibility 12 ports, crc
  2B61ED04, sha256 02b381492c43752e8fe5963538295e0788a78b9448c87d0670da1ecc8f13fa4c; port suites 50 OK on it.
  Soak, same pairing (Heat idle v Kitty-N CPU 100), cold boots: 4 of 4 full songs (`runtime/soak_ae_1..4.json`):
  draws won by P1 (run 1) and P2 (runs 2, 3), none in run 4; P2's streak reached 9 in run 2 (a crash before the fix).
  Disc ad had hung in 4 of 5 runs.

## Endings (2026-11-26)

- `claude/combat-ending-check-20261125` (`notes/combat_ending_check_20261125/HANDOFF.md`, another session, same disc
  bytes as ae: sha256 02b38149..., crc 2B61ED04) ran DEBUG > ENDING VIEWER as Heat, a VS match (modules registered
  under Game Flow) and a whole 1P campaign through its ending to the Score Ranking: clean. The 4af4d1c guarded
  effect-module stub holds in the endings.
- Pander's and Robo-Z's own endings (the user's report, 2026-11-25), `runtime/ending_check.py OBJECT` (new: DEBUG >
  ENDING VIEWER, the dancer by select object, until the title), disc ae, cold boots, 3x speed:
  Pander (object 6): ending state 27 for 86 s, credits over Pander, back to the title, no stall (`ending_6.json`);
  Robo-Z Gold (object 11): 76 s, credits over Robo-Z, back to the title (`ending_11.json`). Pander's ending crash is
  fixed; Robo-Z's does not crash.

## SHOW STEALER! (2026-11-26)

User request 2026-11-25: when an attack downs a player before a solo and steals it, "ShOW / STEALER!" in the
attacker's space with the combo words' animation and letter shake, without the flight to the groove bars.

- Art, user-approved step by step (rule: approve art first): Lettering Studio export (preset select-double, Tengoku
  Mix, outline 5, 180 x 48, 4 bpp; `tools/assets/combat/show_stealer_studio.tim` + settings), palette A without the red
  edge ("A1"), normal outline thickness (thicker variants were measured against the retail COOL / CHILLIN' / FREEZE
  border: retail dark + light green border mostly 3-4 px; not chosen), inner outline edge smoothed with the blue -> white
  blend (`art/show_stealer_smooth.py` -> `tools/assets/combat/show_stealer.tim`, with its CLUT). Both TIMs are committed
  with `git add -f` (*.tim is ignored).
- Placement (`tools/show_stealer.py`, build step after hud_hints, extension builds only): whole letters did not fit the
  combo-word sheet (HUD pack child 3, page 576,256, g_HudSprites[2]; about 3,100 texels free in blocks), so each of the
  12 letters (with the outline around it, OVERLAP 2) is cut into horizontal slices of at most 9 rows: 38 pieces, placed
  on zero texels outside every rectangle the game draws from the sheet (glyph tables 8009E93C / 8009EA30, FEVER TIME
  8009EAD4, the Ready / Go! / You / Lose / Win / Draw banners; MARGIN 1) plus one CLUT row at texel (192,255) = VRAM
  624,511 (word 0x7FE7). Retail glyph rectangles and texels are unchanged (`tools/test_show_stealer.py`, 9 tests).
- Code (`meter_hud.c` stealer(), `#ifdef CE_GFX_EXTENSION`, called from Meter_DrawEffects: REBALANCE, not Practice):
  trigger = g_SoloSectionCount (8005FBA0) one higher than last frame with g_StolenTurn (801CC4DA) set, i.e. the retail
  turn hand-over in match_frame.c (one side's hit_flag_b at the first solo after a both section; an armed hit sets it
  for its 1..3-bar knockdown). Shown centred on the stealer's half at y 0xA6, 85 % height like DrawGlyph's Y85 routine,
  each letter shaken every third frame with HudPopup_JitterGlyph type 4's ranges (x, y -2..+2, scale 0xE00 + 0..15 x
  0x40) from a private LCG (the game's rand() sequence is untouched), still while paused, held g_BarFrames. Slices of a
  letter compute shared cut lines from the same letter-relative row: no seams. OT slot 0 as the words. Default pool
  unchanged (58,816 bytes); extension 8,884 / 16,384 bytes.
- Disc af (`BAG2_build/tests/combat-rebalance-af`, bca42bc8 + this, uncommitted at build time): gate 966, BAG1
  compatibility for all ports, port suites + test_show_stealer 59 OK; crc A47E7080, sha256 ea61358e...
- Runtime, disc af, cold boots, VERSUS Heat vs Hiro, both CPU 100 (`runtime/stealer_probe.py`): a natural steal
  (g_StolenTurn 2 at solo 1, first run) showed SHOW STEALER! over Hiro's half; then forced (`--force`: P1 hit_flag_b 1,
  recover_bars 2, P2 hit_flag_b 0 until the solo, FORCED) g_StolenTurn 2 at solo 1, word shown for the bar, letters
  shaking, no seams at the slice cuts (`stealer_forced_full.png`, full-resolution crops of frames 0/15/30/45;
  `stealer_forced.gif`). A natural 8-minute wait on a second boot saw no steal (2 solos, then the next round).
  Probe pitfall: `drv.read` translates Studio addresses through the relink, raw `drv.call('write_memory')` does not
  (the first forced runs wrote the pre-relink MatchSide and forced nothing); use `drv.write`.
- Shake (user, 2026-11-26: "the same intensity as cool, chillin, and freeze"): kept at CHILLIN' / FREEZE's retail
  ranges (it already was). Spacing ("The spacing should also be the same"): every letter is now a glyph of its own
  (the art's fill and blend ramp, a complete outline of the art's 3-texel thickness) laid out like
  HudPopup_LayoutGlyphs at the retail spacing -3 (median of CHILLIN' / FREEZE's PopupSpacing between letters):
  lines 109 / 174 px wide (CHILLIN'! 199, FREEZE! 219); 36 slices; `tools/show_stealer.py` letters() / spacing().
- Sound (user: "a short crowd cheer sound from the ending rather than the usual combo finisher sound"; the ending's
  SFX banks hold no crowd, it is in the ending show's XA: "Use number 1, but cut it down shorter, and have it fade
  out"): `tools/show_stealer_cheer.py` cuts BUST2E04.XA ch3 9.6 s + 1.2 s (fade-in 0.03 s, cos^2 fade-out 0.5 s),
  11,025 Hz mono, SPU ADPCM (7,600 bytes, 24 dB SNR), as program 25 / SFX 0x19 of the boot-resident common bank
  (entry 1 child 0, opened by Game_Main 8001EC90..8001ECDC; Sound_RegisterBankSfx 8002CBE0 copies the VAB header
  into the 0x116C0-byte header heap at 8006EFB0, +512 bytes). stealer() plays it panned to the stealer. Pitfall:
  every ending SFX is keyed at note 60 under a centre note 75..92, so it plays at 7..18.5 kHz; decoding at 44.1 kHz
  makes crowds sound like clanks.
- Words behind it (user: "prevent the next combo finisher words from appearing behind it, but the combo finisher
  sound should still play"): a DrawGlyph check did not fit the timing pool (108 bytes free; the HUD unit's slot
  packing failed at 43,048 bytes), so meter_hud.c words() does it from the extension, which runs before both sides'
  UpdateSide: a held word's letters (state 2 with step_time) get scale 0 and its jitter counter is held below the
  threshold; restored when SHOW STEALER! ends. Timing, flight, lamp events and the judge's sounds are untouched. A word
  spawned on a frame draws once at full size first (behind the letters).
- Disc ag (`BAG2_build/tests/combat-rebalance-ag`): gate 966, port suites + test_show_stealer 64 OK; extension 9,048 /
  16,384; crc 1848FC42. Cold boot, forced steal (P2 Hiro): SHOW STEALER! with the new spacing
  (`runtime/stealer_ag_full.png`), SFX 0x19 registered (g_SfxTable entry 25, vab 0 program 25) and playing in voice
  slot 4 at the steal, VAB header heap 64,192 of 71,360 bytes (Heat v Hiro). Not observed: the hiding (no word was held
  on the stealer's side in the captured bar). Probe pitfall: drv.rt reads runtime addresses untranslated; globals need
  drv.raw / drv.read.
- Not done: CLASSIC shows nothing (retail-like by choice).
- Hiding checked (disc ag, `runtime/stealer_probe.py --force --inject`, FORCED: a type-0 word injected on the
  stealer's side at the steal): laid out at scale 0x1000, all letters at scale 0 from two frames later to the end of
  the capture, step_time running (126): about two frames visible, not one.

## Runtime checks of the 2026-11-25 batch (disc ag, 2026-11-26)

- CPU Fever skip (`runtime/fever_skip_probe.py --force`, FORCED scores P1 0 / P2 30000 until the result): P2 (CPU 100)
  won with Fever (step 6.2); P1's Start left the Fever after 0.02 s. PASS.
- PIERCED: real play (VERSUS CPU 100 v CPU 100, one song) produced none (the first probe version read the flag after
  the song, when that memory is the result overlay's: bogus events). Display, FORCED (`runtime/pierced_probe.py
  --display`: CE_Pierced[1] set and a MISS popup injected on P2): "PIERCED" drawn in the MISS style above P2's name,
  flag cleared after 94 frames (3/4 bar) (`runtime/pierced_display.png`). Trigger: new unit test
  `tools/test_combat_rules.py Phase2Rules.test_pierced_flag` (the whole defence matrix: set exactly for a hit through
  a Guard, Counter or finisher, cleared otherwise). An idle player gets no MISS text (pressing nothing is not a miss).
- VERSUS persistence (`notes/versus_cpu_20261120/runtime/vs_persist_rt.py vs` on my emulator with [Pad2] None): P1's
  cell and command difficulty 2 kept after the title and back; the CPU joins on its cell with difficulty 1. PASS.
- RANDOM stage (`runtime/random_stage_rt.py`): browsing the RANDOM slot still cycles the previews (as designed); once
  decided, the preview is gone from the first exit frame (one pulsing border line, RANDOM label). PASS for the stage.
  Correction (same day): the first run's "spoiler" (P1's panel already Pinky) was the probe's own mistake: Up from
  Strike wraps to cell 20 (Pinky) now, and RANDOM is object 23 (bottom right, drv.GRID). With P1 really on RANDOM
  (`drv.choose(23)`): the panel keeps the name "Random" on RANDOM_PANEL's blue with the portrait cycling dancers
  through the stage select and the exit fade; the dancer (id 23) shows only in the match (the roll is on the fade's
  black frame, select_variants.c). Nothing to hide; no change (the user had answered "Yes, hide them" to the wrong
  report).

## Merged into candidate: the Columbo (1G) conflict (2026-11-26) -- READ before the next combat merge

Combat 8ba1490f is merged into local `candidate-20261110` as bb352966 (C:/workspace/candidate-build-20261112; canonical
Studio imported: 75 components, the Game Flow Extension program, C receipt; scripts in
notes/candidate_20261126/ on candidate). Candidate had gained the Columbo (1G) port (3a2d578, 2026-11-25) after
combat last took candidate in (447713c); the git merge itself only conflicted in edits.json / ce_build.py /
check_port_compatibility.py (resolved), but four combat rules then failed the port gate against the new port:

1. Sound ids: combat's BAG1 voice fix (a0c0b8c, merged as eb7dd1c) moved Frida's bank to 0x2E00..; Columbo (1G) had
   taken 0x2E00.. the next day. Columbo (1G) now uses 0x0F00..0x0F0F (winner voice 0x0F03); 0x23..0x2F are all ports,
   0x30/0x31 name calls, 0x22 the ending bank. Rule for new ports: pick a range no SFX table on the disc uses and that
   tools/test_port_voices.py still checks (below 0x3000).
2. Mix lists: Columbo (1G) inherited BAG2 Columbo's OLD Mix lists. He is now in tools/combat/mix_rebalance.py VARIANT
   (+ LATE_PORTS: ports newer than the command audit take NORMAL from their C table) and mix_lists.py ASSETS; mix_middle.py
   regenerates every other character byte-identical. Any later 1st Groove port must be added the same way.
3. tools/test_port_identity.py INHERITED: Columbo (1G) records EndPoseCount (combat's 287d86a extended it to every id).
4. tools/test_columbo1_port.py test_bag2_columbo_is_untouched compared BAG2 Columbo's code overlay with retail; combat
   changes every BAG2 dancer's DBI (Mix, effect-module stub), so the DBI child is excluded, as the other 1G ports do.
These fixes are committed on candidate only: the combat branch must merge candidate back before its next build that
touches ports or Mix lists, or rebuilding mix_lists.json here drops Columbo (1G).

## Studio reconciliation (integration owner)

The D6 import exists only in this checkout's `patches/ghidra/edits.json` and `decomp/timing_display/imported.json`.
Importing it into canonical Studio would remove the `8009C5EC` hook that every other checkout's timing receipt
pins, so it must wait until this branch is integrated. Then: `python tools/timing_display.py --apply` under the
Studio lock (its guard accepts exactly the pinned pre-import D6 bytes), export, and name `Match_JudgeBar`
(`8009AD44` in this placement) in Ghidra.

## Remaining binary dependencies

`Hud_DrawNameLabel`, `Dancer_StartVibration`, `TimingGauge_*`, `FeverTime_Begin`, the match setup and finish
(`Match_Prepare`, `GameFlow_FinishMatch`), VS and Practice setup, the pad judge (readable, differential-tested, not source-built), the animation
system and every character overlay. Since 2026-11-18 source-built: D6, Command_SelectNext, the lamp meter, the word
pop-ups, the per-frame match flow, Fever steps, pause menu and Practice screens, and (third round) all of
Match_UpdateFrame, Match_ResetState, Chart_Load and Cpu_AdvanceCommandInput (decomp/game_flow/match_judge/).

## Environment notes for the next session

- Build from this worktree with `BAG2CE_MAIN=<worktree>` (else `tools/pinky_env.py` writes Pinky's rows into the
  primary checkout's generated archive; one such build here appended to the primary's
  `BAG2_build/generated/frida_model/BUST2.BIN` and `BUST2_04.XA` at 23:35 on 2026-11-17; `build_frida_model.py`
  rewrites that archive from scratch on the next build).
- `BAG2_build/tests` must be a real folder; `generated` was copied from `C:/workspace/robo-giant-20261114` (at
  `cf3d5c4`); `candidate` and `memorycards` are junctions to the primary.
- Receipt-hashed sources need the temporary CRLF mirror for a build
  (`python notes/combat_rebalance_20261117/tools/crlf_mirror.py apply`, then `restore` before committing).
- Relinked differentials need `BAG2_D6_NATIVE_BUILD` pointed at a copy of the baseline image (the shared
  candidate moves under other sessions; BASELINE.md lists copies).
- Run `crlf_mirror.py apply` BEFORE `timing_display.py --offline`: the receipt must record the CRLF digests of
  the readable headers, or `ce_c.require_synced` refuses the build.
- Next verifiable step: Phase 2 step 18 (strengths and costs, then the defence matrix with the blue Block of 5.8),
  after the user picks the stagger clip (step 17 above).

## Workflow failure and correction (2026-11-23)

- A selection probe was started as `cat > /tmp/sel_probe.py 2>/dev/null; timeout 400 python - <<EOF ...`. The bare
  `cat` waited for stdin forever, so Python never ran, and `timeout` covered only the Python part. The user (via
  Codex) found `cat.exe` alive and a zero-byte `sel_probe.py`. The invocation was stopped, the stray file removed, and
  the probe written to a file and run with one hard timeout around the whole command (exit 0 in about 25 s).
- Rules for the rest of the task (user): cancel a blocked invocation before starting another; one hard timeout around
  the entire shell operation, setup included; progress messages before every potentially blocking step; if progress
  stops for 60 s, inspect the process and its last output instead of waiting longer; never rerun an unchanged failed
  or hung command without a reason it will behave differently.
- What the probe found: in the VERSUS select (candidate af52dfd's rework) P2's first press joins it. When P2's cursor
  already rests on the wanted character (Comet, select object 2), harness.choose() pressed nothing, so the join used
  up the select press and the command-mode menu was never confirmed (the match never started). Fix: harness.prepare
  presses Right on pad 2 before choose(p2, 1). Verified: P2 joins, its menu opens and closes, Stage Select follows.
- Also found while capturing: select object 21 is Gas-O, not Pinky (20); feedback_shots.py used 21 for the Curse.

## Smoothed CE title logo and the SHOW STEALER! break-up exit (2026-11-26)

User: "re implement this part of the CE logo, but reimport it so it does not look so jagged. display a preview of what
it will look like before importing and building"; then "it needs dark black outlines, but it shouldnt have a dark
blue background" (the dark blue was only the preview backdrop); and "have the show stealer text disappear by breaking
into a bunch of pieces, and spinning around until it falls down offscreen". Both previews approved ("Build both").

- Logo (`tools/build_title_logo.py smooth_art()`): before, the 2946 x 573 source was LANCZOS-resized to 311 x 24 and
  forced onto the 16 retail colours without dither (stair steps; black mapped to the clear index, so no outline).
  Now an area average of premultiplied alpha (each texel the coverage blend, composited over black), kept at >= 50 %
  coverage, median-cut palette of up to 200 colours in the 8-bit CLUT's free entries 33.. (32 = clear, 0x0000; 0..31
  as before). The source's black outline stays opaque black; outside it is clear. The disc-shine assert now checks
  for a colour near the retail bright green. Intermediate attempt (outline cleared) dropped the letters' inner line
  work; not kept.
- Exit (`meter_hud.c shards()`, `tools/show_stealer.py shards()`): after the one-bar hold the 36 slices become 73
  shards (columns <= 16 texels, `StealerShards` in show_stealer_data.h). Closed-form flight from the frames since the
  break (no per-shard state): kick 0.035 x offset from the word centre +-0.7 px, 2..4 px up, gravity 0.2 px/frame^2,
  spin 5..14 degrees/frame (128-step sine table), values from a hash of the shard index and the frozen shake seed;
  FALL_END 80 frames; combo words stay hidden until the last frame; paused = still. Tests: test_show_stealer Exit
  (shards rebuild each piece; the slowest shard falls > 240 lines by FALL_END), 16 OK.
- Disc `BAG2_build/tests/combat-rebalance-ah`: BAG1 compatibility passed (13 ports), extension 10,624 / 16,384.
  Cold boots: title (`runtime/title_logo_12.png`: black outlines, title blue through the clear texels; the slightly
  different blue box behind BUST A GROOVE 2 is the retail art's own background); FORCED steal (Heat v Hiro, P1
  hit_flag_b): word holds, breaks at about frame 120 of the capture, shards spin and fall, none left by frame 180
  (`runtime/stealer_shatter_sheet.png`, `stealer_shatter.json`). Packet buffer (80080BA8, 0x4B80 per frame): peak
  15,324 of 19,328 bytes while the shards fly vs 14,420 in the hold and 8,724 before the steal (readings alternate by
  frame parity; compared per parity). Not measured on other stages.
- Build pitfalls hit: `BAG2CE_MAIN` must be this worktree (`(Get-Location).Path`); unset or the primary path, build.py
  used the primary's Pinky tools ("registered stage rows without a DBI_ child 0: [150]") and rewrote the primary's
  generated frida_model/BUST2.BIN and pinky/overlay (regenerated by its next build). `-Werror=parentheses` on
  `a * t + b >> 8`. After an extension C change: `game_flow_extension.py map-workspace` before the build; Studio
  import (`... studio`) still pending with the earlier extension refresh.

## Whole-letter exit and the logo's outer outline (2026-11-27)

User: "the left edge of the C in the CE logo is cut off a bit. as well, the individual letters should shatter, not
everything should shatter into a million pieces"; of two mock-ups (A: each letter whole, B: each letter's 2-3 slices)
"A: whole letters".

- Exit (`meter_hud.c fly()`): the 73-shard break-up is gone (StealerShards and show_stealer.py shards() removed).
  The letters leave in reading order, LETTER_GAP 3 frames apart, each drawn whole as its slices rotated about the
  letter centre (shared cut lines, no seams): vx 0.02 x the offset from the word centre + -0.9..0.9 px, vy -2..-3.5
  px, gravity 0.2 px/frame^2, spin 4..10 degrees/frame; FALL_END = 3 x 11 + 77 frames. Tests: Exit (the slowest,
  last letter falls > 240 lines by FALL_END; no shard table), 16 OK.
- Logo: the crop used the bright pixels (bbox 62..2892 of the 2946-wide source), cutting the black outline off the
  outer letters; now the alpha bbox (24..2924).
- Disc `BAG2_build/tests/combat-rebalance-ai`: BAG1 compatibility passed, extension 10,500 / 16,384. Cold boots
  (`runtime/ai/`): title (the C's outline whole); FORCED steal: letters leave one by one, spinning, all gone by about
  frame 200 of the capture; packet buffer peak 15,028 of 19,328 bytes (10,432 before the steal).

## SHOW STEALER! behind the HUD (2026-11-27)

User: "The letters animations need to be behind the UI layer (including command bars and score". Both draws of
SHOW STEALER! (the hold and the flying letters) moved from top ordering-table slot 0 (in front, where the combo
words draw) to FX_SLOT 3, as the orbs: linked after the command row, so they draw first, behind the row, the score
bar, the name and every other HUD item. Disc `BAG2_build/tests/combat-rebalance-aj` (BAG1 compatibility passed):
FORCED steal, letters seen behind the command icons and the score bar (`runtime/aj/zoom.png`); packet peak 14,948.

## Streaks past 8, and SHOW STEALER! under CLASSIC (2026-11-27)

User: "why does freeze stay on screen until you mess up?"; "ensure that show stealer appears even if combat is set to
vanilla. as well, why do streaks go higher? what commands appear on higher streaks than 8?"; then "Start a fresh
chain, but how is it possible for a level up to occur in the middle of a combo?"

- Cause (traced, `runtime/streak_trace.py`, and the 2026-11-25 hang record): retail command routes are at most 8
  commands per level (levels 0/1: 6, 2..4: 8, computed from g_CmdByLevel 8004ED8C and the pair table 8009EC98) and
  end in a rest bar (command 0) that resets the streak. A REBALANCE level-up (Tier_Update every judged bar on the
  groove points; the groove-draw prize) sets CE_LevelUp, and since 2026-11-25 Command_SelectNext then offers the new
  level's first command at once: no rest bar, the streak carried on (two routes, streak 11+). Every new value past 8
  spawned another pop-up word (FREEZE, the 2026-11-25 clamp) and the specials' Actor_StartEffect(streak + 0x0F)
  asked for ids from 0x18. Defences, attacks and rests restart at 1 on the next success (last result not a normal
  move), so the level-up path was the only bridge.
- Fix (command_select.c): a level-up restart sets the streak to 0, a fresh chain as every retail route. The pop-up and
  effect clamps were tried first and dropped (the HUD unit's slots overflowed, 43,040 bytes; not needed once streaks
  stay <= 8). Pool 58,820 / 58,924. Test `CommandSelectDifferential.test_level_up_starts_a_fresh_chain` (the
  differential compares with retail, which has no CE_LevelUp: the random states keep it 0).
- SHOW STEALER! under CLASSIC (meter_hud.c Meter_DrawEffects): stealer() runs before the REBALANCE-only `active()`
  return (the steal is the retail turn logic); not in Practice.
- Disc `BAG2_build/tests/combat-rebalance-ak` (BAG1 compatibility passed; Phase4Groove 16 OK, CommandSelect 3 OK).
  `runtime/ak/levelup.log` (FORCED CE_LevelUp + level 1 at streak 3): route start 5 offered with streak 0, chain rebuilt
  from 1. `runtime/ak/classic_steal_*` (rule byte 800527FF = 1, FORCED steal): SHOW STEALER! holds and its letters
  fly off under the retail HUD. A full CPU 100 song on disc aj peaked at streak 7 (no mid-route level-up).

## Ported stages: the song's tail before Fever / the result (2026-11-27)

User: "First groove stages hang for too long when waiting for a fever time". Cause (research + runtime): the result flow
(MatchEnd_WaitIdleAndBranch) waits for the stage song to stop; retail stops its songs 3.7..11.4 s after the chart's
last beat, while the ported songs' duration entries are the whole recordings (docs/PORTING_BAG1.md s6), 13..23 s on
Capoeira, Heat, Hiro, Strike and Kitty-N (1G). Fix (Game Flow Extension, meter_hud.c Meter_SongTail, called once per
displayed frame from Gfx_Frame; the pool's HUD unit could not take it: 43,124 bytes needed): on a ported stage
(g_StagePreDraw[0] == 801DB6B8, the ports' shared draw wrapper; the stage byte reads 0 there) outside Practice, a song
still playing 4 s after flow step 4 fades out over a second (Xa_RequestFade(0x3C); Xa_Update calls Xa_StopNow at the
fade's end). Native stages keep their timing. g_StagePreDraw added to game_flow_extension.EXT_GLOBALS.
Disc `BAG2_build/tests/combat-rebalance-am` (BAG1 compatibility passed), `runtime/fever_wait_probe.py`:
Capoeira (1G) (stage 24, JP track 182) song stop 6.1 s after the chart (17.6 s on disc ak), flow on at 9.8 s (21.7);
Heat's native stage (0): stop 4.9 s, no fade. The probe's score write did not reach Fever (VERSUS, address unverified):
the Fever entry is the same flow step, not observed.
