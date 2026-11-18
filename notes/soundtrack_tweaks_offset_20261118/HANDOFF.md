# TWEAKS > SOUNDTRACK native rows: Tweaks-byte offset fix (2026-11-18)

Branch `claude/soundtrack-tweaks-offset-20261118` (worktree `.claude/worktrees/nifty-moore-7a581b`), on 58b40b9
(candidate-20261110). Not merged, not pushed, live Studio not changed (edits written into this branch's
`patches/ghidra/edits.json` offline).

## Bug

Options > TWEAKS > SOUNDTRACK's native rows (COMET, SHORTY, KITTY-N, KELLY) stored their JP bits at expanded save
offset +0x37 instead of the Tweaks byte +0x47. Found by the DEBUG paging session
(`claude/debug-menu-unlock-skip-20261118`, `runtime/soundtrack_probe.py`): COMET -> JP left +0x37 = 0x08, +0x47 = 0x00.
Effect: the native JP choice never reached the XA swap (the US theme kept playing) and set a bit in cleared[24]
(Strike (1G)'s clear flag) instead. Present since the paged SOUNDTRACK C took over the native rows (2026-11-09,
Shorty (1G) port, a1f2a6d); before that the packed controller wrote absolute 8004F687, which the relink retargets.
The published release ce-2026-10-19-ghidra predates the paged writer and is not affected.

## Cause (Confirmed: source + relink code + runtime)

`tools/save_block.py` grows the save block 0x84 -> 0x94 (cleared[18] -> cleared[32]); fields from old +0x31 move
+0x10 (`remap()`), and g_Save moves to 800548CC.

| User | How it addresses the Tweaks byte | After relink |
|---|---|---|
| XA swap stub 8002ECF0 (`patches/soundtrack_select.patch`: `lui t0,0x8005; lbu t0,-0x979(t0)` = 8004F687) | absolute, traced lui pair | retargeted with `remap(0x37)` -> new g_Save + 0x47 |
| `decomp/options/readable/ce_pages.c` (packed controller, OPT_U8(0x8004F687)), `rivals_menu.c` TWEAK, `menus_base.c` page-5 check, `build_random_rivals.py`, `build_debug_menu.py`, `select_pool.c` bits 6-7 | absolute 8004F687 | + 0x47 (same remap) |
| `roster.c` Roster_StageLoad `g_Save[0x3B]` | `R.linked(0x8004F650)` base + expanded offset | +0x3B = cleared[28] (correct, CE port bits) |
| `soundtrack_ports.c` songs[] (paged SOUNDTRACK writer and reader of the box value) | base pointer word 800A37E0 (`save_block.py` retargets it to the new base, no field remap) + `SAVE_TWEAKS` | **0x37 = cleared[24]: wrong** |

So the only wrong user was the base-pointer writer that used an old-layout offset; port songs (+0x3B) were already
expanded-layout and correct. No other `+0x37` users through a relinked base pointer exist (grep of
`tools/options_menus`, `decomp`, `tools/*.py` for 0x37 / 8004F687 / SAVE_TWEAKS).

## Fix (NEW CE code)

- `tools/options_menus/soundtrack_ports.c`: `SAVE_TWEAKS = 0x47` (comment explains the two addressing forms).
- `tools/options_menus/soundtrack_rows.py`: `SAVE_TWEAKS = 0x47` (receipt rows and the test fixture use it).
- `tools/test_soundtrack_pages.py`: fixtures assert +0x47; new `test_native_offset_matches_the_relinked_readers`
  ties `SAVE_TWEAKS` to `save_block.remap(0x8004F687 - 0x8004F650)`; the native-store test also asserts +0x37 stays 0.
  16 tests OK.
- Re-import: `notes/soundtrack_tweaks_offset_20261118/import_offline.py` runs the guarded
  `soundtrack_pages.options_edits` plan (region = receipt allocation, chain predecessors from the receipt) and writes
  `patches/ghidra/edits.json` offline + `decomp/options/soundtrack_ports_import.json`. The only Studio delta is
  CE Options Menus songs[] data: four entries' offset byte 37 -> 47 (code bytes unchanged).
  Live Studio at integration: `python notes/soundtrack_tweaks_offset_20261118/import_offline.py --apply` (takes the
  ghidra lock, patch_bytes + save), then export.

## Existing cards with a stray bit in cleared[24]: leave them (no migration)

