# Move Studio handoff · 2026-10-20

## Delivered

Added the Move Studio to the existing local lettering site, with navigation in
both tools. Generated page: `BAG2_build/generated/typeface/BAG2_Move_Studio.html`.
The standalone HTML embeds the complete command catalog and its JavaScript.
Source/build/use/import details are in `docs/BAG2_MOVE_STUDIO.md`.

All 18 original characters and CE Frida, Easy/Normal/Mix, and 73 commands per
mode are viewable as arrows/face buttons. Mouse controls replace, insert,
append, remove, and reorder steps. Includes group filters, search, undo/redo,
resets, catalog-specific local drafts, changed/full JSON export, and reimport.
Exports describe intent, exact source data, expected bytes, and all copies.
They do not write game files or claim to allocate safe replacement space.

## Verified source analysis

Confirmed the live Ghidra program was **Main Executable** in the primary
`BAG2CE_Studio` project. Inspected `FUN_80011a04`, `FUN_80011c3c` and
`FUN_800118f4` through MCP. The first two resolve the character/mode/player
command tables at `8004EDCC` and `8004F00C`, accepting IDs 1–42 and 50–80.
`800118f4` walks input history backward while walking command words forward,
supporting the reversed command storage documented in the earlier research.
Read the level-start and command-mask data at `8004ED8C` through MCP as well.
No Ghidra bytes, analysis, or exported edits were changed for this task.

The generated catalog comes from the existing candidate's packed executable
and BUST2 archive, not invented move lists or a proposed replacement generator.
CE's overlay-table relocation selects Frida's costume-2 entries 34 / 36.
All four original player/costume copies have identical logical commands.
Frida's two player copies also match. The generator checks this before merging
copies and records each location separately. Total: 4,161 logical command rows,
16,206 stored sequence records, maximum length seven. All source masks are
single supported directional or face-button inputs.

Independently compared every Heat command against the earlier retail dump at
`notes/frida_port_research/commands/heat_bag2_commands.json`. Compared every
Frida command with the BAG1 conversion source/proposal and Heat mode endings.
The actual candidate bytes matched those independent references.

## Tests actually run

- `python tools/test_bag2_moves.py`: seven tests passed, covering completeness,
  all binary encodings, independent Heat/Frida references, invalid/truncated
  sequences, source hashes, and protection of extracted originals.
- `node tools/move_studio/test_core.cjs`: all 4,161 logical rows / 16,206 copies
  validated; changed/full export round-trips, expected reverse byte encoding,
  mode/length restrictions, malformed imports, and baseline preservation passed.
- Browser loaded the generated local page successfully. Inspected arrow/button
  rendering and selected Frida Mix. Inserted a step and changed command 1 from
  Square to Left, Square. Downloaded the actual changed JSON through the UI;
  independently parsed it and verified encoded bytes `800000800000`, old Square,
  and both target entries 34 / 36.
- Changed the final button to Up. Visible validation correctly disabled export.
  Undo restored the valid sequence. Moving a final arrow out of position also
  produced the expected invalid-ending message; moving it back cleared it.
- Reload retained the edited draft. Reset all, then loaded the downloaded JSON
  through the actual file chooser. The browser reported one restored edit.
- Downloaded **Export all moves** through the UI. Independently parsed the file:
  19 characters, 4,161 rows, correct active edit, valid reimport.
- Easy showed only the four directional controls. Together showed 31 moves;
  switching to that group selects its first visible row. Reviewed a clean
  Frida Mix pair command in the final page.
- Cleared all temporary browser edits after testing. The delivered catalog
  retains the actual game's commands. `studio_preview.png` records the UI.
- Unrelated concurrent CE work changed the packed source files during testing.
  Refreshed the catalog, compared all logical commands and command locations
  with the tested snapshot (no differences), then downloaded and reimported
  both export types against the refreshed catalog. Hashes are in
  `validation.json`. The visible final-source import completed successfully.

## Limits

No commands were imported into the game, so no game disc was built, booted, or
published for this task. The candidate, originals, memory card, Ghidra workspace,
and pre-existing unrelated working-tree changes were preserved.

This tool edits command inputs only, not animations, timing, scores, progression,
or generic attack/dodge controls. Its baseline is an explicit candidate snapshot,
not live unsaved Ghidra memory. Different future baselines require reconciliation.
Sequence aliases and growing allocations must be handled by the later importer;
the JSON includes those requirements. Browser downloads/reimports were tested
through the local preview; direct file-opening and narrow/mobile layouts were
not separately browser-tested.
