"""prove_exe units, batch 10 group M3 (NEW CE 2026-11-27): vanilla routines CE calls, hooks around or took a call
away from (actors and camera, archive and loading, memory card, model nodes). Their bytes are the same in USA,
prelink and disc (the disc only relocates the moved BSS globals they address), so each C has no CE block and must
pass all three references.

    python tools/prove_exe.py --units <names> --states 1000 --modes retail,ce,final

Sources (decomp/main_executable/readable/):
  actor_core.c    Camera_InitMatch 80013E50, Actor_StartEffect 80019AE0, Actor_GetAnimStatus 80027A80,
                  Clip_SeekFrame 800126B8, ModelNode_ComposeTree 80013430, ModelNode_DrawIfInFront 80029D84,
                  RotMatrixZYX 8001EEF8 (GTE), Side_SetBaseMatrix 8002B63C, Vec_ScaleToShort 80035CFC (GTE LZCS; it
                  runs since gte_model.py executes COP2 instructions in branch delay slots, 2026-11-27)
  archive_core.c  Match_LoadSharedArchive 8001DFAC, Archive_LoadEntry 8001F6C0, IsBpeMagic 8001F89C,
                  Archive_GetChild 8001F8CC, Copy32Bytes 8001F0C8, Bpe_Decompress 80035DC4 (scratchpad),
                  TimTable_Resolve 80030310
  memcard_retry.c MemCard_ProbeRetry 80023D90, MemCard_SaveRetry 80023E3C

GTE / scratchpad: the units RotMatrixZYX and Bpe_Decompress run on tools/proof_units/exe_x2.py's
harness (tools/gte_model.py on the COP2 instructions, the 1F800000 scratchpad mapped and compared, the GTE command
trace compared). The plugin loader executes exe_x2.py after this module (file order), so its GTE_UNITS registry does
not exist yet when this module is imported: M3_GTE holds the entries, and a registry hook (below) adds them to the
registry of the exe_x2 instance that patched prove_exe.Machine, at the moment a Machine is built (before exe_x2's
init looks its entry up). The hook adds registry entries only; the GTE machinery is exe_x2's.

Natively run on both sides (same bytes in every image): Clip_Bind 800124E4 and Clip_Rewind 80012654 (Clip_SeekFrame),
Copy32Bytes (ModelNode_ComposeTree, Side_SetBaseMatrix), GetClut / GetTPage
(TimTable_Resolve; PsyQ LIBGPU, pure). Everything else a routine calls is a stub; the camera stubs, CompMatrix,
MulMatrix0 and Matrix_ScaleByVector are models that write a function of what they see into compared RAM.
"""
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
READABLE = ROOT / 'decomp/main_executable/readable'
ACTOR_SRC, ARCH_SRC, MC_SRC = READABLE / 'actor_core.c', READABLE / 'archive_core.c', READABLE / 'memcard_retry.c'
FREE = 0x80150000            # fabricated records: 0x80150000..0x8016FFFF
LOG = 0x8016F000             # what modelled stubs saw (compared RAM)
SCRATCH = 0x1F800000

M3_GTE = {}                  # retail entry -> exe_x2 GTE_UNITS entry


# ---- the registry hook ----------------------------------------------------------------------------------------------
def _x2_registry(init):
    """The GTE_UNITS dict of the exe_x2 instance whose patched __init__ is in the chain starting at `init`."""
    seen = set()
    f = init
    while f is not None and id(f) not in seen:
        seen.add(id(f))
        g = getattr(f, '__globals__', {})
        if 'GTE_UNITS' in g and str(g.get('__file__', '')).endswith('exe_x2.py'):
            return g['GTE_UNITS']
        nxt = None
        for name, cell in zip(f.__code__.co_freevars, f.__closure__ or ()):
            if name == 'init0':
                nxt = cell.cell_contents
        f = nxt
    return None


