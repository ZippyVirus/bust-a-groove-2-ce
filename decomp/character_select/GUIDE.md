<!-- MANUALLY MAINTAINED beginner guide. -->
# Reading the character select screen: a beginner's guide

You do not need to read MIPS to follow this screen. Use the readable C in
`readable/` to understand *what* happens, and Ghidra to see *where* it lives and
to make byte edits. When the two disagree, Ghidra and the bytes win.

## 1. Open the two programs

1. Double-click `Open BAG2 CE.cmd`. Studio opens with the **Character Select**
   CodeBrowser.
2. In the project window, **CE Workspace → Character Select** is the retail screen
   (plus a little CE code). **CE Workspace → Select Extension** holds the CE tables
   and helpers. Open both; switch between them with the CodeBrowser tabs.
3. In each program open **Window → Symbol Tree** and expand *Functions* and
   *Labels*. Every name below is there. Press **G** and type a name or address to
   jump. **Window → Data Type Manager → BAG2CE_Select** holds the structures.

## 2. Look at these first

| Order | Program | Name | Why |
| --- | --- | --- | --- |
| 1 | Select Extension | `Select_Grid_ObjectIDs` | the screen order (value = object + 1) |
| 2 | Character Select | `IconGrid_Initialize` | turns that table into 24 icons with positions and links |
| 3 | Select Extension | `Select_Icon_UV` | which atlas tile each **object** shows |
| 4 | Character Select | `CharacterCursor_Input` | how a cursor moves and confirms |
| 5 | Character Select | `CharacterSelect_TryCommit` | where the choice becomes `g_PlayerCharacter` |
| 6 | Character Select | `SelectStateHandlers` | the 7 screen states |
| 7 | Character Select | `g_SelectScreen` (data) | state, timers, unlock masks |

Then read `ICON_ORDER_TRACE.md` for the full position → character chain.

## 3. Follow the flow

**Initialization** — `CharacterSelect_Init` (`8008F76C`):
loads entry 13 (`SelectAssets_Load`), loads the Select Extension and stage picker
(`CE_Select_LoadRow40` → `CE_Select_LoadIconsAndDescriptors` → main exe → music),
builds the unlock masks (`CharacterSelect_LoadUnlocks`), builds the grid
(`CE_IconGrid_InitWrapper` → `IconGrid_Initialize`), places the grid
(`IconGroup_SetPosition`, the three `GridY_Setter` labels give y=44).
Readable C: `readable/character_select/select_flow.c`, `select_grid.c`, `select_assets.c`.

**Every frame** — `CharacterSelect_Update` (`8008F9B0`) runs the exit fade check
and calls `SelectStateHandlers[g_SelectScreen.state]`:

| State | Handler | What the player sees |
| --- | --- | --- |
| 0 | `SelectState_Setup` | cursors placed on the last characters |
| 1 | `SelectState_Choosing` | moving cursors, command mode, Start = challenger (1P) |
| 2 | `SelectState_IconsFlyOut` | icons fall away, stage panel slides in (VS) |
| 3 | `SelectState_StageSelect` | stage ring, preview, name |
| 4 | `SelectState_IconsReturn` | Triangle in stage select: icons come back |
| 5 | `SelectState_ExitFade` | fade out to the next game state |
| 6 | `SelectState_Challenger` | "new challenger" slide into VS |

**Input** — `CharacterCursor_Input` (movement, Cross/Circle confirm and costume),
`CommandMode_Input` (Up/Down mode, confirm), `StageCursor_Input` (stage ring).
Readable C: `select_cursor.c`, `select_stage.c`. Pad bits are named in
`bag2_select_types.h` (`SelectPadBit`).

**Drawing** — `IconGrid_Draw` + `IconGrid_DrawCursor` (grid and frames),
`PlayerPanel_Draw` (portrait, tag, name, tint), `Profile_Draw` (1P card),
`Heading_Draw`, `StagePanel_DrawPreview/DrawName`. Low-level packet builders are in
`select_draw_helpers.c`. Readable C: `select_panels.c`.

**Selection** — when both cursors are decided, `CharacterSelect_TryCommit`
applies the mirror-costume rule and stores the choice; VS goes to the stage select,
whose `StageSelect_TryCommit` stores the stage. Both end in the CE fix-up chain
(objects 18–23) and `SelectState_BeginExit`. `CONNECTIONS.md` draws the chain.

## 4. Typical edits and where they go

| I want to… | Edit | Notes |
| --- | --- | --- |
| reorder icons | `Select_Grid_ObjectIDs` | grid-only; see `ICON_ORDER_TRACE.md` |
| change an icon image | `Select_Icon_UV[object]` or run `BAG2CE_IconSprite` | by object, not position |
| move the grid | `BAG2CE_GridPosition` | edits the three `GridY_Setter` immediates and the x origin |
| change a profile/name/tint | `Select_Profiles` / `Select_NameLabels` / `Select_PanelColors` | by object |
| change what a cell stores | the commit routines or `CE_Select_StoreFixup_Range` | code edit; test carefully |

Then run **BAG2CE_BuildCandidate** and cold-boot the candidate, as described in
`docs/GHIDRA_WORKFLOW.md`. Renames and comments never change the game.

## 5. Reading the C honestly

- `readable/` is **hand-written from the decompiler output and the instructions**.
  It explains behaviour; it does not compile and is not guaranteed equivalent.
- `raw/studio/` is exactly what Studio's decompiler shows today.
  `raw/linked/` comes from a throwaway image where the CE thunks are followed
  inline, so the relocated tables appear by name.
- "Confirmed", "Likely" and "Unknown" mark evidence strength everywhere
  (`symbols.csv`, plate comments, C comments).
