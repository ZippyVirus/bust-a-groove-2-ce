"""victim_framing.py: Tsutomu's attack camera frames every victim id (NEW CE, link time, 2026-11-13).

Retail (decomp/tsutomu/readable/tsutomu_attack_camera.c): Tsutomu's overlay (rows 109/110; costume 2 rows 181/182
are byte-identical) frames his attack with a camera placed from a per-victim distance h = FRAMING[victim id], an s16
table of 18 rows (ids 0..17) in the overlay. The attack start (801CCA74) and the reframe (801CCF44) each re-read
FRAMING[victim->id] at every use (8 and 14 reads). A victim id past 17 read the overlay's next data: the loaded
roster slots 25/26 (Shorty (1G), Kelly (1G), Burger Dog, ...) got -32768 / 0 and the native ports 19..24 got
0, 16384, 4096, 0, 0, 8192. With h = 0 the camera sits inside the victim, with -32768 it flies away: the attack
is not on screen (user report 2026-11-13: Tsutomu against Shorty (1G)).

CE change (native re-layout, no new data area, no cave):
- Tsutomu_GetActors (801CC92C, called only by the attack start, before any read) re-read the side byte four times;
  compacted, its freed words compute h once for the victim it stores:
      id' = id < 18 ? id : BaseCharacter[id];  g_FramingH = FRAMING[id']
  BaseCharacter (relinked, native_tables) holds each added id's template (ports 19..24 from native_tables,
  slots 25/26 written by every roster record from its template row), so a port is framed like its template.
  Ids 0..17 read exactly the retail row.
- Every read `lbu R,4(victim); sll R,R,1; addu R,R,base; lh X,0(R)` becomes `lui R,hi(H); lh X,lo(H)(R); nop; nop`
  in place (lhu stays lhu); instructions between them are untouched.
- g_FramingH is a new halfword after the overlay's bss: the DBI_ header's bss grows 0x3F8 -> 0x3FC (the P1 slot runs
  to the P2 base 801D3B64, P2 to the stage overlay; Gas-O/Bi-O grow their bss the same way).
- Since 2026-11-22 (combat rebalance P4 group A) Tsutomu's overlays carry an effect module (tools/combat/fx_modules.py):
  their bss is then explicit zeros inside the body, the stub and the module follow, and the header's bss is 0.
  g_FramingH then follows the module (bss 0 -> 4). In P2 that is past 801D8000, so its upper half differs from
  FRAMING's: the compacted Tsutomu_GetActors then loads hi(g_FramingH) itself in one of its two spare words.
Applied after the global-data relink (relayout.apply), so Studio keeps the retail bytes; every word is guarded.

    python tools/victim_framing.py      # print the planned edits
"""
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

FIRST_ADDED = 18                          # FRAMING has rows for ids 0..17
RETAIL = (380, 420, 380, 300, 380, 380, 400, 380, 400, 420, 380, 380, 300, 300, 300, 400, 460, 480)
BSS = 0x3F8                               # retail DBI_ bss size of all four overlays
NEW_BSS = BSS + 4
# Tsutomu_GetActors (31 words): out[0..1] = g_Actor[side][0..1], out[2..3] = g_Actor[side ^ 1][0..1]. The words
# that hold relinked addresses (the actor table's lui/addiu) are compared with their relinked values, not literally.
GET_ACTORS = (0x3C060000, 0x90820005, 0x24C60000, 0x000210C0, 0x00461021, 0x8C430000, 0x00000000, 0xACA30000,
              0x90820005, 0x24C70004, 0x000210C0, 0x00471021, 0x8C430000, 0x00000000, 0xACA30004, 0x90820005,
              0x00000000, 0x38420001, 0x000210C0, 0x00461021, 0x8C430000, 0x00000000, 0xACA30008, 0x90820005,
              0x00000000, 0x38420001, 0x000210C0, 0x00471021, 0x8C430000, 0x03E00008, 0xACA3000C)
RELINKED = {0: 0xFFFF0000, 2: 0xFFFF0000}  # word index -> mask of the fixed part
# (component, overlay base, Tsutomu_GetActors offset, FRAMING address, read count)
SITES = (('Tsutomu - Costume 1 - P1', 0x801CC510, 0x41C, 0x801D14BC, 22),
         ('Tsutomu - Costume 1 - P2', 0x801D3B64, 0x014, 0x801D6E38, 22),
         ('Tsutomu - Costume 2 - P1', 0x801CC510, 0x41C, 0x801D14BC, 22),
         ('Tsutomu - Costume 2 - P2', 0x801D3B64, 0x014, 0x801D6E38, 22))
READ_RANGES = {0x801CC510: (0x564, 0xDAC), 0x801D3B64: (0x15C, 0x9A4)}   # attack start .. end of the reframe
V0, V1, A0, A1, A2, A3, T0, T1, T2 = 2, 3, 4, 5, 6, 7, 8, 9, 10
NOP = 0