def _hook(M):
    if getattr(M.Machine, '_m3_registry', False):
        return
    init0 = M.Machine.__init__

    def init(self, image, entry, stubs):
        reg = _x2_registry(type(self).__init__)
        if reg is not None:
            reg.update(M3_GTE)
        init0(self, image, entry, stubs)

    M.Machine.__init__, M.Machine._m3_registry = init, True


def _install():
    main = sys.modules.get('__main__')
    if main is not None and Path(getattr(main, '__file__', '') or '').name == 'prove_exe.py':
        _hook(main)
    import prove_exe
    _hook(prove_exe)


_install()


# ---- helpers ----------------------------------------------------------------------------------------------------------
def _rd(uc, a, n):
    return bytes(uc.mem_read(a & 0x1FFFFFFF, n))


def _wr(uc, a, b):
    uc.mem_write(a & 0x1FFFFFFF, bytes(b))


def _clobber(rng):
    return [rng.randrange(1 << 32) for _ in range(12)]


def _log_append(uc, data):
    """Append data (16 bytes) to the LOG ring (255 slots)."""
    n = struct.unpack('<I', _rd(uc, LOG, 4))[0]
    _wr(uc, LOG + 0x10 + 0x10 * (n % 255), data[:0x10].ljust(0x10, b'\0'))
    _wr(uc, LOG, struct.pack('<I', n + 1))


def _linked(a):
    import prove_exe
    return prove_exe.linked(a)


def gte_regs(rng):
    """Random GTE control and data registers (the routines here read none of them; the trace compares the file)."""
    c = [(r, rng.randrange(1 << 32)) for r in range(31)]
    d = [(r, rng.randrange(1 << 32)) for r in list(range(0, 15)) + list(range(16, 29)) + [30]]
    return dict(gte_c=c, gte_d=d)


# ==== Camera_InitMatch 80013E50 =========================================================================================
CAM_LO, CAM_HI = 0x8005E3C0, 0x8005E560
STAGE_REC, PATHS = FREE + 0x100, FREE + 0x200


def _cam_snapshot(uc, regs):
    """Camera state as the callee would see it (CRC of 8005E3C0..8005E560), at both the Studio and the relinked
    addresses (one of the two is the routine's, the other unrelated bytes equal on both sides)."""
    import zlib
    _log_append(uc, struct.pack('<II', zlib.crc32(_rd(uc, CAM_LO, CAM_HI - CAM_LO)),
                                zlib.crc32(_rd(uc, _linked(CAM_LO), CAM_HI - CAM_LO))))
    return 0


def cam_state(rng):
    mem = [(LOG, 0, 0x1000)]
    for a in range(CAM_LO, CAM_HI, 4):                          # stale director state
        mem.append((a, rng.randrange(1 << 32), 4))
    mem.append((0x8005E6A4, rng.choice([4, 4, 4, 0, 1, 2, 3, 5, 0x104, rng.randrange(0x10000)]), 2))   # g_GameType
    mem.append((0x8008A2C8, STAGE_REC, 4))                       # g_StageObject
    rec = bytearray(rng.randbytes(0xA8))
    rec[0] = rng.choice([0, 0, 0, 1, 11, 16, rng.randrange(256)])
    struct.pack_into('<I', rec, 0xA4, PATHS)
    mem.append((STAGE_REC, int.from_bytes(rec, 'little'), len(rec)))
    mem.append((PATHS, rng.choice([FREE + 0x400, rng.randrange(1 << 32)]), 4))
    return dict(mem=mem, args=[], clobber=_clobber(rng),
                rets={'Random': [rng.randrange(0x8000)], 'GetRCnt': [rng.randrange(0x10000)]})


