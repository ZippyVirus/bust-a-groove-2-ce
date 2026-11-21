# Match_UpdateFrame D6: the bar judgement as compiled C

| | |
| --- | --- |
| Component | Game Flow overlay (BUST2.BIN entry 4), `Match_UpdateFrame` section D6, `8009AD30..8009C5FB` |
| Lifetime | every frame of a match (1P, VS, Practice, attract demo); does work once per bar |
| Source of truth | [`match_judge.c`](match_judge.c) (`Match_JudgeBar`), since 2026-11-17 on `claude/combat-rebalance-20261117` |
| Importer | `tools/timing_display.py` (same guarded Game Flow C pool as the timing HUD); `--offline` writes this checkout's export only |
| Retail comparison | `tools/test_match_judge_decomp.py`: native D6 bytes against the compiled C in unicorn, 20,000 randomized states, all RAM and the ordered callee list; 7 mutation checks; a second class repeats it on two built, relinked images |
| Kind | ORIGINAL LOGIC, RECONSTRUCTED, plus the CE CPU LEVEL adaptations that were already in the native bytes |

## How it is entered

Since 2026-11-18 the whole of `Match_UpdateFrame` is compiled C (below): `match_frame.c` calls
`Match_JudgeBar(human0, human1)` after D5. From 2026-11-17 to 2026-11-18 it was entered from the native routine
through `8009AD30: move a0,s2 / jal Match_JudgeBar / move a1,s3 / j 8009C69C / lui v1,0x8006` (the
differential test still enters it that way, from an off-image trampoline);
`s2`/`s3` were D5's human flags. Liveness of the native function
(`notes/combat_rebalance_20261117/tools/liveness.py`) shows that section E reads nothing the block wrote except
`v1 = 0x80060000`, which the stub sets exactly as the native exit did. No branch, jump or data word in Game Flow
points into `8009AD44..8009C5FB`, so that range is plain room in the compiled pool.

## What it replaced

- The native block (6,348 bytes) with 25 CE words: the CPU LEVEL flag save and CPU-judgement test
  (`tools/options_menus/cpu_level.py`, retired there), four `cpu_level` reads, and the `CE_TimingNext` call
  (formerly a `CALLS` hook in `timing_display.py`, now a direct call from the C).
- `timing_display.D6_ADOPTED_SHA256` pins those pre-import bytes; any other edit inside D6 stops the import.

## The rest of Match_UpdateFrame, and three setup routines (2026-11-18)

| File | Routines |
| --- | --- |
| `match_frame.c` | Match_UpdateFrame 8009A058 (body `Match_Frame`): pause, phase steps (its switch table 8008F7D4 is room now), one-shot flags, beat engine D0..D5, command bars, Ready/GO, song end, Fever, animation flush |
| `match_setup.c` | Match_ResetState 80099748 (`Match_Reset`), Chart_Load 8009999C (`Chart_Read`), Cpu_AdvanceCommandInput 80099DC0 (`Cpu_StepInput`; its switch table 8008F7BC is room now) |
| `match_load.c` | VsMatch_LoadScene 80099B5C, Practice_LoadScene 8009D824 and OnePlayer_Load 800962F4 (the 1P scene, with its rival pick and the CE route / mirror / Frida-Hamm helpers it carried) as one body (`VsMatch_Load`, `Practice_Load`, `OnePlayer_Load` entries) |

Both keep the CE edits that were in the native bytes: the DEBUG CPU LEVEL human flags (D5) and per-side
level (match reset, CPU miss chance), the timing-feedback calls `CE_TimingRead` / `CE_TimingCpu` /
`CE_TimingScale`, `CE_IntroHud` (song title) and `Combat_ResetThenSelect` (meter reset). They were hooks or
mapped instruction blocks (`timing_display.CALLS`, `tools/options_menus/cpu_level.py GAME_FLOW`), now retired
there; `timing_display.ABSORBED` records the bytes each range held, and the importer accepts the first
import only over exactly those. Game Flow callees are called at their native entries (`_N` names in
`timing_display.BINDINGS`). One documented difference: Cpu_AdvanceCommandInput compared, for a command
longer than 7 buttons, with an uninitialised register; no command is that long, and the C does not advance
there.

Tests (`tools/test_match_judge_decomp.py`): `MatchFrameDifferential` runs the native routine (retail with the
CE words it carried) and the C from 8009A058 to their return on randomized match state, with 11 mutation
checks (plus focused scenarios for the READY threshold and a turn steal merging at 16 beats);
`MatchSetupDifferential` and `ChartLoadDifferential` do the same for the setup routines (10 mutations).

## Still binary around it

`Dancer_StartVibration`, `TimingGauge_*`, `FeverTime_Begin` (BAG1 Fever port gate), `Match_Prepare`,
`GameFlow_FinishMatch`, `VsMatch_LoadScene`, `Practice_LoadScene`, `Practice_Init`, `Hud_DrawNameLabel`,
`Campaign_RecordClearUnlocks` and `GameFlow_Init` (save block), the main-executable pad judge
(readable and differential-tested, not source-built) and every character overlay.

