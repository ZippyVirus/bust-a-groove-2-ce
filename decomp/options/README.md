# Options, DEBUG and TWEAKS code

2026-11-18: the DEBUG page is paged and owned by `tools/options_menus/debug_page.c` (PAGE row, STAGE
SELECT, ENDING VIEWER, P1/P2 CPU LEVEL; page 2 UNLOCK ALL, STAGE SKIP). It supersedes `cpu_level.c`; the
packed controller keeps only the two DEBUG launches and the STAGE SKIP box's choice/close. Receipt
`debug_page_import.json`; details in `notes/OPTIONS_TWEAKS_IMPLEMENTATION.md` (last section).

2026-10-27: Soundtrack US/JP and Rivals OFF/ON popups now call the existing
`Options_PopupAnimateOpen` through `CE_MenuPopupHook` in CE Options Menus.
They use Vibration's armed phase, 8x2 growth steps and 42x10 target; choices
appear after growth, with popup input blocked during opening. Soundtrack's
four rows, values, cursor and popup move up 28 pixels, retaining logical row
IDs and setting bits. Reviewed source: `tools/options_menus/menus.c`; guarded
import/evidence: `notes/options_popup_20261027/`. The historical baseline
differences below no longer describe these popup types in the candidate.
The pre-panel call at Title/Options 80092864 now targets the extension;
the old resident popup hook at 8002EE84 is preserved but bypassed.
Normal packed text callers target `CE_MenuText`; the adjacent shade-aware
CHARACTER POOL text entry remains intact.

2026-10-23: the live candidate now has dedicated Tweaks, Soundtrack, Debug and
Rivals drawing, supplied TIM headings, distinct submenu IDs and native panel
flash entry/back transitions. The new mapped program is **CE Options Menus**.
See `docs/GHIDRA_WORKFLOW.md` and `notes/options_logos_20261023/HANDOFF.md`.
The original generator/reconstruction differences described below are historical
baseline behavior, not the complete current Studio implementation. The packed
controller and its CHARACTER POOL changes remain in use for settings and launches.

Start with `readable/options_animation.c`. Its four functions are real C build
inputs now. Run **Build Edited C.cmd** with Studio open, then cold-boot the
candidate. The normal guards preserve independent edits and reject code that
exceeds its original slot. Current total: 26 enabled C functions, including
these four Options functions. No animation redesign was applied in this pass.

## Where to make changes

| File | What it explains | Build status |
|---|---|---|
| `readable/options_animation.c` | Retail popup growth and panel transition flash | Four whole functions imported into Title and Options |
| `readable/options.h` | Named runtime fields and their exact addresses | Build input |
| `readable/options_input.c` | Wrapping, held-button repeat, popup movement, starting the cursor pulse | Compiled for diagnostics, not imported |
| `readable/options_draw.c` | Cursor pulse/entrance, sprite allocation and layering, popup frame pieces | Compiled for diagnostics, not imported |
| `readable/ce_pages.c` | Added DEBUG/TWEAKS navigation, soundtrack/rivals popups, launch routing and draw hooks | Compiled for diagnostics, not imported |
| `raw/studio/` | All 85 Title and Options functions, raw C and instruction listings | Evidence, never build source |

There are 13 named public readable reconstructions, plus private helpers. The
other overlay functions, including sound and memory-card screens, currently
have raw decompiler coverage. This is not a complete hand-cleaned overlay.

## Useful controls in the enabled C

`Options_PopupAnimateOpen` draws the current dimensions and then advances toward
`g_OptionsPopupTargetW/H` using `g_OptionsPopupStepW/H`. Initial positions, sizes
and steps come from the caller. Its armed phase first zeros the dimensions.
This routine currently serves native popups, including VIBRATION. The added
US/JP and OFF/ON boxes do not use it yet.

`Options_TransitionUpdate` draws a 393x154 panel at (42,49), using the existing
blend-rectangle renderer. Its brightness rises from 180 to 255 in steps of five
and then falls. This is a panel flash. `Options_TransitionStart` enables it;
`Options_TransitionAtPeak` permits a transition at unsigned brightness >=252
while still rising. These routines are used by DEBUG > STAGE SELECT too.
Speed and completion threshold are coupled: changing only the increment can
skip that narrow window. Keep behavior changes small and test the exit route.

