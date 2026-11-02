# Options > TWEAKS > WIDESCREEN, 2026-11-01

Worktree `.claude/worktrees/widescreen`, branch `feature/widescreen`, from d17fb0e.
Not committed, not imported into canonical Studio, not merged, not published. Test image only.

## What the player gets

TWEAKS row 3, **WIDESCREEN OFF/ON**, with the same popup as the Soundtrack rows. The setting is saved
with SAVE DATA as bit 7 of expanded-save +0x91. With ON, and the TV or emulator stretching the
console's 4:3 picture to 16:9 (DuckStation: Display > Aspect Ratio 16:9, widescreen hack OFF):

- **Gameplay (any frame that runs the 3D camera)**: the view is anamorphic 16:9. The camera x scale is
  1.2 instead of 1.6, and billboards are x4.8 instead of x6.4. The whole HUD (the game's 4-entry top
  OT) is squeezed by 3/4 about x = 256, so it keeps its 4:3 shape in the centre. Sprites are rebuilt as
  textured quads from the frame's packet buffer.
- **Everything else (title, Options, select, VS, route/loading)**: true 4:3 pillarbox, like Mario
  Party 8. The 512-dot picture is shown in 640-dot mode over 1920 of 2560 scanline cycles, VRAM x
  16..495, through the game's DISPENV (screen.x 79, screen.w 192). This also covers screens blitted
  straight into VRAM, which an OT pass could not reach.

It is all ordinary PS1 GPU/GTE behaviour, so it works on hardware with a 16:9 TV set to stretch.
That has not been tried on hardware.

## Design and evidence

- Research captures (OT walks at Game_Main's DrawOTagEnv): every HUD primitive is in the top table;
  3D and stage backdrops are in the main OT. Tools: `ot_capture.py`, `ot_walk.py`.
- Camera builder 80017A50 (now Camera_BuildView) scales row 0 / t.x by 0x199A. A live poke of 0x1333
  gave correct widescreen 3D (`proto_comet_16x9.png`). A live DISPENV poke gave an exact pillarbox
  (`proto_title_pillarbox_16x9.png`).
- Space: no free resident code. Uses vacated character-table slots (`vacated_slots.py`, after
  native_tables/save_block/remap/added_stages). The C version needed about 1.3 KB, so the installed
  code is hand-scheduled MIPS (`tools/widescreen/resident.S`, 30+32+264+272+284 bytes). The C model is
  `tools/widescreen/reference.c`.
- Install at final link (`tools/widescreen.py install`, from `tools/relayout.py`), like Controller
  Remap. The exe edits and their guards are listed in `decomp/widescreen/README.md`.
  `install_diff.py`: relinking the current candidate's prelink changes exactly the widescreen regions
  (830 exe bytes); BUST2.BIN is identical.
- Options row: `tools/options_menus/widescreen_menu.c` at CE Options Menus 800A7500, chained ahead of
  DEBUG CPU LEVEL. Plan: `python tools/widescreen.py menu`. The plan was written OFFLINE into this
  worktree's `patches/ghidra/edits.json` (`--offline`); canonical Studio is untouched.
  **Integration: run `python tools/widescreen.py menu --apply` under the Studio lock, then export.**
- Decompiled retail logic: `decomp/main_executable/readable/frame_display.c`, and 10 routines + 8
  globals in `decomp/main_executable/annotations.json` (Camera_BuildView, PrimBuffer_Reset,
  PutDispEnv/DrawOTagEnv/PutDrawEnv, the five Sprite3D billboard variants, g_CameraView, g_DispEnv,
  ...). Ghidra renames are left to the integration annotation pass (no canonical Studio writes).
- Gate: `tools/test_ported_stage_guards.py` CPU LEVEL chain test now follows the WIDESCREEN wrapper.
  The built allocation must equal `decomp/widescreen/menu_import.json`, whose predecessors must be the
  CPU LEVEL entries; the invariant that CPU LEVEL is reached is unchanged.
- Unit tests: `tools/test_widescreen.py`, 8 passed. It runs the installed MIPS in the port tests'
  interpreter: sprite->quad, tiles, polygons, buffer-half limits, libgpu terminator, constants,
  pillarbox env, one-frame display lag.

## Test image and runtime

- `BAG2_build/tests/widescreen/image/BAG2CE_USA.cue`, built with `BAG2CE_MAIN=<worktree>
  python tools/ce_build.py build --experiment community --out ...`. Port gate passed (Frida, Hamm, Gas-O).
- Private DuckStation: `BAG2_build/tests/widescreen/runtime`, MCP 2352, 16:9, widescreen hack off,
  private copy of the CE card. Driver: `ds.py`, `sample.py`. 2346 was used only for read-only research
  and RAM-poke prototypes on the candidate, and was cold-booted back to the candidate afterwards (its
  shutdown wrote DuckStation's automatic resume state). The persistent card is unchanged:
  EF9334A2...BAC9.
- **Test base**: d17fb0e's timing-HUD receipt does not match its own source. The main checkout's
  uncommitted (self-consistent) timing files and edits.json were mirrored here for the test build
  (`TEST_BASE_MIRRORED.txt`). Restore them to HEAD and re-run `menu --offline` before committing.
  Untracked inputs copied from the main checkout: tools/assets (22 files), mkpsxiso/dumpsxiso,
  BAG2_build/generated; junctions to extracted, roms, BAG2_decoded and tools/toolchains.

Cold-boot checks on the test image (`shots/`):

- OFF: logos and select stretched (retail behaviour).
- TWEAKS: row and popup work; ON is applied immediately and the save byte reads 0x83.
- ON: pillarboxed menus, title, select, command box, stage picker and route/loading.
- 16:9 gameplay with a 4:3 HUD on Capoeira's (campaign), Bi-O's (debug), Shorty's (debug) and Heat's
  (campaign, demo) stages. Covered judgement text, Ready, You Lose, combos and close camera cuts.
- DEBUG CPU LEVEL still works (chained).

## Continued and integrated, 2026-11-01 (second client)

The first client stopped at its session limit with the fade fix built but unverified. The feature is now merged, imported into
canonical Studio and in the combined candidate. Results and evidence: `notes/integration_widescreen_20261101/HANDOFF.md`.
The "test base" section above no longer applies: the mirrored timing files were not committed.

Checked since the first client stopped, on the candidate: menu row, ending TV-off effect, Practice, 2P VS, Gas-O VS, command bar,
Bi-O's panorama, frame time on Comet's stage, and SAVE DATA in both directions.

## Known limitations

- **FMV** (intro movie, possibly endings) stays stretched: the movie player uses its own 24-bit
  display mode, and no dot clock gives an exact 4:3 window for it.
- An old version-1/2 save loses bit 7 if Controller Remap saves before any rival-pool save, because
  `remapping.c` rewrites +0x91 = 2. Version-3 saves (the CE card) keep it. Not re-tested.
- No hardware test. GPU time was not measured.
