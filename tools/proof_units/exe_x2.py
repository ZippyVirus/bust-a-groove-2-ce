"""prove_exe units, batch X2 (NEW CE 2026-11-27): drawing -- meshes, stage nodes, sprites, the camera view, the
frame loop (mostly what the WIDESCREEN option changes), and the GTE routines CE sped up.

    python tools/prove_exe.py --units Mesh_TransformVertices,... --states 1000 --modes retail,ce,final

GTE. Unicorn has no COP2. This module wraps prove_exe's Machine (it does not edit prove_exe.py): for a unit listed
in GTE_UNITS the reference machine gets tools/gte_model.py hooked on every COP2 instruction of the routine's code
range (plus any natively run callee ranges) and the C machine on every COP2 instruction of BLOB (plus the same
callee ranges). Both start each state from the same GTE registers (state 'gte_c' / 'gte_d': (register, word) pairs)
and the same scratchpad (1F800000, state 'scratch', mapped here), and both end with two extra entries appended to the
compared call list: ('GTE', every command word with the whole register file as it was when it ran, the final
register file) and ('scratchpad', its 1 KB). A different command, operand, transfer or scratchpad byte fails.

Units and sources (decomp/main_executable/readable/):
  mesh_draw.c    Mesh_TransformVertices 80035F60, Mesh_LightNormals 8003602C, MeshPrim_Type11 80036E44,
                 MeshPrim_Type27 80037D1C, Mesh_Draw 80029588, Stage_DrawNode 80029DBC (twice: the whole stack, and
                 Stage_DrawNode_MeshArgs with Mesh_Draw stubbed to record its arguments), Stage_DrawNodeList 80029F04;
                 CE_MeshBoxCull (NEW CE, 80029A0C) runs inside the node units.
  pose_blend.c   Pose_BlendMatrix 80012140 (with 800120CC / 800122E0), Clip_RootOffset 800128CC
  point_list.c   PointList_Project 8001F278
  camera_view.c  Camera_BuildView 80017A50
  sprite3d.c     Sprite3D_DrawFT4Cam 8002DB48, _DrawFT4 8002DDE4, _DrawFT4Mirror 8002E064, _DrawFT4Base 8002E2E4,
                 _DrawFT4Rotated 8002E580
  hamm_stage_cull.c  Exe_8004BD18 (retail PsyQ_InstallHandlerPair / CE_HammStageCull)
  frame_display.c    Game_Main 8001E840 (its endless loop ends at a scripted state update: the update stub returns to
                 the harness's sentinel with the entry's sp and callee-saved registers on both sides)
Natively run on both sides: the hand-written GTE routines a unit's routine calls (retail bytes vs the C's own), the
PsyQ GTE helpers (SetRotMatrix / SetLightMatrix / SetTransMatrix, RotTransPers, stsxy3/stsz3/RTPT3 helpers,
ApplyMatrixLV), RotMatrix, RotMatrixZ, TransMatrix, Copy32Bytes, SetPolyFT4, SetSemiTrans (same bytes everywhere).
Stubbed: the 32 primitive renderers in the mesh units (a model advances the packet cursor), GPU/display/pad/timer/
CD/sound calls, Clip_SampleRoot, Camera_ConcatTargetInverse (('mem', 32) of its target), the library calls of 8004BD18.
Final-link-only addresses (g_BillboardMagic 800527D0, g_ViewAspectX 800527D4, g_AddedStageTrack 80052684) are written
by final_extra at their literal addresses.
"""
import random
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import gte_model  # noqa: E402

READABLE = ROOT / 'decomp/main_executable/readable'
MESH_SRC = READABLE / 'mesh_draw.c'
SCRATCH = 0x1F800000
BLOB, BLOB_END = 0x801A0000, 0x801B0000

GTE_UNITS = {}                  # retail entry -> dict(ref=[(lo, hi)], native=[(lo, hi)])
_PENDING = [None]


# ---- harness: the GTE model and the scratchpad on both machines -----------------------------------------------------
def _patch(M):
    if getattr(M.Machine, '_x2_gte', False):
        return
    init0, run0 = M.Machine.__init__, M.Machine.run

    def init(self, image, entry, stubs):
        init0(self, image, entry, stubs)
        cfg, ranges = None, []
        if entry in GTE_UNITS:
            cfg = GTE_UNITS[entry]
            same = {a: self.image[a & 0x1FFFFF:(a & 0x1FFFFF) + n] for a, n in cfg.get('same_bytes', ())}
            _PENDING[0] = (cfg, same)
            ranges = list(cfg['ref'])
        elif BLOB <= entry < BLOB_END and _PENDING[0] is not None:
            (cfg, same), _PENDING[0] = _PENDING[0], None
            ranges = [(BLOB, BLOB_END)]
            if same:                # a reference stub the C side does not call (it stubs its own copy instead)
                img = bytearray(self.image)
                for a, data in same.items():
                    img[a & 0x1FFFFF:(a & 0x1FFFFF) + len(data)] = data
                self.image = bytes(img)
        self.x2 = cfg
        if cfg is None:
            return
        ranges += cfg.get('native', [])
        self.uc.mem_map(SCRATCH, 0x1000)
        self.gte = gte_model.GTE()
        delay = set()
        for lo, hi in ranges:
            sites = gte_model.cop2_sites(self.image, 0x80000000, lo, hi, delay)
            self.gte.attach(self.uc, lo, hi, sites=sites, delay_slots=delay)

    def run(self, state):
        if not getattr(self, 'x2', None):
            return run0(self, state)
        g = self.gte
        g.__init__()
        g.trace = True
        for r, w in state.get('gte_c', ()):
            g.ctc2(r, w)
        for r, w in state.get('gte_d', ()):
            g.mtc2(r, w)
        self.uc.mem_write(SCRATCH, bytes(state.get('scratch', b'')).ljust(0x400, b'\0')[:0x400])
        res = run0(self, state)
        res['calls'].append(('GTE', tuple(g.log), g.state()))
        res['calls'].append(('scratchpad', bytes(self.uc.mem_read(SCRATCH, 0x400))))
        return res

    M.Machine.__init__, M.Machine.run, M.Machine._x2_gte = init, run, True


def _install():
    main = sys.modules.get('__main__')
    if main is not None and Path(getattr(main, '__file__', '') or '').name == 'prove_exe.py':
        _patch(main)
    import prove_exe
    _patch(prove_exe)


