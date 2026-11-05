# Editable C tables and PS1 functions

Open `decomp/character_select/readable/select_extension/select_extension_tables.c`.
It is now an editable C build input. The table exporter writes a separate snapshot
under `raw/tables/`, so it cannot overwrite this file.

With BAG2CE_Studio open and GhidraMCP enabled, run **Build Edited C.cmd**, or
press **Ctrl+Shift+B** in VS Code and select **BAG2 CE: Build edited C**.
The equivalent terminal command is `python tools/ce_c.py build`.
This editor build also compiles and guard-imports
`decomp/timing_display/timing_display.c`, then exports both C pipelines before
building the disc. Saving a source file alone does not update candidate.
Use the Python executable recorded in `BAG2_build/generated/ghidra/workspace.json`
if the Windows `python` alias does not work. The launcher does this automatically.

The command compiles the C, validates its data layouts and values, imports
changed tables and reviewed MIPS functions into the existing Ghidra programs, exports all workspace edits,
and invokes `python tools/ce_build.py build` with the existing Studio profile.
The candidate remains `BAG2_build/candidate/BAG2CE_USA.cue`.
It does not boot or publish the disc. Cold-boot the candidate through native
DuckStation MCP and test both cursors, selection, portraits and affected modes.
Follow `docs/BUILD_WORKFLOW.md` for publication and the persistent memory card.

After a C sync, Ghidra's normal **Build Candidate** action can rebuild the disc.
The importer saves successfully changed non-active programs before releasing
them, so their imported bytes survive reopening during export. An active
program in the script's outer transaction is exported live as before.
`python tools/ce_c.py sync` imports/exports without building a disc.
`python tools/ce_c.py compile` only produces an import plan using the last exported
Ghidra bytes. It does not change the project or disc. A regular `ce_build.py build`
refuses C sources that changed since the last successful import.

## Character positions

`Select_Grid_ObjectIDs` has six screen rows of four cells, followed by an all-zero
sentinel row. Positions are counted left to right, starting at 1. Each value is
the character object ID plus 1. Every value 1..24 must occur exactly once.
Swap entries to move characters together with their icon, portrait and identity.
For positions 11 and 13, exchange the `13` in row 3, column 3 and the `7` in row 4,
column 1. Preserve the zero sentinel row. C array indices begin at zero.

## Supported inputs and conflicts

The ten tables in `select_extension_tables.c` are mapped to existing regions of
Character Select and Select Extension. Table sizes cannot change. Invalid grids,
invalid icon rectangles, unknown symbols, relocations, BSS and executable code
in the table translation unit are rejected before import. Existing Ghidra definitions, analysis, other byte
edits and baselines are retained. No original disc, extracted input or memory
card is modified by the compiler.

An unchanged C table preserves independent Ghidra edits. If both C and Ghidra
change the same table differently, import fails with a conflict. Reconcile those
values explicitly. Do not erase edits, regenerate the reference or reimport the
workspace to bypass the check. Reverting a C edit restores its prior table on
the next sync, provided there is no conflicting Ghidra edit.

The versioned `decomp/character_select/c_build/table_reference.json` records the
initial table bytes. `BAG2_build/generated/c_source/applied.json` records the last
successful C import, source hashes and compiler details. Preserve this receipt
alongside the live Ghidra workspace. If it is lost after C imports, reconcile
the source and workspace before resuming, rather than replacing the reference.

## Compilers

The installed Unity Clang is reused, or `BAG2_C_CLANG` can name another Clang.
The compiler emits an ELF32 little-endian i386 **data-only** object. This is valid
for these pointer-free integer tables: layout assertions check widths, offsets
and structures, and extracted table sizes are fixed. Only table bytes enter the
game. No x86 instructions enter the disc. Tests compare the initial compiled
tables byte for byte with the preserved workspace.

