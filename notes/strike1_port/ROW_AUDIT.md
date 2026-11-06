# Strike (BAG1) archive-row audit (2026-11-02)

Goal: 8 BUST2.BIN rows for native id 24 (tex1, tex2, model, alt_tex1, alt_tex2, alt_model, fever,
stage) without growing the 501-entry TOC. A row is usable when every reader that can name it is pointed
at a byte-identical twin. Static work only (no build, no emulator, no Ghidra writes). Labels:
**Confirmed** (checked against bytes), **Likely**, **Unknown**.

Inputs: retail `extracted/USA/{SLUS_011.59,BUST2.BIN}`, the built candidate
`BAG2_build/candidate/{prelink,files}` (Heat (BAG1) build, before any Strike change). Scratch scripts are in
`notes/strike1_port/research/rows/` (`twins.py`, `callers.py`, `refs.py`, `rowrefs.py`, `rawscan.py`,
`coverage.py`, `tables.py`, `disasm.py`, `modules.py`, `dbi_leaves.py`).

## 1. Result

| Rank | Row | Twin | Readers (all of them) | Alias mechanism | Status |
|---|---|---|---|---|---|
| 1 | 152 | 151 | CharModelRows [c][P2][17] (moved table) | `ROW_ALIASES` only (CharModelRows is already in `ALIASED_TABLES`) | Confirmed |
| 2 | 154 | 153 | CharModelRows [c][P2][16] | same | Confirmed |
| 3 | 158 | 157 | CharModelRows [c][P2][13] | same | Confirmed |
| 4 | 161 | 89 | CharOverlayRows [1][P1][10] (moved table) | `ROW_ALIASES` + add `CharOverlayRows` to `ALIASED_TABLES`; **plus** remove Studio component "Capoeira - Costume 2 - P1" | Confirmed |
| 5 | 162 | 90 | CharOverlayRows [1][P2][10] | same; remove "Capoeira - Costume 2 - P2" | Confirmed |
| 6 | 500 | 499 | exe ending P1-model table 80056910[21] (not moved) | Studio data edit, 1 halfword | Confirmed |
| 7 | 468 | 409 | Stage Play ending-props table 80099C24[12..17][0] (not moved) | Studio data edit, 6 halfwords | Confirmed |
| 8 | 410 | 320 | exe ending-host table 80056808[6], [24] (not moved) | Studio data edit, 2 halfwords; **plus** remove Studio component "Pander Ending Host" | Confirmed |

Rows 0 and 1 are **not** free: both are loaded unconditionally at boot (row 1 by Game_Main 8001EC90,
`addiu a0,zero,1`; row 0 by FUN_8001F8F0 at 8001F934, `move a0,zero`, called from Game_Main 8001E8FC; row 0
is also overlay-mode table 80052CBC[5] and the zero filler of 80099C24). No other row is unread:
`coverage.py` unions every table and immediate the readers below can produce and finds every row 0..500
nameable (Confirmed for the candidate). The eight twins above are the only unclaimed byte-identical rows
(`twins.py`: retail and candidate both list exactly 89=161, 90=162, 151=152, 153=154, 157=158, 320=410,
409=468, 499=500 as still-unclaimed pairs). All 8 are needed.

Suggested assignment (the stage row must be < 256; code rows need `CODE_ROWS`; keep code out of 410 so the
Pander host row stops being a DBI row):

| Key | Row | Why |
|---|---|---|
| stage | 152 | < 256 (added-stage list byte), moved-table reader only |
| tex1 | 161 | P1 row with a TIM before the DBI_ in Capoeira's layout too (child 1) |
| tex2 | 162 | P2 row (DBI_ child 0) |
| alt_tex1 | 154 | |
| alt_tex2 | 158 | |
| model | 500 | data only (no DBI_), u16 table |
| alt_model | 410 | data only |
| fever | 468 | data only |

Any permutation is behaviour-preserving; the constraints are only stage < 256 and the integration notes in
section 4.

## 2. Every reader of BUST2.BIN rows

All entry reads go through Archive_StartRead 8001F5E8 (CdRead of `g_ArchiveToc` offset/size). Evidence that
the list below is complete (Confirmed):
- jal/j scan of every word of every code module (Main Executable, rows 2-6, every DBI_ leaf: 87-122,
  159-194, 231-245, the 12 ending-host blocks 252..485; candidate adds Select Extension row 40, CE Select
  row 43, CE Options packed pages/menus, Frida/Hamm/Pinky/Gas-O/Heat (BAG1) rows) for 8001F5E8, 8001F6C0,
  8001F720 (`callers.py`), and a raw byte scan of the whole retail and candidate BUST2.BIN for those
  encodings at any offset (`rawscan.py`: catches non-component code such as the select-variants package in
  row 212; it has none).
- No word equals 8001F5E8/8001F6C0 and no lui/addiu pair builds them, so there is no `jalr` route.
- g_ArchiveToc (8005E7F0, candidate 8005FC90) and g_Bust2Loc (8005E7D8) are read only by the TOC load
  8001F454, Archive_StartRead and FUN_8001F720. FUN_8001F720 (seek-only twin of StartRead) has no caller in
  retail, and the candidate reuses 8001F720.. for XA file-name strings. Other CdRead/CdControl callers are
  libcd file search (800418E4..) and XA control (80035748.., Title 800980B0), not archive entries (Likely,
  library code).

