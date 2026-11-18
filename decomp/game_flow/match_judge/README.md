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

`8009AD30: move a0,s2 / jal Match_JudgeBar / move a1,s3 / j 8009C69C / lui v1,0x8006`

`s2`/`s3` are D5's human flags. Liveness of the native function
(`notes/combat_rebalance_20261117/tools/liveness.py`) shows that section E reads nothing the block wrote except
`v1 = 0x80060000`, which the stub sets exactly as the native exit did. No branch, jump or data word in Game Flow
points into `8009AD44..8009C5FB`, so that range is plain room in the compiled pool.

## What it replaced

- The native block (6,348 bytes) with 25 CE words: the CPU LEVEL flag save and CPU-judgement test
  (`tools/options_menus/cpu_level.py`, retired there), four `cpu_level` reads, and the `CE_TimingNext` call
  (formerly a `CALLS` hook in `timing_display.py`, now a direct call from the C).
- `timing_display.D6_ADOPTED_SHA256` pins those pre-import bytes; any other edit inside D6 stops the import.

## Still binary around it

The rest of `Match_UpdateFrame` (D0 to D5, E to J), `Cpu_AdvanceCommandInput`, `Score_UpdateTier`,
`Dancer_StartVibration`, the other pop-up routines, the main-executable pad judge
(readable and differential-tested, not source-built) and every character overlay.

## Other routines rebuilt here for space (2026-11-18)

All original logic, reconstructed, no CE edits in their ranges, each entered at its native entry through
a `j body` veneer, and each differential-tested in `tools/test_match_judge_decomp.py` (prelink with mutation
checks, and relinked against the candidate):

| File | Routines |
| --- | --- |
| `match_bss.h` | NEW CE: one base pointer for the match globals (uniform relink shift) |
| `command_select.c` | Command_SelectNext 80099280 |
| `lamp_meter.c` | LampMeter_Update 8008FA3C, LampMeter_UpdateMatchFinale 800905B8, LampMeter_Init 8008F864 |
| `practice_screens.c` | Practice_DrawHud 8009DB04, PracticeResult_DrawAndInput 8009DDE0 |
| `hud_popup.c` | HudPopup_JitterGlyph 80091C00 |
| `hud_popups.c` | the judgement-word pop-ups and letter fly-out (HudPopup_ResetSide .. _DrawSpinningGlyph), Hud_ResetMatchState 80093954, Hud_DrawMatchOverlay 80093AD4, Hud_DrawBothSides |
| `match_flow.c` | GameFlow_Update 80096E04, Match_Update, MatchEnd_DecideWinner 800988CC, MatchEnd_WaitIdleAndBranch 80098F04, FeverTime_Update 80099190 (FeverTime_Begin stays native for the BAG1 Fever port), Practice_Update 8009E5D0, PracticeResult_Update, LoopSfx_UpdateFade 80097834 |
| `retry_menu.c`, `retry_menu.h` | Pad_ReadPressedCheckConnected, Pause_CheckOpen 8009747C, Pause_UpdateMenu 8009752C; NEW CE helpers Menu_Choose / Menu_Confirm shared with PracticeResult_DrawAndInput |

Routines without a listed address in the table above have no outside caller and no veneer.

## Space

Pool free space 148 -> 7,000 bytes. See `notes/combat_rebalance_20261117/SPACE.md`.
