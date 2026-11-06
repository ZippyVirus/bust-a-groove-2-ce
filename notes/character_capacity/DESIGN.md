# Character capacity: design (2026-11-02)

Brief: `HANDOFF.md`. Requirement update from the user, same day: "well more than 7 characters need to be
implemented", so the 5-bit id must stop being a ceiling. This file records what was measured, what was chosen and why.
Scripts behind the numbers: `notes/character_capacity/research/`. Status of each step: `HANDOFF.md`, Results.

Evidence labels: **Confirmed** (read from current bytes or measured), **Likely**, **Unknown**.

## 1. The handoff's limits table, checked

Reference image: `BAG2_build/tests/strike1`. Rebuilding it into `BAG2_build/tests/capacity_base` reproduced BIN sha256
`af17ab3d...50fa` in about 2 min (gate 284 tests), so a byte-identical refactor can be proved.

| Limit | Handoff | Checked | Notes |
|---|---|---|---|
| Archive rows, RAM 8005E7F8 (linked 8005FC98), 0xFB0 B | 0 free | **Confirmed** | 501 rows. Copy at 8001F59C. Only 8001F454 and 8001F5E8 read it |
| Archive offsets | sector-aligned, 50,236 sectors, largest row 253 sectors, 517,844 B | **Confirmed** | 0 odd offsets, no empty row. Rows 238..240 are the largest |
| Exact-size readers | row 13 known | **Confirmed**, `size_users.py` over every module: Character Select 8009284C (row 13: places its decompression buffer) and Title 8008F8A8 (rows 9, 10, both multiples of 16). Other hits are tail-call artefacts of the scan | Rounding to 16 B moves row 13's buffer by 4 B and changes nothing else |
| Data area | 16 B free of 0x14A0 | **Confirmed**: `layout()` = 0x1490 | One id costs about 120 B in the data area, 205 B counting homes |
| Relink shift | frozen 0x14A0 | **Confirmed** | Kept |
| Packed byte | 5-bit id, 3-bit costume | **Confirmed**, 85 direct lui-based references (69 Main, 10 Game Flow, 4 Mode 1, 2 Stage Play). Built from `g_PlayerCharacter` 8005FB90 (a whole word per side) and `g_PlayerCostume` 8005FB58 | Key finding: the id is wider than 5 bits until it is packed |
| Save | 0x94 in 152-byte slots | **Confirmed**, but +0x92/+0x93 hold the P2 remap, so only the 4 B past the struct are spare, and struct copies do not carry those. `cleared[25..31]` are unused bytes inside the struct | |
| Pool entries | object 0, 1 only; `+0x91` bit 7 free | **Confirmed** in `select_pool.c` | Not used: `cleared[27]` holds six entries, see section 5 |
| Added-stage list | 5 of 8 | **Confirmed** | Left as is |
| Stage ring | 19 | **Confirmed**. The stage availability mask is also u32: stage ids stop at 31 | |
| Route remap | 19..24 per port | **Confirmed**: one immediate at 800187B4 and 800187D0 | Now covers routes 19..127, once |
| Campaign icons | full | **Confirmed**. Unknown routes fall through to record 12, the '?' icon | Now a call into the roster code |
| Select grid | 24 objects, variants unlimited | **Confirmed** | See Q1 |
| XA | "check which remain" | **Measured**, `xa_channels.py`: section 6 | |
| Disc | not in the table | 271,408 sectors used. 74 min = 333,000, 80 min = 360,000. `DUMMY.BIN` (13,500 sectors) is still on the disc | |

## 2. Who consumes an identity

