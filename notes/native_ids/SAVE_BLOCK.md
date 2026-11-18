# Save block for native ids (design, 2026-10-27)

Status (2026-10-27, later): implemented in tools/save_block.py with a revised plan (see "Implementation"). Card load conversion verified at runtime; save, Options and ranking not yet runtime-tested.

## Why it is needed (Confirmed by disassembly)

`Campaign_RecordClearUnlocks` (Game Flow 800968CC) runs when a campaign's final
node is won. It sets `0x8004F66F + g_PlayerCharacter[side]` (save +0x1F + id, the
"cleared" / Dance View flags, 18 slots) at 800968F4..80096910. For ids 19, 20 and
21 that byte is +0x32, +0x33, +0x34: the route-cleared flags +0x31[4]. A native
character finishing ONE PLAYER would therefore corrupt the save.

## Current layout (0x84 bytes at 8004F650; the card stores 0x80)

| Offset | Field | Users (audit, `saveaudit.py` method) |
| --- | --- | --- |
| +0x00..+0x10 | settings words; card copy loops step 16 bytes | exe 80023A68.., 80024280.. (8 x 16 copy) |
| +0x12/+0x14/+0x16 | settings | exe save/load paths, 80022BF8 |
| +0x17..+0x1E | unlock flags (Pander, Robo-Z, ids 12..17) | exe merge loop x8, Title/Options, Character Select 800926B8 |
| +0x1F..+0x30 | cleared[18] (also Dance View flags) | merge loop x18, Game Flow 800968F4, Title 80098920 |
| +0x31..+0x34 | route cleared[4] | merge loop x4, Game Flow 80096920 |
| +0x35/+0x36/+0x37 | CE bytes (random select, pool, flags) | exe 8002EF7C.., 8002ECF4, Select Extension |
| +0x38..+0x7F | ranking 6 x 12 | exe 800244E8.. (indexed), Title |
| +0x7C | (inside ranking area) | Stage Play 800952A4, Game Flow 80096DA8 |
| +0x80 | "loaded" flag (not on card) | exe 8002433C, 80024508, 800249A8, 80024F5C, Title |

The table after the block, 8004F6D4 [18] u16 (one reader, 80018D88), is in the
way of growing the block in place.

## Plan (developer-style: the arrays grow, later fields move)

1. cleared[18] -> cleared[32] (+14 bytes), padded to keep the rest aligned:
   every field from +0x31 moves up by 0x10; the block becomes 0x94 bytes, the
   card copy 0x90 bytes (9 x 16), the "loaded" flag +0x90.
2. Move 8004F6D4 out of the way with `native_tables` (36 bytes; fits the rest of
   the vacated CommandTableLong slot after the HUD records).
3. Rewrite every user: absolute references through the relink's target remap
   (offset >= 0x31 -> +0x10); base-register users through their load/store
   offsets (as `offset_edits`); the merge loops' counts (cleared x18 -> x32) and
   the 8 x 16 copy -> 9 x 16. Each site listed and asserted like `MANUAL`.
4. Card migration: a version byte in the new pad (+0x3F). Loading a card whose
   marker is missing reads the old layout (fields from +0x31 at -0x10) and the
   next save writes the new one. Check the card file size: the save is one
   8 KB block, so 0x90 bytes fit.
5. Tests: frame-timed RAM comparison (the block's moved fields at their new
   offsets), card load of the persistent card (flags intact), save then load,
   and a campaign clear with a native id (flag at the new cleared[id] only).

## Implementation (2026-10-27, later): `tools/save_block.py`

### What the audit found (Confirmed by disassembly and data)

- **No slack in the struct.** +0x00..+0x0F is the signature `"BUST_A_GROOVE_2\0"` (not free
  settings words). +0x0D+n is also written by Game Flow 800969C4 through table 8009EC70. Ranking is
  6 entries of 12 bytes at +0x38: name +0..+5 (`HEA`…, filled with 0x20), character +6, side byte +7,
  score word +8. The loaded flag is +0x80, and +0x81..+0x83 are padding.
- **Five instances, all packed tightly.** Each one is followed directly by other globals at +0x84:
  | Instance | Studio address | User |
  | --- | --- | --- |
  | g_Save | 8004F650 (exe data; table 8004F6D4 follows) | everything |
  | g_SaveBackupA | 80060900 (exe BSS) | card state machine 1 (8002414C) |
  | g_SaveBackupB | 80060990 (exe BSS, = A + 0x90) | card state machine 2 (autosave) |
  | g_OptionsSave | 801919F8 (Title BSS; 80191A7D.. follow) | Options working copy |
  | g_OptionsSaveOld | 80191B60 (Title BSS) | compared with g_Save before saving (800242DC) |
  Growing them in place would need an exe BSS insertion **and** a Title-overlay BSS re-layout
  (about 200 neighbouring references). The struct is copied as a whole by 11 inline loops
  (`addiu end, src, 0x80` + four lw/sw per pass + tail word); found by
  `notes/native_ids/save_copies.py`. No size-0x84 memcpy calls exist.