_install()


# ---- state helpers ----------------------------------------------------------------------------------------------------
class St:
    def __init__(self, rng):
        self.rng, self.mem, self.bytes_ = rng, [], []

    def m(self, a, v, n):
        self.mem.append((a, v & ((1 << 8 * n) - 1), n))

    def b(self, a, data):
        self.bytes_.append((a, bytes(data)))

    def done(self, args, **kw):
        return dict(mem=self.mem, bytes=self.bytes_, args=args, **kw)


def s16(rng, lo=-0x8000, hi=0x7FFF):
    return rng.randint(lo, hi) & 0xFFFF


def gte_regs(rng, h=None):
    """Plausible GTE registers: a rotation matrix of unit-ish rows (or random), translation, light/colour matrices,
    BK/FC, the screen offset and H (the game's 0x180, or random), DQA/DQB, ZSF3/4; random data registers."""
    c = []
    for r in range(5):                                   # rotation
        c.append((r, rng.choice([rng.randrange(1 << 32), (s16(rng, -0x1000, 0x1000) | s16(rng, -0x1000, 0x1000) << 16)])))
    for r in (5, 6, 7):                                  # TR
        c.append((r, rng.choice([rng.randint(-0x4000, 0x4000), rng.randint(0, 0x8000), rng.randrange(1 << 32)])))
    for r in range(8, 21):                               # light, BK, light colour
        c.append((r, rng.choice([rng.randrange(1 << 32), s16(rng, -0x1000, 0x1000) | s16(rng, -0x1000, 0x1000) << 16,
                                 rng.randint(0, 0x1000)])))
    for r in (21, 22, 23):                               # FC
        c.append((r, rng.choice([rng.randint(0, 0xFF0), rng.randrange(1 << 32)])))
    c += [(24, rng.choice([0x1000000, 0x1400000, rng.randrange(1 << 32)])),
          (25, rng.choice([0x780000, 0x800000, rng.randrange(1 << 32)])),
          (26, h if h is not None else rng.choice([0x180, 0x200, 0x100, rng.randrange(0x10000)])),
          (27, rng.choice([rng.randrange(0x10000), 0xFFFF - 0x80])), (28, rng.randrange(1 << 32)),
          (29, rng.randrange(0x10000)), (30, rng.randrange(0x10000))]
    d = [(r, rng.randrange(1 << 32)) for r in list(range(0, 15)) + list(range(16, 29)) + [30]]
    return dict(gte_c=c, gte_d=d)


def svec_words(rng, n, extra=2, span=0x2000):
    out = bytearray()
    for _ in range(n + extra):
        out += struct.pack('<4h', *(rng.randint(-span, span) for _ in range(3)), rng.randint(-0x8000, 0x7FFF))
    return out


# ---- Mesh_TransformVertices 80035F60 -----------------------------------------------------------------------------------
VERTS, XY, Z = 0x80150000, 0x80158000, 0x8015C000


def transform_state(rng):
    st = St(rng)
    n = rng.choice([0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, rng.randint(12, 0x80), rng.randint(1, 0x200)])
    span = rng.choice([0x100, 0x2000, 0x7FFF])
    st.b(VERTS, svec_words(rng, n, 2, span))
    st.b(XY, bytes(rng.randrange(256) for _ in range(4 * n + 16)))
    st.b(Z, bytes(rng.randrange(256) for _ in range(4 * n + 16)))
    xy, z = rng.choice([(XY, Z), (SCRATCH, SCRATCH + 0x200), (XY, SCRATCH + 0x200)])
    if xy == SCRATCH:
        n = min(n, 0x80)
    return st.done([VERTS, xy, z, n], scratch=bytes(rng.randrange(256) for _ in range(0x400)),
                   clobber=[rng.randrange(1 << 32) for _ in range(12)], **gte_regs(rng))


GTE_UNITS[0x80035F60] = dict(ref=[(0x80035F60, 0x80036028)])


# ---- Mesh_LightNormals 8003602C ----------------------------------------------------------------------------------------
NORMALS, LIT = 0x80150000, 0x80158000


def light_state(rng):
    st = St(rng)
    ga, gb = rng.choice([0, 1, 2, 3, 5]), rng.choice([0, 0, 1, 2, 3])
    data, total = bytearray(), 0
    for _ in range(ga):
        n = rng.choice([1, 2, 3, 4, 5, 6, 7, 8, rng.randint(1, 40)])
        data += struct.pack('<II', rng.randrange(1 << 32), n) + svec_words(rng, n, 0, 0x1000)
        total += n
    data += svec_words(rng, 3, 0, 0x1000)          # what the triple loop preloads past the last group
    if gb:
        data = data[:-24]
    for _ in range(gb):
        n = rng.choice([1, 2, 3, rng.randint(1, 12)])
        data += struct.pack('<II', rng.randrange(1 << 24) | rng.choice([1, 2, 3, 4, 8]) << 24, n)
        data += svec_words(rng, n, 0, 0x1000)
        total += n
    data += svec_words(rng, 2, 0, 0x1000)
    st.b(NORMALS, data)
    st.b(LIT, rng.randbytes(4 * total + 16))
    return st.done([NORMALS, LIT, ga, gb], clobber=[rng.randrange(1 << 32) for _ in range(12)], **gte_regs(rng))


GTE_UNITS[0x8003602C] = dict(ref=[(0x8003602C, 0x80036230)])


# ---- the two renderers that waited after NCLIP: types 11 (80036E44) and 27 (80037D1C) ---------------------------------
PKT, PRIMS, XYT, ZT, OTB = 0x80150000, 0x80154000, 0x80156000, 0x80156400, 0x80160000


def prim_state(rng, prim_size):
    st = St(rng)
    count = rng.choice([0, 1, 2, 3, 5, rng.randint(1, 40)])
    st.b(PKT, rng.randbytes(0x34 * count + 8))
    st.b(PRIMS, rng.randbytes(prim_size * count + 8))
    span = rng.choice([0x40, 0x200, 0x400])
    st.b(XYT, b''.join(struct.pack('<hh', rng.randint(-span, span), rng.randint(-span, span)) for _ in range(256)))
    st.b(ZT, b''.join(struct.pack('<I', rng.choice([rng.randrange(0x10000), rng.randrange(0x800)]))
                      for _ in range(256)))
    st.b(OTB, rng.randbytes(0x10000))
    return st.done([count, PKT, PRIMS, XYT, ZT, rng.randrange(1 << 32), OTB],
                   clobber=[rng.randrange(1 << 32) for _ in range(12)], **gte_regs(rng))


