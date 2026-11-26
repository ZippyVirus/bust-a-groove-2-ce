# Vanilla routines under 4af4d1cc, 083fc95b, 410cb3d7 and the uncommitted hide/sound diff (2026-11-26)

Read-only inventory (subagent report, checked against the census in `census.json`). Abbreviations: MJD =
`tools/test_match_judge_decomp.py`, TTD = `tools/test_timing_display.py`, GF = Game Flow (base 0x8008F6C0).

Key test fact: the MJD differentials run with COMBAT RULES = CLASSIC (RULES 0x800527FF = 1, MJD lines 427, 618, 766,
875), so they prove the retail path and never exercise the CE (REBALANCE) branches.

## MISSING vanilla C (by importance)

1. Character-overlay Setup routines (`CharOverlay_Setup[side][id]`, table 800549FC) for every character with an effect
   module, and the paths that call them: Actor_LoadModelPackage 80030A4C, Match_ReplayReset 80031E70. The effect-module
   register stub (`tools/combat/fx_modules.py` stub(), 13 hand-assembled words + a word patch of Setup) is a binary patch.
2. Actor_RequestClip 80027B10 two-part clip timing (the 3-turn knockdown `bars = t + 1` relies on it); only
   `main_executable/readable/animation_request_excerpt.c` (documentation).
3. Stage Play ending event handlers (the slot-4 handler the Pander-ending pool alias hit).
4. StagePanel_DrawPreview 80093610, StageCursor_Input 8009105C (select): readable only (`select_stage.c`), not compiled
   or tested; `stage_cover` / `stage_label` (versus_players.c gap function) rely on them.
5. Boot font-palette upload (g_FontSheets), SharedArchive_LoadEntry8 8003227C, TimTable_DecompressUpload 800302CC:
   VRAM/CLUT assumptions (KOREAN_SPANS, gain-digit CLUT row, SHOW STEALER! CLUT 624,511) rest on them.
6. Sfx_Play 8002D230, Font_DrawText 8001F970: readable, not compiled/tested.

## Covered by compiled C + differential (retail path only)

Command_SelectNext 80099280 (command_select.c), Score_UpdateTier 800986A8 and VsMatch_Update 8009D65C (match_flow.c),
Match_UpdateFrame (match_frame.c), LampMeter_UpdateMatchFinale 800905B8 (lamp_meter.c), D6 / Match_JudgeBar
(match_judge.c), HudPopup_* (hud_popups.c: but `HudPopupsDifferential.test_equal_on_random_states` FAILS, the native
Studio image predates the CE HUD edits), HudPopup_JitterGlyph 80091C00 (hud_popup.c), HudPopup_DrawMissText 800916F8,
PolyFT4_DrawScaledCenteredY85 800919F8, result banners / Hud_DrawJitterWord (timing_display.c:246-279, 1054; TTD
test_result_banners_match_retail_packets), Hud_DrawScore 80094B44, Hud_DrawAttackStockP1/P2 (meter_hud.c; TTD).

## CE changes not on top of vanilla C

- fx_modules.py stub(): hand asm + Setup word patch (binary).
- match_flow.c VsMatch_Update: inline-asm lui/ori address of exe 800527FC; CE path untested.
- Match_UpdateFrame section C: the retail 8-bar latch moved into NEW CE Groove_Latch (timing_display.c) for pool space.
- meter_hud.c stealer(): re-implements PolyFT4_DrawScaledCenteredY85 and HudPopup_JitterGlyph ranges instead of sharing
  them; tools/show_stealer.py BANNERS duplicates timing_display.c banners[].
- versus_players.c stage_cover: gap function writes select sprite data instead of building on StagePanel_DrawPreview C.
- Combat_Resolve replaces the retail D6c hit path under REBALANCE (by design; retail reachable under CLASSIC).

## Verification gaps

PIERCED, the CE_PopupHide hide path (uncommitted), the VERSUS CPU Fever skip: no tests. Compiler-flag changes in 4af4d1cc
re-ran only CommandSelect, LampMeter and MatchFrame differentials (not MatchJudge, RetryMenu, SceneLoad).
