# Global timing feedback

Implemented 2026-10-29; JUST rendering and native final-input filtering corrected
2026-10-30. Editable source:
`decomp/timing_display/timing_display.c`. Build/import tool:
`tools/timing_display.py`. The primary editing workspace remains
`BAG2_ghidra/BAG2CE_Studio.gpr`; its existing Game Flow program owns the bytes.

Command-row rhythm guidance is documented in `COMMAND_BAR_GUIDANCE.md`. It uses
this same compiled HUD source, independently of the accuracy-display modes below.

## Display settings

`CE_TimingMode` is the centralized configuration byte: 0 OFF, 1 PARTIAL,
2 FULL. Its disc default is **1**. `CE_PracticeTimingMode` defaults to **2**,
using the same revamped feedback with its native moving pink cursor. Global OFF also disables Practice;
otherwise Practice uses its separate override. No Options row or save-format
change was added. The Options and Game Flow overlays have separate lifetimes;
a saved menu setting would require resident/save storage and guarded menu changes.
The centralized configuration is used here. Setting the Practice override to 1
hides its pink cursor while retaining the revamped feedback. These named bytes are available in Studio; exact current addresses
are in `decomp/timing_display/annotations.json` and `imported.json`.

PARTIAL retains the retail 188x3 base, native green region and HUD placement.
It omits the moving cursor. FULL uses this exact same renderer, coloured
markers, target flash and JUST animation, adding the original moving pink cursor. There is no additional audio.

## Verified native timing path

These are Studio/prelink addresses. Runtime globals below 8008F6C0 move through
`relayout.linked`; Game Flow code addresses and its own state do not move.

- `Chart_Load` (8009999C) builds the beat table, initializes the native good and
  perfect windows, calls `TimingGauge_BuildTimes` (80097C40), and scales the
  seven gauge points using `TimingGauge_ScaleToPixels(182)` (80097C98).
- `Match_UpdateFrame` (8009A058) advances the shared XA music clock, rebuilds
  gauge times at each bar, and runs both ordinary and Practice input handling.
  Practice's gauge is a rendering restriction, not a separate timing engine.
- `TimingGauge_TimeToX` (80097D08) performs the original piecewise interpolation
  between the seven native time/pixel points. It is **not replaced**.
  The green region is native points 1 through 5, the broader good window.
  Points 2 and 4 describe the narrower perfect window. Chart initialization
  sets good=5 and perfect=1, but feedback does not assume these constants.
- `PadJudge_ReadBar` (80011C3C) reads the 148-sample pad-history ring. The CE
  observer calls it first, then reads the newest final-input sample from that
  same ring, including skipped-render samples. It uses the original per-mode
  **final-input masks at 8004EDAC**, including attack/dodge where that native mode
  supports them. The broader 8004EDB4 masks also admit directional command-entry
  steps. Those steps must not create timing markers or cancel JUST in Normal/Mix.
  The original gauge timestamp is updated only by 8004EDAC; Directions mode can
  legitimately include arrows in its final-input mask. Input phase is the native
  XA sample time minus native bar start. Boundary samples use the previous
  start in the actual beat table, rather than approximating a bar duration.
- `PadJudge_FinishBar` (80011F00) and the native match evaluator finalize the
  result at beat four plus the native good window. The CE next-command wrapper
  reads `MatchSide.result_kind` and `.perfect` and `SideAnim.input_time` before
  `Command_SelectNext` (80099280) clears the latter. It does not evaluate
  timing, commands, scoring, combos, attacks or dodges itself.

The six guarded call changes are the two ordinary human pad reads
(8009AC6C/8009ACA4), the two native CPU input calls (8009AC88/8009ACC0),
the post-judgement next-command call (8009C5EC), and the
chart's scale call (80099B20), which also resets cosmetic state. All native
input/evaluator/scoring functions remain in place. CPU overrides retain the
existing native human/CPU routing. The CPU wrapper calls the original
`Cpu_AdvanceCommandInput` without changing either argument or its RNG calls;
it only records which feedback record follows that route.

CPU results display on the same native command rows. The CPU has no pad press
timestamp: the native evaluator writes `SideAnim.input_time=0` and chooses
`SideAnim.timing_offset` plus its result/perfect flags. Its feedback therefore
plots the native gauge's fourth-beat centre plus that signed error through the
unchanged native pixel lookup. Zero is not treated as an actual early press.
The marker appears when the native judgment exists, coloured yellow or rainbow
from that judgment. A CPU failure without a final input creates no fabricated
red press. CPU command-entry steps do not create a moving timing cursor.