| Consumer | Width today | In a match? | What the chosen design does |
|---|---|---|---|
| `g_PlayerCharacter[2]`, `g_PlayerCostume[2]` | word, byte | set before, read during | Holds a roster id until the scene load, then the slot id |
| Packed bytes 8008A318/9 | 5+3 bits | yes, 85 sites | Unchanged. Holds slot id plus costume |
| Actor +4 id, +6 costume | bytes | yes | Unchanged, sees the slot id |
| 25 per-id tables (`native_tables.TABLES`), 705 reader sites, 3,267 rewritten index words | strides fixed at link | yes | Unchanged. Gain two rows, filled at load |
| Overlay [side][id] pointers | 7 tables | yes | Part of the record |
| `cleared[32]` and Dance View | one byte per id | written at campaign end | Bytes 25, 26 are slot bytes the native code may write and nothing reads. Roster ids have no cleared flag; ports are already ORed in by `select_grid.c`, and Dance View offers no identity variant |
| Route table 4 x 17 | u8, signed reads in places | no | Route value = roster id, so at most 127 |
| Pool | u32, 24 objects + 8 entries | no | Registry table of entries. **8 entries stay the limit** until a second word exists |
| Select objects, variants | 24 objects, `signed char` identity | no | A variant's identity may be a roster id, at most 127 |
| Added-stage identity byte | u8, compared with `packedP2 & 0xDF` | load only | List unchanged. A miss falls to the roster path, which uses `g_Roster[1]` |
| Debug stage select marker | `marker - 13 < 6` | no | Stage 19 up maps to roster 32 up (`select_flow.c`) |
| Mirror rules | compare id | no | `Roster_Bind` flips P2's costume for the same roster character in the same costume |
| Campaign icon | byte table in code, full | load | Falls back to `Roster_MapIcon`: a record byte per roster id, '?' by default |
| Ranking | Title display | no | **Unknown**: audit before shipping a roster port. Slot ids must not reach a saved score record |
| Ending | indexes by id, not bounded for ids >= 19 | no | **Limit**: see section 7 |

## 3. Options for the id wall

**A. Widen the id everywhere (16-bit ids).** 85 packed-byte sites, 705 table readers, the actor's byte fields read by compiled code and by every overlay, and every
table's RAM grows by about 205 B per character: 8 KB for 40 more characters, when the data area had 16 B. The save struct also changes. Highest risk, and it does not fit in RAM anyway. **Rejected.**

**B. Replace per-id tables with one pointer per character into the character's package.** Removes RAM growth, but rewrites all 705 reader sites, including compiled overlays and retail
code that indexes twice in one expression. Clean in a rebuild, large and risky here, and it still needs a roster id somewhere. **Rejected.**

**C. Loaded slots (chosen).** Only two dancers exist in a match. Ids 25 and 26 become slots: P1 dances as id 25 and P2 as id 26, whichever character was picked. A roster character (id >= 32) keeps a
small record on disc, and when a scene loads, the record's values are written into the slot's rows of the ordinary tables. Every native reader keeps indexing `table[id]` with a small id,
and nothing in match code can tell. Ids 0..24 stay as they are: no port moves and no frozen Studio baseline changes.

| | A widen | B pointers | C slots |
|---|---|---|---|
| Reader sites changed | 705 + 85 + overlays | 705 + overlays | 0, plus a call at the start of `Scene_LoadStep` |
| RAM per added character | 205 B | 4 B | 0 |
| RAM once | - | - | about 270 B of rows, 1,200 B of code, 4 B of state |
| Roster limit from identity | 65,535 | 65,535 | 127 (byte, signed reads of routes) |
| Risk to existing ports | high | high | none by construction: ids 0..24 take the old path |

The path activates only for an id >= 32. **Ids 27..31 are deliberately unused:** roster numbering starts at 32 so a roster id can never equal a slot id in the mirror comparison in `Match_Prepare`.
They could still become fixed ids, at 120 B each in the data area, if a reason appears.

### How it runs

1. Selection and routes store a roster id in `g_PlayerCharacter[side]`, as they already store any id.
2. `Scene_LoadStep(0)` runs `Roster_Bind` first, through a jump in its first instruction (`roster.c`, `tools/roster.py`). For each side that is not 0xFF and has an id >= 32: read the record if the slot does not hold it already,
   copy its blocks, remember the character in `g_Roster[side]`, set the slot id, recompute the packed byte. If both sides are the same roster character in the same costume, P2's costume flips.
