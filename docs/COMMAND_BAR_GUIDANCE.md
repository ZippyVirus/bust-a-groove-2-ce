# Four-beat command-row guidance

The implementation lives in `decomp/timing_display/timing_display.c` and uses the existing guarded timing HUD importer. `Hud_DrawCommandRow` supplies its side index to the shared frame renderer. Normal (command mode 0) and Easy (2) enable guidance; Mix (1) takes the unchanged frame path. This choice is independent of the human/CPU route and of the separate timing-accuracy display mode.

## Timing and rendering

`g_XaClock`, `g_BarBeat` and the actual song-specific `g_BeatTimes` table own phase. The fill is `clamp((clock - beat[bar]) * 168 / (beat[bar+3] - beat[bar]), 0, 168)`. Beat 4 is the third interval after beat 1, exactly the centre used by the native final-input evaluator. The fill holds through the remainder of beat 4 and resets when the native bar advances. Before commands start, the native frame is retained. No independently incremented animation state is added.

The six green texture pieces retain their UVs, CLUT, silhouette and position. Filled pixels use neutral modulation 160, or 192 for the first five native clock ticks of beats 1/2/3. Unfilled pixels use the original 127. Only the texture piece crossing the moving edge splits into two disjoint sprites, adding at most 28 packet bytes per visible row. All filled pieces share the same brightness; there are no section or individual-command flashes. Icons retain the native coordinates, ordering and completion dimming.

The red seventh piece keeps its original palette flash, including its native four-tick advance. At the actual beat-4 centre it uses the native scaled textured-quad helper for eight ticks (about 134 ms at NTSC): scales 4352,4608,4512,4288,4096,4000,4064,4096 in 12-bit fixed point. Peak scale is 1.125. The centre remains fixed. If that side already has an active JUST popup, guidance leaves the native reward in control. No judgment, RNG, input window, score, palette, texture, or sound is changed.

## Allocation

The source still occupies complete existing HUD function ranges in Game Flow. The rolling-score native body actually ends at 80095003, as shown by its raw decompile and instructions; the old allocator stopped 256 bytes early at 80094F03. The remaining tail is now included with guarded baseline checks. The existing score-panel gradient constructors at 80095520..800958F3 also share a compact, packet-equivalent writer, preserving both original entry points and untouched padding. This adds no overlay size, heap, BSS reservation, or model memory. All eight original native entries retain trampolines. Compiler placement has hard bounds.

## Verification

`python -m unittest discover -s tools -p test_timing_display.py -v` executes compiled MIPS. In addition to the existing feedback and JUST regressions, tests cover every clock tick at three song tempos/offsets, both sides, human/CPU state, complete/missed commands, fill width, shared flash brightness, stationary icons, unchanged gameplay records, Mix packets versus retail, and clock-driven bounce without successful input. Two hundred score-panel fixtures compare exact native packets, including nonzero prior contents/padding and all blend modes.

Actual disc hashes, cold-boot modes, screenshots and remaining limitations belong in `notes/four_beat_guidance_20261030/HANDOFF.md`; compile/MIPS results alone are not runtime acceptance.
