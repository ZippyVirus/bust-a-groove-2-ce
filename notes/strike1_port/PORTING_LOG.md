# Strike (BAG1) port log (native id 24, BAG2 Strike template)

Started 2026-11-02 (Claude, primary checkout, branch `gaso-port`, not committed). Labels: **Confirmed**
(checked), **Likely**, **Unknown**. Shared rules: docs/PORTING_BAG1.md, section "BAG1 version of a BAG2
character" (Heat (BAG1) is the precedent; its tools `tools/heat1_*.py` are the reference).

## User decisions (2026-11-02)

- Port BAG1 Strike and his BAG1 stage.
- **Japanese** song and **Japanese** character model: the JP model has an animation that differs from
  the American version.
- Everything else follows the Heat (BAG1) precedent: a native id on the BAG2 character as template,
  picked as Strike's variants 03/04 (`tools/select_variants.json` already lists them, gated on
  `port:Strike (BAG1)`), his stage right after BAG2 Strike's in the stage ring, 1st Groove labels.

## Constants (fixed for every part of the port)

| Piece | Value |
|---|---|
| Native id | 24 (`native_tables.STRIKE1`), template BAG2 Strike (id 1) |
| BAG1 id | 1 (song, chart and BAG1 table index) |
| Sources | BAG1 JP (`extracted/BAG1_JPN`, exe `SLPS_012.32`): `PLAYER1/P_STRIA1.DFS`, `PLAYER2/P_STRIA2.DFS`, `PLAYER3/P_STRIA3.DFS`, `PLAYER4/P_STRIA4.DFS`, `XA/DANCEXA1.XA` ch 1 |
| BAG2 Strike rows | tex 107/108 (costume 2: 179/180), model 143 (costume 2: 215), Fever row 30 (CharAnimBlock[1][0]), name voice 0x3010/0x3011, FeverClipCount 5 |
| Archive rows | `native_tables.STRIKE1_ROWS`, the last eight byte-identical rows: tex 161/162, alt tex 154/158, model 500, alt model 410, Fever 468, stage 152 (`ROW_AUDIT.md`). The first plan, growing the directory to 511 entries, was dropped: the relink shift is frozen (`docs/PORTING_BAG1.md`) |
| Stage | stage id 18, row 152, Debug marker 0x92, added-stage identity 0x18, ring slot 5, right after BAG2 Strike's stage 1 |
| Song | BAG1 JP `DANCEXA1.XA` ch 1 (2476 sectors) -> `BUST2_03.XA` ch 1 = XA track 17 (a filler Fever copy, 3395-sector channel) |
| SFX ids | 0x26xx (Pinky 0x23xx, Gas-O 0x24xx, Heat (BAG1) 0x25xx) |

## JP vs USA files (Confirmed, byte comparison)

| File | Children that differ |
|---|---|
| `P_STRIA1` (8 children) | 1, 2 (BAG1 2D art: never used), 3 (DBI_ overlay: JP body 0x1532 / bss 0x752, USA 0x1522 / 0x742; a different compile), 5 (second model TIM) |
| `P_STRIA2` | 0 model (JP 59772 B, USA 59948 B); child 1 clips identical |
| `P_STRIA3` | as A1 (child 4 = costume-2 TIM is the same in both regions) |
| `P_STRIA4` | 0 costume-2 model (JP 51724, USA 51828); clips identical |
| `ST_STRI` | 0 DBI_ only (JP 5023, USA 4887); textures, model, camera identical |

So the JP-only animation is not in the clips: it is the model, its second TIM and the overlay code
(which drives hand codes / props).

## Status

Runtime results and limitations: `HANDOFF.md`. Overlay: `OVERLAY.md`. Stage: `STAGE.md`. Row evidence: `ROW_AUDIT.md`.