Attract-mode demonstrations (native game type 0, main state 11) use the same
match update and CPU routes for both dancers, so the displays are enabled there
with the normal global mode. A cold-boot/title-idle test observed yellow and
rainbow JUST results on both sides, checked against native timing errors, and
verified the loaded timing bytes against the candidate. The demo regression
also checks both CPU records together with OFF, PARTIAL and FULL packet output.
Evidence: `notes/timing_display_20261030/demonstrations/HANDOFF.md`.

An immediate red marker reports a native final-input press. Directional command
entry in Normal/Mix does not create a marker. A successful native result
then supplies yellow or rainbow, at the original input position. This upgrade
waits for the game's final judgement. Claiming a final JUST result immediately
at the press would require prediction. A yellow marker can legitimately be
slightly early or late relative to the perfect point. No marker snaps to centre.

The native lookup can return positions beyond the short base bar for very late
presses. PARTIAL preserves those positions; the PS1 screen naturally clips an
extreme P2 marker beyond its right edge. The pink cursor retains the retail <197 clipping.

## Rendering and state

Each player has one recent-input marker and one accepted-result marker in a
20-byte record, including ages and event metadata. The total is 40 state bytes
plus two configuration bytes, all inside initialized, mapped HUD routine space.
No heap, new BSS, new archive entry, texture, palette mutation or model-buffer
allocation is used. A new final input replaces the recent-input slot immediately and
cancels the preceding award, bounce, sparks and target flash. The next input
cannot inherit that animation. Command-entry steps leave the previous result
at its fixed position and allow its short fade to finish; they do not move the
line or extinguish the rainbow. Accepted results retrigger their own bounded slot.
There is no particle queue.

The complete timing display uses the native back ordering-table slot **3**,
with the base, target, input markers and particles emitted after their command
panel. The prepended list plays in reverse emission order, so timing draws behind
that panel and the original button popups in slots 1/2. The top table has only
four entries; no extra slot is addressed. The native panel's own blending
can occlude/tint an effect behind it; the effect's source RGB does not darken.
Opaque tiles use the original colour byte FF; the base retains its native blend.

Six opaque Gouraud quads interpolate a fixed bright red/yellow/green/cyan/blue/
magenta palette (full channels 255, light channels 127). Their RGB endpoints
remain identical at every age. JUST disappearance uses geometry/coverage contraction.
Ordinary red/yellow markers instead hold their complete 2x3 rectangle at the
original input position. They retain full RGB through age 8, then fade brightness
over ages 9..23 and disappear at age 24 (about 400 ms total). Their RGB channel
level is 255 during the hold, then `16*(24-age)`. Red uses `(level,0,0)` and
yellow `(level,level,0)`. Height and position never contract or move. This is
an opaque RGB fade, not GPU alpha blending. Rainbow and particle RGB remain fixed.

JUST lasts up to **48 native clock ticks**, approximately 0.8 seconds. A damped
native-sine height pulse settles over the first 24 ticks, followed by a gradual
height contraction. The timing marker's X stays at the original input position.
The six gradient strips partition that total height, including zero-height strips
near the end; no additional heap, sprites or texture assets are needed.

Six rounded particles start at the fourth command box's centre (row x+183, y+8:
213/468, 121), the point the box's native bounce scales about. Until 2026-11-05
they used `ButtonPopup_X[side]` (214/470), 1-2 px right of the box. They are
emitted after the 188x3 base, so slot-3 playback draws them behind the base,
markers and command panel. The same native JUST judgment starts both effects. The timing line keeps its own
actual input position; the particles do not originate from that line. They spiral out to **32 native X pixels**
over 32 ticks using cubic smoothstep. Rotation advances 1/64 turn per tick;
vertical travel is halved for the game's non-square native pixels. They keep
rotating at the final radius while their visible area contracts. Particle i ends
at tick 36+2*i, so the six lifetimes are staggered from roughly 600 to 767 ms.
A rounded 6x5 dot (26 pixels; first 4x3, then a doubled 8x6) contracts to 4x4,
then 2x2, then disappears.
The combined burst loses coverage in small steps while every remaining pixel
keeps its palette colour. This is a geometric fade, not arbitrary per-pixel alpha.
The native low-resolution raster necessarily quantizes these size changes.

The target retains its short white/gold-to-green flash. Ages follow the elapsed
native XA clock, including skipped render frames; there is no extra clock or
particle integration state. Both visible modes share the same feedback state.
OFF bypasses cosmetic input/history work. Actual equations and full lifetime
captures are in `notes/timing_display_20261030/smooth_coverage/HANDOFF.md`.

