"""Template branches for roster slots: id-specific executable paths keyed on a per-id branch table.

NEW CE code (2026-11-09, Shorty (1G) port). A roster character dances as slot id 25 (P1) / 26 (P2), whose table rows
copy its template's (tools/roster.py). Table readers therefore see the template, but code that compares the actor's
id with a literal does not: BAG2 has four such places for Shorty (id 5) in the Main Executable, so a slot bound to a
character on BAG2 Shorty's packages loses her pigtail posing and Columbo, her companion actor
(decomp/main_executable/readable/template_branches.c has the retail logic and the evidence):

  S1 8002C0EC  pose selector: id 5 -> pose 80012AE0 then the overlay's hair routine (+0x396C); ids 4 and 7 own
               branches; everything else the generic pose 80012F84 (8002C2C4).
  S2 80030EB8  companion selector in Actor_LoadModelPackage: id 6 -> companion id 6, id 5 -> companion id 12
               (Columbo, child 2 of the model package), 10 / 14 -> themselves; else no companion.
  S3 80027E2C  Actor_RequestClip, the dance-start clips 0xA0..0xA4: id 5 places the companion at her offset
               (BRANCH in at; the 10/14 pair split that follows keeps testing the raw id).
  S4 800289D4  Actor_RequestClip, the end: id 5 (and id 6) request the same clip on an active companion.

Each site now reads BRANCH[id] instead of id, a 32-byte table that maps every id to itself except the two slots: a
roster record writes BRANCH[slot] = its template when the registry record says "template_branches": true, else
the slot id (every record writes it, as PropClass, so a slot keeps no stale value). Ids 0..24 take exactly the
retail path (the table is the identity there; tools/test_roster_template_branches.py runs retail and rewritten
code side by side). BRANCH lives in the code S4 frees: the id-5 and id-6 halves of S4 were the same body apart
from their exit, so both ids now enter the id-6 body and the id-5 copy's 32 words hold the table. No data area,
freed RAM or cave is used, and the sites keep their instruction counts (S1 15, S2 17, S3 16, S4 82 words).

Applied at link time to the final executable, after the global-data relink (tools/roster.install, as prop_hook);
every site is guarded against its retail words (relinked immediates masked). Studio keeps the retail bytes.

Only a template whose id-specific code the port's overlay provides may set template_branches: BRANCH 5 calls the
overlay's +0x396C (hair) and, through Columbo (id 12), +0x282C (his node map) and +0x4410 (his pre-pose hook) on
the overlay loaded for that side. Kelly (1G) (template 4) must not: BAG2 Kelly's id-4 branch calls +0x3AEC, which
lies inside kelly1_attack.c's code in her overlay.
"""
import struct

BRANCH = 0x80028A00                 # 32 bytes in the freed id-5 copy of S4 (800289FC..80028A84)
BRANCH_SIZE = 32
FREED = (0x800289FC, 0x80028A88)     # the id-5 copy's body, dead after the rewrite (block 6 starts 80028A88)
SITES = {'S1': (0x8002C0EC, 15), 'S2': (0x80030EB8, 17), 'S3': (0x80027DFC, 16), 'S4': (0x800289C0, 82)}
POSE_RETARGET = 0x8002C0C0          # bne v1,v0,8002C0F4 (companion check) -> 8002C0EC

# Retail words of every site (extracted/USA SLUS_011.59); RELOC marks the words whose 16-bit immediate the
# global-data relink may change (globals); the guard compares only their upper halves.
RETAIL = {
    'S1': (0x92430004, 0x24020005, 0x1062002D, 0x28620006, 0x10400005, 0x24020004, 0x10620008, 0x3C028006,
           0x0800B0B1, 0x00000000, 0x24020007, 0x1062003C, 0x3C028006, 0x0800B0B1, 0x00000000),
    'S2': (0x93C30004, 0x24020006, 0x10620019, 0x28620007, 0x10400005, 0x24020005, 0x1062000A, 0x02603021,
           0x0800C42D, 0xAEC00004, 0x2402000A, 0x1062001F, 0x2402000E, 0x10620047, 0x02603021, 0x0800C42D,
           0xAEC00004),
    'S3': (0x92230005, 0x00000000, 0x00031080, 0x00431021, 0x00021080, 0x00431023, 0x000210C0, 0x00481021,
           0xAC450074, 0xAC460078, 0xAC44007C, 0xAC470080, 0x92230004, 0x24020005, 0x14620022, 0x2402000A),
}
RELOC = {'S1': (7, 12), 'S2': (), 'S3': ()}
S4_HEAD = (0x3C028006, 0x8443E6A4, 0x24020004, 0x1062004E, 0x24020005, 0x92230004, 0x00000000, 0x14620022,
           0x3C048006)           # 800289C0..800289E0; words 0, 1, 8 relocatable
