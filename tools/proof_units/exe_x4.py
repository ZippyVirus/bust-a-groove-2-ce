"""prove_exe units, batch X4 (NEW CE 2026-11-27): hit effects and the battle camera.

    python tools/prove_exe.py --units Effect_StartHitA,... --states 1000 --modes retail,ce,final

Sources: decomp/main_executable/readable/hit_effects.c (Effect_StartHitA 8001A640, Effect_UpdateHitA 8001A8AC,
Effect_UpdateHitB 80019E0C, Effect_StartBurst 8001B320, Effect_DrawBurstFan 8001D028, Effect_DrawBurstRing 8001D408)
and battle_camera.c (Camera_StartResultShot 8001525C, Camera_UpdateAttackTarget 800163DC).

What CE changed (all prelink; the final link only relocates these routines, CharDanceBytes moves with 16-byte rows):
  - the effects: every kind-11 test reads the stage object's byte +3 (tools/stage11_view.py rider-view kind) instead
    of +0: `ATTACK_KIND()` under `#if BAG2CE`. The states set bytes +0 and +3 independently (11 / 5 / 0 / other).
  - the camera: `lb g_Stage11Side` at 80015640 / 800165C0 became `j` to a thunk in the stage-11 overlay (801DB5F0 /
    801DB628, tools/robo1_studio.py "two giants": -1 = both giants). The thunk block 801DB58C..801DB79F is copied
    into every state from the candidate image's "Robo-Z Gold" stage overlay (prelink copy; it is dead memory in
    retail mode, where nothing jumps there); `GIANT_SIDE()` under `#if BAG2CE`. g_Stage11Side is 0 / 1 / -1 / any.

State: free RAM 0x80150000..0x8016FFFF (actors 0x8015x000 with their fx block at +0x15A0, node arrays, the stage
object, the ordering table, a primitive buffer, the model script); globals at their Studio addresses (the runner
maps them for final mode).

Stubs (recorded with argument widths; ('mem', n) = the bytes a pointer argument points at, stack pointers compare
as one token): Sprite3D_DrawFT4 8002DDE4 / Sprite3D_DrawFT4Mirror 8002E064 (draw), Sfx_Play 8002D230 (scripted
voice slot), the burst helpers 8001BF8C / 8001B9C0, Actor_GetCameraTarget 80014068, Random 80018068, the pose sampler
800128CC, Camera_PlaySlot 80014328, 80014584, and the GTE routines with models that only depend on their inputs
(identical on both sides): CompMatrix 8004572C, SetRotMatrix 80045F4C, SetTransMatrix 80045FDC, RotMatrix 8001EEF8,
ApplyMatrixSV 80045D7C, 80035CFC (in -> out, 12 bytes), 80035C48 (returns a cross-product component),
RotTransPers 800460AC and RotTransPers4 8004619C (results from a per-state script: depth inside / at the edges of /
outside 0x60..0x105F, flag sometimes negative). The PsyQ packet helpers SetPolyG3 8004AE0C, SetPolyG4 8004AE8C,
SetSemiTrans, GetTPage and SetDrawTPage run natively (same bytes in all three images, no hardware).
"""
import struct
from pathlib import Path

from unicorn.mips_const import UC_MIPS_REG_SP

ROOT = Path(__file__).resolve().parents[2]
READABLE = ROOT / 'decomp/main_executable/readable'
FX_SRC = READABLE / 'hit_effects.c'
CAM_SRC = READABLE / 'battle_camera.c'
IMAGE = ROOT / 'BAG2_build/tests/candidate-20261126'

ACTOR, COMP, OTHER, OTHER_COMP = 0x80150000, 0x80152000, 0x80154000, 0x80156000
NODES = 0x80158000                                   # 4 x 0x1000 (23 nodes of 0xB0)
STAGE, SHOT, WINNER, RING = 0x8015D000, 0x8015D100, 0x8015D200, 0x8015D300
CLIPS = 0x8015D400                                   # pose tables (+0x824 pointers, +0x828 lengths)
OT_LO, OT, OT_HI = 0x80162A00, 0x80163000, 0x80167400
PRIMS = 0x80168000
SCRIPT = 0x8016E000                                  # model script: counter, 16 x 32-byte RotTransPers results
MSCRIPT = 0x8016F000                                 # RotMatrix model bytes
THUNKS, THUNKS_END = 0x801DB58C, 0x801DB7A0