CAM_STUBS = {'Camera_ResetDirector': (0x80014584, (), _cam_snapshot),
             'Camera_StartResultPath': (0x80016BA8, (), _cam_snapshot),
             'Camera_StartPath': (0x80014300, (32, 32, 32)),
             'Random': (0x80018068, ()),
             'GetRCnt': (0x8004B828, (32,)),
             'Camera_Seed': (0x80018060, (32,)),     # 8 bytes before Random: its 12-byte stub's delay slot is
                                                     # Random's stub word (both sides alike)
             'Camera_ResetShake': (0x80017F18, (), _cam_snapshot),
             'Camera_ResetFade': (0x80018560, ()),
             'Camera_ResetFlash': (0x80018088, ())}


# ==== Actor_StartEffect 80019AE0 ========================================================================================
ACTOR = FREE + 0x1000


def effect_state(rng):
    actor = bytearray(rng.randbytes(0x1800))
    actor[5] = rng.choice([0, 1, 0, 1, 2, 3])
    ident = rng.choice(list(range(0, 24)) + [0x0F, 0x10, 0x11, 0x12, 0x13, 0x15, 1, 2, 3, 19,
                                             rng.randrange(0x10000), 0x10000 + rng.randrange(24),
                                             rng.randrange(1 << 32)])
    mem = [(0x8005E670, rng.randrange(1 << 32), 4)]
    return dict(mem=mem, bytes=[(ACTOR, actor)], args=[ACTOR, ident], clobber=_clobber(rng))


EFFECT_STUBS = {'Effect_StartHitA': (0x8001A640, (32,)), 'Effect_StartHitB': (0x80019D20, (32,)),
                'Effect_StartBurst': (0x8001B320, (32,)), 'Effect_StartCounterRing': (0x80018BE0, (32,))}


# ==== Actor_GetAnimStatus 80027A80 ======================================================================================
def anim_state(rng):
    wait = rng.choice([0, 0, 1, 2, -1, -0x80000000, 0x7FFFFFFF, rng.randrange(1 << 32)])
    return dict(mem=[(ACTOR + 0x44, wait & 0xFFFFFFFF, 4)], args=[ACTOR], clobber=_clobber(rng),
                rets={'Anim_PeekEndFlags': [rng.choice([0, 1, 2, 3, rng.randrange(1 << 32)])]})


# ==== Clip_SeekFrame 800126B8 ===========================================================================================
BLOCK, CLIP, CLIP2 = FREE + 0x2000, FREE + 0x3000, FREE + 0x8000


def make_clip(rng, base):
    """A clip: +0 offset of the stream table - 4, +4 u16 key count, +6 key step, +7 extra channels n, +8 their ids;
    streams {u16 length, s16 start, length - 4 code bytes} for the root then 3 per extra channel. Returns (bytes,
    count, step, layout {channel: [(start pointer, start value)] * 3})."""
    count = rng.choice([1, 2, 3, 5, 8, 16, rng.randint(1, 40)])
    step = rng.choice([0, 1, 1, 2, 2, 3, 4, rng.randrange(256) if rng.random() < .05 else 2])
    nx = rng.choice([0, 1, 2, 3, 5, 8, 29, rng.randint(0, 12)])
    ids = rng.sample(range(30), min(nx, 30))
    head = bytearray(struct.pack('<IHBB', 0, count, step, len(ids)) + bytes(ids))
    head += bytes(-len(head) % 4)
    struct.pack_into('<I', head, 0, len(head) - 4)
    body = bytearray()
    layout = {}
    for ch in [0] + [i + 1 for i in ids]:
        layout[ch] = []
        for k in range(3):
            n = 3 * count + rng.randint(0, 8)
            if ch == 0:
                codes = bytes(rng.choice([0x80, rng.randrange(256), rng.randrange(256)]) for _ in range(n))
            else:
                codes = bytes(rng.choice([0xF0 | rng.randrange(16), rng.randrange(256), 0x78]) for _ in range(n))
            start = rng.randrange(0x10000)
            layout[ch].append((base + len(head) + len(body) + 4, start))
            body += struct.pack('<HH', n + 4, start) + codes
    return bytes(head + body), count, step, layout