GTE_UNITS[0x80036E44] = dict(ref=[(0x80036E44, 0x80036F20)])
GTE_UNITS[0x80037D1C] = dict(ref=[(0x80037D1C, 0x80037DF8)])


# ---- Pose_BlendMatrix 80012140 (helpers 800120CC Pose_LerpRow, 800122E0 Pose_NormalizeRow) ------------------------
POSE_SRC = READABLE / 'pose_blend.c'
MA, MB, MOUT = 0x80150000, 0x80151000, 0x80152000


def matrix_bytes(rng, pose=True):
    def row():
        if rng.random() < .85:
            return [rng.randint(-0x1000, 0x1000) for _ in range(3)]
        return [rng.choice((-0x8000, 0x7FFF, 0, 1, -1, rng.randrange(-0x8000, 0x8000))) for _ in range(3)]
    flag = 0x80000000 if pose and rng.random() < .12 else rng.randrange(1 << 32)
    return struct.pack('<9hH', *(row() + row() + row()), rng.randrange(0x10000)) + struct.pack('<I', flag) +         rng.randbytes(8)


def blend_state(rng):
    st = St(rng)
    n = rng.choice([0, 1, 2, 3, 5, 8, -1]) if rng.random() < .3 else rng.randint(1, 8)
    for k in range(max(n, 0) + 1):
        st.b(MA + 0x20 * k, matrix_bytes(rng))
        st.b(MB + 0x20 * k, matrix_bytes(rng))
    st.b(MOUT, rng.randbytes(0x20 * (max(n, 0) + 1)))
    t = rng.choice((0, 0x1000, 0x800, 1, 0xFFF)) if rng.random() < .25 else rng.randint(0, 0x1000)
    st.b(0x80010000 - 0x100, rng.randbytes(0x100))        # what an index below the rsqrt table reads
    return st.done([MA, MB, MOUT, t, n & 0xFFFFFFFF], scratch=rng.randbytes(0x400),
                   clobber=[rng.randrange(1 << 32) for _ in range(12)], **gte_regs(rng))


GTE_UNITS[0x80012140] = dict(ref=[(0x800120CC, 0x800123E8)])


# ---- Clip_RootOffset 800128CC -----------------------------------------------------------------------------------------
ACTOR, CLIPS, STAGE_REC, ROOT_OUT = 0x80150000, 0x80156000, 0x8015D000, 0x8015E000
STAGE_PTR, ADDED_TRACK, ROBO_TINY = 0x8008A2C8, 0x80052684, 0x801DB8DC


def root_state(rng):
    st = St(rng)
    actor = bytearray(rng.randbytes(0x1560))          # 'mem' is written before 'bytes': fields go into the blob
    struct.pack_into('<I', actor, 0x824, CLIPS)
    struct.pack_into('<I', actor, 0x154C, rng.randint(0, 3))
    actor[5] = rng.choice([0, 1, 2, 3, rng.randrange(256)])
    actor[7] = rng.choice([0, 0, 1, rng.randrange(256)])
    st.b(ACTOR, actor)
    for k in range(4):
        st.m(CLIPS + 4 * k, CLIPS + 0x100 + 0x20 * k, 4)
        st.m(CLIPS + 0x100 + 0x20 * k + 6, rng.choice([0, 1, 2, 3, 4, 5, 8, 0xFF]), 1)
    st.m(STAGE_PTR, STAGE_REC, 4)
    st.m(STAGE_REC, rng.choice([11, 11, 0, 0, 5, rng.randrange(256)]), 1)
    track = rng.choice([0xC6, 0xC6, 0, 0xC5, rng.randrange(256)])
    st.m(ADDED_TRACK, track, 1)
    st.b(ROBO_TINY, bytes(rng.choice([0, 0, 1, rng.randrange(256)]) for _ in range(256)))
    st.b(ROOT_OUT, rng.randbytes(16))
    return st.done([ACTOR, rng.randrange(1 << 32), rng.randrange(1 << 32), ROOT_OUT,
                    rng.choice([0, 1, 7, 8, 9, 0x40, rng.randrange(1 << 16), rng.randrange(1 << 32)])],
                   rets={'Clip_SampleRoot': [rng.randrange(1 << 32)]}, track=track,
                   clobber=[rng.randrange(1 << 32) for _ in range(12)])


def root_final(rng, st):
    """The disc reads g_AddedStageTrack at its literal address (BaseCharacter's vacated slot after the relink)."""
    st = dict(st)
    st['mem'] = st['mem'] + [(ADDED_TRACK, st['track'], 1)]
    return st


# ---- PointList_Project 8001F278 ---------------------------------------------------------------------------------------
PL_SRC = READABLE / 'point_list.c'
# the PsyQ GTE helpers it calls, run natively on both sides (same bytes in every image) on the same model
GTE_HELPERS = [(0x80045FFC, 0x80046010), (0x8004601C, 0x80046030), (0x800460AC, 0x800460DC), (0x80047BDC, 0x80047C08)]


def point_list_state(rng):
    st = St(rng)
    n = rng.choice([2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, rng.randint(2, 0x60)])
    span = rng.choice([0x100, 0x1000, 0x7FFF])
    st.b(VERTS, svec_words(rng, n, 3, span))
    xy, z = rng.choice([(XY, Z), (XY, Z), (SCRATCH, SCRATCH + 0x200)])
    st.b(XY, rng.randbytes(4 * n + 16))
    st.b(Z, rng.randbytes(4 * n + 16))
    regs = gte_regs(rng)
    regs['gte_c'].append((31, rng.randrange(1 << 32)))
    return st.done([VERTS, xy, z, n], scratch=rng.randbytes(0x400),
                   clobber=[rng.randrange(1 << 32) for _ in range(12)], **regs)


GTE_UNITS[0x8001F278] = dict(ref=[(0x8001F278, 0x8001F450)], native=GTE_HELPERS)


# ---- Camera_BuildView 80017A50 ----------------------------------------------------------------------------------------
CAM_SRC = READABLE / 'camera_view.c'
APPLY_MATRIX_LV = (0x8004588C, 0x80045A00)         # PsyQ ApplyMatrixLV (MVMVA), run natively on the model
VIEW_ASPECT_X = 0x800527D4                          # NEW CE g_ViewAspectX (final link only, literal address)
DANCER_OBJS, DANCER_A = 0x80060E30, 0x80154000


