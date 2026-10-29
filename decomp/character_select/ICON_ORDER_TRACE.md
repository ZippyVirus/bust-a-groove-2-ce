<!-- MANUALLY MAINTAINED. Values read from the CURRENT workspace (live Studio bytes,
     2026-10-21, identical to baseline + patches/ghidra/edits.json). -->
# Icon order, end to end

## The chain in one line

**screen position** → cell in `Select_Grid_ObjectIDs` → **value = object id + 1** →
`g_SelectIconGroup.icon[object]` (position + links + UV) → `Select_PortraitSprites[object]`
(portrait), `Select_NameLabels[object]`, `Select_Profiles[object]`, `Select_PanelColors[object]` →
**`g_PlayerCharacter[side] = object`** (then CE fix-ups for objects 18–23).

Only the first arrow depends on the screen position. Everything after it is keyed by
object id, which for 0–17 *is* the game's character id.

## Step by step

1. **Screen position → grid cell.** Positions are counted left to right from the
   upper-left icon. Position *n* is the *n*-th non-zero value in the 6×4 table
   `Select_Grid_ObjectIDs` (Select Extension `0x800A2800`, `short[7][4]`, the 7th row is
   the zero sentinel). The Studio helper `BAG2CE_IconSprite` uses the same rule
   and reads the live table.
2. **Grid cell → object.** `IconGrid_Initialize` (`80092274`) loops over objects
   0..23 and, for object *n*, finds the cell holding *n*+1. That cell decides the
   icon's screen position (`x = -92 + 47*col`, `y = 28*row`, relative to the group
   origin at x=256, y=44 in VS) and its four links (`link_up/down/left/right`
   = neighbouring cell values).
3. **Object → icon image.** `Select_Icon_UV[n]` (`0x800A2840`) gives the 44×28
   rectangle in the 24-icon atlas page (VRAM 960,0; every icon's tpage is forced
   to 15 by `CE_IconGrid_InitWrapper`).
4. **Object → portrait.** `Portrait_Upload` (`80092100`) copies
   `Select_PortraitSprites[n]` (`0x800A2900`, filled at load) into the player's VRAM
   slot whenever that player's cursor moves.
5. **Object → name, profile, tint.** `NameLabel_Draw`, `Profile_FormatText` and the
   panel routines index `Select_NameLabels`, `Select_Profiles`, `Select_PanelColors`
   by *n*.
6. **Object → character identity.** The commit routines store
   `g_PlayerCharacter[side] = cursor.index` (= *n*) at `0x8005FB90/94`, and the costume
   chosen with Cross/Circle at `0x8005FB58/59`. CE then rewrites: *n* ≥ 19 → 0 (Heat,
   costume 0); *n* = 18 → 0 with costume `(c & 1) | 2` (Frida).

## Current table (live values)

| Pos | Row,Col | Value | Object | Character (0–11 Confirmed by stage-name order; 12–17 Likely) |
| --- | --- | --- | --- | --- |
| 1 | 0,0 | 1 | 0 | Heat |
| 2 | 0,1 | 3 | 2 | Comet |
| 3 | 0,2 | 6 | 5 | Shorty |
| 4 | 0,3 | 2 | 1 | Strike |
| 5 | 1,0 | 4 | 3 | Tsutomu |
| 6 | 1,1 | 11 | 10 | Capoeira |
| 7 | 1,2 | 10 | 9 | Bi-O |
| 8 | 1,3 | 9 | 8 | Hiro |
| 9 | 2,0 | 8 | 7 | Kitty-N |
| 10 | 2,1 | 5 | 4 | Kelly |
| **11** | **2,2** | **13** | **12** | Columbo (Likely) |
| 12 | 2,3 | 12 | 11 | Robo-Z Gold |
| **13** | **3,0** | **7** | **6** | Pander |
| 14 | 3,1 | 14 | 13 | Sushi Boy (Likely) |
| 15 | 3,2 | 17 | 16 | McLoad (Likely) |
| 16 | 3,3 | 15 | 14 | Chichi and Sally (Likely) |
| 17 | 4,0 | 16 | 15 | Michael Doi (Likely) |
| 18 | 4,1 | 18 | 17 | Hustle Kong (Likely) |
| 19 | 4,2 | 19 | 18 | Frida (CE; stored as Heat costume 2/3) |
| 20–24 | 4,3 … 5,3 | 20–24 | 19–23 | Heat test cells (stored as Heat costume 0) |

Names for 0–11 follow the order of the stage-name strings in Character Select
(`HEAT`, `STRIKE`, … `ROBO-Z GOLD` at `8008F6D4..`, one stage per character).
Names for 12–17 come from `tools/ce_ghidra.py` `NAMES` (loader-table order) and
were not runtime-verified here, as `notes/CHARACTER_SELECT_ICONS.md` also warns.