def bind_block(rng, block, clip_addr, count, layout, arg):
    """The block as Clip_Bind leaves it, then advanced to a random key (pointers moved into their streams)."""
    struct.pack_into('<IHH', block, 0, clip_addr, arg & 0xFFFF, count)
    cur = rng.choice([0, 0, rng.randrange(count), count - 1])
    struct.pack_into('<I', block, 8, cur)
    for ch in range(31):
        if ch in layout:
            for k, (p, v) in enumerate(layout[ch]):
                off = rng.choice([0, rng.randrange(3 * cur + 1)])
                struct.pack_into('<I', block, 0xC + 4 * (3 * ch + k), p)
                struct.pack_into('<I', block, 0x180 + 4 * (3 * ch + k), p + off)
                struct.pack_into('<h', block, 0x2F4 + 8 * ch + 2 * k, v - 0x10000 if v >= 0x8000 else v)
        else:
            struct.pack_into('<I', block, 0xC + 12 * ch, 0)
            struct.pack_into('<I', block, 0x180 + 12 * ch, 0)
    return cur


def clip_state(rng):
    data, count, step, layout = make_clip(rng, CLIP)
    data2, count2, step2, layout2 = make_clip(rng, CLIP2)
    block = bytearray(rng.randbytes(0x500))
    arg = rng.randrange(1 << 32)
    use = rng.choice(['bound', 'bound', 'other', 'random'])
    cur = 0
    if use == 'bound':
        cur = bind_block(rng, block, CLIP, count, layout, arg)
    elif use == 'other':
        bind_block(rng, block, CLIP2, count2, layout2, arg)
    else:
        struct.pack_into('<I', block, 0, rng.randrange(1 << 32))
    keys = count * max(step, 1)
    frame = rng.choice([0, cur, cur + 1, max(cur - 1, 0), count - 1, count, count + 5, keys - 1, keys,
                        rng.randrange(keys + 1), rng.randrange(keys + 1), rng.randrange(1 << 32)])
    return dict(bytes=[(CLIP, data), (CLIP2, data2), (BLOCK, block)], mem=[],
                args=[BLOCK, arg, CLIP, frame & 0xFFFFFFFF], clobber=_clobber(rng))


# ==== ModelNode_ComposeTree 80013430 / ModelNode_DrawIfInFront 80029D84 ================================================
NODES, SRCM, PARENT, SCALE, LIGHTM = FREE + 0x4000, FREE + 0x5000, FREE + 0x5800, FREE + 0x5900, FREE + 0x5A00


def _mix(a, b, salt):
    return bytes((x * 3 + y * 5 + salt + i) & 0xFF for i, (x, y) in enumerate(zip(a, b)))


def _comp(uc, regs):            # CompMatrix(m0, m1, m2): m2 = f(m0, m1)
    _wr(uc, regs[2], _mix(_rd(uc, regs[0], 32), _rd(uc, regs[1], 32), 1))
    return regs[2]


def _mul0(uc, regs):            # MulMatrix0(m0, m1, m2)
    _wr(uc, regs[2], _mix(_rd(uc, regs[0], 32), _rd(uc, regs[1], 32), 7))
    return regs[2]


def _scale(uc, regs):           # Matrix_ScaleByVector(m, v): m = f(m, v)
    v = _rd(uc, regs[1], 12) * 3
    _wr(uc, regs[0], _mix(_rd(uc, regs[0], 32), v[:32], 3))
    return 0


