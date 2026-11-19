# Soundtrack menu: step 2 findings (2026-11-18)

Base: `8eeb041` (local `candidate-20261110`; it moved from `58b40b9` to the DEBUG paging commit while this task was
planned). Candidate build read: `BAG2_build/candidate` (91875596...), linked `files/` and pre-relink `prelink/`.

## Reported facts, checked

| Plan item | Result | How |
|---|---|---|
| CE marker 5 unused | Confirmed. Values in use: 1 ending viewer, 2/3 Debug Stage Select, 4 pool editor (grep of every `8002ED48` / `g_CE_DebugRoute` / `CE_MARKER` reader in `decomp/`, `tools/`). | source |
| Record bytes 0x94..0xFB unused | Confirmed. `MemCard_Save` 800239CC zeroes the 0x400 stack image, copies 0x94 bytes of `g_Save` into each record, XORs 63 words. `SaveBlock_LoadRecord` copies 0x94. | linked disassembly |
| +0x37 / +0x47 | Confirmed bug, already found and fixed separately by `claude/soundtrack-tweaks-offset-20261118` (not merged): the paged SOUNDTRACK C stored native JP bits at +0x37 (cleared[24]); readers use +0x47. The menu is retired here, so that fix becomes moot. | that branch's HANDOFF |
| Merge autosaves | Both (`AUTO SAVE ON` 8002414C, state 32) copy `g_Save` to a backup, reload the card into `g_Save` through the load retry 80023E90 -> 80023C90, OR flags back, restore +0x45..+0x47 (8002EFD0 / 8002EF70), then save. Load call sites: merges 8002436C, 80025040; plain loads 80024C40, 80025AD4. | linked disassembly |
| Row 212 gap | 800E60A0 (Gas-O portrait end) .. 800E7000 (Kelly (1G) preview) = 3936 B, from `tools/select_variants.py` constants; 800D9E18..800DA000 = 488 B; package budget 800CB200..800CCFFF. To confirm with a runtime dump in step 5. | constants |

## Resident space for the picker and the save tail (no existing feature displaced)

The relink retargets every traced reference into a moved range (BSS, the save instances, moved tables), so Studio or
overlay code cannot address the new homes below directly; the code is installed at link time with linked addresses,
as `save_block.install` (SaveBlock_LoadRecord) and `roster.install` (roster.c) already do.

| Home (linked) | Size | Why it is free |
|---|---|---|
| 8002ECF0..8002ED47 | 88 B | the retired soundtrack stub (`soundtrack_select.patch`), entered only by `j 8002ECF0` at 8004AA64 (end of the Frida XA hook) |
| 8004BEB4..8004BF2B | 120 B | PsyQ LIBAPI `_patch_pad` (signature-confirmed, `psyq_symbols_USA.csv`): no j/jal, pointer word or lui pair reaches it in any module (`notes/widescreen_20261101/dead_scan.py` on this candidate); same kind of slot as WIDESCREEN's `.ws_cull` |
| 8004BF2C..8004BF9B | 112 B | PsyQ LIBAPI `_remove_ChgclrPAD`, same evidence |
| 8002EF8C..8002EFCF | 68 B | old CampaignRoutePristine bytes (moved to 8004F41C by native_tables); reserve, code only (Studio refs there are remapped) |
| 8004F650..8004F6D3 | 132 B | the old `g_Save` image (g_Save lives at 800548CC since the save relink); no reference in the linked image; reserve |
| BSS 80061DA0..80061E23 | 132 B | the old `g_SaveBackupA` slot (Studio 80060900 + SHIFT); the instance moved to 80052CE0; no reference; zeroed by the startup clear (begins at the image end 80060800) |
| BSS 80061E30..80061EB3 | 132 B | the old `g_SaveBackupB` slot, same; reserve |
| 80023D44..80023D74 | 13 words | the card loader's old copy loop, bypassed by `j 80023D78` since the save relink: becomes the tail unpack in place |

Reference scan used: lui/addiu|ori|load|store pairs within 40 instructions, 32-bit pointer words and j/jal targets over
the linked SLUS and BUST2.BIN (scratch scripts, results quoted above). Runtime checks of the BSS slots follow in step 3.

## Budget decided

- Save tail RAM `Song_Ram` at 80061DA0: [0] merge flag, [1] rolled key + 1, [2] chosen track, [3] pad, [4..55] the tail
  (52 bytes: [0] format marker, [1 + slot] one byte per registry entry, capacity 51). Card: record +0x94..+0xC7 in both
  records, inside the checksummed 63 words.
- Code: Xa hook, scene-start reset, merge-load wrapper and API word in 8002ECF0..8002ED47; the tail pack in
  8002EF8C..8002EFCF; `Song_Pick` (C) and the entry table in the two dead LIBAPI routines.