The original slots have fixed budgets: popup opening 244 bytes (232 used),
transition update 280 (280 used), start 32 (24 used), query 68 (60 used).
An overflow is a build error. Relocating a larger routine requires a reviewed
allocation; do not enlarge these ranges over neighboring functions.

## What the added menus do differently

Verified in the generator's instructions, with a readable rendering in
`ce_pages.c`:

- Added-page Up/Down changes `g_OptionsRow` directly. It does not set the
  cursor pulse mode/tick as native `Options_InputUp/Down` do.
- Added pages read new presses, with no native held-button repeat timer.
- The US/JP and OFF/ON frame appears at its full inner size 42x10. There is no
  opening-size interpolation in `CEOptions_PopupHook`.
- Native rows 0..2 are rendered during the native update. Added rows 3..4 and
  value text are drawn afterward. The popup frame hook runs earlier, following
  primitive reset, so relocating it changes ordering-table layering.
- Page changes replace labels/cursor immediately. There is no page-transition
  interpolation in this controller.

These differences are plausible contributors to rough animation. This pass did
not establish which visual defect each difference causes. The native update
can also modify shared state after the controller runs: a recorded return from
TWEAKS reached main row 0 although the saved main cursor byte was 3. The isolated
controller reconstruction must not be mistaken for the entire frame's behavior.

## Remaining work before editing every menu effect in C

`ce_pages.c` is a readable reconstruction of the existing Python-generated MIPS
payload. Editing it does not change that payload yet. The generator remains
`tools/build_debug_menu.py`; its positions include ROW_Y, LABEL_X, VALUE_X and
the two popup text offsets.

The unpacked payload is now its own Studio program, **CE Additions/Options/CE
Options Pages** (8009DF00..8009E704, below the 8009E800 buffer). It has 8 named
functions (`CEOptions_Update`, `CEOptions_PopupHook`, `CEOptions_TransitionHook`,
`CEOptions_DrawItem`, `CEOptions_DrawText`, `CEOptions_PlayEffect`, and the
register helpers `CEOptions_CursorRowBit`/`CEOptions_RowBit`), named branch
labels and typed data (`CEOptions_State`, `CEOptions_PageRows`, `CEOptions_RowY`,
`CEOptions_Str_*`, ...). The loader in Title and Options is `CEOptions_Loader`.
Byte edits in this program are recompressed into the disc by the normal build
(see "Packed components" in `docs/GHIDRA_WORKFLOW.md`). Tested on 2026-10-22: a
one-byte edit (TWEAKS → TWEAKZ) was exported, repacked, cold-booted and appeared
on the Options screen. It was then restored. C-authored replacement of this
payload is the next step and is not done yet.

The next useful integrations are the cursor renderer/input and the added-page
controller. They will allow the same cursor pulse and popup growth to be used
on DEBUG/TWEAKS. The draw helpers also need explicit guarded bindings and budget
review before their reconstructions replace the retail routines.

## Evidence and reproduction

The raw snapshot was exported from the existing Studio program before the four
C replacements were imported. `annotations.json` records 18 named entries;
these names were applied and saved in Studio. No workspace was reimported and
no baseline was regenerated. To export a NEW snapshot, select Title and Options
and run `python decomp/tools/export_options.py`; this overwrites raw files, so
preserve any earlier evidence you need first.

`notes/c_source/options_runtime.json` records a candidate cold boot, exact
matching live bytes for all four Options code regions, ordinary o32 returns
and preserved registers for each function, VIBRATION growth to 42x10, a
SOUNDTRACK popup/cancel, and DEBUG > STAGE SELECT reaching game type 3. It also
records the transition peak and identical persistent-card hashes. No save
states or RAM writes were used. `options_tests.log` records 43 passing automated
tests. No hardware test, full visual equivalence claim, or publication.