def tree_state(rng):
    n = rng.choice([1, 1, 2, 3, 4, 6, 8])
    nodes = [NODES + 0xA0 * i for i in range(n)]
    mem, byts = [], []
    for i, a in enumerate(nodes):
        node = bytearray(rng.randbytes(0xA0))
        for off in (8, 0xC, 0x10):
            struct.pack_into('<i', node, off, rng.choice([0x1000, 0x800, 0x2000, rng.randint(-0x4000, 0x4000),
                                                          rng.randrange(-1 << 31, 1 << 31)]))
        struct.pack_into('<I', node, 0x28, SRCM + 0x20 * rng.randrange(8))
        later = nodes[i + 1:]
        struct.pack_into('<I', node, 0x94, rng.choice(later + [0, 0]) if later else 0)
        struct.pack_into('<I', node, 0x98, rng.choice(later + [0]) if later else 0)
        byts.append((a, node))
    # keep the tree acyclic and each node reached once at most: a later node is referenced by one parent only
    used = set()
    for a, node in byts:
        for off in (0x94, 0x98):
            p = struct.unpack_from('<I', node, off)[0]
            if p in used:
                struct.pack_into('<I', node, off, 0)
            elif p:
                used.add(p)
    byts.append((SRCM, rng.randbytes(0x100)))
    byts.append((PARENT, rng.randbytes(0x20)))
    byts.append((LIGHTM, rng.randbytes(0x20)))
    scale = [rng.choice([0x1000, 0x800, rng.randint(-0x3000, 0x3000), rng.randrange(-1 << 31, 1 << 31)])
             for _ in range(3)]
    byts.append((SCALE, struct.pack('<3i', *scale)))
    mem.append((0x80060CB8, LIGHTM, 4))                          # g_LightMatrixSrc
    mem.append((0x8005E4D0, rng.randrange(1 << 256), 32))        # g_ViewMatrix
    root = rng.choice([NODES, NODES, NODES, 0])
    return dict(mem=mem, bytes=byts, args=[root, PARENT, SCALE], clobber=_clobber(rng))


TREE_STUBS = {'CompMatrix': (0x8004572C, (('mem', 32), ('mem', 32), 32), _comp),
              'MulMatrix0': (0x8004561C, (('mem', 32), ('mem', 32), 32), _mul0),
              'Matrix_ScaleByVector': (0x8001337C, (('mem', 32), ('mem', 12)), _scale)}


def draw_state(rng):
    z = rng.choice([0, 1, 3, 4, 0x3FFC, 0x3FFF, 0x4000, 0x4003, -1, -4, -0x10000, 0x7FFFFFFF, -0x80000000,
                    rng.randrange(0x4000), rng.randrange(1 << 32)])
    return dict(mem=[(NODES + 0x88, z & 0xFFFFFFFF, 4)], args=[NODES], clobber=_clobber(rng))


# ==== RotMatrixZYX 8001EEF8 / Vec_ScaleToShort 80035CFC (GTE) ===========================================================
ANGLES, OUTM, VEC_IN, VEC_OUT = FREE + 0x6000, FREE + 0x6100, FREE + 0x6200, FREE + 0x6300


def rot_state(rng):
    ang = [rng.choice([0, 0x400, 0x800, 0xC00, 0xFFF, 0x1000, rng.randrange(0x1000), rng.randrange(0x10000)])
           for _ in range(4)]
    return dict(mem=[], bytes=[(ANGLES, struct.pack('<4H', *ang)), (OUTM, rng.randbytes(0x20))],
                args=[ANGLES, OUTM], scratch=rng.randbytes(0x400), clobber=_clobber(rng), **gte_regs(rng))


M3_GTE[0x8001EEF8] = dict(ref=[(0x8001EEF8, 0x8001F038)])


def vec_state(rng):
    def comp():
        bits = rng.choice([0, 1, 4, 13, 14, 15, 16, 20, 28, 31, 32])
        v = rng.randrange(1 << bits) if bits else 0
        return (-v if rng.random() < .5 else v) & 0xFFFFFFFF
    vec = [comp() for _ in range(3)]
    out = rng.choice([VEC_OUT, VEC_OUT, VEC_IN])
    return dict(mem=[], bytes=[(VEC_IN, struct.pack('<3I', *vec)), (VEC_OUT, rng.randbytes(12))],
                args=[VEC_IN, out], scratch=rng.randbytes(0x400), clobber=_clobber(rng), **gte_regs(rng))


