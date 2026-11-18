# Combat rebalance: compiled Game Flow space

Measured from `BAG2_build/generated/timing_display/timing.linked` (the linked slots of
`tools/timing_display.py`). Compiler: PSn00bSDK GCC 12.3 `-Oz`; the HUD unit (`timing_display.c`) is
unchanged; rebuilt units add `-fno-ipa-ra -fschedule-insns -fno-aggressive-loop-optimizations
-fno-strict-aliasing -fno-jump-tables` (`REBUILT`).

## Result (2026-11-18)

| Step | Pool capacity | Used | Free |
| --- | --- | --- | --- |
| Before (HUD pool only) | 16,164 | 16,016 | 148 |
| Phase 0: D6 as C (commit b9f83a6) | 22,492 | 22,008 | 484 |
| Base-pointer globals + Command_SelectNext (4298a14) | 23,716 | 22,148 | 1,568 |
| + LampMeter pair, Practice screens, letter jitter, two dead switch tables (109954d) | 31,708 | 27,636 | 4,072 |
| + LampMeter_Init | **32,180** | **28,020** | **4,160** |
| Plan: Phases 1 to 3 need | | | 3,700 to 4,900 |
| Plan: Phase 0 target | | | 5,000 |

## Per rebuilt routine

| Native routine | Native bytes | C bytes (+8 veneer if an entry) | Saved |
| --- | --- | --- | --- |
| Match_UpdateFrame D6 (`8009AD30`) | 6,348 | 5,300 + 20 stub | 1,028 |
| Command_SelectNext (`80099280`) | 1,224 | 752 + 8 | 464 |
| LampMeter_Update + LampMeter_UpdateMatchFinale (`8008FA3C`, `800905B8`) | 5,228 | 3,816 + 16 | 1,396 |
| Practice_DrawHud + PracticeResult_DrawAndInput (`8009DB04`, `8009DDE0`) | 1,812 | 1,220 + 16 | 576 |
| HudPopup_JitterGlyph (`80091C00`) | 824 | 484 + 8 | 332 |
| LampMeter_Init (`8008F864`) | 472 | 376 + 8 | 88 |
| Switch tables of the lamp and jitter code (`8008F6C4`, `8008F744`) | 128 | 0 | 128 |
| **Total** | **16,036** | | **4,012** |

What worked: (1) one base pointer for the match globals, which the relink moves by one uniform
shift (`decomp/game_flow/match_judge/match_bss.h`); (2) helpers for repeated many-argument calls
(the lamp sprite, labels and numbers, the letter jitter): the largest savings; PolyFT4_DrawRotScaledCentered
was measured and skipped (multiply-heavy, under 100 bytes to gain); (3) `-fschedule-insns`
fills more delay slots. What did not: compiler flags on the HUD unit, removing its per-function
`optimize` pins, the base pointer in the HUD unit (all within 12 bytes).

## Remaining candidates (no CE edits, no references into the body, no switch tables)

GameFlow_Update 1,208, HudPopup_UpdateGlyphs 1,164, HudPopup_DrawSpinningGlyph 756, Practice_Update 732,
PolyFT4_DrawRotScaledCentered 640, PracticeResult_Update 632, LoopSfx_UpdateFade 632, Match_Update 552,
Hud_DrawNameLabel 540, Hud_DrawMatchOverlay 460: about 7.3 KB of native code; at
10% to 25% roughly 0.8 to 1.9 KB. The rest of Match_UpdateFrame (7,280 bytes outside D6; CE hooks at
D5, four timing calls and the intro block) estimates at 0.3 to 1.1 KB.

There is no free RAM outside the overlay during a match (canary fill, notes/native_ids/RELAYOUT.md)
and no executable cave left (hamm_studio.CAVES all used).
