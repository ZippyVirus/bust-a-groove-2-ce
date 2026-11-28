"""prove_exe units, batch 10 group M1 (NEW CE 2026-11-27): the mesh primitive renderers Mesh_Draw 80029588 calls
(retail by jal for all 32 types; CE by jal for types 0-9 and through its table 800299B4 for 10-31).

    python tools/prove_exe.py --units MeshPrim_Type0,... --states 1000 --modes retail,ce,final

Source: decomp/main_executable/readable/mesh_prims.c (types 0-10, 12-26, 28-31; 11 and 27 are exe_x2.py's, in
mesh_draw.c). None of the routines differ between retail, prelink and disc, so the same C runs in all three modes
with no BAG2CE / BAG2CE_LINKED block.

GTE: the routines run NCLIP (the only GTE command they execute) and lwc2 / swc2 / mfc2. This module reuses
tools/proof_units/exe_x2.py's harness (the GTE model on the routine's COP2 instructions and on BLOB, the state's
gte_c / gte_d registers and 1F800000 scratchpad, ('GTE', ...) and ('scratchpad', ...) appended to the compared calls):
it adds its entries to exe_x2's GTE_UNITS. prove_exe loads every tools/proof_units/*.py with its own module object
(not via sys.modules), and exe_x2 installs its wrapper at import; importing exe_x2 here would give a second copy whose
wrapper would win and whose registry would lack exe_x2's own entries. So this module only adds a thin step in front
of Machine.__init__ that finds the GTE_UNITS of whichever exe_x2 copy installed the wrapper (by following the
wrapped __init__ chain) and adds this module's entries to it before exe_x2's wrapper looks the entry up. The same step
appends ('caller_args', the caller's words sp+0x10..sp+0x1B after the call) to the compared calls: the routines read
z / lit / ot from there and CE's Mesh_Draw stores z and lit there once for all calls, so the proof shows they are
left intact (prove_exe itself does not compare the stack).

State (realistic as Mesh_Draw sets it up, and wider): count 0 (retail calls every type, CE only nonzero counts),
1, 2, 3, 5 or up to 48; records with vertex indices 0..255 (0..127 and the tables in the scratchpad 1F800000 /
1F800200 when the state uses Mesh_Draw's scratchpad layout); xy tables with few distinct values in some states
(degenerate triangles: MAC0 = 0 must drop the primitive); depths 0..0x7FFF; lit indices mostly small, some up to
0xFFFF (lit[] at 80120000, every word read is written by the state); the ordering table at 80168000 (32 KB).
"""
import random
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SRC = ROOT / 'decomp/main_executable/readable/mesh_prims.c'
SCRATCH = 0x1F800000
SP = 0x801CC000                 # prove_exe.SP
PRIMS, XYT, ZT, PKT, OT, LIT = 0x80150000, 0x80152000, 0x80152400, 0x80160000, 0x80168000, 0x80120000

# (type, entry, end, record size, packet size, lit record words)  -- end = next routine
TYPES = [
    (0, 0x80036230, 0x80036310, 0x08, 0x14, 1), (6, 0x80036310, 0x80036424, 0x0C, 0x1C, 2),
    (2, 0x80036424, 0x80036508, 0x10, 0x20, 1), (4, 0x80036508, 0x80036618, 0x14, 0x28, 2),
    (8, 0x80036618, 0x80036778, 0x18, 0x40, 3), (1, 0x80036778, 0x80036874, 0x08, 0x18, 1),
    (7, 0x80036874, 0x800369B0, 0x0C, 0x24, 2), (3, 0x800369B0, 0x80036AAC, 0x10, 0x28, 1),
    (5, 0x80036AAC, 0x80036BE8, 0x18, 0x34, 2), (9, 0x80036BE8, 0x80036D90, 0x20, 0x58, 4),
    (10, 0x80036D90, 0x80036E44, 0x10, 0x20, 0),
    (12, 0x80036F20, 0x8003703C, 0x14, 0x3C, 2), (13, 0x8003703C, 0x80037188, 0x18, 0x4C, 2),
    (14, 0x80037188, 0x8003728C, 0x10, 0x34, 1), (15, 0x8003728C, 0x800373B0, 0x14, 0x40, 1),
    (16, 0x800373B0, 0x80037464, 0x08, 0x14, 0), (17, 0x80037464, 0x80037534, 0x08, 0x18, 0),
    (18, 0x80037534, 0x80037614, 0x08, 0x1C, 1), (19, 0x80037614, 0x80037710, 0x08, 0x20, 1),
    (20, 0x80037710, 0x80037824, 0x0C, 0x24, 2), (21, 0x80037824, 0x80037960, 0x10, 0x2C, 2),
    (22, 0x80037960, 0x80037A14, 0x08, 0x1C, 0), (23, 0x80037A14, 0x80037AE4, 0x08, 0x20, 0),
    (24, 0x80037AE4, 0x80037B98, 0x10, 0x1C, 0), (25, 0x80037B98, 0x80037C68, 0x14, 0x24, 0),
    (26, 0x80037C68, 0x80037D1C, 0x18, 0x28, 0),
    (28, 0x80037DF8, 0x80037EB8, 0x18, 0x44, 0), (29, 0x80037EB8, 0x80037F98, 0x20, 0x58, 0),
    (30, 0x80037F98, 0x8003804C, 0x10, 0x24, 0), (31, 0x8003804C, 0x8003811C, 0x14, 0x2C, 0),
]
M1_GTE = {e: dict(ref=[(e, end)]) for _, e, end, *_ in TYPES}