# The retail routine executes `mfc2 $a2, $31` (80035D34) in the delay slot of `jal Min3`: tools/gte_model.py runs
# a COP2 instruction in a delay slot from a hook on its branch since 2026-11-27 (attach(), delay_slots).
VEC_GTE = dict(ref=[(0x80035CFC, 0x80035D68)], native=[(0x80035C9C, 0x80035CFC)])
M3_GTE[0x80035CFC] = VEC_GTE


# ==== Side_SetBaseMatrix 8002B63C =======================================================================================
def base_state(rng):
    mem = []
    actors = [FREE + 0x9000 + 0x1600 * i for i in range(4)]
    for side in range(2):
        mem.append((0x80060E30 + 8 * side, actors[2 * side], 4))
        mem.append((0x80060E34 + 8 * side, rng.choice([0, 0, actors[2 * side + 1]]), 4))
    byts = [(a + 0x14C0, rng.randbytes(0x28)) for a in actors]
    m = rng.choice([FREE + 0x6400, FREE + 0x6400, actors[0] + 0x14C4 + rng.choice([-8, 4, 16])])
    byts.append((FREE + 0x6400, rng.randbytes(0x20)))
    return dict(mem=mem, bytes=byts, args=[rng.choice([0, 1, 0, 1]), m], clobber=_clobber(rng))


# ==== archive_core.c ===================================================================================================
def shared_state(rng):
    mem = [(0x8005E668, rng.randrange(1 << 32), 4), (0x8005E66C, rng.randrange(1 << 32), 4)]
    dst = rng.choice([0x800DDF88, FREE + 0x100, FREE + rng.randrange(0x1000) * 4])
    buf = rng.choice([0x800DDF98, FREE + 0x8000])
    return dict(mem=mem, args=[dst, buf], clobber=_clobber(rng),
                rets={'SharedArchive_LoadEntry8': [rng.choice([0, 4, 0x1F00, rng.randrange(1 << 32)])]})


def load_state(rng):
    polls = []
    for _ in range(rng.randint(1, 6)):
        polls.append(rng.choice([5, 3, 1, 1, -1, -2, 0x7FFFFFFF, -0x80000000]) & 0xFFFFFFFF)
    polls.append(0)
    polls += [rng.choice([0, 2, -1 & 0xFFFFFFFF]) for _ in range(rng.randint(0, 3))]
    return dict(mem=[], args=[rng.choice([0, 4, 8, 13, 241, 500, rng.randrange(1 << 16)]), FREE + 0x100],
                clobber=_clobber(rng),
                rets={'Archive_StartRead': [rng.randrange(1 << 20) for _ in range(rng.randint(1, 4))],
                      'Archive_PollRead': polls})


def magic_state(rng):
    w = rng.choice([b'BPE_', b'BPE_', b'DBI_', b'DFS_', b'BPE\0', b'bpe_', b'BPF_', b'APE_', rng.randbytes(4)])
    return dict(mem=[(FREE + 0x100, int.from_bytes(w, 'little'), 4)], args=[FREE + 0x100], clobber=_clobber(rng))


def child_state(rng):
    arch = FREE + 0x1000
    index = rng.choice([0, 1, 1, 2, 3, 5, 12, 100, rng.randrange(400), -1 & 0xFFFFFFFF, -3 & 0xFFFFFFFF])
    return dict(mem=[], bytes=[(arch - 0x20, rng.randbytes(0x20 + 0x1000))],
                args=[arch, index, FREE + 0x100], clobber=_clobber(rng))


def copy_state(rng):
    src = FREE + 0x1000 + 4 * rng.randrange(8)
    dst = rng.choice([FREE + 0x2000, src + 4 * rng.randint(-8, 8), src])
    return dict(mem=[], bytes=[(FREE + 0x1000, rng.randbytes(0x80)), (FREE + 0x2000, rng.randbytes(0x40))],
                args=[dst, src], clobber=_clobber(rng))


