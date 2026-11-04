# Four-beat command-row guidance

The implementation lives in `decomp/timing_display/timing_display.c` and uses the existing guarded timing HUD importer. `Hud_DrawCommandRow` supplies its side index to the shared frame renderer. Normal (command mode 0) and Easy (2) enable guidance; Mix (1) takes the unchanged frame path. This choice is independent of the human/CPU route and of the separate timing-accuracy display mode.

## Timing and rendering

`g_XaClock`, `g_BarBeat` and the actual song-specific `g_BeatTimes` table own phase. Progress is visible only during a beat's flash (user decision 2026-11-01, replacing first a constant-speed fill and then a stepped fill that stayed lit). For eight native clock ticks after each of beats 1, 2 and 3 the lit width is `56 * count(clock >= beat[bar+k], k = 0..2)`: one, two, then all three thirds of the green section. Outside those windows the whole row is drawn exactly like the native dark row. Beat 4, the centre used by the native final-input evaluator, belongs to the red box and lights no green. Before commands start, the native frame is retained. No independently incremented animation state is added.

The six green texture pieces retain their UVs, silhouette, position and semi-transparent mode. Filled pixels switch from native CLUT row 67, the normal green `(0,0x40,0)`, to native row 66, the game's own flash green `(0x50,0xD8,0)`. Those rows share silhouette indices, so no texture or palette is added. Lit pixels use the flash modulation below; all other pixels keep the original row and 127. Each step lands on a piece boundary (56 pixels is two pieces), so no sprite splits and packet size matches the native row. There is no separate bar.

Correction, 2026-11-01: the first version only raised modulation on row 67 (127 to 160/192). After the 50% blend that adds about 8 units of green on screen, so the fill was nearly invisible and the bar did not read as filling. Geometry and timing were right; the colour was not.

For eight native clock ticks after each of beats 1, 2 and 3, read from `g_BeatTimes` rather than a beat counter, modulation is a constant 0xF8. There is no fade: the row shows only two shades, full flash or the native dark row (user decision 2026-11-01). Zero beats looks exactly like between beats: guided rows also drop the native whole-row lead flash before the first beat. Mix keeps it. All filled pieces share one brightness; there are no section or individual-command flashes. Icons retain the native coordinates, ordering and completion dimming.

The red seventh piece keeps its original palette flash, including its native four-tick advance, and in guidance modes that flash is held through the bounce. Previously it ended one tick after the bounce began. At the actual beat-4 centre it uses the native scaled textured-quad helper for eight ticks (about 134 ms at NTSC): scales 4608,5120,4864,4352,4096,3968,4032,4096 in 12-bit fixed point. Peak scale is 1.25, below the 1.5 of the native JUST glow. The centre remains fixed. If that side already has an active JUST popup, guidance leaves the native reward in control. No judgment, RNG, input window, score, palette, texture, or sound is changed.

The 188x3 strip under the row is not part of this feature. It is the separate timing display (`TIMING_DISPLAY.md`), controlled by `CE_TimingMode`; retail draws it only in Practice.

## Allocation

The source still occupies complete existing HUD function ranges in Game Flow. The rolling-score native body actually ends at 80095003, as shown by its raw decompile and instructions; the old allocator stopped 256 bytes early at 80094F03. The remaining tail is now included with guarded baseline checks. The existing score-panel gradient constructors at 80095520..800958F3 also share a compact, packet-equivalent writer, preserving both original entry points and untouched padding. This adds no overlay size, heap, BSS reservation, or model memory. All eight original native entries retain trampolines. Compiler placement has hard bounds.

## Verification

`python -m unittest discover -s tools -p test_timing_display.py -v` executes compiled MIPS. In addition to the existing feedback and JUST regressions, tests cover every clock tick at three song tempos/offsets, both sides, human/CPU state, complete/missed commands, fill width, shared flash brightness, stationary icons, unchanged gameplay records, Mix packets versus retail, and clock-driven bounce without successful input. Two hundred score-panel fixtures compare exact native packets, including nonzero prior contents/padding and all blend modes.

Actual disc hashes, cold-boot modes, screenshots and remaining limitations belong in `notes/four_beat_guidance_20261030/HANDOFF.md` and, for the corrected fill, `notes/command_bar_fill_20261101/HANDOFF.md`; compile/MIPS results alone are not runtime acceptance.


## Action-binding pulse correction, 2026-11-04

R1 and L1 use the same `guidance_scale` curve and native centered scaled-quad
renderer as the fourth command box. This replaces the earlier vertical bob.
Only the binding expands; the action word stays at unit scale. Availability,
color, response windows, stock and fade rules remain unchanged. See
[the scoped handoff](../notes/gameplay_fixes_20261103/BINDING_SCALE_HANDOFF.md)
for candidate identity, native geometry captures and validation limits.
