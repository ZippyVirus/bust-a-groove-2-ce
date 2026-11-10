# Groove bar / lottery on ported stages, and Hiro's smoke and select icon (2026-11-09)

Worktree `.claude/worktrees/compassionate-archimedes-e8a071`, branch `claude/project-thread-akjlqt`, uncommitted, on top of the Hiro JP restore.
Test image `BAG2_build/tests/port-fixes-20261109`, BIN SHA256 `41e043b374f687d269737698f595a8ec90531448dd26219116f0464c5a27dad8`, port gate 390 tests OK.

## Groove bar / lottery

**Cause (Confirmed).** Every native stage overlay's update callback (slot 80052F10) contains `if (g_HypeVoiceTick) { g_StageBonusFlag = 1; g_BonusStageRequest = 1; }`
(for example Heat 801DC8E0, Bi-O 801E1248, Kelly 801DC3FC). The ports installed an empty callback, so the lamp matched, the voice played, and the bonus never started.
Without it the sentinel 8005FBC5 stays positive: no eight doubled measures, and no campaign route override.

**Fix.** `tools/stage_bonus_bridge.py`: the same native sequence at 801E1780, in the zero padding every ported stage leaves before its BAG1 body at 801E17B0.
Pinky, Gas-O, Heat (BAG1), Strike (BAG1) and Kelly (BAG1) install it from their generators. Frida and Hamm are Studio components, so theirs are Studio edits
(`studio_edits.json`: both stages, plus Main Executable 800188B4 and 800396E0, their slot-table words). Burger Dog uses Hamm's stage.
The hype-level half of the native callback (FC90 -> FC93) is left out on purpose: it only drives stage transformations.

**Gate.** `tools/test_stage_bonus_bridge.py` (new): slot values, bytes, behaviour under emulation with the tick on and off, and the relinked addresses.
The Gas-O, Heat (BAG1) and Strike (BAG1) tests used to require update == post-draw == an empty stub. They now require the update slot to be this callback; post-draw must still be the stub.

**Runtime.** `runtime/bonus_rt.py`, cold boots, VS, real pad input. The lamp finale is set up as in the balance research (the HUD's own state is written once; the HUD publishes the match and the stage must do the rest).
Nothing writes the sentinel, counters, request or scores. Result files: `runtime/<case>_results.json`.

| Case | Stage loaded (BAG1 body equals its row) | Sentinel negative | Latched | Counters |
|---|---|---|---|---|
| Comet (native control) | n/a | beat 33 | beat 33 | 8, ran down |
| Heat (BAG1) | yes | 13 | 13 | 8, ran down |
| Strike (BAG1) | yes | 13 | 13 | 8, ran down |
| Kelly (BAG1) | yes | 13 | 13 | 8, ran down |
| Frida | yes | 13 | 13 | 8, ran down |
| Hamm | yes | 13 | 13 | 8, ran down |
| Pinky | yes | 13 | 13 | 8, ran down |
| Gas-O | yes | 13 | 13 | 8, ran down |

Not tested: a lamp match reached by actual play on a ported stage; the doubled points themselves on a ported stage (players were idle, scores stayed 0; the doubling is shared engine code, confirmed on Comet by the balance research);
a campaign route change caused by the override; Burger Dog's route to Hamm's stage (same package and slot table as Hamm); real hardware.

## Build pitfall

A checkout under `.claude/worktrees` makes `tools/pinky_env.py` put the **primary checkout's** tools first, so `build_pinky.py` silently used the old `pinky_stage.py`. The new gate test caught it.
Build such a worktree with `BAG2CE_MAIN=<the worktree>`.

## Also fixed

`tools/apply_ending_studio_edits.py` had a literal line break inside a string (line 118) and could not run; it is now `'\n'`.

## Hiro on this image

Passed: VS as P1 on eight stages, as P2 on Comet, One Player against the first rival (`notes/hiro_jp_restore/runtime/one_player_results.json`).

Not tested: **Hiro's second costume**. The two `hiro_c2` cases poked the packed byte at stage select, but the game wrote it back to the main costume (`second costume stayed packed` failed), so those runs were the main costume and their other passes say nothing about costume 2.
His second costume cannot currently be selected in CE (no registered variant). Its two overlays are covered only by the static gate test. Also not tested: the smoke on real hardware, Hiro's ending.

Studio: the three renames planned for 801CCA3C/801CCE30/801CD440 were not applied, because `Hiro - Costume 1 - P1` has no functions defined at those addresses. `decomp/hiro/hiro_smoke.c` holds the reconstruction.

## State

Canonical Studio holds the Frida, Hamm and Main edits and is saved. This worktree's `patches/ghidra/edits.json` is the matching export; the primary checkout's copy does not have them yet.
Not in `BAG2_build/candidate`: the shared emulator on 2346 had it mounted, so the image was not replaced. To promote, stop emulation there, then run from this worktree:
`BAG2CE_MAIN=<this worktree> python tools/ce_build.py build --experiment community`. The BIN should equal the hash above.