# ---- Bpe_Decompress 80035DC4 ------------------------------------------------------------------------------------------
BPE_SRC, BPE_DST, BPE_END = FREE + 0xA000, FREE + 0xC000, FREE + 0x100


def bpe_block(rng):
    """One encoded block (pair table, u16 count, packed bytes); pairs are acyclic and at most 6 levels deep."""
    npairs = rng.choice([0, 1, 3, 10, 40, rng.randint(0, 120)])
    pair_codes = rng.sample(range(256), npairs)
    depth = {}
    order = list(pair_codes)
    rng.shuffle(order)
    defs = {}
    for c in order:                                  # each pair uses literals or pairs defined before it
        pool = [x for x in range(256) if x not in pair_codes or (x in defs and depth[x] < 5)]
        l, r = rng.choice(pool), rng.choice(pool)
        defs[c] = (l, r)
        depth[c] = 1 + max(depth.get(l, 0), depth.get(r, 0))
    table = bytearray()
    c = 0
    while c < 256:
        # a skip run of literal codes, then exactly one entry; or b + 1 entries
        if rng.random() < .5 and c not in defs:
            k = 1
            while c + k < 256 and (c + k) not in defs and k < 128 and rng.random() < .9:
                k += 1
            table.append(0x7F + k)
            c += k
            if c == 256:
                break
            n = 1
        else:
            n = rng.randint(1, min(128, 256 - c))
            table.append(n - 1)
        for _ in range(n):
            if c in defs:
                l, r = defs[c]
                if l == c:                           # a pair whose left is its own code reads as a literal
                    l = (c + 1) % 256 if (c + 1) % 256 not in defs else c
                    defs[c] = (l, r)
                table.append(l)
                if l != c:
                    table.append(r)
            else:
                table.append(c)                      # an explicit literal entry
            c += 1
    count = rng.choice([0, 1, 2, 10, 50, rng.randint(0, 200)])
    packed = bytes(rng.randrange(256) for _ in range(count))
    return bytes(table) + struct.pack('>H', count) + packed


def bpe_state(rng):
    blocks = b''.join(bpe_block(rng) for _ in range(rng.choice([0, 1, 1, 1, 2, 3])))
    size = 8 + len(blocks)
    data = b'BPE_' + struct.pack('>I', size) + blocks
    src = BPE_SRC + rng.randrange(8)
    dst = BPE_DST + rng.randrange(8)
    return dict(mem=[], bytes=[(src, data), (BPE_DST, rng.randbytes(0x400)), (BPE_END, rng.randbytes(4))],
                args=[src, dst, BPE_END], scratch=rng.randbytes(0x400), clobber=_clobber(rng), **gte_regs(rng))


M3_GTE[0x80035DC4] = dict(ref=[(0x80035DC4, 0x80035F60)])


# ---- TimTable_Resolve 80030310 ----------------------------------------------------------------------------------------
def _hud():
    import importlib.util
    spec = importlib.util.spec_from_file_location('proof_units_hud_loaders_m3', Path(__file__).parent / 'hud_loaders.py')
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


_HUD = _hud()
TIM_ARCHIVE, TIM_TABLE = FREE + 0x10000, FREE + 0x18000


def resolve_state(rng):
    mem = []
    n = rng.choice([0, 1, 2, 3, 4, 6])
    _HUD.sprites(rng, mem, TIM_TABLE, n)
    start = rng.choice([0, 1, 2, 5])
    data = _HUD.archive(rng, [_HUD.tim(rng) for _ in range(start + n)])
    mem.append((TIM_ARCHIVE, int.from_bytes(data, 'little'), len(data)))
    return dict(mem=mem, args=[TIM_TABLE, TIM_ARCHIVE, start], clobber=_clobber(rng))