def camera_state(rng):
    st = St(rng)
    small = lambda: rng.choice([0, 0, 1, 2, 3, rng.randrange(256)])
    for k in range(3):
        st.m(0x8005E538 + 4 * k, rng.choice([rng.randint(-0x8000, 0x8000), rng.randrange(1 << 32)]), 4)
    st.m(0x8005E4C4, rng.choice([0, 1, rng.randrange(256)]), 1)
    st.m(0x8005E548, s16(rng), 2)
    st.m(0x8005E530, rng.randrange(1 << 64), 8)                    # angles
    st.m(0x8005E500, rng.randrange(1 << 256), 32)                  # g_CameraRot (RotMatrix rewrites it)
    st.m(0x8005E4D0, rng.randrange(1 << 256), 32)                  # g_CameraView (Copy32Bytes rewrites it)
    st.m(0x8005E560, rng.choice([0, rng.randint(-0x1000, 0x1000), rng.randrange(1 << 32)]), 4)
    st.m(0x8005E4C0, rng.choice([0, rng.randint(-0x400, 0x400)]), 4)
    st.m(0x8005FC36, rng.choice([0, 0, 1, s16(rng)]), 2)
    st.m(0x8005FC68, rng.choice([0, 0, 1, s16(rng)]), 2)
    stage = bytearray(rng.randbytes(0x60))
    stage[0] = rng.choice([11, 11, 11, 5, 5, 0, rng.randrange(256)])
    st.b(STAGE_REC, stage)
    st.m(STAGE_PTR, STAGE_REC, 4)
    st.m(0x801EA08C, rng.choice([0, 1, 0xFF, rng.randrange(256)]), 1)
    st.m(0x8005FB4A, small(), 1)
    st.m(0x8005FBCA, rng.choice([0, 1, small()]), 1)
    st.m(0x8005FB89, small(), 1)
    st.m(0x8005E6A4, rng.choice([1, 1, 2, 3, 4, s16(rng)]), 2)
    st.m(0x8005FC81, rng.choice([0, 1, small()]), 1)
    st.m(0x8005FBB0, rng.choice([0, 1, 1, 2, small()]), 1)
    for k in range(-2, 2):                                          # (s8)(side ^ 1) is -2..1
        obj = DANCER_A + 0x2000 * (k + 2)
        st.m(DANCER_OBJS + 8 * k, obj, 4)
        st.b(obj + 0x14C4, rng.randbytes(0x20))
    st.m(0x8005E3E8, rng.choice([0, 0, 1, rng.randrange(256)]), 1)
    st.m(0x8005E3EA, rng.choice([0, 0, 1, s16(rng)]), 2)
    st.m(0x8005E4CC, rng.choice([0, 0, 1, rng.randrange(1 << 32)]), 4)
    regs = gte_regs(rng)
    return st.done([], scratch=rng.randbytes(0x400), aspect=rng.choice([0x199A, 0x1334, rng.randrange(0x10000)]),
                   clobber=[rng.randrange(1 << 32) for _ in range(12)], **regs)


def camera_final(rng, st):
    st = dict(st)
    st['mem'] = st['mem'] + [(VIEW_ASPECT_X, st['aspect'], 2)]
    return st


GTE_UNITS[0x80017A50] = dict(ref=[(0x80017A50, 0x80017DE8)], native=[APPLY_MATRIX_LV])


# ---- the five billboard routines 8002DB48 / 8002DDE4 / 8002E064 / 8002E2E4 / 8002E580 -------------------------------
SPRITE_SRC = READABLE / 'sprite3d.c'
GTE_LIB = [(0x80045F4C, 0x80046030), (0x800460AC, 0x800460DC)]    # Set*Matrix, stsz3/stsxy3, RotTransPers
BILLBOARD_MAGIC = 0x800527D0                                        # NEW CE g_BillboardMagic (final link only)
SPR_POS, SPR_PRIMS, SPR_OT = 0x80150000, 0x80158000, 0x80160000


def view_words(rng):
    """A camera-like MATRIX: rows near unit length, t with depth mostly in the billboard range."""
    m = [rng.randint(-0x300, 0x300) for _ in range(9)]
    for k in (0, 4, 8):
        m[k] = rng.choice([0x1000, 0xC00, -0x1000, rng.randint(-0x1000, 0x1000)])
    if rng.random() < .15:
        m = [rng.randint(-0x8000, 0x7FFF) for _ in range(9)]
    tr = [rng.randint(-0x600, 0x600), rng.randint(-0x600, 0x600), rng.choice([rng.randint(0x100, 0x4400),
                                                                              rng.randint(-0x8000, 0x10000)])]
    if rng.random() < .15:          # no rotation: SZ3 = t.z exactly, the billboards' depth limits (otz 0x60 / 0x105F)
        m = [0] * 9
        tr[2] = rng.choice([0x17C, 0x17F, 0x180, 0x183, 0x417C, 0x417F, 0x4180, 0x4183])
    return m, tr