STAGE_PTR, STAGE11_SIDE, DANCERS = 0x8008A2C8, 0x801EA08C, 0x80060E30
PAUSE, FRAME_STEP, FRAME_COUNTER, OT_PTR, PRIM_NEXT = 0x8005E7C4, 0x8006EE8C, 0x8006EE80, 0x8006EE88, 0x80052E10
SFX_SLOTS, CAMERA_ROT, CAMERA_VIEW = 0x8006EEE8, 0x8005E500, 0x8005E4D0
HUD_U, HUD_V, HUD_TPAGE, HUD1_CLUT = 0x80055FDA, 0x80055FDB, 0x80055FE2, 0x80056010
NODE = 0xB0


def _thunk_block():
    """The shipped thunk block (stage overlay "Robo-Z Gold", candidate prelink image)."""
    import sys
    sys.path.insert(0, str(ROOT / 'tools'))
    import relayout
    src = {'SLUS_011.59': IMAGE / 'prelink/SLUS_011.59', 'BUST2.BIN': IMAGE / 'prelink/BUST2.BIN'}
    for n, b, d in relayout.load(src)[2]:
        if n == 'Robo-Z Gold' and b <= THUNKS and THUNKS_END <= b + len(d):
            return bytes(d[THUNKS - b:THUNKS_END - b])
    raise SystemExit('Robo-Z Gold stage overlay not found in the candidate image')


_THUNKS = None


def thunks():
    global _THUNKS
    if _THUNKS is None:
        _THUNKS = _thunk_block()
    return _THUNKS


# ---- models (identical on both sides: they depend only on their inputs and the state's script) ---------------------
def _rd(uc, a, n):
    return bytes(uc.mem_read(a & 0x1FFFFFFF, n))


def _wr(uc, a, b):
    uc.mem_write(a & 0x1FFFFFFF, bytes(b))


def _script_next(uc):
    n = struct.unpack('<I', _rd(uc, SCRIPT, 4))[0]
    _wr(uc, SCRIPT, struct.pack('<I', (n + 1) & 0xFFFFFFFF))
    return struct.unpack('<8I', _rd(uc, SCRIPT + 4 + 32 * (n % 16), 32))   # otz, flag, sxy0..3, p, spare


def rot_trans_pers(uc, regs):
    otz, flag, sxy, _, _, _, p, _ = _script_next(uc)
    _wr(uc, regs[1], struct.pack('<I', sxy))
    _wr(uc, regs[2], struct.pack('<I', p))
    _wr(uc, regs[3], struct.pack('<I', flag))
    return otz


def rot_trans_pers4(uc, regs):
    sp = uc.reg_read(UC_MIPS_REG_SP)
    ptr = struct.unpack('<6I', _rd(uc, sp + 16, 24))          # sxy0..3, p, flag pointers
    otz, flag, s0, s1, s2, s3, p, _ = _script_next(uc)
    for k, v in enumerate((s0, s1, s2, s3, p, flag)):
        _wr(uc, ptr[k], struct.pack('<I', v))
    return otz


def comp_matrix(uc, regs):
    m0, m1 = _rd(uc, regs[0], 32), _rd(uc, regs[1], 32)
    _wr(uc, regs[2], bytes((x + 3 * y + i) & 0xFF for i, (x, y) in enumerate(zip(m0, m1))))
    return regs[2]


def vec_scale(uc, regs):
    v = struct.unpack('<3i', _rd(uc, regs[0], 12))
    _wr(uc, regs[1], struct.pack('<3i', *[(x >> 5) ^ 0x11 for x in v]))
    return 0


def vec_cross_y(uc, regs):
    a = struct.unpack('<hxxhxxhxx', _rd(uc, regs[0], 12))
    b = struct.unpack('<hxxhxxhxx', _rd(uc, regs[1], 12))
    return (a[2] * b[0] - a[0] * b[2]) & 0xFFFFFFFF


def rot_matrix(uc, regs):
    v = _rd(uc, regs[0], 6)
    s = _rd(uc, MSCRIPT, 32)
    _wr(uc, regs[1], bytes((x + v[i % 6]) & 0xFF for i, x in enumerate(s)))
    return regs[1]