- Nothing reads cleared[24] today except `Campaign_RecordClearUnlocks` (Game Flow 800968CC), which only tests it for
  zero before writing 1. Dance View, the stage-skip loop, unlock counting and Title all loop over ids 0..17
  (`select_grid.c`, `hud_score_and_match_setup.c`, `flow_pause_sound_gauge.c`). A stray bit therefore has no visible
  effect now.
- The stray values are indistinguishable from a real clear: KITTY-N JP wrote 0x01, exactly what a Strike (1G) clear
  writes; the persistent completed card already holds cleared[24] = 0x01 with +0x47 bit 0 set (KITTY-N JP), so a
  "clear bits 0..3" migration could erase a genuine Strike (1G) clear. 0x02/0x04/0x08 alone would be detectable but
  not worth new exe code and a card-format rule for unpublished test cards.
- Only unpublished candidate builds since 2026-11-09 wrote it; the user's JP choice itself never took effect, so a
  player just re-selects JP once.
- Any future reader of cleared[18..31] (e.g. Dance View for ports) must treat the flag as boolean, as retail does.
- Consequence for the DEBUG UNLOCK ALL work: cleared[24] is NOT a CE settings byte (that reading came from this bug);
  only cleared[27] (pool entries) and cleared[28] (port song bits) are. UNLOCK ALL may set cleared[24] if it ever sets
  port clear flags.

## Runtime

Test image `python tools/ce_build.py build --experiment community --out BAG2_build/tests/soundtrack-offset-20261118`
(this worktree, `BAG2CE_MAIN` set, isolated BAG2_build: `generated` copied from the 58b40b9 worktree, `candidate` /
`ghidra` / `memorycards` junctions, `extracted` / `roms` / `tools/toolchains` junctions; CRLF copies of remapping.c,
remap_input.c, rivals_menu.c, remap_art.c for the receipts, restored before commit). BIN sha256
d37e057b3d830c37dff93914c19db46ac1f00904795bb56bb141cca38809f991, gate 863 tests OK (862 + the new offset test),
BAG1 compatibility checks passed for all 12 ports. Built exe: XA stub 8002ECF0/F4 = `lui t0,0x8005; lbu t0,0x4913(t0)`
= 80054913 = linked g_Save 800548CC + 0x47 (reader confirmed in the image).

Own DuckStation `C:/workspace/ds_soundtrack_offset_20261118` (MCP 2474, private card that started empty), driver
`runtime/st_rt.py`, results `runtime/{set,check,us}_results.json`, screenshots `runtime/shots/`. Cold boots, real pad
input, no save states, no RAM writes.

| Case | Result |
|---|---|
| `set`: SOUNDTRACK > COMET -> JP: +0x47 0x00 -> 0x08, +0x37 stays 0, cleared[] unchanged (`set_comet_jp.png`) | PASS |
| `set`: MEMORY CARD > SAVE DATA > YES: SAVE OK (`set_save_result.png`); card file records 0x2200/0x2300: +0x47 = 0x08, +0x37 = 0, version 1 | PASS |
| `check`: cold boot with that card: g_Save +0x47 = 0x08, +0x37 = 0 | PASS |
| `check`: DEBUG STAGE SELECT, Comet's stage (id 2): XA track 8008A350 = 18 (Comet JP), never 2 (`check_match.png`) | PASS |
| `us` (control): COMET -> US clears bit 3; same match plays track 2 | PASS |

Not run: SHORTY / KITTY-N / KELLY rows at runtime (same table, bits 4/1/2, covered by the unit tests); a 1P
campaign stage with a JP theme; Dance View / BGM paths; widescreen; hardware. Observation (not this task): the song
title HUD shows MAGIC TOWER while the JP theme plays; whether the JP release titles it differently was not checked.

## Retail / CE baselines, evidence, remaining binary dependencies

- Retail: XA play 0x80035760 (US tracks 2/4/5/7; JP 18/20/21/23 = US + 16). Unchanged.
- CE: swap stub (binary patch, `soundtrack_select.patch`) still binary; packed controller (CE Options Pages) still
  binary with diagnostic C in `decomp/options/readable/ce_pages.c`. This fix only touches NEW CE C.
- Decompile-while-adding: no new original logic touched; the readers were checked against `save_block.remap` and the
  existing readable C listed above.