Readers and how their row number is produced (candidate; retail differs only where noted):

| Site | Row source |
|---|---|
| Game_Main 8001EC90 | immediate 1 |
| FUN_8001F8F0 8001F934 | immediate 0 |
| FUN_8002A6C0 8002A700 / 8002A73C | overlay mode table 80052CBC [4,6,5,3,2,0,440,440,440] |
| Fever_LoadStep 80031480 (CE: jal 80038D64 / 8004AA6C) | CharAnimBlock (moved, 8005F238); hook immediates 50, 42 |
| FUN_8003227C 800322AC | immediate 8 |
| Scene_LoadStep 800333B0 / 8003341C (CE helpers 8004A940/8004A96C, 800482B8, 8003ACCC) | LoadPortraits (moved, 8005F6F8); hook immediates 38, 39, 130, 132 |
| 80033FB8 / 800340E0 (CE hooks 80047DDC / 80047DEC) | CharOverlayRows (moved, 8005F2F8) [c][side][id]; Hamm immediates 46/47/134/136 |
| 8003409C (ending, P2 = host id 18) | 80056808[(P1 id & 0x1F) + 18*(P1 costume & 1)] (CE clamps the costume; retail used costume*18) |
| 80034198 | stage random 80056974[rand % 3] |
| 800341C0 -> 80038EBC -> AddedStage 8004F18C | stage table 80056958[stage], or the added-stage list entry byte +2 (u8 row), Frida/Hamm stage immediates 41, 49 |
| 800342B0 (CE 80048520 / 80047DFC) | ending: 80056910[(byte >> 5)*18 + id]; else CharModelRows P1; immediates 37, 48, 138 |
| 800343F4 (CE 80047E0C) | ending with P2 = host: 800568E0[12*(c&1) + (P1 id < 12 ? id : 0)]; else CharModelRows P2 |
| 80034518 / 8003452C | immediates 12, 7 |
| 8002D9C8 (CE) | immediate 43 |
| Title and Options 8008F898, 8008FF58, 800925C0, 80098870 | immediates 9, 10; constants 8009C3A8 = 11, 8009C788 = 14 (only read, never written) |
| Stage Play 80091ED0 (FUN_80091E24) | per-winner list `*(80099BDC[id]) [k]` (lists 80099AB8..80099BDC; k script-driven) |
| Stage Play 80091FB4 (FUN_80091F50) | ending props 80099C24[a0][a1], 18 x 6 u16; a0 = winner id via FUN_800240D4 (id 0 costume >= 2 -> 12) or raw winner id; a1 = 0 or the script counter 801C9E92 |
| Stage Play 800927AC | immediate 246 |
| Character Select 8009283C, 80096E4C | immediates 13, 40 |
| CE Select Assets 800A8274, 800A8A80 | immediates 212, 156 |

Dead copies (no reader in any module; lui/offset and data-flow scans, Confirmed): retail 80056778
(CharOverlayRows), 80056850 except entries [0..13] (reachable only through the 80056808 host overflow,
max index 31+18 = 49), and the old Frida-slot copy 8004A790..8004A93F (the "4A868" in earlier notes; also
`native_tables.py` line 150). The "voice table" that lists 152/154 is 80056B88: u16 sprite data after the
u8 table 80056B74 (reader 80035190, a draw call), never an archive row (no reader indexes there).
**Earlier notes that 152/154/158 are read by ending tables are wrong** (80056808 cannot reach the P2 half of
80056850, and 8004A868 is dead).

## 3. Per-row findings and exact edits

### 152, 154, 158 (P2 main-costume models of ids 17, 16, 13) - Confirmed
- Retail bytes: 152 == 151 (349552 B), 154 == 153 (340792 B), 158 == 157 (358140 B); unchanged in the
  candidate (prelink == files == retail).
- Only reader: CharModelRows (P2 model loads 800343F4 -> hook 80047E0C). Candidate table 8005F4F8 holds
  them at [0][1][17/16/13] and the costume-2/3 copies [2][1][..], [3][1][..]. `native_tables` moves this
  table and it is already in `ALIASED_TABLES`, so `finish()` rewrites every occurrence.
- Edit (`tools/native_tables.py`): add to `ROW_ALIASES` `152: 151, 154: 153, 158: 157`. Nothing else.
  Identical bytes: a P2 Michael Doi/Chichi/Columbo... (ids 13/16/17) dancer loads the P1 copy instead.

### 161, 162 (Capoeira costume-2 overlay/texture rows) - Confirmed
- Retail 161 == 89, 162 == 90; in the candidate both pairs are still identical (campaign_icons extends
  child 0 of every P1 HUD sheet by content and relayout relinks both DBI_s identically).
- Only reader: CharOverlayRows (P1 80033FB8 -> 80047DDC, P2 800340E0 -> 80047DEC). Candidate table 8005F2F8:
  161 at [1][0][10], 162 at [1][1][10] only.