def i_type(op, rs, rt, imm):
    return (op << 26) | (rs << 21) | (rt << 16) | (imm & 0xFFFF)


def r_type(rs, rt, rd, sa, fn):
    return (rs << 21) | (rt << 16) | (rd << 11) | (sa << 6) | fn


def hi_lo(address):
    return (address + 0x8000) >> 16 & 0xFFFF, address & 0xFFFF


def base_character():
    import native_tables as N
    N.layout()
    return next(t for t in N.TABLES if t.name == 'BaseCharacter').new


TSUTOMU_FX_TAG = 0xCEF10003           # fx_modules: CB_FX_TAG | Tsutomu's id, the module header's first word


def module_header(body):
    """The offset of Tsutomu's effect-module header when the body ends in one (fx_modules.grown: bss made explicit,
    an 8-word stub, the module), else None."""
    tail = len(body) // 4 * 4
    return next((o for o in range(max(32, tail - 0x1000), tail, 4)
                 if struct.unpack_from('<I', body, o)[0] == TSUTOMU_FX_TAG), None)


def has_module(body):
    return module_header(body) is not None


def retail_bss(body):
    """Offset of the retail bss: after the body, or, with an effect module, the explicit zeros before its stub."""
    h = module_header(body)
    return len(body) if h is None else h - 32 - BSS


def scratch(base, body):
    """g_FramingH: the halfword after the overlay's bss (the retail bss, or the end of an effect module)."""
    return base + (len(body) + 3 & ~3 if has_module(body) else len(body) + BSS)


def get_actors(act_hi, act_lo, framing, h):
    """The compacted Tsutomu_GetActors with the framing lookup (31 words, same entry, same outputs)."""
    bc_hi, bc_lo = hi_lo(base_character())
    tab_hi, tab_lo = hi_lo(framing)
    h_hi, h_lo = hi_lo(h)
    code = [
        i_type(0x0F, 0, A2, act_hi),              # lui   a2, hi(g_Actor)
        i_type(0x24, A0, V0, 5),                  # lbu   v0, 5(a0)          side
        i_type(0x09, A2, A2, act_lo),             # addiu a2, a2, lo(g_Actor)
        r_type(0, V0, V1, 3, 0x00),               # sll   v1, v0, 3
        r_type(V1, A2, V1, 0, 0x21),              # addu  v1, v1, a2         &g_Actor[side]
        i_type(0x0E, V0, V0, 1),                  # xori  v0, v0, 1
        r_type(0, V0, V0, 3, 0x00),               # sll   v0, v0, 3
        r_type(V0, A2, V0, 0, 0x21),              # addu  v0, v0, a2         &g_Actor[side ^ 1]
        i_type(0x23, V1, A3, 0),                  # lw    a3, 0(v1)
        i_type(0x23, V1, T0, 4),                  # lw    t0, 4(v1)
        i_type(0x23, V0, T1, 0),                  # lw    t1, 0(v0)          the victim
        i_type(0x23, V0, T2, 4),                  # lw    t2, 4(v0)
        i_type(0x2B, A1, A3, 0),                  # sw    a3, 0(a1)
        i_type(0x2B, A1, T0, 4),                  # sw    t0, 4(a1)
        i_type(0x2B, A1, T1, 8),                  # sw    t1, 8(a1)
        i_type(0x2B, A1, T2, 0xC),                # sw    t2, 12(a1)
        i_type(0x24, T1, V0, 4),                  # lbu   v0, 4(t1)          victim id
        i_type(0x0F, 0, A3, bc_hi),               # lui   a3, hi(BaseCharacter)
        i_type(0x0B, V0, V1, FIRST_ADDED),        # sltiu v1, v0, 18
        i_type(0x05, V1, 0, 3),                   # bnez  v1, +3 (native row)
        r_type(A3, V0, A3, 0, 0x21),              # addu  a3, a3, v0         (delay slot)
        i_type(0x24, A3, V0, bc_lo),              # lbu   v0, lo(BaseCharacter)(a3)   added id: its template
        NOP,
        i_type(0x0F, 0, A3, tab_hi),              # lui   a3, hi(FRAMING)
        r_type(0, V0, V0, 1, 0x00),               # sll   v0, v0, 1
        r_type(V0, A3, V0, 0, 0x21),              # addu  v0, v0, a3
        i_type(0x21, V0, V0, tab_lo),             # lh    v0, lo(FRAMING)(v0)
        0x03E00008,                               # jr    ra
        i_type(0x29, A3, V0, h_lo),               # sh    v0, lo(g_FramingH)(a3)   (delay slot)
        NOP,
        NOP,
    ]
    if tab_hi != h_hi:                            # g_FramingH after an effect module, past a 64 KB boundary
        code[27:29] = [i_type(0x0F, 0, A3, h_hi), # lui   a3, hi(g_FramingH)   (the lh's load delay slot)
                       0x03E00008,                # jr    ra
                       i_type(0x29, A3, V0, h_lo)]   # sh v0, lo(g_FramingH)(a3)
        del code[30]
    assert len(code) == len(GET_ACTORS)
    return code


