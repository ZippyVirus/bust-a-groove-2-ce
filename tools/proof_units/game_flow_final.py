"""prove_exe units: Game Flow routines the final link changes (decomp/game_flow/final_link/*.c), NEW CE 2026-11-27.

prove_exe's images load Game Flow at 8008F6C0 next to the executable (retail, prelink, disc), so a native Game Flow
routine is proven like an executable one. Hud_DrawNameLabel 80093D88: the label records and texture-slot pointers are
written entry by entry at their Studio addresses, so the relink map (prove_exe.linked) puts each where the disc reads
it; in final mode every one of the 2 x 32 texture-slot entries points at its own sheet, so a 19-row stride shows.
SetSprt / SetDrawTPage are PsyQ (pure) and run in both images.
"""
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SRC = ROOT / 'decomp/game_flow/final_link/hud_draw_name_label.c'
ACT, SHEETS, PRIMS, OT = 0x80150000, 0x80154000, 0x80160000, 0x8016F000


def state(rng):
    mem = []
    add = lambda a, v, n: mem.append((a, v, n))
    for s in range(2):
        a = ACT + 0x1000 * s
        add(a, rng.randrange(1 << 64), 8)
        add(a + 4, rng.randrange(18), 1)                         # character
        add(a + 6, rng.choice([0, 1, 1, 0]), 1)                  # costume
        add(0x80060E30 + 8 * s, a, 4)
        add(0x8005FBBC + s, rng.choice([0, 1, 2]), 1)            # g_PlayerCommandMode
    for s in range(2):
        for c in range(19):                                       # CharTexSlots[side][character] (entry by entry)
            add(0x800548CC + 4 * (19 * s + c), SHEETS + 0x400 * (19 * s + c), 4)
    for k in range(38):                                           # the label sheets: 8 records of 0x30 each
        base = SHEETS + 0x400 * k
        for r in range(8):
            add(base + 0x30 * r + 0xE, rng.randrange(1 << 16), 2)   # u, v
            add(base + 0x30 * r + 0x16, rng.randrange(0x200), 2)    # tpage
    for cos in range(2):                                          # NameLabel_Records[costume][character]
        for c in range(18):
            at = 0x8009EB20 + 6 * (18 * cos + c)
            add(at, rng.randrange(1 << 32), 4)                    # u, v, w, h
            add(at + 4, rng.randrange(8), 2)                      # sprite
    add(0x8009EBF8, rng.randrange(1 << 32), 4)                    # NameLabel_AnchorX[2]
    add(0x8009EBFC, rng.randrange(1 << 24), 3)                    # NameLabel_ClutRowByMode[3]
    add(0x80056010, rng.randrange(1 << 16), 2)                    # g_HudSprites[1].clut
    add(0x80052E10, PRIMS + 4 * rng.randrange(0x100), 4)          # g_PrimNext
    add(0x8006EE74, OT, 4)
    add(OT, rng.randrange(1 << 32), 4)
    return dict(mem=mem, args=[rng.choice([0, 1]) | rng.randrange(256) << 8])


def final_extra(rng, st):
    """The disc's table: 32 entries per side, each its own sheet (CE rows 19..31 included)."""
    import prove_exe as P
    st = dict(st, mem=list(st['mem']))
    import native_tables
    native_tables.layout()
    t = next(t for t in native_tables.TABLES if t.name == 'CharTexSlots')
    for s in range(2):
        for c in range(32):
            k = (32 * s + c) % 38
            st['mem'].append((t.new + 4 * (32 * s + c), SHEETS + 0x400 * k + 0x10 * (c >= 19), 4))
    return st


UNITS = [dict(name='Hud_DrawNameLabel', entry=0x80093D88, source=SRC, ret=0, state=state, final_extra=final_extra)]