def apply_sv(uc, regs):
    m = struct.unpack('<9h', _rd(uc, regs[0], 18))
    v = struct.unpack('<3h', _rd(uc, regs[1], 6))
    _wr(uc, regs[2], struct.pack('<3H', *[(sum(m[3 * i + j] * v[j] for j in range(3)) >> 12) & 0xFFFF
                                         for i in range(3)]))
    return regs[2]


def camera_target(uc, regs):
    """Actor_GetCameraTarget(actor, out): the actor's root words (+0x14B8..) stand in for its centre."""
    _wr(uc, regs[1], _rd(uc, regs[0] + 0x14B8, 12))
    return 0


def pose_sample(uc, regs):
    """Pose_SampleRoot(actor, clip, data, out, frame): a function of clip, data and frame."""
    sp = uc.reg_read(UC_MIPS_REG_SP)
    frame = struct.unpack('<I', _rd(uc, sp + 16, 4))[0]
    a1, a2 = regs[1], regs[2]
    out = [(a1 * 0x101 + frame) & 0xFFFFFFFF, (a2 ^ (frame * 3)) & 0xFFFFFFFF, (a1 * 7 - a2 + frame) & 0xFFFFFFFF]
    _wr(uc, regs[3], struct.pack('<3I', *out))
    return 0


SPRITE_W = (32, 32, 32, ('mem', 6)) + (32,) * 9
DRAW = {'Sprite3D_DrawFT4': (0x8002DDE4, SPRITE_W), 'Sprite3D_DrawFT4Mirror': (0x8002E064, SPRITE_W),
        'Sfx_Play': (0x8002D230, (32, 32, 32, 32))}
MATRIX_STUBS = {'CompMatrix': (0x8004572C, (('mem', 32), ('mem', 32), 0), comp_matrix),
                'SetRotMatrix': (0x80045F4C, (('mem', 32),)),
                'SetTransMatrix': (0x80045FDC, (('mem', 32),))}
HITA_STUBS = {**DRAW, **MATRIX_STUBS, 'Vec_ScaleToShort': (0x80035CFC, (('mem', 12), 0), vec_scale),
              'Vec_CrossY': (0x80035C48, (('mem', 12), ('mem', 12)), vec_cross_y)}
BURST_STUBS = {'Effect_BurstSpawnA': (0x8001BF8C, (32, 32)), 'Effect_BurstSpawnB': (0x8001B9C0, (32, 32))}
FAN_STUBS = {'RotTransPers': (0x800460AC, (('mem', 8), 0, 0, 0), rot_trans_pers)}
RING_STUBS = {'RotTransPers4': (0x8004619C, (('mem', 8),) * 4 + (32,) * 4 + (0, 0), rot_trans_pers4)}
RESULT_STUBS = {'Actor_GetCameraTarget': (0x80014068, (32, 32), camera_target), 'Random': (0x80018068, ()),
                'Pose_SampleRoot': (0x800128CC, (32, 32, 32, 32, 32), pose_sample),
                'Camera_PlaySlot': (0x80014328, (32, 32, ('mem', 16))),
                'Camera_DefaultResultShot': (0x80014584, ())}
ATTACK_STUBS = {'Actor_GetCameraTarget': (0x80014068, (32, 32), camera_target),
                'RotMatrix': (0x8001EEF8, (('mem', 6), 0), rot_matrix),
                'ApplyMatrixSV': (0x80045D7C, (('mem', 32), ('mem', 6), 0), apply_sv)}


# ---- state pieces ----------------------------------------------------------------------------------------------
class St:
    def __init__(self, rng):
        self.rng, self.mem, self.bytes, self.rets = rng, [], [], {}

    def m(self, a, v, n):
        self.mem.append((a, v & ((1 << 8 * n) - 1), n))

    def b(self, a, data):
        self.bytes.append((a, bytes(data)))

    def done(self, args, **kw):
        return dict(mem=self.mem, bytes=self.bytes, args=args, rets=self.rets,
                    clobber=[self.rng.randrange(1 << 32) for _ in range(12)], **kw)


def _s(rng, lo, hi):
    return rng.randrange(lo, hi) & 0xFFFFFFFF