def sprite_state(rng, rotated=False):
    st = St(rng)
    regs = gte_regs(rng, h=rng.choice([0x180, 0x180, 0x200, rng.randrange(0x10000)]))
    m, tr = view_words(rng)
    c = dict(regs['gte_c'])
    c[0], c[1] = (m[0] & 0xFFFF) | (m[1] & 0xFFFF) << 16, (m[2] & 0xFFFF) | (m[3] & 0xFFFF) << 16
    c[2], c[3], c[4] = (m[4] & 0xFFFF) | (m[5] & 0xFFFF) << 16, (m[6] & 0xFFFF) | (m[7] & 0xFFFF) << 16, m[8] & 0xFFFF
    c[5], c[6], c[7] = (x & 0xFFFFFFFF for x in tr)
    c[31] = rng.choice([0, 0, 0, 0x1000, 0x80001000, rng.randrange(1 << 32)])
    regs['gte_c'] = sorted(c.items())
    m2, tr2 = view_words(rng)
    st.b(0x8005E4D0, struct.pack('<9hH3i', *m2, rng.randrange(0x10000), *tr2))
    st.b(SPR_POS, struct.pack('<4h', *(rng.randint(-0x400, 0x400) for _ in range(3)), rng.randrange(-0x8000, 0x8000)))
    st.m(0x8006EE84, rng.choice([0x180, 0x180, 0x100, 0x200, rng.randint(1, 0x7FFF), -rng.randint(1, 0x7FFF)]), 4)
    st.m(0x80052E10, SPR_PRIMS, 4)
    st.b(SPR_PRIMS, rng.randbytes(0x30))
    st.b(SPR_OT, rng.randbytes(0x4400))
    wh = lambda: rng.choice([rng.randint(1, 0x80), rng.randint(-0x80, 0x100), rng.randrange(1 << 32)])
    args = [rng.randrange(1 << 32), rng.randrange(1 << 32), rng.randrange(1 << 32), SPR_POS,
            rng.randrange(1 << 32), rng.randrange(1 << 32), rng.randrange(1 << 32), wh(), wh(), rng.randrange(1 << 32),
            rng.choice([0x1000, 0x800, 0x2000, rng.randint(0, 0x4000), rng.randrange(1 << 32)])]
    if rotated:
        args.append(rng.choice([0, 0x400, 0x800, rng.randrange(0x10000), rng.randrange(1 << 32)]))
    args += [rng.choice([0, 0, 1, 2, 3, 4, rng.randrange(1 << 32)]), SPR_OT]
    return st.done(args, magic=rng.choice([0x66666667, 0x4CCCCCCE, rng.randrange(1 << 32)]),
                   clobber=[rng.randrange(1 << 32) for _ in range(12)], **regs)


def sprite_final(rng, st):
    st = dict(st)
    st['mem'] = st['mem'] + [(BILLBOARD_MAGIC, st['magic'], 4)]
    return st


for _e, _end in ((0x8002DB48, 0x8002DDE4), (0x8002DDE4, 0x8002E064), (0x8002E064, 0x8002E2E4),
                 (0x8002E2E4, 0x8002E580), (0x8002E580, 0x8002E96C)):
    GTE_UNITS[_e] = dict(ref=[(_e, _end)], native=GTE_LIB)


# ---- Mesh_Draw 80029588, Stage_DrawNode 80029DBC, Stage_DrawNodeList 80029F04 (CE_MeshBoxCull 80029A0C) -------------
RENDERERS = [0x80036230, 0x80036778, 0x80036424, 0x800369B0, 0x80036508, 0x80036AAC, 0x80036310, 0x80036874,
             0x80036618, 0x80036BE8, 0x80036D90, 0x80036E44, 0x80036F20, 0x8003703C, 0x80037188, 0x8003728C,
             0x800373B0, 0x80037464, 0x80037534, 0x80037614, 0x80037710, 0x80037824, 0x80037960, 0x80037A14,
             0x80037AE4, 0x80037B98, 0x80037C68, 0x80037D1C, 0x80037DF8, 0x80037EB8, 0x80037F98, 0x8003804C]


def renderer_model(uc, regs):
    """A renderer stand-in: the packet cursor advances by 0x10 per primitive (the count is the s16 in a0)."""
    n = ((regs[0] & 0xFFFF) ^ 0x8000) - 0x8000
    return (regs[1] + 0x10 * n) & 0xFFFFFFFF


RENDER_STUBS = {f'MeshPrim_{k:02d}': (a, (32,) * 7, renderer_model) for k, a in enumerate(RENDERERS)}
MESH_GTE = [(0x80029588, 0x80029F84), (0x80035F60, 0x80036230)]     # Mesh_Draw, CE_MeshBoxCull, the node walk,
                                                                     # Mesh_TransformVertices, Mesh_LightNormals
OT_PTR, DISPLAY_BUFFER = 0x8006EE88, 0x8006EE90


def build_mesh(rng, base, slots, lit_room):
    """A type-1 mesh at base with its arrays after the 0x120-byte header; returns (bytes, end)."""
    nverts = rng.choice([0, 1, 2, 3, 4, 5, 8, 12, rng.randint(1, 0x40), rng.randint(0x40, 0x90)])
    nin = rng.choice([0, 0, 1, 3, rng.randint(0, 16), rng.randint(0, 0x30)])
    nout = rng.choice([0, 0, 1, 3, rng.randint(0, 16)]) if nverts else 0
    if nverts + nin > 0xFF:
        nin = 0xFF - nverts
    h = bytearray(rng.randbytes(0x120))
    body = bytearray()
    at = [base + 0x120]

    def put(data):
        a = at[0]
        body.extend(data)
        at[0] += len(data)
        return a
    verts = put(svec_words(rng, nverts, 2, rng.choice([0x200, 0x1000, 0x7FFF])))
    groups, total = bytearray(), 0
    ga, gb = rng.choice([0, 1, 2, 3]), rng.choice([0, 0, 1, 2])
    for _ in range(ga):
        n = rng.choice([1, 2, 3, 4, 5, rng.randint(1, 12)])
        groups += struct.pack('<II', rng.randrange(1 << 32), n) + svec_words(rng, n, 0, 0x1000)
        total += n
    for _ in range(gb):
        n = rng.choice([1, 2, rng.randint(1, 5)])
        groups += struct.pack('<II', rng.randrange(1 << 24) | rng.choice([1, 2, 3]) << 24, n) + \
            svec_words(rng, n, 0, 0x1000)
        total += n
    groups += svec_words(rng, 3, 0, 0x1000)
    normals = put(groups)
    copy_out = put(b''.join(struct.pack('<I', rng.randrange(nverts) | (rng.randrange(256) << 8) |
                                         rng.randrange(slots) << 16) for _ in range(nout)))
    copy_in = put(b''.join(struct.pack('<I', rng.randrange(slots) | (nverts + k) << 16) for k in range(nin)))
    struct.pack_into('<5I', h, 0, 1, verts, normals, copy_out, copy_in)
    struct.pack_into('<6i', h, 0x94, nverts, rng.randint(0, max(0, lit_room - total)), ga, gb, nout, nin)
    for k in range(32):
        struct.pack_into('<H', h, 0xAC + 2 * k, rng.choice([0, 0, 0, 0, 1, 2, rng.randint(0, 9), rng.randrange(0x10000)]))
    if rng.random() < .2:
        h[0xAC:0xEC] = bytes(0x40)
    box = [rng.randint(-0x800, 0x800) for _ in range(3)]
    size = [rng.randint(0, 0x800) for _ in range(3)]
    struct.pack_into('<4h4h', h, 0xF0, *box, 0, *(b + s for b, s in zip(box, size)), 0)
    return bytes(h) + bytes(body), at[0]


