# Ordinary 1P character select as compiled C (2026-11-04)

Task `select1p`, batch `select-1p-c-20261104` (tools/multi_llm.py, sealed). Worktree
`C:/workspace/select-1p-c-20261104`, branch `claude/select-1p-c-20261104`, based on `b0e9003`
(codex/integrate-gameplay-fixes-20261103, the newest validated source; the primary checkout is older).
Emulator: task-owned DuckStation, MCP `http://127.0.0.1:2351/mcp`, PID 14092, runtime
`BAG2_build/tests/select-1p-c/runtime`, private copy of the CE card (client.json). 2346 was never driven.
Studio: canonical BAG2CE_Studio (8080, PID 35124); every import/annotation/export ran under
`multi_llm.py run --resource ghidra`; programs saved afterwards.

## What executes as C now

The ordinary 1P path runs compiled C for its screen logic: 47 select routines in total (24 added here),
each read against every current instruction, with retail-original vs CE differences stated in its source
comment. Added in this task (all `ENABLED C` in `decomp/character_select/readable/`):

| Routine | Notes |
| --- | --- |
| CharacterSelect_Init, CharacterSelect_Update, ScreenFade_UpdateExit, SelectState_Setup, SelectCursors_Setup, SelectState_Choosing, SelectState_BeginExit, Challenger_Begin, SelectState_Challenger | select_flow.c; GRID_Y and the RANDOM ring slot are named constants |
| CharacterCursor_Input, CommandMode_Input, CharacterSelect_TryCommit | select_cursor.c |
| PlayerPanel_Draw, PlayerPanel_DrawChoosing, PlayerPanel_DrawCommandMode, PlayerPanel_DrawDecided, PlayerTag_Draw, PanelBackground_Draw | select_panels.c; the relocation thunks are bypassed |
| IconGrid_Draw, Sprite_DrawWaveStrips, SelectAssets_Load | grid, draw helpers, assets |
| CE_Select_LoadIconsAndDescriptors, CE_IconGrid_InitWrapper | Select Extension, NEW CE C reconstructing CE code |

Already compiled before (unchanged in behaviour, recompiled): IconGroup_SetPosition, IconGrid_ClearCursorBits,
Cursor_MarkIcon, the Motion helpers, Portrait_Upload, CharacterCursor_Init, IconGrid_Initialize,
CharacterSelect_LoadUnlocks, SelectMusic_Start, Profile_FormatText, FormatDecimal, IconGrid_DrawCursor,
NameLabel_Draw, Profile_Draw, Heading_Draw, CommandModeLabel_Draw, PolyFT4_DrawRect, Tile_Draw, LineG2_Draw,
Selection_ApplyMirrorCostume, SelectState_ExitFade, StagePreview_Upload, CE_DebugSelect_Update, the pool
wrapper (state 13) and the variant hooks.

CE assembly reached through non-ABI jumps is reconstructed as marked NEW CE C inside compiled callers:
CE_SelectConfirmState (800240FC), CE_StageForRouteOpponent (800187CC, result in a0) and the commit identity
chain (22->19, 21->22, 20->21, 19->Heat|4, >=23->0, 18->Heat|2, then BeginExit). The fragments stay for
the VS stage commit (CE_Picker_Finalize).

## Deliberate boundaries (still machine code, called by entry)

- **CE_Select_LoadRow40 (80096E3C, 13 instructions, read in full).** Retail quirk: Sprite_DrawWaveStrips
  reads `PortraitWaveOffsets[g_SelectFrameCounter]` unmasked for its first strip, sampling the bytes after
  the table. Replacing these bytes changed that strip's offset at counters 136..187 (found by the
  debug_pick differential run), so they stay byte-identical. After about 12 minutes on the screen the read
  reaches Select Extension code that every C import changes (earlier imports already did).
- **CE_LoadStagePickerThenMusic (Main 8002D9B4)**: tools/roster.py retargets its tail jump at relink
  (Roster_SelectOpen). The port asset chain from 800A8A00 is port-generated CE code.
- **VS / Practice / debug stage select only** (preserved, verified through the VS scenario): StageSelect_Open,
  icon fly-out/return and stage-select states, StageSelect_Cancel, StageCursor_Input, StageSelect_TryCommit,
  StagePanel_DrawPreview/DrawName, CenterEmblem_Draw, PolyFT4_DrawScaledCentered, PolyFT4_DrawRotScaled,
  StagePreview_UploadRetailPath and the picker fragment.
- **External services** (bindings): Frame_Begin/ResetGraphics, Sound_*, Sfx_Play, Xa_*, Font_*, Archive_*,
  Bpe_Decompress, TimTable_*, LoadImage(2), libgpu/libspu/libcd, BIOS string services.

## Importer changes (tools/ce_c_functions.py; docs/C_SOURCE_WORKFLOW.md section "Ordinary one-player select path")

- Automatic `Native_<name>` entry bindings for every non-enabled select routine (and EXTERNAL_ENTRIES);
  only aliases the installed code calls are guarded bindings.
- `c_build/adopted_studio_edits.json`: per-word pins (baseline bytes and exported bytes) for Studio edits
  inside routines C now owns (cursor confirm call, ring table move, RANDOM slot, grid Y, loader tail jump).