def put(buf, off, fmt, v):
    fmt = fmt.upper()                                     # store the masked value unsigned
    struct.pack_into('<' + fmt, buf, off, v & ((1 << 8 * struct.calcsize(fmt)) - 1))


def nodes(rng):
    n = bytearray(rng.getrandbits(8 * 0x1000).to_bytes(0x1000, 'little'))
    for k in range(23):
        for off in (0x2E, 0x34, 0x3A):
            put(n, k * NODE + off, 'h', rng.randrange(-0x800, 0x800))
        for off in (0x40, 0x44, 0x48):
            put(n, k * NODE + off, 'i', rng.choice([rng.randrange(-0x4000, 0x4000), rng.randrange(-1 << 31, 1 << 31)]))
    return n


def particle(rng, buf, off, hit):
    """One 0x30-byte particle (hit effects)."""
    put(buf, off + 0x2F, 'B', rng.choice([1, 1, 1, 0, 2, rng.randrange(256)]))
    put(buf, off + 0x2E, 'B', rng.choice([0, 1, 1, 1, 2, rng.randrange(256)]))
    put(buf, off + 0x26, 'H', rng.choice([0, 1, 2, 3, 24, 25, 29, 30, 31, 79, 80, 81, 100, rng.randrange(0x10000),
                                          rng.randrange(-5, 120)]))
    put(buf, off + 0x20, 'H', rng.choice([0, 1, 4, 8, 9, 0x80, rng.randrange(0x10000)]))
    put(buf, off + 0x2C, 'B', rng.randrange(8))
    put(buf, off + 0x2D, 'B', rng.choice([0, 1, 2, rng.randrange(256)]))
    for f in (0x22, 0x24, 0x28):
        put(buf, off + f, 'H', rng.choice([rng.randrange(0x10000), rng.randrange(0, 0x400)]))
    for f in (0, 4, 8):
        put(buf, off + f, 'i', rng.randrange(-0x10000, 0x10000))


def actor(rng, st, addr, side, nodes_addr, kind=None, fx=None):
    a = bytearray(rng.getrandbits(8 * 0x1800).to_bytes(0x1800, 'little'))
    put(a, 0, 'B', rng.choice([1, 1, 1, 0, 2]))
    put(a, 4, 'B', kind if kind is not None else rng.choice([10, 10, 0, 5, 12, 17, rng.randrange(18)]))
    put(a, 5, 'B', side)
    put(a, 7, 'B', rng.choice([0, 0, 1, rng.randrange(256)]))
    put(a, 0x28, 'I', nodes_addr)
    put(a, 0x80A, 'B', rng.randrange(23))
    for off in (0x810, 0x814, 0x818, 0x14BC, 0x1528, 0x1538, 0x14B8, 0x14C0, 0x14D8, 0x14DC, 0x14E0):
        put(a, off, 'i', rng.choice([rng.randrange(-0x8000, 0x8000), rng.randrange(-1 << 31, 1 << 31)]))
    put(a, 0x1518, 'i', rng.choice([0x1000, rng.randrange(0x800, 0x2000), rng.randrange(-1 << 31, 1 << 31)]))
    put(a, 0x1544, 'H', rng.choice([0, 0x1000, 0x1000, rng.randrange(0x10000)]))
    put(a, 0x154C, 'i', rng.choice([0x5D, 0x5D, 3, rng.randrange(0, 0x60), rng.randrange(1 << 32)]))
    put(a, 0x1554, 'I', rng.choice([0, 5, 14, 15, 16, 100, rng.randrange(1 << 32)]))
    if fx:
        fx(a)
    st.b(addr, a)
    st.b(nodes_addr, nodes(rng))
    return a