Functions use the compiler-only Windows toolchain from the official
[PSn00bSDK v0.24 release](https://github.com/Lameguy64/PSn00bSDK/releases/tag/v0.24):
`gcc-mipsel-none-elf-12.3.0-windows.zip`. Extract it into
`tools/toolchains/psn00bsdk-0.24/` so `bin/mipsel-none-elf-gcc.exe` exists.
The installed archive SHA256 is
`51df48145d5ef4b396d3932b72ccba538cc605c7c7745b32c58c277aa00523c5`.
This records the download used here, not an independently signed upstream hash.
Alternatively set `BAG2_MIPS_BIN` to its `bin` directory. Toolchain downloads
are ignored by Git. The build records compiler version, executable hash, flags,
linked ELF hash, placement bytes and function symbols.

`tools/ce_c_functions.py` compiles all fourteen readable function translation units
as freestanding MIPS-I, o32, soft-float, no PIC/abicalls and `-G0`. It checks
32-bit pointers and the relevant structure sizes/offsets. The persistent
`c_build/function_prototypes.h` replaces the temporary syntax-check header.
Declarations in this header are not address bindings or proof of an ABI.

## Enabled function replacements

There are now 26 enabled functions: the 22 character-select functions below
and four Options animation functions in
`decomp/options/readable/options_animation.c`. See `decomp/options/README.md`
for popup growth, transition controls, DEBUG/TWEAKS reconstructions and the
explicit limits of what is buildable. Options uses its existing Studio program
and the same guarded importer. Other menu reconstructions compile only for
diagnostics. The 14 function translation units share the MIPS compiler, while
only explicitly reviewed roots enter the disc.

Edit the actual function bodies in these readable files:

- `character_select/select_grid.c`: `IconGroup_SetPosition`,
  `IconGrid_ClearCursorBits`, `Cursor_MarkIcon`.
- `character_select/select_draw_helpers.c`: `Motion_AccelToward`,
  `Motion_EaseToward`, `Motion_DecayVelocity`, `PolyFT4_DrawRect`, `Tile_Draw`,
  `LineG2_Draw`.
- `character_select/select_grid.c` also enables `CharacterSelect_LoadUnlocks`
  and `IconGrid_Initialize`.
- `character_select/select_cursor.c`: `CharacterCursor_Init`.
- `character_select/select_panels.c`: `Portrait_Upload`, `Profile_FormatText`,
  `FormatDecimal`, `NameLabel_Draw`, `Profile_Draw`, `Heading_Draw`,
  `CommandModeLabel_Draw`.
- `character_select/select_grid.c` also enables `IconGrid_DrawCursor`.
- `character_select/select_assets.c`: `SelectMusic_Start`.
- `character_select/select_stage.c`: `StagePreview_Upload`.

The original six ordinary o32 helpers link into the existing Select Extension padding
at `0x800A2600..0x800A27FF`, after the relocation thunks and before the grid
tables. Entry 40 loads this area before CharacterSelect_Init calls the helpers.
The original eight-byte entries become `j compiled_symbol; nop`; the original
callers retain their `jal` and return address. No new overlay or growing memory
block is introduced. The initial six bodies occupy 388 bytes, padded to the
512-byte reservation. Larger edits fail rather than spill into tables.

Seven further functions replace their complete original instruction ranges:
Portrait_Upload (184 bytes), CharacterCursor_Init (76), IconGrid_Initialize
(1088), CharacterSelect_LoadUnlocks (360), SelectMusic_Start (96),
Profile_FormatText (544), and FormatDecimal (324). They remain at their original
entry addresses. Linked code must fit its slot; the unused tail becomes NOPs.
The reviewed `link_for` helper is placed inside the grid initializer's slot.

StagePreview_Upload replaces the complete routine via an eight-byte entry hook
to code at `0x800A2200`, in a separate, checked 512-byte zero-padding reservation.
Its 172-byte C body implements both retail and Frida previews, using an ordinary
o32 stack frame and returning to the original caller. It bypasses the old
`CE_Picker_StagePreview` fragment, so no call to the interior retail continuation
is needed. The picker package still supplies Frida's TIM and the other stage UI.

Eight rendering functions additionally use their original slots: cursor frames,
name labels, the profile card, the heading, command banners, textured rectangles,
flat tiles and gradient lines. They reuse the retail GPU/font routines through
explicit bindings. The build asserts the packet layouts and records per-file
compiler flags. A compile-time rename gives the panels' private `alloc_sprt`
helper a separate symbol from the grid helper; the source calls remain unchanged.
Both helpers and the shared blend-mode helper have explicit slot owners.

There are twenty-two enabled public functions. The linker retains only these
roots plus the explicitly reviewed local helpers. Unknown reachable calls must
resolve or linking fails. Explicit bindings cover LoadImage/LoadImage2,
strncpy/strlen, five XA music routines, GPU packet constructors, font drawing/
measurement routines, and the required sprite/table/string
addresses. Every binding must fit an existing Studio component. Retail routine
entry bytes must match the preserved baseline, and the importer checks the live
binding bytes before changing any program. The linker rejects unexpected or
moved absolute symbols. This verifies target placement and guarded entry bytes,
not every callee's behavior for arbitrary inputs.
Final validation rejects unresolved symbols/relocations, unexpected global
functions, allocations outside the declared slots/reservations, BSS/data sections, and other
ELF architectures. The whole reservation is replaced and zero-padded on every
changed import, so shorter code leaves no stale instructions. Live Ghidra
references into replaced entries are rejected. Initial bytes must match the
preserved baseline or the desired result; later imports must match the previous
C receipt or desired result. Conflicting Ghidra code edits stop the import.
Calls to a private helper inside another compiled slot are allowed only from
guarded compiled callers. Changed callers must pass their old-byte guards;
unchanged callers must match the planned compiled bytes in live memory.
Unowned references into a replaced slot are still rejected.
Two existing Ghidra edits are explicitly reconciled on first ownership:
the grid X instruction (-94 to -92) and the old stage-preview entry jump to
`800A8000`. Their exact original and edited bytes are pinned. Other edits in
those regions cause a conflict. No baseline is regenerated. New regions can
be added after review; removing/moving old owned regions requires reconciliation.

The grid initializer now checks row/column edges before reading neighboring
cells. The assembly performed out-of-bounds reads and then overwrote those
edge values with zero. The compiled C avoids those undefined reads and preserves
the resulting links for the validated 24-object permutation. Edit its `k = -92`
for a permanent X change. Ghidra's old `GridPosition ... center` operation targets
an instruction inside the replaced body and will fail its precondition; ordinary
Y setter editing still targets the original callers.

The importer updates instruction definitions only in the compiled ranges and
retains original function names and unrelated analysis. Saving the active
program inside GhidraScript's outer transaction is deferred; save it after the
action completes. Exported bytes and the build do not depend on that save.

Compilation of the remaining functions is diagnostic only. Editing them changes
source provenance but does not enable them in the disc. Their readable bodies
are still reconstructions. In particular `CE_DebugPractice_Finish`,
`CE_Picker_StagePreview`, `CE_Picker_Finalize`, `Frida_Select_PreserveCostume`,
and `CE_LoadStagePickerThenMusic` retain their assembly bytes. The old preview
fragment is bypassed by the complete C preview routine; the other hooks still run.
`StagePreview_UploadRetailPath` is deliberately unbound. It must not be assigned
an interior address as an ordinary C function. Broader replacements need ABI,
control-flow, allocation and runtime review before adding linker roots.

## Frida stage C integration (2026-10-22)

`decomp/frida_stage/readable/camera.c` now supplies two enabled replacements:
FridaCamera_Update and FridaCamera_Angle. This raises the enabled total to 28.
They use the existing Frida - Stage component and checked zero padding at
801DF000..801DF8FF. The original entries are guarded eight-byte jumps. The
BAG1 decoder/director remain relocated original code with explicit bindings.
The compiler also compiles the extracted ready/go block for diagnostics; it is
not linked. See `decomp/frida_stage/README.md` for editable framing, banners,
asset packing, and the exact distinction between compiled and diagnostic C.

## Single debug stage and VS presentation (2026-10-22)

There are now 32 enabled public functions. The four additions are:
`SelectState_ExitFade` in the existing select_flow.c, and `GameFlow_FinishMatch`,
`CE_DebugScene_LoadStep`, `CE_EndingViewerDispatch` in
`decomp/game_flow/c_build/debug_match.c`. That file is persistent editable source.
Build Edited C compiles and imports them through Studio's existing guards.
The original reconstructed Game Flow files remain analysis inputs, not these
functions' enabled build source. See decomp/game_flow/README.md for the exact
entry addresses, allocation, debug-marker lifetime and return transition.

The importer explicitly adopts two existing resident CE fragments by pinning
both the preserved Main Executable baseline digest and their exact exported
old bytes. It does not replace the baseline. The scene wrapper reuses only
8002D8D8..8002D943 after the complete C select exit bypasses the old fragment;
CE_SelectedStage begins at 8002D944. The new select C body uses checked zero
padding 800A1900..800A1FFF, below the existing relocation thunks. Native select
rendering dependencies use explicit aliases so diagnostic reconstructions with
the same public names cannot accidentally enter the disc.

## Sequential debug selector and identity (2026-10-25)

The reviewed function allowlist now has 35 roots across 19 translation units.
CE_DebugSelect_Update is in character_select/debug_select.c and maps to
800A8C00 in CE Select Assets and Hooks. Selection_ApplyMirrorCostume is enabled
from select_cursor.c and relocated to 800A8F00 in that same component.
CE_DebugGameFlowInit in game_flow/c_build/debug_match.c uses Main 8002DAD0.
The importer accepts that existing component and preserves its other art and
Burger Dog hooks. See GHIDRA_WORKFLOW.md for the exact retired-allocation
migration. Run test_ce_c.py and test_ce_c_functions.py after importer changes.

The debug request uses VS presentation for selection and routes controller 1
samples sequentially. Marker 3 then selects ordinary human-versus-CPU gameplay
and bypasses only the initial campaign CPU assignment. The complete native
loader, native match code, campaign flow and existing ending viewer remain in
their established paths. Runtime pad tests must cover cursor backtracking,
actual opponent identity after loading, and an unrelated selected stage.

## Ordinary one-player select path (2026-11-04)

The ordinary 1P character-select path now executes compiled C for its
screen logic. Handoff and evidence: `notes/select_1p_c_20261104/HANDOFF.md`.
Twenty-four further routines are enabled, each read against every current
instruction and marked `ENABLED C` in its readable source:

- `select_flow.c`: CharacterSelect_Init, CharacterSelect_Update,
  ScreenFade_UpdateExit, SelectState_Setup, SelectCursors_Setup,
  SelectState_Choosing, SelectState_BeginExit, Challenger_Begin,
  SelectState_Challenger.
- `select_cursor.c`: CharacterCursor_Input, CommandMode_Input,
  CharacterSelect_TryCommit.
- `select_panels.c`: PlayerPanel_Draw, PlayerPanel_DrawChoosing,
  PlayerPanel_DrawCommandMode, PlayerPanel_DrawDecided, PlayerTag_Draw,
  PanelBackground_Draw.
- `select_grid.c`: IconGrid_Draw. `select_draw_helpers.c`: Sprite_DrawWaveStrips.
- `select_assets.c`: SelectAssets_Load.
- `select_extension.c` (Select Extension, NEW CE C reconstructing CE code):
  CE_Select_LoadIconsAndDescriptors, CE_IconGrid_InitWrapper.

CE assembly that the screen reached through non-ABI jumps is reconstructed
as marked NEW CE C inside the compiled callers: CE_SelectConfirmState
(Main 800240FC), CE_StageForRouteOpponent (Main 800187CC, result in a0) and
the commit identity chain (800A211C -> 800A8B00 -> 8003FA1C -> 800A2124 ->
80096E00 -> 8002DA6C). The fragments stay in place for the VS stage commit,
which still reaches them through CE_Picker_Finalize.

Deliberate machine-code boundaries, called by entry:

- CE_Select_LoadRow40 (80096E3C): Sprite_DrawWaveStrips' retail first-strip
  read samples these bytes (see its comment); they stay byte-identical.
- CE_LoadStagePickerThenMusic (Main 8002D9B4): tools/roster.py retargets its
  tail jump at relink (Roster_SelectOpen). The port asset chain from 800A8A00
  is generated by the port tools; new ports extend that chain.
- VS/Practice-only routines stay original and call the compiled routines at
  their unchanged entries: StageSelect_Open, the icon fly-out/return states,
  stage-select state, StageSelect_Cancel, StageCursor_Input,
  StageSelect_TryCommit, StagePanel_DrawPreview/DrawName, CenterEmblem_Draw,
  PolyFT4_DrawScaledCentered, PolyFT4_DrawRotScaled and the picker fragment.

### Importer mechanisms added for this path

- Native entries: every select routine that is not enabled is bound as
  `Native_<name>` at its original entry in all other translation units
  (`native_aliases`), so compiled code never links a diagnostic body. Only
  aliases the installed code calls are bindings; their entry bytes stay
  guarded. `EXTERNAL_ENTRIES` adds CE routines outside the select programs.
- Adopted Studio edits: `c_build/adopted_studio_edits.json` pins, per word,
  the preserved baseline bytes and the exported edited bytes of Studio edits
  inside a routine that C now owns. Nothing else is accepted.
- Pinned binding entries: `PINNED_BINDING_ENTRIES` names CE callees whose
  entries are Studio edits (exact 16 bytes).
- Spare-slot placement: Character Select and Select Extension slots form one
  pool. A body larger than its slot moves into spare bytes of another
  compiled slot and its entry holds `j body; nop`; static helpers are packed
  first-fit decreasing. The placement is recorded in `toolchain.placement`.
  ld runs with `--no-check-sections` because overlays share RAM; the importer
  checks every pair of compiled sections of one component for overlap.
- Select units compile with `-fno-ipa-ra`. tools/relayout.py follows each
  `lui` and ends a value at a call in a caller-saved register, as the o32 ABI
  says; interprocedural register allocation kept such a value live across a
  same-unit call and the relink left that use at its Studio address.
- Globals moved by the relink are address-marked externs in
  `bag2_select_externals.h` (`extern T x; /* @0xADDR */`), never raw-address
  macros: GCC shares one `lui` between nearby constants, which the relink
  cannot split once they move into different upper halves.
- `STAGE_RING_RANDOM_SLOT` comes from `port_registry.STAGE_RING`;
  tools/stage_ring.py skips the RANDOM sites owned by compiled C.

### Differential test

`tools/select_frames.py` runs the real state-13 frame handler (and
CharacterSelect_Init) in unicorn on RAM captured from the cold-booted
candidate (`notes/select_1p_c_20261104/runtime/capture.py`), once with the
candidate's code and once with this checkout's C placed exactly as the build
places it (compile, pre-relink files, tools/relayout.py). After every frame
all main RAM except dead stack, the scratchpad and the hardware-facing calls
(uploads with data digests, CD commands, reverb, OT clears) must match.
Archive loads and the sound-bank open during Init are replayed from the
recorded run. `notes/select_1p_c_20261104/tools/fastdiff.py` runs the
scenarios (1P, challenger, VS, pool editor, debug selector, cold Init).