3. Everything after that sees ids 25 and 26. Retry does not reload, so the slot stays valid. A later campaign node rebinds only a side whose character changed.

The read is synchronous. Every caller has stopped XA first (`Match_Prepare` case 0, VS and Practice the same way). Runtime reached the first beats in every mode tested; nobody has listened to it.

The record is one sector, generated at link time: a header (stage directory entry, per-frame call, track, block counts) and self-describing blocks, `{u32 dest, u16 length, bytes}`.

## 4. Archive rows

RAM directory: **u16 sector, u16 size in 16-byte units** per row (largest row 1,048,560 B; file limit 65,535 sectors, 134 MB, now 103 MB). On disc the directory stays 8-byte entries, so `children()`, Studio spans and every
tool keep working. Row 0 moves to the end of the file so the header can grow over its old sectors (room for 4,607 rows); no other row moves.

**Row window (found while sizing, this replaced the plain plan).** Plain rows gave 27 ports at most, and with the bind code in the freed RAM only about 10. Instead:

- The RAM directory is 568 rows: 501 retail, 56 records (501..556), 11 **window rows** (557..567).
- A roster character's own rows have numbers from 568 up. They exist only in the file's directory. The boot copy stops at 568.
- The table rows of a slot name window rows. The record's blocks write the character's real sector and size into those window entries, and a stage's entry into the stage window. `Archive_StartRead` needs no change, because a window row is just a row.

So a roster character costs **one** RAM directory row however many rows it has on disc. The slot keeps 0xFB0 bytes:

| Use | Bytes |
|---|---|
| Directory, 568 rows x 4 | 2,272 |
| Freed: `CharDanceBytes` at 27 rows | 432 |
| Freed: pool entries, roster icons | 72 |
| Freed: roster code | 1,208 |
| Freed: spare | 24 |
| Freed: select cells | 8 |

Freed RAM lies above the end of initialised data, so using it needs two things a rebuilt executable would have: the image grows to cover it (0x4F800 -> 0x50800; BSS in between stays zero in the file), and the startup clear at 80038270 starts after it.

## 5. The rival pool and old cards

`pool_entries` in the registry: `[family object, route value]`, in pool-bit order, written at link into the freed RAM. Bit 24 + k is entry k, as before for Heat and Strike. Entries 2..7 are saved in `cleared[27]` bits 0..5: no id uses that byte, old cards hold it as zero, and zero means "not in the pool", which is
what the first two entries already mean on a card without them. The version byte and the record's layout do not change, so **an old card needs no migration**. One side effect: the card merge ORs cleared bytes, so an entry removed on one card could reappear after merging with another. The other save data needs nothing, because roster characters have no cleared flag.

## 6. Other limits sized for the roster, with numbers

| Limit | Number | Binds at | Note |
|---|---|---|---|
| Roster ids | 32..87, by record rows | **56 characters** | Ids could reach 127 with more record rows, at 4 B of RAM each |
| Disc-side rows | 4,607 file rows | about 570 characters | |
| BUST2.BIN | 134 MB by the u16 sector, now 103 MB | about 20 characters at 1.5 MB each | Assets decide; the unit could double |
| XA tracks in tables | 224 | | No table change needed |
| XA free now | tracks 16 and 19 (filler copies, duration entry 1) | **2 more songs with no disc growth** | Measured |
| XA silent channels | 89, all in the short BUST2Exx ending files; extending a file is designed, **not built or tested** | | Each is a usable track number with duration and level entries. A channel plays only as long as its file, so a song needs that file extended with empty interleave; no code or table change |
| Disc, 74-min CD-R | 61,592 sectors free, 75,092 without DUMMY.BIN | **about 23 songs** | 2 free tracks + 3 extended files x 7 channels at about 24,000 sectors each |
| Disc, 80-min CD-R | 88,592 free, 102,092 without DUMMY.BIN | **about 30 songs** | An emulator image is bounded only by the 89 channels |
| Stage ids | 32, u32 availability mask | **13 more stages** (19..31, roster 32..44) | Later characters must share a stage or the mask must grow |
| Stage ring | 32 slots | 13 more | `tools/stage_ring.py` derives every site at link; ring in the registry |
| Pool entries | 8, 2 used | **6 more random rivals** | A second word is needed beyond that. Characters outside the pool are still playable and can be fixed rivals |
| Select grid | 24 objects, 3 reserved | **3 more cells** | Variants unlimited. Q1 |
| Campaign icons | '?' by default | | A record byte per roster id exists; art for a real icon goes in the shared sheet (`campaign_icons.py`) |
| SFX ids | 0x27xx onward, u16 | 216 | No wall |