def dancers(rng, st, side, kind=None, fx=None, comp_active=None):
    """The dancer at ACTOR (on `side`), its companion, the other side's dancer and companion."""
    here = [ACTOR, COMP]
    there = [OTHER, OTHER_COMP]
    actor(rng, st, ACTOR, side, NODES, kind, fx)
    c = bytearray(rng.getrandbits(8 * 0x1800).to_bytes(0x1800, 'little'))
    put(c, 0, 'B', comp_active if comp_active is not None else rng.choice([1, 1, 0, 2]))
    put(c, 5, 'B', side | 2)
    put(c, 0x28, 'I', NODES + 0x1000)
    put(c, 0x80A, 'B', rng.randrange(23))
    for off in (0x810, 0x818):
        put(c, off, 'i', rng.choice([rng.randrange(-0x8000, 0x8000), rng.randrange(-1 << 31, 1 << 31)]))
    st.b(COMP, c)
    st.b(NODES + 0x1000, nodes(rng))
    actor(rng, st, OTHER, side ^ 1, NODES + 0x2000)
    has_comp = rng.random() < 0.6
    rows = {side: [ACTOR, COMP if has_comp else 0], side ^ 1: [OTHER, OTHER_COMP if rng.random() < 0.3 else 0]}
    st.b(OTHER_COMP, rng.getrandbits(8 * 0x1800).to_bytes(0x1800, 'little'))
    for s in range(2):
        st.m(DANCERS + 8 * s, rows[s][0], 4)
        st.m(DANCERS + 8 * s + 4, rows[s][1], 4)


def stage(rng, st):
    kind = rng.choice([11, 11, 0, 5, 2, rng.randrange(256)])
    view = rng.choice([11, 11, 0, kind, rng.randrange(256)])
    s = bytearray(rng.getrandbits(8 * 16).to_bytes(16, 'little'))
    put(s, 0, 'B', kind)
    put(s, 3, 'B', view)
    put(s, 4, 'h', rng.choice([0x100, 0x80, 0x200, rng.randrange(-0x8000, 0x8000)]))
    st.b(STAGE, s)
    st.m(STAGE_PTR, STAGE, 4)
    st.m(STAGE11_SIDE, rng.choice([0, 1, 0xFF, 0, 1, 0xFF, rng.randrange(256)]), 1)
    st.b(THUNKS, thunks())


def globals_fx(rng, st):
    st.m(PAUSE, rng.choice([0, 0, 0, 0, 1, rng.randrange(256)]), 1)
    st.m(FRAME_STEP, rng.choice([1, 1, 2, 3, 4, 0, rng.randrange(1 << 32)]), 4)
    st.m(FRAME_COUNTER, rng.randrange(1 << 32), 4)
    st.m(HUD_U, rng.randrange(256), 1)
    st.m(HUD_V, rng.randrange(256), 1)
    st.m(HUD_TPAGE, rng.randrange(0x10000), 2)
    st.m(HUD1_CLUT, rng.randrange(0x10000), 2)
    st.m(CAMERA_ROT, rng.randrange(1 << 48), 6)
    st.m(CAMERA_VIEW, rng.randrange(1 << 256), 32)
    slots = bytearray(rng.getrandbits(8 * 0xC8).to_bytes(0xC8, 'little'))
    for k in range(25):
        if rng.random() < 0.5:
            put(slots, 8 * k, 'H', 0xFFFF)
    st.m(SFX_SLOTS - 8, int.from_bytes(slots, 'little'), 0xC8)            # slot -1 .. 23
    st.rets['Sfx_Play'] = [rng.choice([-1, 0, 3, 13, rng.randrange(14)]) for _ in range(4)]


def fx_hit(rng, a, variant=None):
    for i in range(8):
        particle(rng, a, 0x15A0 + 0x30 * i, True)
    put(a, 0x15A0 + 0x2A, 'h', rng.choice([1, 1, 0, rng.randrange(-0x8000, 0x8000)]))
    put(a, 0x15A0 + 0x17F, 'B', rng.choice([0, 0, 1]))
    put(a, 0x15A0 + 0x180, 'h', rng.choice([-1, 0, 5, 13, rng.randrange(-1, 14)]))
    put(a, 0x15A0 + 0x182, 'B', variant if variant is not None else rng.choice([0, 0, 1, 7, rng.randrange(256)]))
    put(a, 0x15A0 + 0x183, 'B', rng.choice([0, 0, 1, rng.randrange(256)]))
    put(a, 0x15A0 + 0x184, 'h', rng.choice([1, 2, 3, rng.randrange(-5, 25)]))


def script(rng, st):
    """16 RotTransPers results: depth, flag, sxy0..3, p."""
    recs = struct.pack('<I', 0)
    for _ in range(16):
        otz = rng.choice([rng.randrange(0x60, 0x400), rng.randrange(0x60, 0x400), rng.randrange(0x60, 0x1060),
                          0x60, 0x105F, 0x5F, 0x1060, 0, 0xFFFFFFFF, rng.randrange(1 << 32)])
        flag = rng.choice([0, 0, 0, 0x1000, 0x80000000 | rng.randrange(1 << 31), rng.randrange(1 << 31)])
        recs += struct.pack('<8I', otz, flag, *[rng.randrange(1 << 32) for _ in range(6)])
    st.b(SCRIPT, recs)


