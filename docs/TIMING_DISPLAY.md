# Global timing feedback

Implemented 2026-10-29. Editable source:
`decomp/timing_display/timing_display.c`. Build/import tool:
`tools/timing_display.py`. The primary editing workspace remains
`BAG2_ghidra/BAG2CE_Studio.gpr`; its existing Game Flow program owns the bytes.

## Display settings

`CE_TimingMode` is the centralized configuration byte: 0 OFF, 1 PARTIAL,
2 FULL. Its disc default is **1**. `CE_PracticeTimingMode` defaults to **2**,
preserving Practice's original visualization. Global OFF also disables Practice;
otherwise Practice uses its separate override. No Options row or save-format
change was added. Setting the Practice override to 1 enables the new feedback
there too. These named bytes are available in Studio; exact current addresses
are in `decomp/timing_display/annotations.json` and `imported.json`.

PARTIAL retains the retail 188x3 base, native green region and HUD placement.
It omits the moving cursor. FULL retains the original cursor, cached white
input marker, native flash and original bar. There is no additional audio.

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
  observer calls it first, then reads the newest relevant sample from that
  same ring, including skipped-render samples. It uses the original per-mode
  masks at 8004EDB4, including the attack/dodge bits. Input phase is the native
  XA sample time minus native bar start. Boundary samples use the previous
  start in the actual beat table, rather than approximating a bar duration.
- `PadJudge_FinishBar` (80011F00) and the native match evaluator finalize the
  result at beat four plus the native good window. The CE next-command wrapper
  reads `MatchSide.result_kind` and `.perfect` and `SideAnim.input_time` before
  `Command_SelectNext` (80099280) clears the latter. It does not evaluate
  timing, commands, scoring, combos, attacks or dodges itself.

The four guarded call changes are the two ordinary human pad reads
(8009AC6C/8009ACA4), the post-judgement next-command call (8009C5EC), and the
chart's scale call (80099B20), which also resets cosmetic state. All native
input/evaluator/scoring functions remain in place. CPU overrides retain the
existing native human/CPU routing.

An immediate red marker reports a relevant press. A successful native result
then supplies yellow or rainbow, at the original input position. This upgrade
waits for the game's final judgement. Claiming a final JUST result immediately
at the press would require prediction. A yellow marker can legitimately be
slightly early or late relative to the perfect point. No marker snaps to centre.

The native lookup can return positions beyond the short base bar for very late
presses. PARTIAL preserves those positions; the PS1 screen naturally clips an
extreme P2 marker beyond its right edge. FULL retains the retail <197 clipping.

## Rendering and state

Each player has one recent-input marker and one accepted-result marker in a
20-byte record, including ages and event metadata. The total is 40 state bytes
plus two configuration bytes, all inside initialized, mapped HUD routine space.
No heap, new BSS, new archive entry, texture, palette mutation or model-buffer
allocation is used. A new input replaces the recent-input slot immediately.
Accepted results retrigger their own bounded slot. There is no particle queue.

The source uses the native `Tile_AddRect` and ordering-table slot 3. Markers and
the target are opaque, matching the original fourth colour byte FF; the base
retains its original blend mode. Emission order preserves base, target, marker
layering. Rainbow bands alternate primary and complementary colours using
untextured rectangles. Three tiny sparks are computed from the marker's age
and disappear without allocation. The vertical stretch uses the native sine
table, following the original button-popup envelope. X never bounces.

The target uses a six-tick white/gold-to-green colour ramp. Sparks exist only
at ages 2..9. All markers disappear at age 15. Ages follow elapsed native XA
clock ticks, so pause and skipped render frames do not create an extra clock.
For this NTSC game, 15 ticks is about 250 ms; ordinary scene updates commonly
consume two ticks. Rapid presses cannot extend an older spark effect. FULL
and OFF do not queue unseen coloured awards for a later mode switch.

Peak feedback uses at most 152 bytes of native tile/mode packets per visible
player, including a concurrent red input, rainbow marker, three sparks, target
and base. No particles accumulate across events. Original hardware performance
has not been measured.

## Code allocation and verification

The compiler reuses complete existing HUD instruction ranges:

| Retail routine(s) | Existing range |
| --- | --- |
| Score colour interpolation | 800946D8..80094B43 |
| Rolling score drawing | 80094B44..80094F03 |
| Button popup | 800958F4..80095F8F |
| Command frame and original gauge | 80097DA0..800981D3 |
| Command row | 800981D4..8009860F |

The repetitive colour, digit, icon and packet blocks are compact C loops. Five
native entries retain eight-byte trampolines. The original gauge's sole caller
is the replaced command row, so its C implementation may move within these
ranges. Whole compiler sections are packed with hard size checks. The total
range is 5,944 bytes, including five trampolines; current code/data uses 5,784
bytes plus those 40 trampoline bytes. The overlay size is unchanged.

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

`python -m unittest discover -s tools -p test_timing_display.py -v` executes
retail and compiled MIPS using Unicorn. Install `unicorn` in the test Python if
needed. Tests compare actual native GPU packets, state and score-display values
for hundreds of valid fixtures, including the original button envelope and
Practice FULL. Other tests cover both player records, boundary timestamps,
raw attack/dodge masks, precedence, interruption, cleanup and mode switches.
These tests do not emulate the whole game or prove original PS1 performance.

Actual candidate tests, hashes and limitations are recorded in
`notes/timing_display_20261029/HANDOFF.md`. There are deliberately no afterimages,
streak effects or additional HUD text.