**Resulting roster limit: 25 ids + 56 roster characters = 81 identities.** On a real CD the practical limit is songs, about 23 to 30 unless ports share songs, and stages at 13 more unless they share.

## 7. Limits this does not remove, and bugs found

- **The ending viewer hangs on Gas-O (id 22), on the unchanged reference image as well.** Black for at least 170 s at 2x speed, game state 27, packed 0x16/0x12. Pander's ending plays through (state 27 for about 100 s, then the title), first run since the rows moved. Natives-with-own-id ports are the affected class; Pinky, Heat (BAG1) and Strike (BAG1) were not run. The ending tables are not bounded for ids >= 19 (`notes/strike1_port/ROW_AUDIT.md` s4). **A campaign finished as a native-id or roster character may hang the same way.** Not fixed; it needs its own decompilation of the ending flow.
- **The ending viewer does not reach a roster character**: picking Gas-O's id 32 variants stored 0x16 (id 22), because the viewer's commit path skips the variant identity. So a roster ending has not run at all.
- **A VS rematch opened the select cursor off the grid (fixed).** Select reopens its cursors from the stored characters. Strike (BAG1), id 24, did this on the reference image: cursor 24, garbage portrait. The commit now remembers the cell and `Roster_SelectOpen` restores it for ids >= 19. Confirmed by run for Strike and for id 32. Pinky, Gas-O and Heat (BAG1) take the same path, but were not run through a rematch.
- **Dance View** offers no identity variants, as for ids 23 and 24.
- **Ranking**: not audited for slot ids.
- **Save bytes 25, 26**: native code may set them at a campaign's end. Harmless, since nothing reads them.

## 8. One port record (byte-identical step)

`tools/bag1_ports.json` gained `native_ids` (Pinky, Gas-O, Heat (BAG1), Strike (BAG1): id, template, rows, twins, overlay module, overrides), `added_stages`, `stage_ring`, `pool_entries`, and `roster`, empty today. Pinky is not in `ports` because `ports` means gate-registered and she predates that; adding her would change what `select_variants` treats as finished, so she stays out and the new section carries her. `tools/port_registry.py` reads it, and `native_tables`, `added_stages`, the relink and `stage_ring` derive from it. Per-port names (`N.GASO_ROWS`, ...) stay available for existing tests. The build's bytes came out identical to the reference.

Link-time ring: with the ring Studio already holds, `stage_ring.install` changes nothing; a longer ring rewrites the tables and all 24 counted sites at link.

A test-only fixture (`BAG2CE_PORT_FIXTURE`, `BAG2CE_SELECT_VARIANTS`) adds a throwaway character without registering or shipping it; `ce_build.py` refuses it without `--out`.

## 9. Questions for the user

**Q1. How should a roster larger than the grid be presented?** There are 24 cells, 3 reserved. Options: (a) new characters are L1/R1 variants of an existing family, available today but it puts unrelated characters under one cell; (b) use the 3 reserved cells, then (a); (c) a second page of the select grid, which needs new select-screen work. Nothing built so far depends on the answer, since a variant's identity may be any roster id. The test uses (a) under Gas-O.