def draw_buffers(rng, st):
    st.b(OT_LO, rng.getrandbits(8 * (OT_HI - OT_LO)).to_bytes(OT_HI - OT_LO, 'little'))
    st.b(PRIMS, rng.getrandbits(8 * 0x800).to_bytes(0x800, 'little'))
    st.m(OT_PTR, OT, 4)
    st.m(PRIM_NEXT, PRIMS + 4 * rng.randrange(8), 4)
    script(rng, st)


# ---- units: the effects ----------------------------------------------------------------------------------------
def hit_a_start_state(rng):
    st = St(rng)
    side = rng.randrange(2)
    dancers(rng, st, side, fx=lambda a: fx_hit(rng, a))
    stage(rng, st)
    return st.done([ACTOR])


def hit_update_state(rng, variant=None):
    st = St(rng)
    side = rng.randrange(2)
    dancers(rng, st, side, fx=lambda a: fx_hit(rng, a, variant))
    stage(rng, st)
    globals_fx(rng, st)
    return st.done([ACTOR])


def burst_fx(rng, a):
    put(a, 0x15A0 + 0x184, 'h', rng.choice(list(range(10, 20)) * 3 + [9, 20, 0, rng.randrange(-0x8000, 0x8000)]))
    put(a, 0x15A0 + 0x142, 'B', rng.randrange(256))


def burst_start_state(rng):
    st = St(rng)
    side = rng.randrange(2)
    dancers(rng, st, side, kind=rng.choice([10, 10, 3, rng.randrange(18)]), fx=lambda a: burst_fx(rng, a))
    stage(rng, st)
    return st.done([ACTOR])


def fan_fx(rng, a):
    put(a, 0x15A0 + 0x14, 'i', rng.choice([rng.randrange(0, 0x40000), rng.randrange(-1 << 31, 1 << 31)]))


def fan_state(rng):
    st = St(rng)
    side = rng.randrange(2)
    dancers(rng, st, side, fx=lambda a: fan_fx(rng, a))
    stage(rng, st)
    draw_buffers(rng, st)
    st.m(0x8005E568, rng.getrandbits(8 * 0x110), 0x110)  # g_BurstFan (+ the word past it, read at n == 16)
    return st.done([ACTOR])


def ring_fx(rng, a):
    put(a, 0x15A0 + 0x184, 'h', rng.choice([15, 16, 17, 18, 18, 19, 19, rng.randrange(0, 30), 0x7FFF, -1]))


def ring_state(rng):
    st = St(rng)
    side = rng.randrange(2)
    dancers(rng, st, side, fx=lambda a: ring_fx(rng, a))
    stage(rng, st)
    draw_buffers(rng, st)
    rg = bytearray(rng.getrandbits(8 * 0x20).to_bytes(0x20, 'little'))
    put(rg, 0, 'h', rng.randrange(-0x2000, 0x2000))
    put(rg, 4, 'h', rng.randrange(-0x2000, 0x2000))
    put(rg, 0x14, 'i', rng.choice([rng.randrange(0, 0x2000), rng.randrange(-1 << 31, 1 << 31)]))
    put(rg, 0x18, 'h', rng.randrange(-0x2000, 0x2000))
    put(rg, 0x1A, 'h', rng.randrange(-0x8000, 0x8000))
    st.b(RING, rg)
    return st.done([ACTOR, RING])


# ---- units: the camera -----------------------------------------------------------------------------------------
def clip_tables(rng, a):
    put(a, 0x824, 'I', CLIPS)
    put(a, 0x828, 'I', CLIPS + 0x400)


