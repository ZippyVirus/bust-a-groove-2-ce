"""VS screen route per character: the US portrait screen or the name-only screen. NEW CE code (2026-11-17).

User rule 2026-11-17: "for 1st Groove characters (besides Frida, Hamm, B-Dog, Gas-O and Pinky) they maintain the
US versus screen rather than the JP one, simply using their 2nd Groove versus portrait". It replaces the 2026-10-28
rule (docs/PORTING_BAG1.md s0) for the 1st Groove versions of BAG2 characters only.

CE_VsPresentationMode (Main Executable 800483AC, a Studio edit; three callers in Scene_LoadStep: 80033354,
800334B8, 800345C4) returns the game type the VS screen presents: 2 = the US screen with side portraits, 1 = the
name-only screen (names, VS, NOW LOADING). The Studio version (notes/pinky_port/PORTING_LOG.md, "takes ids >= 19")
returns 1 in VS mode when either side's packed byte (8008A318, costume << 5 | id) has costume 2..5 (Frida, Hamm) or an
id of 19 or more, so every port took the name-only screen, the 1st Groove ones too.

This rewrite (applied to the final executable after the global-data relink, by tools/roster.install, like the other
id hooks there) keeps the costume test and reads ids 19..26 from an 8-byte table instead: 1 = name-only. Ids 21
(Pinky) and 22 (Gas-O) are 1, Heat (BAG1) 23 and Strike (BAG1) 24 are 0, and each roster record writes its slot's
byte (25 P1, 26 P2) from the registry: 0 for a record with "vs_screen": "portrait" (the 1st Groove characters), else
1 (Burger Dog). Either side's 1 still gives the whole screen the name-only route, as before.

The 1st Groove ids already load their BAG2 counterpart's VS portrait: LoadPortraits rows are inherited from the
template (tools/test_port_identity.py INHERITED), so no table changes are needed.

Room: the routine (26 words) goes in the freed id-5 copy of S4 after the BRANCH table (tools/roster_template_branches
FREED: 80028A20..80028A88, NOPs once TB.install ran); the helper's entry becomes `j routine`, and the table takes the
helper's next two words.
"""
import struct
import roster_template_branches as TB

HELPER = 0x800483AC
ROUTINE = 0x80028A20
TABLE = HELPER + 8               # ids 19..26
FIRST = 19
SIZE = 8
ROUTINE_END = TB.FREED[1]
# The Studio helper (Main Executable 800483AC..80048408): words 0/1 (g_GameType) and 4/5/6 (the packed bytes) carry
# relinked immediates; the guard compares only their opcodes and upper halves.
STUDIO = (0x3C028006, 0x8442E6A4, 0x240E0002, 0x144E000F, 0x3C180009, 0x9319A318, 0x9318A319, 0x332E001F,
          0x2DCE0013, 0x272FFFC0, 0x2DEF0080, 0x11C00009, 0x330E001F, 0x15E00007, 0x2DCE0013, 0x270FFFC0,
          0x11C00004, 0x2DEF0080, 0x004F1023, 0x03E00008, 0x00401821, 0x080120FE, 0x24020001, 0, 0)
RELOC = (0, 1, 4, 5, 6)

T5, T6, T7, T8, T9, RA = 13, 14, 15, 24, 25, 31


def _rel(have, want):
    return all(h == w or (k in RELOC and h >> 16 == w >> 16) for k, (h, w) in enumerate(zip(have, want)))


def sltiu(rt, rs, imm): return 0x2C000000 | rs << 21 | rt << 16 | imm & 0xFFFF
def andi(rt, rs, imm): return 0x30000000 | rs << 21 | rt << 16 | imm & 0xFFFF
def jr(rs): return rs << 21 | 8


def _addr(hi_word, lo_word):
    return ((hi_word & 0xFFFF) << 16) + ((lo_word & 0xFFFF) ^ 0x8000) - 0x8000