- **Card format.** The file image is 0x400 bytes: header 0x200 (from 8005285C), then two records
  of 0x100 bytes at +0x200/+0x300. Each record is a whole-struct copy (0x84 bytes, loaded flag
  included), checksummed as the XOR of 63 words, stored at record +0xFC (save 800239CC, check
  80023C48, load 80023C90). The image is zeroed first, so on old cards record bytes
  +0x84..+0xFB are **always zero**. That is the version marker; the design's +0x3F is not (it is a
  ranking byte in the old layout). The live card's records are at file offsets 0x2200/0x2300.
- **Autosave hooks.** 8002EF70 (state 32, backup B) read the caller's `t0` (lui 0x8006, shared with
  state variable 80060A36 read at 80025738). 8002EFD0 (backup A) already had its own lui.

### Design as built

- Layout 0x94: +0x00..+0x30 unchanged, cleared[32] at +0x1F..+0x3E, pad +0x3F/+0x40, everything
  from old +0x31 at +0x10 (route cleared +0x41, CE bytes +0x45..+0x47, ranking +0x48..+0x8F),
  loaded flag +0x90, version byte +0x91 (1 = this layout).
- The instances move instead of growing in place, into slots vacated by native_tables (exe data):
  g_SaveBackupA 80052CE0 and B 80052D78 (HandlerA/B); g_Save 800548CC, g_OptionsSave 80054964 and
  g_OptionsSaveOld 800549FC (CharTexSlots/Init/Setup). `check_homes` asserts each home lies in a
  vacated slot and overlaps no table placed in one. BSS instances are zeroed in the image.
- `relayout.relink` merges `save_block.plan` readers into `final()` (each lui reference into an
  instance becomes new + remap) and applies its edits. `relayout.linked()` maps instance addresses
  too, so harnesses keep using Studio addresses. `TABLE_HI` now includes 0x8019 (the Options
  copies); Options-copy references count only from Main/Title/CE Options modules.
- Pointer users whose offset crosses +0x31 or reaches +0x80 are listed in `CROSSING` with asserted
  words (+0x10 on the immediate): 11 copy bounds 0x80->0x90, route-merge bases 0x31->0x41 (x2),
  ranking copies 0x38/3C/40 (x2), loaded flag (6 sites), Game Flow route cleared 80096920, and 18
  Title ranking display, name-entry and insert sites. `REWRITE`: card-merge cleared count 18->32
  (800243E4, 800250B4), and the card-load copy in 80023C90 replaced by `jal SaveBlock_LoadRecord`.
- `SaveBlock_LoadRecord(a0 record, a1 dest)` (24 hand-assembled words at 800565DC, the old
  CharOverlay_Event slot): if record[+0x91] is 0, copy +0x00..+0x30, zero +0x31..+0x40, copy old
  +0x31.. to +0x41.., then set +0x91 = 1; otherwise copy 0x94 bytes. Saving needs no change,
  because records have room up to +0xFB.
- Studio edit (Main Executable, exported to `patches/ghidra/edits.json`): 8002EF70 now
  `lui t1,0x8006; lhu t2,0x9C6(t1); lbu t1,0x9C5(t1); lui t3; sb; j 80025738; sh`, using the
  dead word 8002EF88. `t0` must stay the caller's 0x80060000 (80025738 reads 0xA36(t0)).
  A first attempt with `lui t0` broke that and was replaced.
- Not changed, on purpose: cleared loops over the retail roster (Game Flow 800969D4 x12, 80097338
  <18, Title 80098920 x14). 8004F6D4 stays (g_Save moves away from it).

### Audit tools (kept here)

- `save_audit.py`: crossing audit per instance (follows pointers through addiu/addu/stack slots).
  Use it after any program change that touches save code.
- `save_copies.py`: finds the inline struct copies; `mdis.py MODULE START END` disassembles prelink.
- Pitfalls: a self-add (`addiu r, r, imm`) is not always a loop walk (80091A84 crosses). The Bash
  disassembler stops at data words. Calls that "receive" a save pointer were all leftover registers
  (8001FD40, 80035BE0 and 80095C6C overwrite or ignore them).

### Verification so far

- Build: `python tools/ce_build.py build --experiment community --out BAG2_build/native_test`
  passes the port gate (Frida, Hamm; 39 tests); relink 17,611 words.