- Edit (`tools/native_tables.py`): `ROW_ALIASES` += `161: 89, 162: 90`; `ALIASED_TABLES = ('CharModelRows',
  'CharOverlayRows')`. Safe: `finish()` aliases before `OVERRIDES`, and the pre-override CharOverlayRows
  holds only retail overlay rows and Frida 34/36/44/45, none of which is an alias key. (Equivalent
  alternative: `OVERRIDES['CharOverlayRows'][(1, 0, 10)] = 89`, `[(1, 1, 10)] = 90`.)
- Required alongside (not a reader, but the build breaks without it): the Studio manifest components
  "Capoeira - Costume 2 - P1" `[161,1]` and "Capoeira - Costume 2 - P2" `[162,0]` must be removed (they
  have **no** exported Ghidra edits: `ce_ghidra.read_edits()` lists 19 components with edits, none of
  them), and `ce_ghidra.overlay_identity` needs an explicit mapping for Strike's rows before its
  retail-80056778 lookup, which would otherwise name any DBI_ in 161/162 "Capoeira - Costume 2". Register
  Strike's code rows in `native_tables.CODE_ROWS`.

### 500 (Tsutomu ending P1 model, costume 2) - Confirmed
- 500 == 499 (200308 B), unchanged in the candidate.
- Only reader: ending P1 model 800342B0, 80056910[(costume)*18 + id]; 500 is entry 21 = (costume 1, id 3)
  and also (costume 0, id 21 = Pinky) because the index is not clamped. Table is not moved
  (`native_tables.py` "Not moved yet"), candidate bytes == retail; no legacy patch touches it.
- Edit (Ghidra, Main Executable data): **8005693A: `F4 01` -> `F3 01`** (file offset 0x4713A).
- Do not rely on ROW_ALIASES here (finish() only rewrites moved tables); a `ROW_ALIASES[500] = 499` entry
  is harmless bookkeeping.

### 468 (cut ending prop image, secret characters) - Confirmed
- 468 == 409 (32848 B), unchanged.
- Only reader: Stage Play FUN_80091F50 at 80091FB4, table 80099C24 [18][6] u16: 468 is [12..17][0]; 409 is
  [6][0]. The per-winner lists 80099AB8..80099BDC do not contain 468.
- Edit (Ghidra, Stage Play component, base 8008F6C0): six halfwords `D4 01` -> `99 01` at
  **80099CB4, 80099CC0, 80099CCC, 80099CD8, 80099CE4, 80099CF0** (component offsets 0xA5F4, 0xA600, 0xA60C,
  0xA618, 0xA624, 0xA630). Candidate bytes == retail; no patch touches the range.

### 410 (Pander ending host = copy of Heat's host 320) - Confirmed
- 410 == 320 (219720 B); both relinked identically in the candidate.
- Only reader: 8003409C, 80056808[id + 18*(c&1)]: [6] and [24] = 410 (Pander, both costumes; also P1 id 24
  costume 0, i.e. Strike himself if he ever reached the host show).
- Edit (Ghidra, Main Executable data): **80056814: `9A 01` -> `40 01`** and **80056838: `9A 01` -> `40 01`**
  (file offsets 0x47014, 0x47038).
- Required alongside: remove Studio component "Pander Ending Host" `[410,0]` (no exported edits). Note
  `ce_ghidra.overlay_identity` reads the **current** exe's 80056808, so after the edit a DBI_ left in row
  410 would be "Unmapped code overlay": keep code out of 410 (model/fever data there is fine).

## 4. Integration notes

- **Rows >= 256:** the only byte-wide row store seen is the added-stage list (entry +2, `lbu a0, 2(a0)`
  in the AddedStage path; `added_stages.strike1_row()` already refuses >= 256). Every other consumer is a
  u16 table (CharOverlayRows, CharModelRows, CharAnimBlock, LoadPortraits, ending tables, Stage Play props
  and lists) or a 16-bit immediate, and `native_tables.finish()` packs 2-byte tables with `<H`. So the stage
  row must be 152/154/158/161/162; 410/468/500 are fine for model, alt_model and fever.
- **Tests:** the Gas-O/Heat tests assert `ROW_ALIASES[row] == row - 1`. That holds for 152/154/158/500 but
  not for 161 (89), 162 (90), 468 (409), 410 (320); `test_strike1_port` must check the twin explicitly.
  `build_*` scripts assert `retail[a] == retail[t]` for every ROW_ALIASES pair: all eight pairs pass.
- The unmoved-table edits (500, 468, 410) are three Studio data adjustments (Main Executable x3 halfwords,
  Stage Play x6). A port test should assert those tables no longer name the reused rows.
- Out of scope but noticed (Unknown impact): in ending mode the host/props/P1-model indexes are not bounded
  for ids >= 19 (80056808[id + 18*(c&1)] reads 80056850 for odd costumes; 80056910[c*18 + id];
  80099C24[id] past its 18 rows). Added characters are said to take the credits-only ending; verify that
  path never loads these for id 24.