Peak PARTIAL feedback uses at most 464 bytes of native primitive packets per visible
player, including a concurrent red input, rainbow marker, six rounded particles, target
and base. FULL adds one 16-byte pink cursor tile when visible. No particles
accumulate across events. Original hardware performance
has not been measured.

## Code allocation and verification

The compiler reuses complete existing HUD instruction ranges:

| Retail routine(s) | Existing range |
| --- | --- |
| Score colour interpolation | 800946D8..80094B43 |
| Rolling score drawing | 80094B44..80095003 |
| Button popup | 800958F4..80095F8F |
| Command frame and original gauge | 80097DA0..800981D3 |
| Command row | 800981D4..8009860F |
| Native draw-mode reset | 80098610..800986A7 |
| Score-panel gradient constructors | 80095520..800958F3 |
| Result banners (Lose1P, Win1P, P1Wins, P2Wins, Draw) | 80092FB8..80093953 |

The repetitive colour, digit, icon and packet blocks are compact C loops. Eight
native entries retain eight-byte trampolines. The five result banners (added
2026-11-05) are one 9-record table and the shared sprite writer; each native
entry is a direct `j banner; li a0,first|count<<4`, packet-identical to retail
(`test_result_banners_match_retail_packets`). With the later stock/panel slots
the total is 12,944 bytes; the 2026-11-05 code/data plus veneers use 11,156. The original gauge's sole caller
is the replaced command row, so its C implementation may move within these
ranges. Whole compiler sections are packed with hard size checks. The total
range is 7,332 bytes, including eight trampolines; current code/data uses 7,188
bytes plus those 64 trampoline bytes. The added reset routine is verified
packet-for-packet against retail. The overlay size is unchanged.

The importer checks current bytes against the preserved native baseline on
first adoption, or the previous import receipt thereafter. Independent Studio
edits conflict rather than being overwritten. Source/config/header provenance
is checked by `ce_build.py`, and the existing port gate still runs. Globals use
individual linker symbols so the normal CE RAM relinker can relocate them.
No baseline was regenerated and no existing program was reimported.

To edit and rebuild, with Studio open:

```powershell
python tools/timing_display.py --apply
# Run BAG2CE_ExportEdits in Studio, then:
python tools/ce_build.py build --experiment community
```

The importer also writes the annotation map. Apply that map using the existing
`BAG2CE_ApplyAnnotations.java` script in Studio mode, then save Game Flow.
Its C implementation names use `CE_C_`; original caller entries remain native.
`BAG2CE_TimingDataLabels.java` refreshes only this feature's compiler-owned data
labels after section packing, without writing game bytes.

`python -m unittest discover -s tools -p test_timing_display.py -v` executes
retail and compiled MIPS using Unicorn. Install `unicorn` in the test Python if
needed. Tests compare actual native GPU packets, state and score-display values
for hundreds of valid fixtures, including the original button envelope. The
shared-renderer test verifies FULL is PARTIAL feedback plus the native pink
cursor. Other tests cover both player records, boundary timestamps,
raw attack/dodge masks, precedence, interruption, cleanup and mode switches.
Gradient tests check the actual Gouraud packet vertices, continuous colour
endpoints, fixed X and ordering within the back HUD slot behind the command panel for both players throughout
the lifetime. Particle tests check six rounded dot pairs, centre emission,
rotation, smoothstep radius, constant colour, shrinking coverage, staggered expiry
and bounded packet counts across ages.
A new-press regression checks that only a stationary red 2x3
marker and the normal target remain after interrupting JUST.
The ordinary-marker tests cover both sides at every age through expiry, checking
fixed 2x3 geometry, the brightness ramp and elapsed-clock cleanup. An accepted
rainbow reference additionally checks exact packet hashes and state in 36 cases.
These tests do not emulate the whole game or prove original PS1 performance.

Actual candidate tests, hashes and limitations are recorded in
`notes/timing_display_20261029/HANDOFF.md` and the 2026-10-30 correction in
`notes/timing_display_20261030/HANDOFF.md`. The final-input mask correction and
continuous command-entry regression are in
`notes/timing_display_20261030/report_followup/HANDOFF.md`. The brighter six-hue
gradient and six-dot spiral burst are recorded in
`notes/timing_display_20261030/spiral_burst/HANDOFF.md`; the slower fixed-colour
revision and layer change are in `notes/timing_display_20261030/smooth_coverage/HANDOFF.md`. The native-button
emitter revision is in `notes/timing_display_20261030/button_origin/HANDOFF.md`.
The ordinary red/yellow hold-and-fade correction is in
`notes/timing_display_20261030/red_yellow_fade/HANDOFF.md`.
There are deliberately no afterimages,
streak effects or additional HUD text.