# ---- harness: register with exe_x2's GTE wrapper; compare the caller's argument words -------------------------------
def _x2_registry(M):
    """GTE_UNITS of the exe_x2 copy whose wrapper is in M.Machine.__init__'s chain (None if there is none)."""
    todo, seen = [M.Machine.__init__], set()
    while todo:
        f = todo.pop()
        if id(f) in seen or not callable(f):
            continue
        seen.add(id(f))
        g = getattr(f, '__globals__', {})
        if Path(g.get('__file__', '') or '').name == 'exe_x2.py' and isinstance(g.get('GTE_UNITS'), dict):
            return g['GTE_UNITS']
        todo += [c.cell_contents for c in (getattr(f, '__closure__', None) or ()) if callable(c.cell_contents)]
    return None


def _patch(M):
    if getattr(M.Machine, '_m1_reg', False):
        return
    init0, run0 = M.Machine.__init__, M.Machine.run

    def init(self, image, entry, stubs):
        reg = _x2_registry(M)
        if reg is not None:          # without exe_x2 loaded, an M1 unit stops at its first COP2 instruction
            reg.update(M1_GTE)
        init0(self, image, entry, stubs)

    def run(self, state):
        res = run0(self, state)
        if state.get('m1_args'):
            res['calls'].append(('caller_args', bytes(self.uc.mem_read((SP + 0x10) & 0x1FFFFFFF, 12))))
        return res

    M.Machine.__init__, M.Machine.run, M.Machine._m1_reg = init, run, True


def _install():
    main = sys.modules.get('__main__')
    if main is not None and Path(getattr(main, '__file__', '') or '').name == 'prove_exe.py':
        _patch(main)
    sys.path.insert(0, str(ROOT / 'tools'))
    import prove_exe
    _patch(prove_exe)


_install()


# ---- state ------------------------------------------------------------------------------------------------------------
def gte_regs(rng):
    """Random GTE registers (exe_x2.gte_regs' register sets; NCLIP reads only SXY0..2, the rest checks the file)."""
    c = [(r, rng.randrange(1 << 32)) for r in range(31)]
    d = [(r, rng.randrange(1 << 32)) for r in list(range(0, 15)) + list(range(16, 29)) + [30]]
    return dict(gte_c=c, gte_d=d)


def prim_state(rng, rec_size, nlit):
    mem, blobs = [], []
    count = rng.choice([0, 0, 1, 2, 3, 5, rng.randint(1, 16), rng.randint(1, 48)])
    scratch_layout = rng.random() < .35          # Mesh_Draw: xy at 1F800000, z at 1F800200 (<= 128 vertices)
    nv = 0x80 if scratch_layout else 0x100
    vidx = lambda: rng.randrange(nv)
    # screen xy: plain random, small spans, or a handful of distinct points (degenerate / zero-area triangles)
    kind = rng.random()
    span = rng.choice([0x40, 0x200, 0x3FF])
    pts = [struct.pack('<hh', rng.randint(-span, span), rng.randint(-span, span)) for _ in range(rng.randint(1, 4))]
    if kind < .2:
        xy = b''.join(rng.choice(pts) for _ in range(nv))
    elif kind < .3:
        xy = b''.join(struct.pack('<hh', rng.randint(-2, 2), rng.randint(-2, 2)) for _ in range(nv))
    else:
        xy = b''.join(struct.pack('<hh', rng.randint(-span, span), rng.randint(-span, span)) for _ in range(nv))
    z = b''.join(struct.pack('<I', rng.choice([rng.randrange(0x8000), rng.randrange(0x800), 0, 0x7FFF]))
                 for _ in range(nv))
    lit_idx = lambda: rng.choice([rng.randrange(0x40), rng.randrange(0x400), rng.randrange(0x10000)])
    recs, used = bytearray(), set()
    for _ in range(count):
        a, b, c, d = vidx(), vidx(), vidx(), vidx()
        if rng.random() < .1:
            b = a
        rec = bytearray(rng.randbytes(rec_size))
        struct.pack_into('<I', rec, 0, d | a << 8 | b << 16 | c << 24)
        for k in range(1, 1 + nlit):
            lo, hi = lit_idx(), lit_idx()
            used.update((lo, hi))
            struct.pack_into('<I', rec, 4 * k, lo | hi << 16)
        recs += rec
    for i in used:                                # every lit word the routine can read
        mem.append((LIT + 4 * i, rng.randrange(1 << 32), 4))
    blobs.append((PRIMS, bytes(recs) + rng.randbytes(8)))
    scratch = bytearray(rng.randbytes(0x400))
    if scratch_layout:
        scratch[0:0x200] = xy
        scratch[0x200:0x400] = z
        xy_arg, z_arg = SCRATCH, SCRATCH + 0x200
    else:
        blobs += [(XYT, xy), (ZT, z)]
        xy_arg, z_arg = XYT, ZT
    blobs.append((PKT, rng.randbytes(0x58 * count + 0x10)))
    blobs.append((OT, rng.randbytes(0x8000)))
    args = [count, PKT, PRIMS, xy_arg, z_arg, LIT, OT]
    return dict(mem=mem, bytes=blobs, args=args, scratch=bytes(scratch), m1_args=True,
                clobber=[rng.randrange(1 << 32) for _ in range(12)], **gte_regs(rng))


def _unit(t, entry, rec, nlit):
    return dict(name=f'MeshPrim_Type{t}', entry=entry, source=SRC, ret=32, stubs={},
                state=lambda rng, rec=rec, nlit=nlit: prim_state(rng, rec, nlit))


UNITS = [_unit(t, e, rec, nlit) for t, e, end, rec, pkt, nlit in TYPES]