def reads(words, lo, hi, tab_lo):
    """[(lbu, sll, addu, load)] word indexes of the FRAMING reads in words[lo:hi]."""
    out = []
    for i in range(lo, hi):
        w = words[i]
        if w >> 26 != 0x24 or w & 0xFFFF != 4:                  # lbu R, 4(victim)
            continue
        r = (w >> 16) & 31
        between = []
        j = i + 1
        while j < hi and words[j] != r_type(0, r, r, 1, 0x00):     # sll R, R, 1
            between.append(j)
            j += 1
        if j >= hi or len(between) > 3:
            continue
        add, load = words[j + 1], words[j + 2]
        if add & 0x3F != 0x21 or add >> 26 or (add >> 11) & 31 != r or r not in ((add >> 21) & 31, (add >> 16) & 31):
            continue
        if load >> 26 not in (0x21, 0x25) or (load >> 21) & 31 != r or load & 0xFFFF:
            continue
        for k in between:                                       # untouched words must not use R
            x = words[k]
            regs = ((x >> 21) & 31, (x >> 16) & 31) + (((x >> 11) & 31,) if x >> 26 == 0 else ())
            if x != NOP and r in regs:
                raise ValueError(f'read at {i}: word {k} uses the index register')
        out.append((i, j, j + 1, j + 2))
    return out


def patch_body(name, base, getactors, framing, count, body):
    words = list(struct.unpack(f'<{len(body) // 4}I', body[:len(body) // 4 * 4]))
    got = struct.unpack_from(f'<{len(RETAIL)}h', body, framing - base)
    if got != RETAIL:
        raise ValueError(f'{name}: FRAMING at {framing:08X} holds {got}')
    g = getactors // 4
    for k, want in enumerate(GET_ACTORS):
        mask = RELINKED.get(k, 0xFFFFFFFF)
        if words[g + k] & mask != want & mask:
            raise ValueError(f'{name} +{getactors + 4 * k:#x}: expected {want:08X}, found {words[g + k]:08X}')
    h = scratch(base, body)
    words[g:g + len(GET_ACTORS)] = get_actors(words[g] & 0xFFFF, words[g + 2] & 0xFFFF, framing, h)
    lo, hi = READ_RANGES[base]
    found = reads(words, lo // 4, hi // 4, framing & 0xFFFF)
    if len(found) != count:
        raise ValueError(f'{name}: {len(found)} FRAMING reads, expected {count}')
    h_hi, h_lo = hi_lo(h)
    for lbu, sll, add, load in found:
        r, x, op = (words[lbu] >> 16) & 31, (words[load] >> 16) & 31, words[load] >> 26
        words[lbu] = i_type(0x0F, 0, r, h_hi)                 # lui R, hi(g_FramingH)
        words[sll] = i_type(op, r, x, h_lo)                   # lh/lhu X, lo(g_FramingH)(R)
        words[add] = NOP
        words[load] = NOP
    out = bytearray(body)
    struct.pack_into(f'<{len(words)}I', out, 0, *words)
    return bytes(out)


def patch_readers(bodies):
    """Install the change in the four Tsutomu overlays. bodies: {component: bytes}, edited in place."""
    for name, base, getactors, framing, count in SITES:
        bodies[name] = patch_body(name, base, getactors, framing, count, bodies[name])


def patch_headers(archive, manifest_components, orig):
    """Grow the four overlays' bss by g_FramingH. orig: the archive the component spans were measured on."""
    import ce_ghidra as g
    names = {s[0] for s in SITES}
    for c in manifest_components:
        if c['name'] not in names:
            continue
        off, size = g.span(orig, c['locator'])
        magic, body_size, bss = struct.unpack_from('<4sII', archive, off - 12)
        module = has_module(archive[off:off + size])
        if magic != b'DBI_' or body_size != size or bss != (0 if module else BSS):
            raise ValueError(f"{c['name']}: DBI_ header {magic} {body_size} {bss:#x}")
        struct.pack_into('<I', archive, off - 4, (size + 3 & ~3) - size + 4 if module else NEW_BSS)


if __name__ == '__main__':
    print(f'BaseCharacter {base_character():08X}')
    for name, base, getactors, framing, count in SITES:
        print(name, f'GetActors {base + getactors:08X}, FRAMING {framing:08X}, g_FramingH = base + body + {BSS:#x}')
