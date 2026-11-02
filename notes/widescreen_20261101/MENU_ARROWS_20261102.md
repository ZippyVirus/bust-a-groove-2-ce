# Tweaks value, remap arrows and stage-select arrows, 2026-11-02

**Merged into the combined source 2026-11-02** with the Heat (BAG1) port and the widescreen follow-up.
Canonical Studio import: `notes/heat1_port/studio_arrows_import.py` (export after every step: Plan()
reads edits.json, so the recipe below without exports would make widescreen.py skip DEBUG CPU LEVEL).
`stage_arrows.py` now guards RANDOM slot 17. Combined evidence: `notes/heat1_port/PORTING_LOG.md`.

User requests, on top of the integrated `gaso-port` (0f0f783), branch `feature/widescreen`.

1. **TWEAKS > WIDESCREEN shows no value on the row.** As with VIBRATION, OFF/ON appears only
   inside the open popup (`tools/options_menus/widescreen_menu.c`, CE_WidescreenDispatch).
2. **Controller Remap: the yellow P1/P2 arrows appear only while the PLAYER row is selected**
   (`tools/options_menus/remapping.c`, CE_RemapDispatch).
3. **Stage select arrows: no artifacts.** Root cause in StagePanel_DrawName (Character Select
   80093AD0). The arrow quad's w/h come from s8, which the compiler shares with the RANDOM ring
   slot. The Pinky/Gas-O ring edits made that 16 (RANDOM_SITES 80093AE0), so the arrows were drawn
   16x16 and sampled the orange/grey bar and dot next to them in the UI sheet. Fix
   (`tools/stage_arrows.py`, five guarded instruction edits): fold the sin-table base into its two
   loads and use the freed slot for `addiu s8,zero,12`. The mirrored right arrow sampled u+12..u+1
   (missing its tip column and showing a 1-pixel stripe, which retail had too but with a
   transparent texel), so it now gets u-1, in the slot of a redundant sign extension. Readable C
   updated in `decomp/character_select/readable/character_select/select_stage.c`.

## Studio

Applied OFFLINE to this worktree's `patches/ghidra/edits.json` (canonical Studio untouched):
`python tools/stage_arrows.py --offline`. Controller Remap was recompiled with its own guarded
`make()` and its receipt recorded. As the CPU LEVEL notes warn, that re-points the Options entries
to remap and resets TWEAKS to 3 rows, so `cpu_level.make()` and `widescreen.py menu` were re-run.
Verified chain: 800A0000/10 -> WIDESCREEN -> CPU LEVEL -> Remap -> CE submenus; Tweaks last row 3.
`notes/widescreen_20261101/edits_diff.py all` shows byte changes only in the Character Select
arrow sites (80093BAC, 80093C1C/1D, 80093C80..86, 80093CAC/AD), CE Options Pages 8009E5C8/CC
(label words rewritten to the same values), the remap allocation and the WIDESCREEN allocation.

**Integration (Studio lock):** `python tools/controller_remapping.py --apply`, export,
`record_import`; then `python tools/options_menus/cpu_level.py --apply`,
`python tools/widescreen.py menu --apply`, `python tools/stage_arrows.py --apply`, export.

## Tests

- Build `ce_build.py build --experiment community --out BAG2_build/tests/widescreen/image`: port
  gate passed (Frida, Hamm, Gas-O).
- `run_tests.py test_widescreen test_ported_presentation test_ported_stage_guards
  test_options_menus test_controller_remapping`: 52 pass. 1 error:
  test_vblank_bridge_preserves_temporaries reads a hard-coded `BAG2_build/candidate` that this
  worktree lacks (the resident bridge it covers is unchanged).
- Cold boots on private DuckStation 2352 (16:9, private card, nothing saved):
  TWEAKS row without value; popup OFF/ON; ON confirmed (flag 0x83), row still without value.
  Controller Remap arrows on PLAYER only, plain "P1" on other rows. Stage picker: both arrows
  12x11, mirror images, no stray pixels, in both frame buffers (VRAM dump pixel maps);
  RANDOM and GAS-O slots correct; a Gas-O stage match started from the picker.