MESH, SHARED_XY, SHARED_Z, MESH_LIT, MESH_OT = 0x80150000, 0x80160000, 0x80162000, 0x80164000, 0x80168000


def mesh_draw_state(rng):
    st = St(rng)
    data, end = build_mesh(rng, MESH, 0x400, 0x300)
    st.b(MESH, data)
    st.b(SHARED_XY, rng.randbytes(0x1000))
    st.b(SHARED_Z, rng.randbytes(0x800))
    st.b(MESH_LIT, rng.randbytes(0xC10))
    st.m(OT_PTR, MESH_OT, 4)
    third = rng.choice([0xFFFFFFFF, 0xFFFFFFFF, 0, 0x80150000, rng.randrange(1 << 32)])
    return st.done([MESH, 0x8015C000, third, SHARED_XY, SHARED_Z, MESH_LIT], scratch=rng.randbytes(0x400),
                   clobber=[rng.randrange(1 << 32) for _ in range(12)], **gte_regs(rng))


GTE_UNITS[0x80029588] = dict(ref=MESH_GTE)

WORK = 0x80150000                                   # the Stage_DrawNode unit's work area (0x15050 bytes)
NODES, NODE_MESHES, NODE_LIST = 0x80166000, 0x80167000, 0x8016E000


EDGE_H, EDGE_OFX, EDGE_OFY = 0x180, 0x1000000, 0x780000     # the projection the edge boxes are made for


def edge_box(rng):
    """A box whose eight corners project (identity rotation, no translation, H 0x180, offset 256/120) into a band
    around one of CE_MeshBoxCull's four limits (x -16 / 0x210, y -16 / 0x100), or behind the 32,767 depth limit."""
    z0 = rng.choice([0x200, 0x400, 0x800, 0x1000])
    if rng.random() < .1:
        z0 = rng.choice([0x7FF0, 0x7FFC, 0x8000])
    z1 = z0 + rng.randint(0, 8)
    side = rng.randrange(4)
    lim = (-16, 0x210, -16, 0x100)[side]
    a, b = sorted(rng.randint(lim - 0x18, lim + 0x18) for _ in range(2))
    inside = sorted(rng.randint(0x40, 0xB0) for _ in range(2))
    ox, oy = (256, 120)
    if side < 2:
        xs, ys = (a, b), inside
    else:
        xs, ys = (inside[0] + 0x40, inside[1] + 0x40), (a, b)
    zmin = z0
    fx = lambda s: (s - ox) * zmin // EDGE_H
    fy = lambda s: (s - oy) * zmin // EDGE_H
    lo = [fx(xs[0]), fy(ys[0]), z0]
    hi = [fx(xs[1]), fy(ys[1]), z1]
    return [max(-0x8000, min(0x7FFF, v)) for v in lo], [max(-0x8000, min(0x7FFF, v)) for v in hi]


def node_tree(rng, st, lit_room=0x200, edge=False):
    """Up to 9 nodes (0xB0 each) as a random tree, 1-3 meshes; returns (root, number of nodes). With `edge`, most
    meshes get a box near a culling limit and the nodes drawing them an identity screen matrix."""
    meshes, at, edgy = [], NODE_MESHES, set()
    for _ in range(rng.randint(1, 3)):
        data, end = build_mesh(rng, at, 0x1E00, lit_room)
        data = bytearray(data)
        if edge and rng.random() < .7:
            lo, hi = edge_box(rng)
            struct.pack_into('<4h4h', data, 0xF0, *lo, 0, *hi, 0)
            edgy.add(at)
        st.b(at, data)
        meshes.append(at)
        at = (end + 0xF) & ~0xF
    n = rng.choice([1, 2, 3, rng.randint(1, 9)])
    nodes = [bytearray(rng.randbytes(0xB0)) for _ in range(n)]
    for k, nd in enumerate(nodes):
        mesh = rng.choice(meshes)
        m, tr = view_words(rng)
        if mesh in edgy and rng.random() < .85:
            m, tr = [0x1000, 0, 0, 0, 0x1000, 0, 0, 0, 0x1000], [0, 0, 0]
        struct.pack_into('<9hH3i', nd, 0x6C, *m, rng.randrange(0x10000), *tr)      # screen
        struct.pack_into('<I', nd, 0x8C, mesh)
        struct.pack_into('<III', nd, 0x94, 0, 0, 0)
        struct.pack_into('<I', nd, 0xA0, rng.choice([1, 1, 1, 0, 2, rng.randrange(1 << 32)]))
    for k in range(1, n):
        while True:
            parent = rng.randrange(k)
            slot = rng.choice([0x94, 0x98])
            if struct.unpack_from('<I', nodes[parent], slot)[0] == 0:
                struct.pack_into('<I', nodes[parent], slot, NODES + 0xB0 * k)
                break
    for k, nd in enumerate(nodes):
        st.b(NODES + 0xB0 * k, nd)
    return NODES, n


def edge_gte(rng, edge):
    regs = gte_regs(rng, h=rng.choice([0x180, 0x200]))
    if edge:
        c = dict(regs['gte_c'])
        c[24], c[25], c[26] = EDGE_OFX, EDGE_OFY, EDGE_H
        regs['gte_c'] = sorted(c.items())
    return regs


def node_list(rng, st, n):
    counts, visible = NODE_LIST + 0x10, NODE_LIST + 0x40
    st.b(counts, b''.join(struct.pack('<h', rng.choice([0, 0, 1, 5, rng.randint(-8, 64)])) for _ in range(n + 1)))
    st.b(visible, bytes(rng.choice([0, 1, 1, 1, rng.randrange(256)]) for _ in range(n + 1)))
    return counts, visible


def draw_node_state(rng):
    st = St(rng)
    edge = rng.random() < .5
    root, n = node_tree(rng, st, edge=edge)
    counts, visible = node_list(rng, st, n)
    st.b(NODE_LIST, struct.pack('<iII', rng.choice([15, 15, rng.randrange(16)]), counts, visible))
    st.b(WORK, rng.randbytes(0x2000))
    st.b(WORK + 0x7800, rng.randbytes(0x1000))
    st.b(WORK + 0x15040, struct.pack('<iIII', rng.choice([-1, 0, 3]), rng.randrange(1 << 32), NODE_LIST,
                                     rng.randrange(1 << 32)))
    st.m(OT_PTR, MESH_OT, 4)
    st.m(DISPLAY_BUFFER, rng.choice([0, 1]), 4)
    root = rng.choice([root, root, root, 0])
    return st.done([root], regs={'v0': WORK}, scratch=rng.randbytes(0x400),
                   clobber=[rng.randrange(1 << 32) for _ in range(12)], **edge_gte(rng, edge))