## Other routines rebuilt here for space (2026-11-18)

All original logic, reconstructed, no CE edits in their ranges, each entered at its native entry through
a `j body` veneer, and each differential-tested in `tools/test_match_judge_decomp.py` (prelink with mutation
checks, and relinked against the candidate):

| File | Routines |
| --- | --- |
| `match_bss.h` | NEW CE: one base pointer for the match globals (uniform relink shift) |
| `command_select.c` | Command_SelectNext 80099280 |
| `lamp_meter.c` | LampMeter_Update 8008FA3C, LampMeter_UpdateMatchFinale 800905B8, LampMeter_Init 8008F864; NEW CE: the REBALANCE groove bar (owned lamps, weighted draw, `Groove_Knock`) |
| `practice_screens.c` | Practice_DrawHud 8009DB04, PracticeResult_DrawAndInput 8009DDE0 |
| `hud_popup.c` | HudPopup_JitterGlyph 80091C00 |
| `hud_popups.c` | the judgement-word pop-ups and letter fly-out (HudPopup_ResetSide .. _DrawSpinningGlyph), Hud_ResetMatchState 80093954, Hud_DrawMatchOverlay 80093AD4, Hud_DrawBothSides |
| `match_flow.c` | GameFlow_Update 80096E04, Match_Update, MatchEnd_DecideWinner 800988CC, MatchEnd_WaitIdleAndBranch 80098F04, FeverTime_Update 80099190 (FeverTime_Begin stays native for the BAG1 Fever port), Practice_Update 8009E5D0, PracticeResult_Update, LoopSfx_UpdateFade 80097834 |
| `retry_menu.c`, `retry_menu.h` | Pad_ReadPressedCheckConnected, Pause_CheckOpen 8009747C, Pause_UpdateMenu 8009752C; NEW CE helpers Menu_Choose / Menu_Confirm shared with PracticeResult_DrawAndInput |

Routines without a listed address in the table above have no outside caller and no veneer.

Second batch in `match_flow.c` (2026-11-18): Match_StopAudio 80096A58, LoopSfx_StartPair 800976E4,
LoopSfx_FadeSwell/FadeUp/FadeDown 80097778/800977B4/800977F4, Sfx_PlayQueuedOnBeat 80097AAC, Hiro_PlayVoice 80097B14,
Score_UpdateTier 800986A8 (body Tier_Update; NEW CE groove level under Rebalance, Phase 3), Match_StartMusic 80098740, the three beat waits 80098834..800988CB,
VsMatch_Update 8009D65C, VsMatch_Init 8009D7B8; without entries: VsMatch_Exit, the three PracticeResult helpers,
Practice_ExitToMenu, Continue_DrawCountdown. PolyFT4_DrawRotScaledCentered (80090EA8) is folded into
`lamp_meter.c`'s lamp(), its only caller. Campaign_RecordClearUnlocks and GameFlow_Init stay native (they touch
the save block, which the CE relink moves).

## NEW CE: combat rebalance (Phase 1, 2026-11-18)

| File | What |
| --- | --- |
| `combat.h`, `combat.c` | the attack meter (plan 5): reset, spend, award with comeback and solo factor; Classic rules keep vanilla stock |
| `combat_tuning.h` | generated by `tools/combat/gen_tuning.py` from `tools/combat/combat_tuning.json` |
| `meter_hud.c` | the meter display (plan 5.7): displayed level, liquid fill, orbs, shake, finisher flash at two circles, blue flame aura; also the native stock circles moved from the HUD unit (Hud_DrawAttackStockP1/P2, Hud_AnimateAttackStock), packet-identical to retail under Classic |
| `hud_popups.c` | Hud_ResetMatchState starts the stock display at the meter's start and resets the meter display |
| `match_judge.c` | D6d pays a launch through Combat_Spend; D6e calls Combat_OnAward |

Phase 2 (2026-11-18, `combat.c`, `match_judge.c`, `match_frame.c`, `match_setup.c`, `hud_popups.c`, `meter_hud.c`):
light/heavy launches, the defence matrix with the blue Block guard, knockdown turns and the 0x7C stagger, pose
guard, the four prototype profiles with Siphon / Curse / Gravity, CPU policy, the JAMMER hint hidden at a downed
opponent and a status diamond. Rules: `decomp/game_flow/BATTLE.md` section 11. Classic keeps the vanilla code.

Rule switch: exe byte 800527FF (800527FE until 2026-11-20) (0 REBALANCE, 1 CLASSIC), RAM-only, set by Options > DEBUG > COMBAT RULES
(`tools/options_menus/cpu_level.c`). Match_ResetState's call 80099958 becomes Combat_ResetThenSelect.

## Space

Pool free space 148 -> 7,000 bytes before Phase 1; 2,660 after it; 4,628 after the rest of Match_UpdateFrame
and the setup routines (2026-11-18). See `notes/combat_rebalance_20261117/SPACE.md`.
