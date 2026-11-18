# Combat rebalance: compiled Game Flow space (Phase 0, step 7)

Measured 2026-11-17 from `BAG2_build/generated/timing_display/timing.linked` (the linked slots of
`tools/timing_display.py`, after the D6 import). Compiler: PSn00bSDK GCC 12.3, `-Oz`, the HUD unit
unchanged, `match_judge.c` with `-fno-ipa-ra`.

## Result

| | Bytes |
| --- | --- |
| Pool capacity before (26 HUD slots + intro room) | 16,164 |
| Used before (receipt) | 16,016 |
| **Free before** | **148** |
| D6 room added (`8009AD44..8009C5FB`; stub `8009AD30..8009AD43`) | 6,328 |
| `match_judge.c` compiled (`Match_JudgeBar` 5,864 + `big_move_voice` 128) | 5,992 |
| Pool capacity now | 22,492 |
| Used now | 22,008 |
| **Free now** | **484** |
| Phase 0 target (plan section 14) | 5,000 |

The native D6 block is 6,348 bytes; the compiled C is 5,992 (stub included, 6,012): a 5.3% saving.
The plan expected D6 in C to free most of the 5,000 bytes. It does not: the native PsyQ code is
already about as dense as GCC 12 `-Oz` makes this block. Flag experiments: `-Oz` 5,992,
`-fno-inline-functions-called-once` 6,000, `-fno-inline` 6,064, `-O2` 6,804. The compiled block is
spill-heavy (136 `lw`, 79 `sw`, 130 `li` of 1,468 instructions).

## Per slot

| Address | Slot | Size | Used | Free |
| --- | --- | --- | --- | --- |
| 800946D8 | Hud_ScoreColorForScore | 1132 | 1132 | 0 |
| 80094B44 | Hud_DrawScore | 1216 | 1216 | 0 |
| 800958F4 | Hud_DrawButtonPopup | 1692 | 1692 | 0 |
| 80097DA0 | Hud_DrawCommandFrame | 1076 | 1076 | 0 |
| 800981D4 | Hud_DrawCommandRow | 1084 | 1084 | 0 |
| 80098610 | Hud_AddResetDrawMode | 152 | 152 | 0 |
| 80095520 | PolyGT4_DrawGradientRect | 484 | 484 | 0 |
| 80095704 | PolyGT4_DrawGradientRectMirrored | 496 | 496 | 0 |
| 80095004 | Hud_DrawAttackStockP1 | 492 | 492 | 0 |
| 800951F0 | Hud_DrawAttackStockP2 | 484 | 464 | 20 |
| 80093FA4 | Hud_DrawScorePanelP1 | 344 | 344 | 0 |
| 800940FC | Hud_DrawScorePanelP2 | 336 | 336 | 0 |
| 8009424C | Hud_UpdateScorePanelColors | 1164 | 1164 | 0 |
| 800953D4 | Hud_AnimateAttackStock | 332 | 332 | 0 |
| 80092FB8 | Result_DrawLose1P | 552 | 444 | 108 |
| 800931E0 | Result_DrawWin1P | 548 | 548 | 0 |
| 80093404 | Result_DrawP1Wins | 540 | 540 | 0 |
| 80093620 | Result_DrawP2Wins | 544 | 544 | 0 |
| 80093840 | Result_DrawDraw | 276 | 276 | 0 |
| 80092A10 | Hud_DrawReady | 280 | 280 | 0 |
| 80092B28 | Hud_DrawGo | 284 | 280 | 4 |
| 80092C44 | Hud_DrawStageNumber | 324 | 324 | 0 |
| 80092E78 | Continue_DrawGameOver | 320 | 320 | 0 |
| 80092818 | Hud_DrawJitterWord | 504 | 500 | 4 |
| 800919F8 | PolyFT4_DrawScaledCenteredY85 | 520 | 516 | 4 |
| 80095F90 | RetryMenu_Draw | 860 | 860 | 0 |
| 8009CCFC | (intro banner room) | 128 | 120 | 8 |
| 8009AD44 | (D6 room) | 6328 | 5992 | 336 |
| | **Total** | **22,492** | **22,008** | **484** |

The HUD unit is packed into its old slots exactly as before (two-stage packing in
`compile_code`), so every HUD byte is unchanged; only the D6 range differs from the receipt.

## What this means for Phases 1 and 2

The plan's estimate for Phases 1 to 3 is 3,700 to 4,900 bytes of code and data. 484 bytes do not
hold Phase 1 (700 to 900). Plan section 13 lists the next routines to rebuild (LampMeter_Update
2,940 bytes, LampMeter_UpdateMatchFinale 2,288, the HudPopup group about 5,000, then Match_UpdateFrame
D2 and F to J). At the 5% to 10% saving measured here, rebuilding all of them yields about 0.5 to
1 KB, not 4.5 KB. Reaching the target needs a different source of space; see the handoff for the
options.