S4_RELOC = (0, 1, 8)
POSE_RETARGET_WORD = 0x1462000C     # bne v1, v0, 8002C0F4


def _off(address):
    return 0x800 + address - 0x80010000


def _words(exe, address, n):
    return list(struct.unpack_from(f'<{n}I', exe, _off(address)))


def _same(have, want, reloc):
    return all(h == w or (k in reloc and h >> 16 == w >> 16) for k, (h, w) in enumerate(zip(have, want)))


def _branch(pc, target, op, rs, rt):
    d = (target - pc - 4) >> 2
    if not -0x8000 <= d < 0x8000:
        raise ValueError(f'{pc:08X}: branch to {target:08X} out of range')
    return op << 26 | rs << 21 | rt << 16 | d & 0xFFFF


def _j(target):
    return 0x08000000 | (target >> 2) & 0x3FFFFFF


def _hi_lo(address):
    return (address + 0x8000) >> 16 & 0xFFFF, address & 0xFFFF


V0, V1, A0, A2, AT, S1, S2, S3, S6, FP = 2, 3, 4, 6, 1, 17, 18, 19, 22, 30
BEQ, BNE = 4, 5
NOP = 0


def lui(rt, imm): return 0x3C000000 | rt << 16 | imm
def addiu(rt, rs, imm): return 0x24000000 | rs << 21 | rt << 16 | imm & 0xFFFF
def lbu(rt, off, base): return 0x90000000 | base << 21 | rt << 16 | off & 0xFFFF
def lh(rt, off, base): return 0x84000000 | base << 21 | rt << 16 | off & 0xFFFF
def sw(rt, off, base): return 0xAC000000 | base << 21 | rt << 16 | off & 0xFFFF
def addu(rd, rs, rt): return rs << 21 | rt << 16 | rd << 11 | 0x21
def move(rd, rs): return addu(rd, rs, 0)