## Both players' cursors

P1 and P2 each have a `SelectCursor` (`80096EFC`, `80096F1C`) pointing at the same
icon group. Each stores only an object index. Movement (`CharacterCursor_Input`)
reads the *current icon's* links (and the up/down neighbours' left/right links for
diagonals), so both cursors navigate the same grid independently. Each frame,
`Cursor_MarkIcon` sets bit 0 (P1) or bit 1 (P2) in the icon's `cursor_bits`, and
`IconGrid_Draw` draws the shared frame with a 1P/2P tag for each set bit. Both
cursors may sit on the same object; the later decider gets the other costume
when both chose the same object/costume (`Selection_ApplyMirrorCostume`).

## Special entries

- **Locked** (save flags; objects 6, 11–17 can be locked): `unlocked_mask` bit clear →
  the icon shows the locked tile (44,168) for objects < 19, links skip over it
  (negative links resolved in the same direction), and the cursor cannot move onto
  it. Confirming additionally needs `selectable_mask` (in Dance View, game type 4,
  this is the Dance View completion flags instead).
- **Hidden**: there is no separate hidden state. An object absent from the grid is
  still built and drawn — at the group origin (0,0 relative), because its position
  is never written. Removing a value from the grid is therefore not a way to hide
  a character.
- **Frida (object 18)**: always unlocked (`0xFC07FF` includes bit 18), portrait
  from the row-40 package, name label sheet 1 at v=226, profile "FEMALE" with `???`
  values, panel colour copied from Heat, stored as Heat costume 2/3 by the main-exe
  CE routine. The mirror-group lookup reads past its 18-entry table for objects
  18–23; for object 23 the word read is `1`, Strike's group, so Strike and the
  last Heat test cell count as the same dancer for the costume-flip rule (quirk).
- **Heat test cells (19–23)**: always unlocked, Heat portrait/colour/name/profile
  copies, never get the locked tile (the override stops at 19), stored as Heat
  costume 0 by `CE_Select_StoreFixup_Range`.

## Exchanging screen positions 11 and 13

Position 11 is cell (2,2) holding **13** (object 12); position 13 is cell (3,0)
holding **7** (object 6, Pander). Swapping them needs **only the grid swap**:

- `0x800A2814` (row 2, col 2): `13` → `7`
- `0x800A2818` (row 3, col 0): `7` → `13`

(Select Extension file offsets `0xA814` and `0xA818`; two little-endian halfwords.)

Why nothing else is needed: positions and links are rebuilt from the grid every
time the screen opens; UV, portrait, name, profile, colour, unlock bit and the
stored identity all follow the object, not the position; the cursor start
position is the last chosen object; `BAG2CE_IconSprite` reads the live grid.

Things that will look different, by design: the icon *images* move with their
characters, and diagonal/edge navigation around the two cells follows the new
neighbours. Documentation that lists positions (`notes/select_icons/mapping.json`,
`notes/select_icons/HANDOFF.md`) would be out of date. This analysis is static;
the swap has not been made or runtime-tested.

## Readable C for this table

```c
/* Select Extension 0x800A2800, current values (object id + 1; 0 = empty). */
static const s16 Select_Grid_ObjectIDs[7][4] = {
    {  1,  3,  6,  2 },   /* Heat, Comet, Shorty, Strike                   */
    {  4, 11, 10,  9 },   /* Tsutomu, Capoeira, Bi-O, Hiro                 */
    {  8,  5, 13, 12 },   /* Kitty-N, Kelly, [object 12], Robo-Z Gold      */
    {  7, 14, 17, 15 },   /* Pander, [object 13], [object 16], [object 14] */
    { 16, 18, 19, 20 },   /* [object 15], [object 17], Frida, Heat test    */
    { 21, 22, 23, 24 },   /* Heat test x4                                  */
    {  0,  0,  0,  0 },   /* sentinel: ends downward navigation            */
};

/* Object id shown at a 1-based screen position, or -1. Same rule as the
 * BAG2CE_IconSprite helper. */
int ObjectAtScreenPosition(int position)
{
    int r, c, seen = 0;
    for (r = 0; r < 7; r++)
        for (c = 0; c < 4; c++)
            if (Select_Grid_ObjectIDs[r][c] != 0 && ++seen == position)
                return Select_Grid_ObjectIDs[r][c] - 1;
    return -1;
}
/* ObjectAtScreenPosition(11) == 12, ObjectAtScreenPosition(13) == 6. */
```

The editable C build input for the per-object tables is
`readable/select_extension/select_extension_tables.c`. Run **Build Edited C.cmd**
with Studio open to compile, sync and build it. The table exporter writes a
separate snapshot under `raw/tables/`. See `../../docs/C_SOURCE_WORKFLOW.md`.