def draw_node_list_state(rng):
    st = St(rng)
    edge = rng.random() < .5
    root, n = node_tree(rng, st, edge=edge)
    counts, visible = node_list(rng, st, n)
    st.m(OT_PTR, MESH_OT, 4)
    st.m(DISPLAY_BUFFER, rng.choice([0, 1]), 4)
    return st.done([root, counts, visible], scratch=rng.randbytes(0x400),
                   clobber=[rng.randrange(1 << 32) for _ in range(12)], **edge_gte(rng, edge))


GTE_UNITS[0x80029DBC] = dict(ref=MESH_GTE, native=GTE_LIB, same_bytes=[(0x80029588, 12)])   # see MeshArgs


def mesh_draw_model(uc, regs):
    """Mesh_Draw stand-in for the argument-recording Stage_DrawNode unit: returns the packet cursor + 0x100."""
    return (regs[1] + 0x100) & 0xFFFFFFFF
GTE_UNITS[0x80029F04] = dict(ref=MESH_GTE, native=GTE_LIB)


# ---- 8004BD18: PsyQ_InstallHandlerPair (retail) / CE_HammStageCull (CE) ----------------------------------------------
CULL_SRC = READABLE / 'hamm_stage_cull.c'
PRE_DRAW0, HAMM_CALL_WORD = 0x80052F44, 0x801DB704


def hamm_cull_state(rng):
    st = St(rng)
    stage = bytearray(rng.randbytes(16))
    stage[0] = rng.choice([0, 0, 0, 1, 5, rng.randrange(256)])
    st.b(STAGE_REC, stage)
    st.m(STAGE_PTR, STAGE_REC, 4)
    st.m(PRE_DRAW0, rng.choice([0x801DB6B8, 0x801DB6B8, 0x801DB430, rng.randrange(1 << 32)]), 4)
    st.m(HAMM_CALL_WORD, rng.choice([0x0C078859, 0x0C078859, 0x0C078858, rng.randrange(1 << 32)]), 4)
    st.b(0x8008F400, rng.randbytes(0x20))
    flag = rng.choice([0, 0x80000000, 0x80040000, rng.randrange(1 << 32)])
    return st.done([], regs={'v0': flag, 's1': rng.choice([0xC0000, 0x240000])},
                   clobber=[rng.randrange(1 << 32) for _ in range(12)])


CULL_STUBS = {'EnterCriticalSection': (0x8004B6DC, ()), 'ExitCriticalSection': (0x8004B6EC, ()),
              'FUN_8004BE7C': (0x8004BE7C, (32, 32)), 'FUN_8004BE6C': (0x8004BE6C, (32, 32))}


# ---- Game_Main 8001E840 (the loop is cut after a scripted number of state updates) ------------------------------------
GM_SRC = READABLE / 'frame_display.c'
GM_SCRIPT = 0x8016F000                  # +0 updates so far, +4 limit, +8/+C/+10 &g_GlobalState/&g_DrawOTHead/&g_DrawTopHead,
                                        # +0x20.. per update: next state, OT heads [2], top heads [2]
GM_OT = 0x80160000
HANDLERS = [0x8001EBE8, 0x80024B18, 0x8008F858, 0x8008F92C]


def _w(uc, a, v):
    uc.mem_write(a & 0x1FFFFFFF, struct.pack('<I', v & 0xFFFFFFFF))


def _r(uc, a):
    return struct.unpack('<I', bytes(uc.mem_read(a & 0x1FFFFFFF, 4)))[0]


def state_update_model(uc, regs):
    """A state handler stand-in: sets the next g_GlobalState and both buffers' OT/top heads from the script (what an
    update and Frame_Begin leave); on the scripted last update it returns to the harness's sentinel with the entry's
    sp and callee-saved registers, which ends Game_Main's endless loop at the same point on both sides."""
    import prove_exe as PE
    from unicorn import mips_const as UR
    n = _r(uc, GM_SCRIPT)
    _w(uc, GM_SCRIPT, n + 1)
    e = GM_SCRIPT + 0x20 + 0x14 * (n % 8)
    _w(uc, _r(uc, GM_SCRIPT + 8), _r(uc, e))
    for k in range(2):
        _w(uc, _r(uc, GM_SCRIPT + 0xC) + 4 * k, _r(uc, e + 4 + 4 * k))
        _w(uc, _r(uc, GM_SCRIPT + 0x10) + 4 * k, _r(uc, e + 0xC + 4 * k))
    if n + 1 >= _r(uc, GM_SCRIPT + 4):
        uc.reg_write(UR.UC_MIPS_REG_RA, PE.RET)
        uc.reg_write(UR.UC_MIPS_REG_SP, PE.SP)
        for i, r in enumerate(PE.SAVED):
            uc.reg_write(r, 0x5A5A0000 + i)
    return 0


def game_main_state(rng):
    st = St(rng)
    st.m(GM_SCRIPT, 0, 4)
    st.m(GM_SCRIPT + 4, rng.choice([1, 2, 3, 4, rng.randint(1, 8)]), 4)
    st.m(GM_SCRIPT + 8, 0x8005E7B4, 4)
    st.m(GM_SCRIPT + 0xC, 0x8005E7D0, 4)
    st.m(GM_SCRIPT + 0x10, 0x8005E698, 4)
    head = lambda: rng.choice([0, GM_OT + 0x4000 + 4 * rng.randrange(0x100), GM_OT + 0x7FFC])
    for k in range(8):
        e = GM_SCRIPT + 0x20 + 0x14 * k
        st.m(e, rng.randrange(4), 4)
        for j in range(4):
            st.m(e + 4 + 4 * j, head(), 4)
    for k, h in enumerate(HANDLERS):
        st.m(0x8004F778 + 4 * k, h, 4)
    st.m(0x8005E6A0, rng.choice([0, 0, 1, rng.randrange(1 << 32)]), 4)
    for a in (0x8005E6CC, 0x8005E7B0, 0x8005E6C8, 0x8005E6C4, 0x8005E6B4, 0x8005E7CC):
        st.m(a, rng.randrange(1 << 32), 4)
    for k in range(2):
        st.m(0x8005E7D0 + 4 * k, head(), 4)
        st.m(0x8005E698 + 4 * k, head(), 4)
    st.b(0x8005E6D0, rng.randbytes(0xB8))
    st.b(0x8005E788, rng.randbytes(0x28))
    st.b(GM_OT, rng.randbytes(0x8000))
    seq = [rng.randrange(1, 4) for _ in range(rng.randint(0, 3))] + [rng.choice([0, 0, -1 & 0xFFFFFFFF])]
    return st.done([], rets={'Timer_Get32': [rng.randrange(1 << 32) for _ in range(5)], 'FUN_80047F88': seq,
                             'rand': [rng.randrange(1 << 15)]},
                   clobber=[rng.randrange(1 << 32) for _ in range(12)])