def routine(game_type, packed):
    """The 26 words at ROUTINE. game_type / packed: the final addresses of g_GameType and P1's packed byte."""
    B = TB._branch
    a = ROUTINE
    w = {}
    hi, lo = TB._hi_lo(game_type)
    w[0] = TB.lui(TB.V0, hi)
    w[1] = TB.lh(TB.V0, lo, TB.V0)
    w[2] = TB.addiu(T6, 0, 2)
    # 3: bne v0, t6, RET (filled below)
    w[4] = TB.addiu(T9, 0, 1)                         # side 1 first, then side 0
    phi, plo = TB._hi_lo(packed)
    w[5] = TB.lui(T8, phi)
    LOOP = 6
    w[6] = TB.addu(TB.AT, T8, T9)
    w[7] = TB.lbu(T5, plo, TB.AT)
    thi, tlo = TB._hi_lo(TABLE - FIRST)
    w[8] = TB.lui(TB.AT, thi)                          # load delay
    w[9] = TB.addiu(T7, T5, -0x40)
    w[10] = sltiu(T7, T7, 0x80)                        # costume 2..5: Frida, Hamm
    # 11: bnez t7, NAME
    w[12] = andi(T6, T5, 0x1F)
    w[13] = sltiu(T7, T6, FIRST)
    # 14: bnez t7, NEXT  (ids below 19: the US screen)
    w[15] = TB.addu(TB.AT, TB.AT, T6)
    w[16] = TB.lbu(T7, tlo, TB.AT)
    w[17] = TB.NOP
    # 18: bnez t7, NAME
    w[19] = TB.NOP
    NEXT = 20
    # 20: bnez t9, LOOP
    w[21] = TB.addiu(T9, T9, -1)
    RET = 22
    w[22] = jr(RA)
    w[23] = TB.move(TB.V1, TB.V0)                      # as the Studio helper: v1 = v0
    NAME = 24
    w[24] = TB._j(a + 4 * RET)
    w[25] = TB.addiu(TB.V0, 0, 1)
    pc = lambda k: a + 4 * k
    w[3] = B(pc(3), pc(RET), TB.BNE, TB.V0, T6)
    w[11] = B(pc(11), pc(NAME), TB.BNE, T7, 0)
    w[14] = B(pc(14), pc(NEXT), TB.BNE, T7, 0)
    w[18] = B(pc(18), pc(NAME), TB.BNE, T7, 0)
    w[20] = B(pc(20), pc(LOOP), TB.BNE, T9, 0)
    words = [w[k] for k in range(26)]
    if a + 4 * len(words) > ROUTINE_END:
        raise ValueError('the VS presentation routine does not fit the freed S4 words')
    return words


def table_bytes(native_ids):
    """Initial bytes for ids 19..26: 1 = name-only. native_ids: the registry's native_ids records."""
    out = bytearray(b'\x01' * SIZE)                   # slots stay name-only until a record binds them
    for character in native_ids:
        k = character['id'] - FIRST
        if 0 <= k < SIZE:
            out[k] = slot_value(character)
    return bytes(out)


def slot_value(character):
    """The table byte of a character: 0 for the US portrait screen ("vs_screen": "portrait"), else 1."""
    return 0 if character.get('vs_screen') == 'portrait' else 1


def guard(exe):
    words = TB._words(exe, HELPER, len(STUDIO))
    if not _rel(words, STUDIO):
        raise ValueError(f'{HELPER:08X}: not the Studio CE_VsPresentationMode: ' + ' '.join(f'{x:08X}' for x in words))
    free = TB._words(exe, ROUTINE, (ROUTINE_END - ROUTINE) // 4)
    if any(free):
        raise ValueError(f'{ROUTINE:08X}..{ROUTINE_END:08X}: the freed S4 words are not free (run after TB.install)')
    return words


def install(exe, native_ids):
    """Rewrite the helper in the final executable exe (bytearray with its 0x800 header)."""
    old = guard(exe)
    game_type, packed = _addr(old[0], old[1]), _addr(old[4], old[5])
    words = routine(game_type, packed)
    struct.pack_into(f'<{len(words)}I', exe, TB._off(ROUTINE), *words)
    struct.pack_into('<2I', exe, TB._off(HELPER), TB._j(ROUTINE), TB.NOP)
    exe[TB._off(TABLE):TB._off(TABLE) + SIZE] = table_bytes(native_ids)
    struct.pack_into(f'<{len(STUDIO) - 4}I', exe, TB._off(TABLE + SIZE), *[TB.NOP] * (len(STUDIO) - 4))
    return words