def site_words(exe):
    """{site: (address, new words)} for the final executable exe (its relinked words are read from it)."""
    out = {}
    # S1 pose selector 8002C0EC..8002C124. v1 = BRANCH[id]; the lui v0 delay words before the id-4/id-7 bodies
    # are the final (relinked) ones; the generic-pose jump keeps its target.
    a, n = SITES['S1']
    old = _words(exe, a, n)
    w = [lbu(V1, 4, S2), lui(V0, _hi_lo(BRANCH)[0]), addu(V0, V0, V1), lbu(V1, _hi_lo(BRANCH)[1], V0),
         addiu(V0, 0, 5)]
    w.append(_branch(a + 4 * len(w), 0x8002C1AC, BEQ, V1, V0)); w.append(addiu(V0, 0, 4))
    w.append(_branch(a + 4 * len(w), 0x8002C128, BEQ, V1, V0)); w.append(old[7])          # lui v0 (final)
    w.append(addiu(V0, 0, 7))
    w.append(_branch(a + 4 * len(w), 0x8002C20C, BEQ, V1, V0)); w.append(old[12])         # lui v0 (final)
    w += [old[8], NOP, NOP]                                                                 # j 8002C2C4; nop
    out['S1'] = (a, w)
    # S2 companion selector 80030EB8..80030EF8: 6 -> 80030F28, 5 -> 80030EFC (a2 = s3 in the delay slot, as
    # retail), 10 -> 80030F64, 14 -> 8003100C (a2 = s3), else no companion.
    a, n = SITES['S2']
    w = [lbu(V1, 4, FP), lui(V0, _hi_lo(BRANCH)[0]), addu(V0, V0, V1), lbu(V1, _hi_lo(BRANCH)[1], V0),
         addiu(V0, 0, 6)]
    w.append(_branch(a + 4 * len(w), 0x80030F28, BEQ, V1, V0)); w.append(addiu(V0, 0, 5))
    w.append(_branch(a + 4 * len(w), 0x80030EFC, BEQ, V1, V0)); w.append(move(A2, S3))
    w.append(addiu(V0, 0, 0xA))
    w.append(_branch(a + 4 * len(w), 0x80030F64, BEQ, V1, V0)); w.append(addiu(V0, 0, 0xE))
    w.append(_branch(a + 4 * len(w), 0x8003100C, BEQ, V1, V0)); w.append(move(A2, S3))
    w += [_j(0x800310B4), sw(0, 4, S6), NOP]
    out['S2'] = (a, w)
    # S3 80027DFC..80027E38: v0 already holds the row (t0 + side * 0x98) the retail code recomputed, so the
    # recomputation's words carry the lookup; the four stores and the id-5 test (80027E30..) stay.
    a, n = SITES['S3']
    old = _words(exe, a, n)
    # The branch value goes to at, not v1 (Capoeira (1G), 2026-11-13): the 5-test (bne) reads at, and v1 keeps the
    # raw id for the retail 10/14 test at 80027EC0, so a slot on BRANCH 10 does not take BAG2's pair split (its
    # overlay places the second alien as BAG1 does). Ids 0..24 (identity table) and BRANCH 5 behave as before.
    assert old[14] == 0x14620022, hex(old[14])           # bne v1, v0, +0x22
    w = [lbu(V1, 4, S1), lui(AT, _hi_lo(BRANCH)[0]), addu(AT, AT, V1), lbu(AT, _hi_lo(BRANCH)[1], AT),
         *old[8:12], NOP, NOP, NOP, NOP, NOP, old[13], old[14] & ~(31 << 21) | AT << 21, old[15]]
    out['S3'] = (a, w)
    # S4 800289C0..80028B04: game type 4 -> 80028B08; id 6 or BRANCH[id] 5 -> the id-6 body (80028A88, exits to
    # 80028B08); else 80028B08 (which retests 10/14 exactly as the old fall-through to 80028B10 did).
    a, n = SITES['S4']
    old = _words(exe, a, n)
    hi, lo = _hi_lo(BRANCH)
    w = [old[0], old[1], lbu(A0, 4, S1), addiu(AT, 0, 4)]
    w.append(_branch(a + 4 * len(w), 0x80028B08, BEQ, V1, AT)); w.append(addiu(AT, 0, 6))
    w.append(_branch(a + 4 * len(w), 0x80028A88, BEQ, A0, AT)); w.append(lui(AT, hi))
    w += [addu(AT, AT, A0), lbu(A0, lo, AT), addiu(AT, 0, 5)]
    w.append(_branch(a + 4 * len(w), 0x80028A88, BEQ, A0, AT)); w.append(NOP)
    w += [_j(0x80028B08), NOP]
    assert a + 4 * len(w) == FREED[0], hex(a + 4 * len(w))
    free = (FREED[1] - FREED[0]) // 4
    w += [NOP] * free
    table = list(struct.unpack('<8I', bytes(range(BRANCH_SIZE))))
    w[(BRANCH - a) // 4:(BRANCH - a) // 4 + 8] = table
    w += old[len(w):]                                                   # the id-6 body, 80028A88..80028B04
    assert len(w) == n
    out['S4'] = (a, w)
    return out


def guard(exe):
    """Raise unless every site holds its retail words (relinked immediates masked)."""
    for name in ('S1', 'S2', 'S3'):
        a, n = SITES[name]
        if not _same(_words(exe, a, n), RETAIL[name], RELOC[name]):
            raise ValueError(f'{name} {a:08X}: not the retail id selector: '
                             + ' '.join(f'{x:08X}' for x in _words(exe, a, n)))
    if not _same(_words(exe, SITES['S4'][0], len(S4_HEAD)), S4_HEAD, S4_RELOC):
        raise ValueError(f'S4 {SITES["S4"][0]:08X}: not the retail companion clip request')
    if _words(exe, POSE_RETARGET, 1)[0] != POSE_RETARGET_WORD:
        raise ValueError(f'{POSE_RETARGET:08X}: not bne v1, v0, 8002C0F4')


def installed(exe):
    """True when exe already carries this rewrite (S1 starts with the BRANCH lookup)."""
    hi, lo = _hi_lo(BRANCH)
    return _words(exe, SITES['S1'][0] + 4, 3) == [lui(V0, hi), addu(V0, V0, V1), lbu(V1, lo, V0)]


def install(exe):
    """Rewrite the four sites and the pose entry of the final executable exe (bytearray, with its 0x800 header)."""
    guard(exe)
    words = site_words(exe)
    for a, w in words.values():
        struct.pack_into(f'<{len(w)}I', exe, _off(a), *w)
    struct.pack_into('<I', exe, _off(POSE_RETARGET), _branch(POSE_RETARGET, 0x8002C0EC, BNE, V1, V0))
    return words


def branch_value(character, slot):
    """BRANCH[slot] for a slot bound to character: its template when the record asks for its template's branches."""
    return character['template'] if character.get('template_branches') else slot


if __name__ == '__main__':
    import sys
    from pathlib import Path
    exe = bytearray(Path(sys.argv[1] if len(sys.argv) > 1 else
                         Path(__file__).resolve().parents[1]/'extracted/USA/SLUS_011.59').read_bytes())
    for name, (a, w) in install(exe).items():
        print(name, f'{a:08X}', ' '.join(f'{x:08X}' for x in w[:20]), '...' if len(w) > 20 else '')
