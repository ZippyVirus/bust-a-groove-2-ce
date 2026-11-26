"""Frida and Hamm as their own character ids 19 and 20. NEW CE code (2026-11-18).

User request 2026-11-18: "Ensure that Hamm, and any other ported characters are not using Heat's costume index."
Until then Frida was BAG2 Heat (id 0) with costumes 2/3 (packed bytes 0x40/0x60) and Hamm Heat with costumes 4/5
(0x80/0xA0); campaign route values 19/20 were turned into those. This is step 2 of the native-id plan
(notes/native_ids/SCOPE.md, Strategy): Frida is id 19 and Hamm id 20, costumes 0/1, the ids the roster research
reserved for them. Their table rows (code/texture rows, models, Fever, VS portraits, HUD label, VS name, victim
reaction, prop class) come from their registry records (tools/bag1_ports.json native_ids; tools/native_tables.py,
tools/roster.py prop_table). This module changes the code that made or recognised the Heat costumes.

Applied to the final executable after the global-data relink, by tools/roster.install, like the other id hooks
there. Every edit is guarded by the exact words of the current build (the relink shift is frozen), so a changed
Studio routine stops the build instead of being half rewritten. Studio keeps the old words; the decompiled
descriptions in decomp/ (ce_external_hooks.c, hud_score_and_match_setup.c, select_cursor.c) say what runs now.

Sites (all CE Studio code; retail where noted):

1. Main 800187E8 CE_FridaCpuCostumeJump (Game Flow Match_Prepare 80096434 calls it when the CPU is not the human's
   character). It jumped to Hamm's then Frida's CPU costume helpers (8004819C, 800449EC), which turned route 20/19
   into id 0 with costume 4/5 or 2/3. Now it does what retail did there, g_PlayerCostume[other] = 0:
       addu v0, a2, v0 ; jr ra ; sb zero, 0(v0)
   The route value stays the CPU's id, and the native mirror rule just before it (same id -> other costume) now
   covers Frida and Hamm like every native character. 800187F0.. (the old frida_cpu body) is not referenced.
   Since 2026-11-19 roster.retry_cpu_hook (applied after this) turns the jr ra into `j Roster_RetryCpu` (a roster
   CPU re-picked on a Retry goes back to its bound slot; roster.c).
2. Main 8003FA1C (VS store fix-up chain, after 800A8B00): select object 19 -> id 20 (was id 0, costume |4).
3. Main 8002DA6C Frida_Select_PreserveCostume (the chain's last link, then SelectState_BeginExit): object 18 -> id
   19 (was id 0, costume |2). The costume the select stored (0/1) stays. The 1P/challenger commit is select C
   (select_commit_identity, select_cursor.c), changed the same way.
4. Main 8002D868 Frida's SFX remap (0x1000..0x1007 -> her bank +0x1E00 since 2026-11-24, was +0xC00): packed & 0xDF == 0x13 (was 0x40).
5. Frida's stage: Main 8002D978 (Debug Stage Select stage 13 gives 0x13, was 0x40) and Frida_StageLoad 80018830/34
   (P2 & 0xDF == 0x13; was P2 & 0xE0 == 0x40).
6. Main 80048520 (ending, game type 5): Frida's model row 37 for P1 packed & 0xDF == 0x13 (was 0x40).
7. RETIRED 2026-11-25 (merge of the port branch's 287d86a): native_tables Table 'EndPoseCount' grows the table in
   place to every id with its template's count (Frida 2), so this site edit is gone; the history below stays.
   Data g_EndPoseCount (exe 80052B48, u8[20], one count per id; retail filled ids 0..17 and left 18/19 at 0): Frida's
   entry, id 19, = 2, her template Heat's count (2026-11-22). match_judge.c end_pose picks the end-of-section pose
   as rand() % count + 0x65 when a section ends on a two-bar move or a perfect final command. With 0 the pool's
   division (built without zero-division traps) gave a garbage clip (0x640A, 0x26E0 at runtime); Actor_RequestClip
   maps it to clip -1 and the clip routine 8002AA5C read the word before Frida's clip table: the game stopped
   (address error at 8002AA90, or `break` at 8002AB14 when that word's +2 was 0). Clips 0x65/0x66 are table
   entries 67/68, which her role map fills (notes/FRIDA_PORT_RESEARCH.md: unmapped roles play her basic step).
   The table is not relocated (tools/native_tables.TABLES: 20 entries already cover id 19); ids 20 and up read
   the bytes after it (the old WinPoseCount slot: 3) and are not affected.

Hooks that recognised costume >= 2 / >= 4 and now never match (left in place, retired; their values are the
registry rows): Hamm's texture/model rows 80047DDC..80047E18, VS portraits/names 8004A940/96C/998/9C8 (800482B8,
8003ACCC, 8003ACF8, 80038D34), HUD name label 80041AD8 (8004AA18, 80041B10), Fever 80038D64/8004AA70, the
campaign mirror exception 8002DB10, Hamm/Frida CPU costume helpers 8004819C/800449EC.
"""
import struct