# ==== memcard_retry.c ===================================================================================================
def probe_state(rng):
    seq = [rng.choice([0, 1, 2, 3, 4, -1 & 0xFFFFFFFF, -2 & 0xFFFFFFFF, 0x80000000, rng.randrange(1 << 32)])
           for _ in range(8)]
    return dict(mem=[], args=[rng.choice([0, 0, 0, 1, 0x10])], clobber=_clobber(rng), rets={'MemCard_Probe': seq})


def save_state(rng):
    seq = [rng.choice([0, 0, 1, 2, -1 & 0xFFFFFFFF, rng.randrange(1 << 32)]) for _ in range(8)]
    return dict(mem=[], args=[rng.choice([0, 0, 0, 1, 0x10])], clobber=_clobber(rng), rets={'MemCard_Save': seq})


UNITS = [
    dict(name='Camera_InitMatch', entry=0x80013E50, source=ACTOR_SRC, ret=0, state=cam_state, stubs=CAM_STUBS),
    dict(name='Actor_StartEffect', entry=0x80019AE0, source=ACTOR_SRC, ret=0, state=effect_state, stubs=EFFECT_STUBS),
    dict(name='Actor_GetAnimStatus', entry=0x80027A80, source=ACTOR_SRC, ret=32, state=anim_state,
         stubs={'Anim_PeekEndFlags': (0x8002A938, (32,))}),
    dict(name='Clip_SeekFrame', entry=0x800126B8, source=ACTOR_SRC, ret=0, state=clip_state),
    dict(name='ModelNode_ComposeTree', entry=0x80013430, source=ACTOR_SRC, ret=0, state=tree_state, stubs=TREE_STUBS),
    dict(name='ModelNode_DrawIfInFront', entry=0x80029D84, source=ACTOR_SRC, ret=0, state=draw_state,
         stubs={'Model_DrawTreeEntry': (0x80029D4C, (32,))}),
    dict(name='RotMatrixZYX', entry=0x8001EEF8, source=ACTOR_SRC, ret=32, state=rot_state),
    dict(name='Side_SetBaseMatrix', entry=0x8002B63C, source=ACTOR_SRC, ret=0, state=base_state),
    dict(name='Vec_ScaleToShort', entry=0x80035CFC, source=ACTOR_SRC, ret=0, state=vec_state),
    dict(name='Match_LoadSharedArchive', entry=0x8001DFAC, source=ARCH_SRC, ret=32, state=shared_state,
         stubs={'SharedArchive_LoadEntry8': (0x8003227C, (32, 32, 32))}),
    dict(name='Archive_LoadEntry', entry=0x8001F6C0, source=ARCH_SRC, ret=32, state=load_state,
         stubs={'Archive_StartRead': (0x8001F5E8, (32, 32)), 'Archive_PollRead': (0x8001F69C, ())}),
    dict(name='IsBpeMagic', entry=0x8001F89C, source=ARCH_SRC, ret=32, state=magic_state),
    dict(name='Archive_GetChild', entry=0x8001F8CC, source=ARCH_SRC, ret=32, state=child_state),
    dict(name='Copy32Bytes', entry=0x8001F0C8, source=ARCH_SRC, ret=0, state=copy_state),
    dict(name='Bpe_Decompress', entry=0x80035DC4, source=ARCH_SRC, ret=32, state=bpe_state),
    dict(name='TimTable_Resolve', entry=0x80030310, source=ARCH_SRC, ret=32, state=resolve_state),
    dict(name='MemCard_ProbeRetry', entry=0x80023D90, source=MC_SRC, ret=32, state=probe_state,
         stubs={'MemCard_Probe': (0x80023814, (32,))}),
    dict(name='MemCard_SaveRetry', entry=0x80023E3C, source=MC_SRC, ret=32, state=save_state,
         stubs={'MemCard_Save': (0x800239CC, (32,))}),
]
