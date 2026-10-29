# C source compiler handoff

## Options update, 2026-10-22

There are now 26 enabled C functions, including four Options animation routines.
See `decomp/options/README.md` and `notes/c_source/OPTIONS_HANDOFF.md` for the
buildable inputs, diagnostic menu reconstructions, actual cold-boot evidence
and remaining compressed-payload work. The 22-function notes below are history.

## 2026-10-22 update

Real MIPS compilation and guarded integration now work for twenty-two public C
functions, in addition to the ten tables. This includes checked in-place code,
retail symbol bindings and the complete two-path stage-preview function.
The Y+8 and profile age+1 demonstrations were cold-boot tested and restored.
See `RENDER_HANDOFF.md` for current scope, tests and limitations, and
`CLAUDE_PARALLEL_TASK.md` for the separate flow/hook review assignment.
`EXPANDED_HANDOFF.md` records the fourteen-function milestone.
`FUNCTION_HANDOFF.md` records the earlier six-helper milestone. The table-only
handoff below is historical.

Date: 2026-10-21, America/Chicago.

## Delivered

- `tools/ce_c.py`: real Clang compilation of the ten integer tables in
  `decomp/character_select/readable/select_extension/select_extension_tables.c`.
- `ghidra/scripts/BAG2CE_CompileC.java`: captures live edits, compiles, validates
  expected bytes, imports changed tables into the existing Studio programs,
  preserves other edits/analysis, exports and optionally builds through
  `python tools/ce_build.py build --experiment frida` (profile read from Studio).
- `Build Edited C.cmd` and `.vscode/tasks.json`: user entry points. The launcher
  reads the workspace's Python path, avoiding this machine's broken Windows alias.
- `ce_build.py`: refuses stale C inputs after Studio exists, and records C source
  hashes, table bytes and compiler provenance in the candidate receipt. Initial
  builds before workspace creation remain possible.
- Table export now writes `raw/tables/select_extension_tables.c` snapshots and
  cannot overwrite the editable source. Workflow: `docs/C_SOURCE_WORKFLOW.md`.

## Actual validation

1. Compiled the initial C tables with installed Unity Clang 22. The ten emitted
   tables matched preserved baseline + exported Ghidra edits byte for byte.
2. Compiler/merge tests cover the actual C position 11/13 swap, exact changed
   halfwords, invalid grids and atlas rectangles, unexpected symbols, function
   code, pointer relocations, malformed objects, C/Ghidra conflicts, preserving
   Ghidra-only changes and reverting a prior C import. Twelve tests passed.
   Two fixture-dependent assertions initially failed while a live restore was
   in progress; the fixtures were isolated from live table state and all twelve
   passed afterward. Existing Ghidra bridge and publication checks also passed.
3. Direct `ce_build.py build --experiment frida` rejected modified C that had
   not been imported, before generating a candidate.
4. Temporarily swapped position 11/13 in the real editable C file. The native
   Ghidra MCP invoked the new script, imported the single grid table and built
   the candidate using the required wrapper. Checked grid bytes in the packed
   candidate and its C provenance receipt (`swap_build.json`).
5. Cold-booted that candidate using native DuckStation MCP. No save state was
   loaded. The persistent `BAG2_build/memorycards/BAG2CE.mcd` was valid and
   contained `BASLUS-01159`. On character select, runtime grid and icon records
   placed object 6 at (2,56), position 11; object 12 at (-92,84), position 13.
   P1 navigated through the actual links to both objects. Screenshots verified
   Pander and Columbo names and portraits at their exchanged positions.
   One Cross on Columbo advanced its cursor to command-mode selection; this
   was not a completed gameplay character-commit test.
6. Restored the original C source, shut down emulation, imported the restoration
   and rebuilt the same candidate. The exported Select Extension changed only
   at `800A2814` and `800A2818`; Character Select bytes were unchanged across
   the restore. See `restoration.json`.
7. Cold-booted the restored candidate. Verified original runtime grid, object 6
   at (-92,84) and object 12 at (2,56), and the persistent card again. Confirmed
   source hashes equal the applied receipt and final candidate receipt.
8. Ran the table exporter and verified the editable C source was unchanged.

Screenshots: `swap_roster.png`, `swap_object_6.png`, `swap_object_12.png`,
`restored_roster.png`. DuckStation is left paused on the restored candidate's
character select. The final mode is Debug Practice (`g_GameType == 3`).

## Limits and remaining work

- Integer tables compile and import. Function-body C files are still readable
  analysis, not supported replacements. Installed Clang has only WebAssembly
  and x86 backends, no MIPS. The table compiler uses i386 ELF32 LE solely for
  pointer-free integer layout, with layout assertions, exact sizes and rejection
  of executable code and relocations. No x86 instructions enter the disc.
- Full function compilation needs a MIPS toolchain, corrected declarations and
  behaviour, mapped allocations/linker bindings, entry hooks and runtime tests.
  A syntax probe of `select_grid.c` found missing declarations, including
  `PolyFT4_DrawRect` and `IconGrid_DrawCursor`.
- P2 navigation, all other modes, full match launch and gameplay were not tested.
  Menu navigation selected 1P for the swap test and Debug Practice for restore.
- Both builds were invoked through the same trusted Ghidra compiler script used
  by the launcher, using native Ghidra MCP. The desktop `.cmd`/VS Code launch
  itself was not exercised: this session's shell cannot access loopback sockets.
- An attempted nested script call from Build Candidate could not resolve the new
  script through Ghidra's script-name lookup. The modal error was rejected with
  No, that integration was reverted, and the supported launcher directly invokes
  the repository compiler script through GhidraMCP. Standard Build Candidate
  remains usable after an explicit C sync.
- No publication was performed. Existing published disc, original/extracted
  inputs, workspace baselines and persistent memory card were not replaced.