NOP = 0


def _off(address):
    return 0x800 + address - 0x80010000


# address -> (current words, new words)
EDITS = {
    # 1. CPU costume: retail g_PlayerCostume[other] = 0 (a2 = other, v0 = &g_PlayerCostume[0])
    0x800187E8: ((0x08012067, 0x00000000, 0x00066080),
                 (0x00C21021, 0x03E00008, 0xA0400000)),
    # 2. object 19 -> id 20, both sides (t0 = 0x8006xxxx base of g_PlayerCharacter, relinked offsets 0x1030/0x1034)
    0x8003FA28: ((0x910B0FF8, 0x152A0004, 0x316B0001, 0xAD001030, 0x356B0004, 0xA10B0FF8,
                  0x8D091034, 0x910B0FF9, 0x152A0004, 0x316B0001, 0xAD001034, 0x356B0004, 0xA10B0FF9),
                 (0x240B0014,                 # addiu t3, zero, 20
                  0x152A0002, NOP,            # bne t1, t2 (19), past the store
                  0xAD0B1030,                 # sw t3, P1 id
                  0x8D091034, NOP,            # lw t1, P2 id
                  0x152A0002, NOP,            # bne t1, t2, past the store
                  0xAD0B1034,                 # sw t3, P2 id
                  NOP, NOP, NOP, NOP)),
    # 3. object 18 -> id 19, both sides
    0x8002DA7C: ((0x910B0FF8, 0xAD001030, 0x316B0001, 0x356B0002, 0xA10B0FF8),
                 (0x240B0013, 0xAD0B1030, NOP, NOP, NOP)),          # (bne delay) addiu t3, zero, 19; sw t3
    0x8002DA9C: ((0x910B0FF9, 0xAD001034, 0x316B0001, 0x356B0002, 0xA10B0FF9),
                 (0x240B0013, 0xAD0B1034, NOP, NOP, NOP)),
    # 4. Frida's SFX bank: id 19
    0x8002D894: ((0x24090040,), (0x24090013,)),
    # 5. Frida's stage: Debug Stage Select stage 13 = id 19; P2 & 0xDF == 19
    0x8002D9A8: ((0x240A0040,), (0x240A0013,)),
    0x80018830: ((0x314A00E0, 0x24090040), (0x314A00DF, 0x24090013)),
    # 6. ending model row 37 for Frida
    0x80048538: ((0x240F0040,), (0x240F0013,)),
    # 7. (retired 2026-11-25) g_EndPoseCount[19] = 2: native_tables 'EndPoseCount' now writes every id's template count
}


def guard(exe):
    for address, (old, _) in EDITS.items():
        have = struct.unpack_from(f'<{len(old)}I', exe, _off(address))
        if have != old:
            raise ValueError(f'{address:08X}: not the Studio Frida/Hamm costume code: '
                             + ' '.join(f'{w:08X}' for w in have))


def install(exe):
    """Rewrite the sites in the final executable exe (bytearray with its 0x800 header)."""
    guard(exe)
    for address, (old, new) in EDITS.items():
        if len(old) != len(new):
            raise ValueError(f'{address:08X}: an edit keeps its length')
        struct.pack_into(f'<{len(new)}I', exe, _off(address), *new)
    return EDITS