def result_state(rng):
    st = St(rng)
    side = rng.randrange(2)
    dancers(rng, st, side, fx=lambda a: clip_tables(rng, a))
    # the other dancer uses the same tables
    st.b(OTHER + 0x824, struct.pack('<II', CLIPS, CLIPS + 0x400))
    for s, a in ((side, ACTOR), (side ^ 1, OTHER)):
        st.b(a + 7, bytes([rng.choice([0, 1, 1, rng.randrange(256)])]))
        st.b(a + 0x154C, struct.pack('<I', rng.randrange(0, 0xC0)))
    st.b(CLIPS, b''.join(struct.pack('<I', rng.randrange(1 << 32)) for _ in range(0x100)))
    st.b(CLIPS + 0x400, b''.join(struct.pack('<H', rng.randrange(0x10000)) for _ in range(0x100)))
    for s in range(2):
        st.m(0x801CC4F8 + 2 * s, rng.choice([0x8C, 0x8D, 0x8E, 0x8F, rng.randrange(0x8C, 0x90),
                                             rng.randrange(0x2E, 0xB0)]), 2)
    stage(rng, st)
    st.b(STAGE, bytes([rng.choice([5, 5, 11, 11, 0, 2, rng.randrange(256)])]))   # the real kind (camera code)
    st.m(0x8005FB89, rng.choice([1, 2, 1, 2, 0, 3, rng.randrange(256)]), 1)
    st.m(0x8005E528, rng.randrange(1 << 32), 4)
    st.b(SHOT, rng.getrandbits(128).to_bytes(16, 'little'))
    st.b(WINNER, rng.getrandbits(32).to_bytes(4, 'little'))
    st.rets['Random'] = [rng.randrange(1 << 32) for _ in range(3)]
    return st.done([WINNER, SHOT])


def attack_state(rng):
    st = St(rng)
    side = rng.randrange(2)
    dancers(rng, st, side)
    # g_DancerObjects[0][0] / [1][0] in side order (the routine indexes by owner)
    stage(rng, st)
    st.m(0x8005FC36, rng.choice([0, 0, 1, rng.randrange(0x10000)]), 2)
    st.m(0x8005FC68, rng.choice([0, 0, 1, rng.randrange(0x10000)]), 2)
    st.m(0x8005E525, rng.choice([1, 2, 1, 2, 3, 0, rng.randrange(256)]), 1)
    st.m(0x8005E44E, rng.choice([1, 5, 30, 0, 0xFF, rng.randrange(256)]), 1)
    st.m(0x8005E560, rng.randrange(1 << 32), 4)
    st.m(0x8005E3C8, rng.getrandbits(8 * 32), 32)                  # eye and target
    st.m(0x8005E4F0, rng.getrandbits(8 * 16), 16)
    st.m(0x8005E550, rng.getrandbits(8 * 16), 16)
    st.b(MSCRIPT, rng.getrandbits(8 * 32).to_bytes(32, 'little'))
    return st.done([])


def final_extra_ids(rng, st):
    """Final mode: CE character ids 19..26 for the dancer (CharDanceBytes rows exist only on the disc)."""
    st = dict(st, bytes=list(st['bytes']))
    if rng.random() < 0.4:
        st['bytes'].append((ACTOR + 4, bytes([rng.randrange(19, 27)])))
    return st


UNITS = [
    dict(name='Effect_StartHitA', entry=0x8001A640, source=FX_SRC, ret=0, state=hit_a_start_state, stubs={}),
    dict(name='Effect_UpdateHitA', entry=0x8001A8AC, source=FX_SRC, ret=0, state=hit_update_state, stubs=HITA_STUBS),
    dict(name='Effect_UpdateHitB', entry=0x80019E0C, source=FX_SRC, ret=0, state=hit_update_state, stubs=DRAW),
    dict(name='Effect_StartBurst', entry=0x8001B320, source=FX_SRC, ret=0, state=burst_start_state,
         stubs=BURST_STUBS),
    dict(name='Effect_DrawBurstFan', entry=0x8001D028, source=FX_SRC, ret=0, state=fan_state, stubs=FAN_STUBS),
    dict(name='Effect_DrawBurstRing', entry=0x8001D408, source=FX_SRC, ret=0, state=ring_state, stubs=RING_STUBS),
    dict(name='Camera_StartResultShot', entry=0x8001525C, source=CAM_SRC, ret=0, state=result_state,
         stubs=RESULT_STUBS, final_extra=final_extra_ids),
    dict(name='Camera_UpdateAttackTarget', entry=0x800163DC, source=CAM_SRC, ret=0, state=attack_state,
         stubs=ATTACK_STUBS),
]
