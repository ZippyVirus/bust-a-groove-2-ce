<!-- MANUALLY MAINTAINED, except the per-function tables, which were generated from
     annotations.json, raw/*/_index.csv and readable/ on 2026-10-21. -->
# Coverage and unresolved regions

## Summary

| | Character Select | Select Extension |
| --- | --- | --- |
| Functions before this task (Studio) | 57 (9 named) | 1 (named) |
| Functions now | 60 (incl. the picker-entered fragment `800921C0`) | 3 + 14 relocation thunks |
| Named / commented / typed | 60 / 60 / 60 prototypes | 17 / 17 / 3 prototypes (thunks have none) |
| Confidence of role | 53 Confirmed, 7 Likely | 17 Confirmed |
| Decompile failures (Studio, linked) | 0, 0 | 0, 0 |
| Code bytes inside function bodies | 26 832 of 26 960 retail-area bytes; CE area 60 of 156 | 352 of 352 code, 280 of 280 thunks |
| Data labels applied | 23 | 10 |
| Flow overrides (thunk sites, `CALL`) | 14 | 0 |

"Readable C exists" is not the same as "reconstructed source". Every function has
a hand-written C representation, but it was produced from the decompiler output and
reconciled against instructions only where noted in each function header (branch
structure, thunk sites, table addresses, unusual arithmetic). It is not compiled,
not tested, and not claimed to be behaviour-equivalent.

## Code not inside any function

| Range | Bytes | Status |
| --- | --- | --- |
| `80091630..80091657` | 40 | Retail random-stage code (`rand() % 12`); unreachable since the Ghidra edit at `80091628`. Readable C in `select_unreachable.c`. |
| `80096DD4..80096DFF` | 44 | First CE init hook (clears 22 icons, points the portrait terminator record at Frida's art); unreachable. Readable C in `select_unreachable.c`. |
| `80096E00..80096E07` | 8 | **Live**: `j 0x8002DA6C` (Ghidra edit) reached by `j` from `800A211C`. A jump pad, not a function; commented in Studio. |
| `80096E08..80096E3B` | 52 | First CE store fix-up; unreachable and missing its first two instructions. Readable C in `select_unreachable.c`. |
| `800921C0..80092217` | 88 | Retail stage-preview body, entered from the picker. A function in Studio (`StagePreview_UploadRetailPath`); inside the picker's flow in the linked image, so it has no separate linked export. |

## Data map

### Character Select (`8008F6C0..80096E6F`)

| Range | Contents | Status |
| --- | --- | --- |
| `8008F6C0..8008F6C3` | word `6` | **Unknown**; no reference from select code found |
| `8008F6C4` | `""` — the name of every TimSprite table's terminator record | Confirmed (TimTable_Resolve loop) |
| `8008F6C8` | `" "` (blank sex text; also the name of every real TimSprite record) | Confirmed |
| `8008F6CC..8008F6D3` | `CharacterSelect_InitArgs` | Confirmed (passed, unused) |
| `8008F6D4..8008F76B` | stage names, `MALE`, `FEMALE`, `AGE` `HGT` `WGT` `B` `W` `H` | Confirmed |
| `800960BC..800960CF` | `IconGroup_OriginX_1P`, `IconGroup_OriginX_VS`, `PanelSlot_X_BySide` | Confirmed |
| `800960D0..800960F7` | `Retail_Grid_ObjectIDs` | superseded, unreferenced |
| `800960F8..80096117` | `StageRing_StageIds`, `Stage_RingSlotById` | Confirmed, live |
| `80096118..8009615F` | `Retail_PanelColors` | superseded, unreferenced |
| `80096160..80096A2F` | TimSprite tables, each ending in a terminator: portraits 18+1, stage previews 12+1, label sheets 3+1, UI sheets 10+1 | live; filled at run time |
| `80096A30..80096A77` | `Retail_Icon_UV` | superseded, unreferenced |
| `80096A78..80096A93` | `SelectStateHandlers` | Confirmed |
| `80096A94..80096AA7` | `Retail_StageIdentity` | superseded (Ghidra edit) |
| `80096AA8..80096AFF` | `MirrorGroupByObject`, `CursorDirectionMasks` | Confirmed, live |
| `80096B00..80096B97` | `Retail_NameLabels` (+ CE Frida row) | superseded |
| `80096B98..80096BC3` | tail of the retail stage-name pointer table | superseded |
| `80096BC4..80096CA7` | `Retail_Profiles` (+ CE Frida row) | superseded |
| `80096CA8..80096CBB` | rest of the retail wave table (moved) | superseded |
| `80096CBC..80096CE3` | `g_SelectScreen` | runtime (zero on disc) |
| `80096CE4..80096CEF` | zero | **Unknown** use; nothing found writes it |
| `80096CF0..80096DB3` | first CE grid / UV / stage-name pointer copies | superseded |
| `80096DB4..80096DD3` | `PortraitWaveOffsets` | Confirmed, live |

### Select Extension (`80098000..800A7573`)

| Range | Contents | Status |
| --- | --- | --- |
| `80098000..800A189F` | DFS package: FRIDA label TIM, Frida portrait TIM | Confirmed |
| `800A18A0..800A1FFF` | zero | padding |
| `800A2000..800A215F` | code | Confirmed |
| `800A2160..800A23FF`, `800A2518..800A27FF` | zero | padding |
| `800A2400..800A2517` | 14 thunks | Confirmed |
| `800A2800..800A289F` | grid, icon UVs | Confirmed |
| `800A2900..800A2D7F` | `Select_PortraitSprites` | runtime (zero on disc) |
| `800A2E80..800A2EDF`, `800A2F00..800A2FBF`, `800A3000..800A311F` | colours, name labels, profiles | Confirmed |
| `800A28A0..800A28FF`, `800A2D80..800A2E7F`, `800A2EE0..800A2EFF`, `800A2FC0..800A2FFF`, `800A3120..800A31FF` | zero | padding |
| `800A3200..800A7573` | icon atlas TIM | Confirmed |

No texture or data range was disassembled as code; the analysis created functions
only at the entries listed in `annotations.json`.

## Unresolved and uncertain

**External routines.** All 53 main-executable / stage-picker routines the select
code depends on are decompiled in `raw/external/` (45 functions; the rest are
labels inside other bodies) and named in Studio's Main Executable: 34 Confirmed,
18 Likely, 1 Unknown. Corrections made by reading them: `8002CA20` and
`8002C7F0` are frame/graphics setup (`SetDispMask`, `ClearOTagR`, ordering-table
swap), not sound; `8002D494` sets SPU reverb (type 3, full depth), it does not
start a sequence. Still Unknown: what level `Sound_SetMixLevel` (`8002D574`)
controls. libsnd/libspu internals below these routines (`8002CBE0`, `8003F27C`,
`800398DC`, `8002D050`) are not named.

**Uncertain types and values**: `TimSprite.unk_04`; `SelectIcon.unk_1B`;
`g_GameType` value 3's retail meaning; the command-mode value order
(EASY/NORMAL/MIX); the image content of the heading, player tags, centre emblem
and command banner; the profile unit glyphs (`a`/`b`/`m`/`t`); character names
for ids 12–17.

**Decompiler artefacts to expect in `raw/`**:
- Studio: after each thunk call the relocated register is shown as `unaff_*`
  (the thunk's effect is in the pre-comment). The detours (`80090BC8`, `80091628`,
  `800921B8`) and every Select Extension routine end in "bad instruction /
  truncating control flow" because their targets are in another program.
- Both: the 8-byte `lwl/lwr` stack copies show as byte-shuffling noise; structure
  fields reached through absolute addresses (e.g. `0x80096f1c`) are not always
  typed because those runtime globals are outside both memory maps.
- Studio's `CharacterSelect_TryCommit` shows the stage store through `extraout_v1`;
  the instructions show `v1 = 0x80060000` set before the call (target `0x8005FB56`).

**Not runtime-validated in this task.** No candidate was built and nothing was
booted: no claim here required it, and all byte-level statements were checked
against the live Studio bytes and the candidate disc files instead.

## Per-function table

### Character Select

| Address | Name | Bytes | Studio raw | Linked raw | Readable C | Confidence |
| --- | --- | --- | --- | --- | --- | --- |
| 8008F76C | CharacterSelect_Init | 580 | ok | ok | character_select/select_flow.c | Confirmed |
| 8008F9B0 | CharacterSelect_Update | 504 | ok | ok | character_select/select_flow.c | Confirmed |
| 8008FBA8 | ScreenFade_UpdateExit | 316 | ok | ok | character_select/select_flow.c | Confirmed |
| 8008FCE4 | SelectState_Setup | 32 | ok | ok | character_select/select_flow.c | Confirmed |
| 8008FD04 | SelectCursors_Setup | 976 | ok | ok | character_select/select_flow.c | Confirmed |
| 800900D4 | SelectState_Choosing | 644 | ok | ok | character_select/select_flow.c | Confirmed |
| 80090358 | StageSelect_Open | 424 | ok | ok | character_select/select_stage.c | Confirmed |
| 80090500 | SelectState_IconsFlyOut | 368 | ok | ok | character_select/select_flow.c | Confirmed |
| 80090670 | SelectState_EnterStageSelect | 48 | ok | ok | character_select/select_flow.c | Confirmed |
| 800906A0 | SelectState_StageSelect | 468 | ok | ok | character_select/select_flow.c | Confirmed |
| 80090874 | StageSelect_Cancel | 92 | ok | ok | character_select/select_stage.c | Confirmed |
| 800908D0 | SelectState_IconsReturn | 612 | ok | ok | character_select/select_flow.c | Confirmed |
| 80090B34 | SelectState_BeginExit | 28 | ok | ok | character_select/select_flow.c | Confirmed |
| 80090B50 | SelectState_ExitFade | 568 | ok | ok | character_select/select_flow.c | Confirmed |
| 80090D1C | Challenger_Begin | 336 | ok | ok | character_select/select_flow.c | Likely |
| 80090E6C | SelectState_Challenger | 496 | ok | ok | character_select/select_flow.c | Confirmed |
| 8009105C | StageCursor_Input | 1704 | ok | ok | character_select/select_stage.c | Confirmed |
| 80091700 | StageSelect_TryCommit | 236 | ok | ok | character_select/select_cursor.c | Confirmed |
| 800917EC | CharacterSelect_TryCommit | 428 | ok | ok | character_select/select_cursor.c | Confirmed |
| 80091998 | Selection_ApplyMirrorCostume | 148 | ok | ok | character_select/select_cursor.c | Confirmed |
| 80091A2C | CommandMode_Input | 544 | ok | ok | character_select/select_cursor.c | Confirmed |
| 80091C4C | CharacterCursor_Input | 1080 | ok | ok | character_select/select_cursor.c | Confirmed |
| 80092084 | Cursor_MarkIcon | 92 | ok | ok | character_select/select_grid.c | Confirmed |
| 800920E0 | IconGrid_ClearCursorBits | 32 | ok | ok | character_select/select_grid.c | Confirmed |
| 80092100 | Portrait_Upload | 184 | ok | ok | character_select/select_panels.c | Confirmed |
| 800921B8 | StagePreview_Upload | 8 | ok | ok | character_select/select_stage.c | Confirmed |
| 80092218 | IconGroup_SetPosition | 16 | ok | ok | character_select/select_grid.c | Confirmed |
| 80092228 | CharacterCursor_Init | 76 | ok | ok | character_select/select_cursor.c | Confirmed |
| 80092274 | IconGrid_Initialize | 1088 | ok | ok | character_select/select_grid.c | Confirmed |
| 800926B4 | CharacterSelect_LoadUnlocks | 360 | ok | ok | character_select/select_grid.c | Confirmed |
| 8009281C | SelectAssets_Load | 268 | ok | ok | character_select/select_assets.c | Likely |
| 80092928 | SelectMusic_Start | 96 | ok | ok | character_select/select_assets.c | Likely |
| 80092988 | IconGrid_Draw | 268 | ok | ok | character_select/select_grid.c | Confirmed |
| 80092A94 | IconGrid_DrawCursor | 1052 | ok | ok | character_select/select_grid.c | Confirmed |
| 80092EB0 | PlayerPanel_Draw | 1024 | ok | ok | character_select/select_panels.c | Confirmed |
| 800932B0 | NameLabel_Draw | 864 | ok | ok | character_select/select_panels.c | Confirmed |
| 80093610 | StagePanel_DrawPreview | 1216 | ok | ok | character_select/select_stage.c | Confirmed |
| 80093AD0 | StagePanel_DrawName | 564 | ok | ok | character_select/select_stage.c | Confirmed |
| 80093D04 | CenterEmblem_Draw | 140 | ok | ok | character_select/select_panels.c | Likely |
| 80093D90 | Profile_FormatText | 544 | ok | ok | character_select/select_panels.c | Confirmed |
| 80093FB0 | Profile_Draw | 1988 | ok | ok | character_select/select_panels.c | Confirmed |
| 80094774 | FormatDecimal | 324 | ok | ok | character_select/select_panels.c | Confirmed |
| 800948B8 | Heading_Draw | 368 | ok | ok | character_select/select_panels.c | Likely |
| 80094A28 | PlayerTag_Draw | 248 | ok | ok | character_select/select_panels.c | Likely |
| 80094B20 | PanelBackground_Draw | 204 | ok | ok | character_select/select_panels.c | Confirmed |
| 80094BEC | CommandModeLabel_Draw | 652 | ok | ok | character_select/select_panels.c | Likely |
| 80094E78 | PlayerPanel_DrawChoosing | 504 | ok | ok | character_select/select_panels.c | Confirmed |
| 80095070 | PlayerPanel_DrawCommandMode | 524 | ok | ok | character_select/select_panels.c | Confirmed |
| 8009527C | PlayerPanel_DrawDecided | 440 | ok | ok | character_select/select_panels.c | Confirmed |
| 80095434 | Sprite_DrawWaveStrips | 544 | ok | ok | character_select/select_draw_helpers.c | Confirmed |
| 80095654 | PolyFT4_DrawScaledCentered | 476 | ok | ok | character_select/select_draw_helpers.c | Confirmed |
| 80095830 | PolyFT4_DrawRect | 392 | ok | ok | character_select/select_draw_helpers.c | Confirmed |
| 800959B8 | Tile_Draw | 364 | ok | ok | character_select/select_draw_helpers.c | Confirmed |
| 80095B24 | PolyFT4_DrawRotScaled | 768 | ok | ok | character_select/select_draw_helpers.c | Confirmed |
| 80095E24 | LineG2_Draw | 412 | ok | ok | character_select/select_draw_helpers.c | Confirmed |
| 80095FC0 | Motion_AccelToward | 108 | ok | ok | character_select/select_draw_helpers.c | Confirmed |
| 8009602C | Motion_EaseToward | 64 | ok | ok | character_select/select_draw_helpers.c | Confirmed |
| 8009606C | Motion_DecayVelocity | 80 | ok | ok | character_select/select_draw_helpers.c | Confirmed |
| 80096E3C | CE_Select_LoadRow40 | 92 | ok | ok | character_select/select_assets.c | Confirmed |
| 800921C0 | StagePreview_UploadRetailPath | 88 | ok | n/a (fragment) | character_select/select_stage.c | Confirmed |

### Select Extension

| Address | Name | Bytes | Studio raw | Linked raw | Readable C | Confidence |
| --- | --- | --- | --- | --- | --- | --- |
| 800A2000 | CE_Select_LoadIconsAndDescriptors | 164 | ok | ok | select_extension/select_extension.c | Confirmed |
| 800A20A4 | CE_IconGrid_InitWrapper | 120 | ok | ok | select_extension/select_extension.c | Confirmed |
| 800A211C | CE_Select_StoreFixup_Range | 76 | ok | ok | select_extension/select_extension.c | Confirmed |
| 800A2400 | CE_Thunk_Grid_InitScan | 20 | ok | ok | select_extension/select_extension.c (thunk table) | Confirmed |
| 800A2414 | CE_Thunk_Grid_Neighbours | 20 | ok | ok | select_extension/select_extension.c (thunk table) | Confirmed |
| 800A2428 | CE_Thunk_Grid_Positions | 20 | ok | ok | select_extension/select_extension.c (thunk table) | Confirmed |
| 800A243C | CE_Thunk_IconUV_Init | 20 | ok | ok | select_extension/select_extension.c (thunk table) | Confirmed |
| 800A2450 | CE_Thunk_Portraits_Upload | 20 | ok | ok | select_extension/select_extension.c (thunk table) | Confirmed |
| 800A2464 | CE_Thunk_Portraits_Panel | 20 | ok | ok | select_extension/select_extension.c (thunk table) | Confirmed |
| 800A2478 | CE_Thunk_Portraits_Choosing | 20 | ok | ok | select_extension/select_extension.c (thunk table) | Confirmed |
| 800A248C | CE_Thunk_Portraits_CommandMode | 20 | ok | ok | select_extension/select_extension.c (thunk table) | Confirmed |
| 800A24A0 | CE_Thunk_Portraits_Decided | 20 | ok | ok | select_extension/select_extension.c (thunk table) | Confirmed |
| 800A24B4 | CE_Thunk_Colors_Panel | 20 | ok | ok | select_extension/select_extension.c (thunk table) | Confirmed |
| 800A24C8 | CE_Thunk_Colors_Choosing | 20 | ok | ok | select_extension/select_extension.c (thunk table) | Confirmed |
| 800A24DC | CE_Thunk_Colors_CommandMode | 20 | ok | ok | select_extension/select_extension.c (thunk table) | Confirmed |
| 800A24F0 | CE_Thunk_NameLabels | 20 | ok | ok | select_extension/select_extension.c (thunk table) | Confirmed |
| 800A2504 | CE_Thunk_Profiles | 20 | ok | ok | select_extension/select_extension.c (thunk table) | Confirmed |

## Execution status (2026-11-04)

Old counts above describe readable coverage on 2026-10-21; this table says what
actually executes in the current build. "compiled C" means the routine's entry
runs code compiled from `readable/` (tools/ce_c_functions.py; a few bodies sit in
spare bytes of another compiled slot behind an 8-byte `j` at the entry, recorded
in the receipt's `toolchain.placement`). Evidence: notes/select_1p_c_20261104.

| Address | Name | Executes as |
| --- | --- | --- |
| 8008F76C | CharacterSelect_Init | compiled C |
| 8008F9B0 | CharacterSelect_Update | compiled C |
| 8008FBA8 | ScreenFade_UpdateExit | compiled C |
| 8008FCE4 | SelectState_Setup | compiled C |
| 8008FD04 | SelectCursors_Setup | compiled C |
| 800900D4 | SelectState_Choosing | compiled C |
| 80090358 | StageSelect_Open | original machine code (VS / Practice / debug stage select only) |
| 80090500 | SelectState_IconsFlyOut | original machine code (VS / Practice / debug stage select only) |
| 80090670 | SelectState_EnterStageSelect | original machine code (VS / Practice / debug stage select only) |
| 800906A0 | SelectState_StageSelect | original machine code (VS / Practice / debug stage select only) |
| 80090874 | StageSelect_Cancel | original machine code (VS / Practice / debug stage select only) |
| 800908D0 | SelectState_IconsReturn | original machine code (VS / Practice / debug stage select only) |
| 80090B34 | SelectState_BeginExit | compiled C |
| 80090B50 | SelectState_ExitFade | compiled C |
| 80090D1C | Challenger_Begin | compiled C |
| 80090E6C | SelectState_Challenger | compiled C |
| 8009105C | StageCursor_Input | original machine code (VS / Practice / debug stage select only) |
| 80091700 | StageSelect_TryCommit | original machine code (VS / Practice / debug stage select only) |
| 800917EC | CharacterSelect_TryCommit | compiled C |
| 80091998 | Selection_ApplyMirrorCostume | compiled C |
| 80091A2C | CommandMode_Input | compiled C |
| 80091C4C | CharacterCursor_Input | compiled C |
| 80092084 | Cursor_MarkIcon | compiled C |
| 800920E0 | IconGrid_ClearCursorBits | compiled C |
| 80092100 | Portrait_Upload | compiled C |
| 800921B8 | StagePreview_Upload | compiled C |
| 800921C0 | StagePreview_UploadRetailPath | original machine code (VS / Practice / debug stage select only) |
| 80092218 | IconGroup_SetPosition | compiled C |
| 80092228 | CharacterCursor_Init | compiled C |
| 80092274 | IconGrid_Initialize | compiled C |
| 800926B4 | CharacterSelect_LoadUnlocks | compiled C |
| 8009281C | SelectAssets_Load | compiled C |
| 80092928 | SelectMusic_Start | compiled C |
| 80092988 | IconGrid_Draw | compiled C |
| 80092A94 | IconGrid_DrawCursor | compiled C |
| 80092EB0 | PlayerPanel_Draw | compiled C |
| 800932B0 | NameLabel_Draw | compiled C |
| 80093610 | StagePanel_DrawPreview | original machine code (VS / Practice / debug stage select only) |
| 80093AD0 | StagePanel_DrawName | original machine code (VS / Practice / debug stage select only) |
| 80093D04 | CenterEmblem_Draw | original machine code (VS / Practice / debug stage select only) |
| 80093D90 | Profile_FormatText | compiled C |
| 80093FB0 | Profile_Draw | compiled C |
| 80094774 | FormatDecimal | compiled C |
| 800948B8 | Heading_Draw | compiled C |
| 80094A28 | PlayerTag_Draw | compiled C |
| 80094B20 | PanelBackground_Draw | compiled C |
| 80094BEC | CommandModeLabel_Draw | compiled C |
| 80094E78 | PlayerPanel_DrawChoosing | compiled C |
| 80095070 | PlayerPanel_DrawCommandMode | compiled C |
| 8009527C | PlayerPanel_DrawDecided | compiled C |
| 80095434 | Sprite_DrawWaveStrips | compiled C |
| 80095654 | PolyFT4_DrawScaledCentered | original machine code (VS / Practice / debug stage select only) |
| 80095830 | PolyFT4_DrawRect | compiled C |
| 800959B8 | Tile_Draw | compiled C |
| 80095B24 | PolyFT4_DrawRotScaled | original machine code (VS / Practice / debug stage select only) |
| 80095E24 | LineG2_Draw | compiled C |
| 80095FC0 | Motion_AccelToward | compiled C |
| 8009602C | Motion_EaseToward | compiled C |
| 8009606C | Motion_DecayVelocity | compiled C |
| 80096E3C | CE_Select_LoadRow40 | CE machine code kept byte-identical (1P path; wave-strip quirk samples its bytes) |
| 800A2000 | CE_Select_LoadIconsAndDescriptors | compiled C |
| 800A20A4 | CE_IconGrid_InitWrapper | compiled C |
| 800A211C | CE_Select_StoreFixup_Range | original machine code (VS / Practice / debug stage select only) |
| 800A2400 | CE_Thunk_Grid_InitScan | CE relocation thunk; bypassed by every compiled caller |
| 800A2414 | CE_Thunk_Grid_Neighbours | CE relocation thunk; bypassed by every compiled caller |
| 800A2428 | CE_Thunk_Grid_Positions | CE relocation thunk; bypassed by every compiled caller |
| 800A243C | CE_Thunk_IconUV_Init | CE relocation thunk; bypassed by every compiled caller |
| 800A2450 | CE_Thunk_Portraits_Upload | CE relocation thunk; bypassed by every compiled caller |
| 800A2464 | CE_Thunk_Portraits_Panel | CE relocation thunk; bypassed by every compiled caller |
| 800A2478 | CE_Thunk_Portraits_Choosing | CE relocation thunk; bypassed by every compiled caller |
| 800A248C | CE_Thunk_Portraits_CommandMode | CE relocation thunk; bypassed by every compiled caller |
| 800A24A0 | CE_Thunk_Portraits_Decided | CE relocation thunk; bypassed by every compiled caller |
| 800A24B4 | CE_Thunk_Colors_Panel | CE relocation thunk; bypassed by every compiled caller |
| 800A24C8 | CE_Thunk_Colors_Choosing | CE relocation thunk; bypassed by every compiled caller |
| 800A24DC | CE_Thunk_Colors_CommandMode | CE relocation thunk; bypassed by every compiled caller |
| 800A24F0 | CE_Thunk_NameLabels | CE relocation thunk; bypassed by every compiled caller |
| 800A2504 | CE_Thunk_Profiles | CE relocation thunk; bypassed by every compiled caller |

CE code outside both programs on the 1P path:

| Address | Name | Executes as |
| --- | --- | --- |
| Main 800240FC | CE_SelectConfirmState | inlined in compiled CharacterCursor_Input (NEW CE C) |
| Main 800187CC | CE_StageForRouteOpponent | inlined in compiled CharacterSelect_TryCommit (NEW CE C) |
| 800A211C, 800A8B00, 8003FA1C, 800A2124, 80096E00, 8002DA6C | commit identity chain | 1P: compiled C (select_commit_identity); VS stage commit: CE machine code |
| Main 8002D9B4 | CE_LoadStagePickerThenMusic | CE machine code (relink site of tools/roster.py) |
| 800A8A00 -> 800A8260 -> 800A8A68 -> 800A8100 | port asset chain | CE machine code generated by the port tools |
| Main 8004F7AC (state 13) -> 800A1ACC | CE_Pool_SelectUpdate | compiled C (select_pool.c) |
| row 212, 800CB200 | select variant package | NEW CE C (tools/select_variants.py) |
| Main Frame_Begin, Xa_*, Sfx_*, Font_*, Archive_*, Bpe_*, TimTable_*, libgpu/libspu/libcd | services | external dependencies (bindings) |