- `PINNED_BINDING_ENTRIES` for Studio-edited callee entries (800A8A00, 8002D9B4).
- Spare-slot placement over Character Select + Select Extension slots: oversize bodies move behind an
  8-byte `j` entry thunk (currently IconGrid_Draw and CE_IconGrid_InitWrapper), helpers are packed
  first-fit decreasing; recorded as `toolchain.placement`. ld uses `--no-check-sections` (overlays share
  RAM) and the importer checks per-component overlap itself.
- Select units build with `-fno-ipa-ra`: tools/relayout.py ends a lui value at a call in a caller-saved
  register (o32), but -fipa-ra kept `%hi(g_PlayerCharacter)` in t1 across a same-unit call and the relink
  left a Studio address there. **Other C units (Game Flow, Options, Frida) may carry the same latent risk.**
- Moved globals in `bag2_select_externals.h` are address-marked externs (no shared `lui` across globals
  that the relink moves into different upper halves).
- `-DSTAGE_RING_RANDOM_SLOT=len(port_registry.STAGE_RING)-1`; tools/stage_ring.py skips C-owned sites.
- Two gate tests now locate the same invariants in the compiled body when a routine is C
  (test_hamm_port ending-viewer rule, test_ported_presentation ring table/RANDOM slot); no invariant was
  dropped. test_ce_c_functions gained a spill test.

## Evidence

Differential execution (`tools/select_frames.py`, `tools/fastdiff.py` here): RAM captured from the
cold-booted candidate (`runtime/capture.py`: 1P, VS, pool, debug, and a pre-Init snapshot with the six
CD/SPU-bound calls replayed). Each frame runs the real state-13 handler in unicorn with the candidate's code
(A) and this checkout's C placed exactly as the build places it (B, through tools/relayout.py); all RAM
except dead stack, the scratchpad (minus Bpe_Decompress's s0/s1 save words) and all hardware-facing calls
(uploads with data digests, CD commands, reverb, OT clears, return values) must match after every frame.
Final results (`tools/fastdiff_results.json`): p1_full 705 frames, p1_select_cross 52, p1_cancel 30,
init_1p 97 (cold Init through commit), vs_full 297 (stage select, cancel, re-decide, VS commit),
pool_edit 106, debug_pick 201, p1_challenger 153 - all identical. Traces show movement (taps, diagonals,
held repeat), all three command modes, Triangle back-steps, Circle costume, mirror costume flip, commit,
exit fade to state 33 and the challenger hand-off.

Build: `ce_build.py build --experiment community --out BAG2_build/tests/select-1p-c/build` passed all gates
(Options 3, widescreen 12, port compatibility 326; Frida, Hamm, Gas-O, Heat (BAG1), Strike (BAG1)).
BIN `79c79f76db2bdef05dc63cf56554c2045f7bb545a6e6db920ac61dc80a3b33a9`, Studio export
`428a5fa06d1affb8d6d07560107a02692c954fa72d2d7dfabfc91a3f5e8c4aa1` (only Main Executable pool pointer,
Character Select, Select Extension and CE Select Assets changed), select ELF `24d68bc6...1a05`.
Unit tests: test_ce_c_functions + test_ce_c, 31 OK.

Runtime, cold boots of that image on 2351 (`runtime/runtime_tests.py`, results_*.json, shots/):
every compiled select region in RAM equals the image; breakpoints hit CharacterSelect_Init,
CharacterCursor_Input, Sprite_DrawWaveStrips, CommandMode_Input and the CE C identity helper; 1P Heat with
command mode 1 into the campaign match (Heat vs Kelly); Pinky -> id 21, Gas-O -> 22, Hamm -> Heat costume 4,
Frida -> Heat costume 2, Heat (BAG1) variant 03 -> id 23, each into campaign loading; challenger to VS with
both identities; Triangle back to the title; VS through stage select to loading; Debug Stage Select commit;
Character Pool editor back to Options. Persistent card unchanged (`e7afcd28...761c`).

## Not done / limits

- Canonical candidate rebuilt after the user approved stopping 2346 (2026-11-04): emulation on 2346
  (PID 7476) was shut down without a resume state, `python tools/ce_build.py build --experiment community`
  ran from this worktree and passed every gate again (Options 3, widescreen 12, port compatibility 326).
  Candidate BIN `79c79f76db2bdef05dc63cf56554c2045f7bb545a6e6db920ac61dc80a3b33a9` (identical to the tested
  isolated image), Studio export 428a5fa0...; local OneDrive ROM copy hash-verified (cloud upload not
  claimed). Cold boot of the candidate on 2351: installed-code and reach checks and the 1P Heat campaign
  load pass (runtime/candidate/). The candidate was then cold-booted on 2346 and left running; the
  task-owned 2351 instance (PID 14092) was shut down and closed.
- Differential runs cover the scripted paths; Dance View selection (game type 4), Practice and the ending
  viewer paths were not exercised in this task's runtime tests.
- The canonical Studio now holds this task's bytes (export 428a5fa0...); the primary checkout's
  `patches/ghidra/edits.json` is older until this branch is integrated.
- No push, no publication.

## Worktree note

The 50 paths in `eol_only_paths.txt` are byte-copies of the clean integration checkout (mixed LF/CRLF
that receipt hashes depend on, e.g. tools/options_menus/remap_policy.h). Their content equals HEAD
(`git diff --ignore-cr-at-eol` is empty); git's autocrlf stat view still listed them, so they are marked
`assume-unchanged` in this worktree's index only. Nothing in them was edited.