GM_STUBS = {n: (a, w) for n, a, w in (
    ('FUN_80038268', 0x80038268, ()), ('FUN_80047C0C', 0x80047C0C, (32,)), ('SetDispMask', 0x80047EF0, (32,)),
    ('FUN_80047D80', 0x80047D80, (32,)), ('FUN_80045254', 0x80045254, ()), ('FUN_8001EEAC', 0x8001EEAC, ()),
    ('FUN_8004031C', 0x8004031C, ()), ('FUN_800403AC', 0x800403AC, (32,)), ('FUN_80047E90', 0x80047E90, (32,)),
    ('Timer_Init', 0x80022758, ()), ('FUN_80023EE4', 0x80023EE4, ()), ('FUN_80022838', 0x80022838, ()),
    ('FUN_8002CA9C', 0x8002CA9C, ()), ('Xa_Init', 0x8003564C, ()), ('FUN_8002CACC', 0x8002CACC, ()),
    ('FUN_8001EDAC', 0x8001EDAC, ()), ('Archive_OpenToc', 0x8001F454, (('mem', 10),)), ('FUN_8001F8F0', 0x8001F8F0, ()),
    ('Pad_Read', 0x80022940, (32,)), ('Timer_Get32', 0x800227EC, ()), ('VSync', 0x8004010C, (32,)),
    ('Pad_SetVibration', 0x80022BE4, (32, 32, 32)), ('Timer_Reset', 0x800227C4, ()),
    ('PutDispEnv', 0x800487B8, (32,)), ('CE_WsPutDispEnv', 0x8005663C, (32,)), ('DrawOTagEnv', 0x800486AC, (32, 32)),
    ('PutDrawEnv', 0x800485EC, (32,)), ('rand', 0x8004B5DC, ()), ('FUN_80047F88', 0x80047F88, (32,)))}
GM_STUBS.update({f'StateHandler{k}': (a, (), state_update_model) for k, a in enumerate(HANDLERS)})

UNITS = [
    dict(name='Mesh_TransformVertices', entry=0x80035F60, source=MESH_SRC, ret=0, state=transform_state, stubs={}),
    dict(name='Mesh_LightNormals', entry=0x8003602C, source=MESH_SRC, ret=0, state=light_state, stubs={}),
    dict(name='MeshPrim_Type11', entry=0x80036E44, source=MESH_SRC, ret=32, state=lambda r: prim_state(r, 0x14),
         stubs={}),
    dict(name='Pose_BlendMatrix', entry=0x80012140, source=POSE_SRC, ret=0, state=blend_state, stubs={}),
    dict(name='Clip_RootOffset', entry=0x800128CC, source=POSE_SRC, ret=0, state=root_state, final_extra=root_final,
         stubs={'Clip_SampleRoot': (0x800126B8, (32, 32, 32, 32))}),
    dict(name='PointList_Project', entry=0x8001F278, source=PL_SRC, ret=0, state=point_list_state, stubs={}),
    dict(name='Camera_BuildView', entry=0x80017A50, source=CAM_SRC, ret=0, state=camera_state,
         final_extra=camera_final, stubs={'Camera_ConcatTargetInverse': (0x80017DE8, (('mem', 0x20),))}),
    dict(name='Sprite3D_DrawFT4Cam', entry=0x8002DB48, source=SPRITE_SRC, ret=0, state=sprite_state,
         final_extra=sprite_final, stubs={}),
    dict(name='Sprite3D_DrawFT4', entry=0x8002DDE4, source=SPRITE_SRC, ret=0, state=sprite_state,
         final_extra=sprite_final, stubs={}),
    dict(name='Sprite3D_DrawFT4Mirror', entry=0x8002E064, source=SPRITE_SRC, ret=0, state=sprite_state,
         final_extra=sprite_final, stubs={}),
    dict(name='Sprite3D_DrawFT4Base', entry=0x8002E2E4, source=SPRITE_SRC, ret=0, state=sprite_state,
         final_extra=sprite_final, stubs={}),
    dict(name='Sprite3D_DrawFT4Rotated', entry=0x8002E580, source=SPRITE_SRC, ret=0,
         state=lambda r: sprite_state(r, True), final_extra=sprite_final, stubs={}),
    dict(name='Mesh_Draw', entry=0x80029588, source=MESH_SRC, ret=32, state=mesh_draw_state, stubs=RENDER_STUBS),
    dict(name='Stage_DrawNode_MeshArgs', symbol='Stage_DrawNode', entry=0x80029DBC, source=MESH_SRC, ret=0,
         state=draw_node_state, stubs={'Mesh_Draw': (0x80029588, (32,) * 6, mesh_draw_model)}),
    dict(name='Stage_DrawNode', entry=0x80029DBC, source=MESH_SRC, ret=0, state=draw_node_state, stubs=RENDER_STUBS),
    dict(name='Stage_DrawNodeList', entry=0x80029F04, source=MESH_SRC, ret=32, state=draw_node_list_state,
         stubs=RENDER_STUBS),
    dict(name='Exe_8004BD18', entry=0x8004BD18, source=CULL_SRC, ret=32, state=hamm_cull_state, stubs=CULL_STUBS),
    dict(name='Game_Main', entry=0x8001E840, source=GM_SRC, ret=0, state=game_main_state, stubs=GM_STUBS),
    dict(name='MeshPrim_Type27', entry=0x80037D1C, source=MESH_SRC, ret=32, state=lambda r: prim_state(r, 0x20),
         stubs={}),
]