- Cold boot with the live (old-layout) card, `save_block_runtime.py` (report
  `save_block_boot.json`): RAM at 800548CC equals the converted record exactly. Signature,
  unlocks/cleared[0..17] = 1, cleared[18..31] and pad zero, ranking at +0x48, version 1.
- Character Select shows the same screen as the unmodified candidate (the `?` cells are the
  secret characters' icons; `notes/pinky_port/runtime/select_candidate_baseline.png`).
- The live card was backed up before the tests and is byte-identical afterwards (sha256 d80b0536…).

### Runtime results 2026-10-28 (candidate, live card backed up and restored, sha256 d80b0536... after)

1. Options > MEMORY CARD > SAVE DATA on the old-layout card: SAVE OK; both records (file 0x2200/0x2300)
   now version 1, valid checksums, byte-equal to RAM g_Save; header, unlocks and cleared[] unchanged and
   old +0x31..+0x7F found at +0x41..+0x8F (ranking intact). A cold boot reloaded it unchanged.
2. **Bug found and fixed:** TWEAKS > RIVALS > RANDOM SELECT could not be turned ON. The CE Options Pages
   helper 8009E1A8 leaves `lui t3, 0x8005` in t3 for its caller, which stores with `sb t4, -0x979(t3)`
   at 8009E190 (old 8004F687). The relink traced the helper's own load but not the caller's store, so the
   write went to the stale old address. tools/relayout.py now follows a lui still held in a temporary at
   `jr ra` to the return sites of every entry of that function in the same module (once). Relink:
   17,611 -> 17,612 words; the executable is byte-identical, the only new consumer is 8009E190.
   After the fix: RANDOM SELECT ON sets g_Save+0x47 bit 0x10, saves to the card and survives a cold boot.
3. Not yet: autosave on/off hooks, ranking/name entry, a campaign clear with a native id, relayout_diff.

### SOUNDTRACK tail (2026-11-18, tools/soundtrack_pick.py)

Each card record carries a 52-byte tail at record +0x94..+0xC7, after the 0x94-byte block and inside the 63
checksummed words (+0x00..+0xFB), so the card format and checksum are unchanged and an old card reads as "no tail"
(the bytes were always zero). Tail byte 0 is a marker (1 = written by a SOUNDTRACK save); bytes 1..51 are the weights of
`tools/soundtrack_songs.json` slots 0..50: bit 7 set = the player's value 0..100 (bits 0..6), clear = use the registry
default. RAM copy: `Song_Ram` +4 (linked 80061DA0, the old backup A slot; +0 merge flag, +1 rolled key + 1, +2 chosen
track). Writes: MemCard_Save 80023A64 `jal Song_TailPack` copies it into both records. Reads: the card-load copy
(SaveBlock_LoadRecord path, 80023D34) unpacks it into Song_Ram, except during the two merges (8002436C AUTO SAVE ON,
80025040 state 32), whose `jal Song_LoadMerge` sets the merge flag so the RAM tail is kept. The first SOUNDTRACK save
clears the retired TWEAKS bits (+0x47 & 0xF0 and +0x3B & 0xF0, old US/JP choices: reset to the 100/100 defaults).
### Still to test (in this order)

2026-10-28 Controller Remap follow-up: +0x92/+0x93 are serialized tail bytes,
not unused card padding. Ghidra C for Main 800239CC shows the final word copied
after each +0x80 loop; the existing crossing edits change this to +0x90. Layout
version 2 uses these two bytes for P2's shoulder mapping, with P1 at +0x3F/40.
Older version 1 mappings remain shared until Apply migrates them. LoadRecord's
nonzero-version path copies the complete 0x94 bytes. See
`decomp/controller_remapping/raw/800239CC_MemCard_Save.c` and the controller
remap handoff for current card tests. The historical backup/restore test
directions below do not authorize replacing the persistent card during builds.

1. Options -> MEMORY CARD save, then load: the record must be written in the new layout
   (+0x91 = 1, ranking at +0x48) and reload unchanged. **Use a copy of the card**: a new-layout
   card is misread by older builds (including the published release). Back up `BAG2CE.mcd`,
   test, restore and compare hashes.
2. Options exit without changes (compare copy, loaded flag +0x90), autosave on/off (both hooks),
   the TWEAKS CE bytes (+0x45..+0x47) surviving a save/load, and the ranking/name-entry screen.
3. A campaign clear with a native id (probe `select_load.py --poke-id 21` + finish ONE PLAYER):
   only cleared[21] (+0x34) changes.
4. The frame-timed RAM diff (`relayout_diff.py`) against the prelink build.

Title-screen input on MCP: 10-frame presses are dropped; 20-frame presses work. Down skips
"2 player game" when port 2 is empty.
