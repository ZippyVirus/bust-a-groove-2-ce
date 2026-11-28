"""prove_exe units, group X3 (NEW CE 2026-11-27): actors, scene and overlay loading, archive, roster.

    python tools/prove_exe.py --units <names> --states 1000 --modes retail,ce,final

Sections (one per piece of work; each keeps its own helpers and its own *_UNITS list):
  MISC   Actor_ClampRootTravel 8002A858, ModeOverlay_Load 8002A6C0, Archive_OpenToc 8001F454, Archive_StartRead
         8001F5E8, Actor_SendEvent 80030600, Actor_SendClipEvent 800306B4, Actor_BindData 80029088, Exe_FrameUpdateB
         8002F1EC, Fever_LoadStep 800313EC, Stage_BuildModel 80031740
  ACTOR  Actor_LoadModelPackage 80030A4C, Actor_LoadCompanion 80030704, Actor_PoseAndDraw 8002BEB4
  SCENE  Scene_LoadStep 80033324
"""
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
READABLE = ROOT / 'decomp/main_executable/readable'
FREE = 0x80150000            # free RAM for fabricated records: 0x80150000..0x8016FFFF

MISC_UNITS = []
ACTOR_UNITS = []
SCENE_UNITS = []

# ==== MISC (begin) ====================================================================================================
_M_LOG = 0x8016F800          # what modelled stubs saw (compared RAM)


def _M_rd(uc, a, n):
    return bytes(uc.mem_read(a & 0x1FFFFFFF, n))


def _M_wr(uc, a, b):
    uc.mem_write(a & 0x1FFFFFFF, bytes(b))


def _M_rand(rng, n):
    return rng.getrandbits(8 * n)


# ---- Actor_ClampRootTravel 8002A858 (readable/actor_root_clamp.c) ----------------------------------------------------
# IntegerSqrt returns a scripted distance; NormalizeVector12 writes a deterministic function of its input vector into
# its output (both are the same stack vector); the CE target 800403E0 (prelink: other CE code; disc: the BAG1 soft
# clamp) is a stub recording its four arguments.
def _M_norm(uc, regs):
    x, y, z = struct.unpack('<3i', _M_rd(uc, regs[0], 12))
    _M_wr(uc, regs[1], struct.pack('<3i', (x * 7 + z) % 4097 - 2048, y, (z * 5 - x) % 4097 - 2048))
    return 0


_M_CLAMP_ACTOR = FREE


def _M_clamp_state(rng):
    a = _M_CLAMP_ACTOR
    mem = [(a, _M_rand(rng, 0x1600), 0x1600)]
    mem.append((a + 4, rng.choice([0, 3, 5, 12, 17, 18, 18, 19, 22, 26, rng.randrange(256)]
                                  if rng.random() < 0.3 else list(range(19))), 1))
    mem.append((a + 6, rng.choice([0, 1, 0, 1, 2, 3, 4, 5, rng.randrange(256)]), 1))
    for off in (0x810, 0x818):
        mem.append((a + off, rng.randrange(-0x3000, 0x3000) & 0xFFFFFFFF, 4))
    origin = a + rng.choice([0x1524, 0x1530])
    anchor = a + 0x14B8
    mem.append((0x80013E18, 0x0C005E94 if rng.random() < 0.75 else rng.choice([0x0C010000 | rng.randrange(1 << 16),
                                                                                 _M_rand(rng, 4)]), 4))
    limit = rng.choice([0, 440, 480, rng.randrange(0x2000), rng.randrange(1 << 32)])
    dist = rng.choice([limit, limit + 1, max(limit - 1, 0), rng.randrange(0x3000), rng.randrange(1 << 32)]) & 0xFFFFFFFF
    return dict(mem=mem, args=[origin, a + 0x810, limit, anchor],
                rets={'IntegerSqrt': [dist], 'Bag1Actor_SoftClamp': [_M_rand(rng, 4)]},
                clobber=[_M_rand(rng, 4) for _ in range(12)])


MISC_UNITS.append(dict(
    name='Actor_ClampRootTravel', entry=0x8002A858, source=READABLE / 'actor_root_clamp.c', ret=32,
    state=_M_clamp_state,
    stubs={'IntegerSqrt': (0x800452DC, (32,)), 'NormalizeVector12': (0x8004540C, (('mem', 12), ('mem', 12)), _M_norm),
           'Bag1Actor_SoftClamp': (0x800403E0, (32, 32, 32, 32))}))
# ---- ModeOverlay_Load 8002A6C0 (readable/overlay_loader.c, Mode_LoadOverlay) ----------------------------------------
# The staging buffers live in the routine's own frame (CE grows it 0x15068 -> 0x19068), so their addresses are the
# behaviour: the modelled stubs log each buffer pointer's distance below the caller's stack pointer (prove_exe.SP) into
# LOG (compared RAM). Archive_LoadEntry writes the next scripted header word (garbage, then the magic the mode wants)
# and 12 header bytes; IsDbiMagic / IsBpeMagic run natively; Bpe_Decompress writes a header derived from its source;
# Overlay_Install (it ends in the BIOS cache flush) records the 16 header bytes and the destination.
_M_SP0 = 0x801CC000
_M_ML_SCRIPT = FREE + 0x100


def _M_ml_log(uc, ptrs):
    n = struct.unpack('<I', _M_rd(uc, _M_LOG, 4))[0]
    for k, p in enumerate(ptrs):
        _M_wr(uc, _M_LOG + 8 + 4 * ((n * 3 + k) % 60), struct.pack('<I', (_M_SP0 - p) & 0xFFFFFFFF))
    _M_wr(uc, _M_LOG, struct.pack('<I', n + 1))


def _M_ml_load(uc, regs):
    k = struct.unpack('<I', _M_rd(uc, _M_LOG + 4, 4))[0]
    _M_wr(uc, _M_LOG + 4, struct.pack('<I', k + 1))
    _M_wr(uc, regs[1], _M_rd(uc, _M_ML_SCRIPT + 16 * (k % 8), 16))
    _M_ml_log(uc, [regs[1]])
    return 0x800 * (k + 1) + regs[0]


def _M_ml_bpe(uc, regs):
    src = _M_rd(uc, regs[0], 16)
    _M_wr(uc, regs[1], b'DBI_' + bytes((b * 5 + 1) & 0xFF for b in src[4:]))
    _M_ml_log(uc, regs[:3])
    return 0


def _M_ml_state(rng):
    mode = rng.choice([0, 1, 2, 3, 4, 5, 5, 6, 7, rng.randrange(1 << 32) if rng.random() < 0.05 else 5])
    want = b'DBI_' if mode < 5 else b'BPE_'
    tries = rng.choice([1, 1, 2, 3, 4])
    script = b''
    for t in range(8):
        head = want if t == tries - 1 else rng.choice([b'DBI_', b'BPE_', b'DF2_', rng.randbytes(4)])
        if t < tries - 1 and head == want:
            head = b'XXXX'
        script += head + rng.randbytes(12)
    mem = [(_M_LOG, 0, 0x100), (_M_ML_SCRIPT, int.from_bytes(script, 'little'), len(script)),
           (0x80010E50, rng.choice([0x8008F6C0, FREE + 0x1000, _M_rand(rng, 4)]), 4)]
    if mode > 7:                                   # an unchecked index: keep the read inside RAM
        mode = rng.randrange(8)
    return dict(mem=mem, args=[mode], rets={}, clobber=[_M_rand(rng, 4) for _ in range(12)])


MISC_UNITS.append(dict(
    name='ModeOverlay_Load', symbol='Mode_LoadOverlay', entry=0x8002A6C0, source=READABLE / 'overlay_loader.c', ret=0,
    state=_M_ml_state,
    stubs={'Archive_LoadEntry': (0x8001F6C0, (16, 32), _M_ml_load),
           'Bpe_Decompress': (0x80035DC4, (('mem', 16), 32, 32), _M_ml_bpe),
           'Overlay_Install': (0x8001F7E0, (('mem', 16), 32))}))
# ---- Archive_OpenToc 8001F454 / Archive_StartRead 8001F5E8 (readable/archive_load.c) --------------------------------
# libcd and the BIOS string calls are stubs. Modelled: memset / strcat do their work (the path is then recorded as
# 80 bytes at each call); CdSearchFile writes the next scripted 24-byte CdlFILE record and returns the next scripted
# value (NULL, -1 or a pointer); CdRead writes the scripted directory (6144 bytes: up to 767 rows) into its buffer,
# with that attempt's scripted first word (garbage, or "DF2_"); CdReadSync returns a scripted sequence (> 0 polls, 0
# done, < 0 error); CdIntToPos writes a function of its sector into the CdlLOC it is given. Counters and scripts sit
# in FREE + 0x2000.. (compared RAM). IsDf2Magic 8001F8B4 and Memcpy_Fast 8001F038 run natively.
_M_AR = FREE + 0x2000           # +0 counters, +0x40 search returns (8 words), +0x60 magic words (8), +0x80 CdlFILE
_M_AR_DATA = FREE + 0x3000      # 6144 bytes: the directory sectors CdRead delivers
_M_AR_TOC = FREE + 0x5000       # Archive_StartRead: a retail TOC (g_ArchiveToc)


def _M_ctr(uc, k):
    n = struct.unpack('<I', _M_rd(uc, _M_AR + 4 * k, 4))[0]
    _M_wr(uc, _M_AR + 4 * k, struct.pack('<I', n + 1))
    return n


def _M_memset(uc, regs):
    _M_wr(uc, regs[0], bytes([regs[1] & 0xFF]) * regs[2])
    return regs[0]


def _M_strcat(uc, regs):
    d = _M_rd(uc, regs[0], 256)
    s = _M_rd(uc, regs[1], 64)
    d0, s0 = d.index(0), s.index(0)
    _M_wr(uc, regs[0] + d0, s[:s0 + 1])
    return regs[0]


def _M_search(uc, regs):
    n = _M_ctr(uc, 0) % 8
    _M_wr(uc, regs[0], _M_rd(uc, _M_AR + 0x80 + 24 * n, 24))
    v = struct.unpack('<I', _M_rd(uc, _M_AR + 0x40 + 4 * n, 4))[0]
    return regs[0] if v == 1 else v


def _M_cdread(uc, regs):
    n = _M_ctr(uc, 1) % 8
    _M_wr(uc, regs[1], _M_rd(uc, _M_AR_DATA, min(regs[0], 3) * 2048))
    _M_wr(uc, regs[1], _M_rd(uc, _M_AR + 0x60 + 4 * n, 4))
    return 1


def _M_inttopos(uc, regs):
    i = regs[0] & 0xFFFFFFFF
    _M_wr(uc, regs[1], bytes([i & 0xFF, (i >> 8) & 0xFF, (i >> 16) & 0xFF, (i * 7) & 0xFF]))
    return regs[1]


_M_AR_STUBS = {
    'memset': (0x8004B5CC, (('mem', 4), 8, 32), _M_memset),
    'strcat': (0x8004B55C, (('mem', 80), ('mem', 16)), _M_strcat),
    'CdSearchFile': (0x80040FCC, (32, ('mem', 80)), _M_search),
    'CdControl': (0x80043F5C, (8, ('mem', 4), 32)),
    'CdRead': (0x80044A6C, (32, 32, 32), _M_cdread),
    'CdReadSync': (0x80044C08, (32, 32)),
    'CdPosToInt': (0x80040F4C, (32,)),
    'CdIntToPos': (0x80043E0C, (32, 32), _M_inttopos),
}


def _M_dir_bytes(rng, count):
    rows = b''.join(struct.pack('<II', rng.choice([rng.randrange(1 << 20) << 11, _M_rand(rng, 4)]),
                                rng.choice([0, 1, 15, 16, 0x7FF, 0x800, 0x801, rng.randrange(0x100000),
                                            _M_rand(rng, 4)])) for _ in range(767))
    return b'DF2_' + struct.pack('<I', count) + rows[:6144 - 8]


def _M_toc_state(rng):
    count = rng.choice([0, 1, 501, 567, 568, 569, 600, 767, rng.randrange(1000), _M_rand(rng, 4)])
    mem = [(_M_AR, 0, 0x40)]
    attempts = rng.choice([1, 1, 2, 3])
    rets = [rng.choice([0, 0xFFFFFFFF]) for _ in range(rng.choice([0, 0, 1, 2]))] + [1]
    rets = (rets * 8)[:8]
    mem.append((_M_AR + 0x40, int.from_bytes(b''.join(struct.pack('<I', v) for v in rets), 'little'), 32))
    magic = [0x5F324644 if k >= attempts - 1 else rng.choice([_M_rand(rng, 4), 0x5F494244]) for k in range(8)]
    mem.append((_M_AR + 0x60, int.from_bytes(b''.join(struct.pack('<I', v) for v in magic), 'little'), 32))
    mem.append((_M_AR + 0x80, _M_rand(rng, 24 * 8), 24 * 8))
    mem.append((_M_AR_DATA, int.from_bytes(_M_dir_bytes(rng, count), 'little'), 6144))
    name = rng.choice([b'bust2.bin', b'BUST2.BIN', b'Bu{t2`z.b', bytes(rng.randrange(1, 256) for _ in range(9))]) + b'\0'
    mem.append((_M_AR + 0x200, int.from_bytes(name, 'little'), len(name)))
    for a, n in ((0x8005E7D8, 24), (0x8005E7F0, 4)):                 # the old record and pointer: overwritten
        mem.append((a, _M_rand(rng, n), n))
    sync = rng.choice([[0], [2, 1, 0], [1, 0xFFFFFFFF, 0], [3, 0], [0xFFFFFFFF, 0]])
    return dict(mem=mem, args=[_M_AR + 0x200], rets={'CdReadSync': sync, 'CdPosToInt': [_M_rand(rng, 4)]},
                clobber=[_M_rand(rng, 4) for _ in range(12)])


def _M_toc_final(rng, st):
    """Final mode (NEW CE): the RAM directory slot (disc 80060368, 568 rows) starts as random bytes."""
    st = dict(st, mem=list(st['mem']))
    st['mem'].insert(0, (0x80060368, _M_rand(rng, 568 * 4), 568 * 4))
    return st


def _M_read_state(rng):
    mem = [(_M_AR_TOC, int.from_bytes(_M_dir_bytes(rng, 501), 'little'), 6144), (0x8005E7F0, _M_AR_TOC, 4),
           (0x8005E7D8, _M_rand(rng, 4), 4)]
    entry = rng.choice([0, 1, 49, 200, 500, rng.randrange(568)])
    return dict(mem=mem, args=[entry, rng.choice([FREE + 0x8000, 0x800DDF98, _M_rand(rng, 4)])],
                rets={'CdPosToInt': [rng.choice([0, 22, rng.randrange(1 << 18), _M_rand(rng, 4)])]},
                clobber=[_M_rand(rng, 4) for _ in range(12)])


def _M_read_final(rng, st):
    """Final mode (NEW CE): rows of the RAM directory (u16 sector, u16 size / 16) at the disc's 80060368."""
    st = dict(st, mem=list(st['mem']))
    st['mem'].append((0x80060368, _M_rand(rng, 568 * 4), 568 * 4))
    for k in range(8):
        st['mem'].append((0x80060368 + 4 * rng.randrange(568), rng.choice([0, 0xFFFF, 1, 0x80, 0x8000]) << 16
                          | rng.randrange(0x10000), 4))
    return st


MISC_UNITS += [
    dict(name='Archive_OpenToc', entry=0x8001F454, source=READABLE / 'archive_load.c', ret=32, state=_M_toc_state,
         final_extra=_M_toc_final, stubs=_M_AR_STUBS),
    dict(name='Archive_StartRead', entry=0x8001F5E8, source=READABLE / 'archive_load.c', ret=32, state=_M_read_state,
         final_extra=_M_read_final, stubs=dict(_M_AR_STUBS, CdRead=(0x80044A6C, (32, 32, 32)))),
]
# ---- Actor_SendEvent 80030600 / Actor_SendClipEvent 800306B4 (readable/actor_dispatch.c) ----------------------------
# The two tables are filled with distinct fake handlers (one stub per [side][id] slot, named by the disc's 32-row
# index), so a wrong row or stride calls the wrong stub. translated_state moves retail rows to the disc's homes;
# final_extra fills the CE rows 18/19..31 and gives the actor a CE id.
_M_EV_H, _M_CE_H = FREE + 0x7000, FREE + 0x7400        # 64 stubs each, 16 bytes apart
_M_EV_TAB, _M_CE_TAB = 0x800565DC, 0x80056674
_M_DISPATCH_STUBS = {f'EventHandler_{k:02d}': (_M_EV_H + 16 * k, (32, 32)) for k in range(64)}
_M_DISPATCH_STUBS.update({f'ClipEventHandler_{k:02d}': (_M_CE_H + 16 * k, (32, 32, 32)) for k in range(64)})


def _M_dispatch_tables(mem):
    for s in range(2):
        for i in range(19):
            mem.append((_M_EV_TAB + 4 * (19 * s + i), _M_EV_H + 16 * (32 * s + i), 4))
        for i in range(18):
            mem.append((_M_CE_TAB + 4 * (18 * s + i), _M_CE_H + 16 * (32 * s + i), 4))


def _M_event_state(rng):
    a = FREE + 0x6000
    mem = [(a, _M_rand(rng, 16), 16)]
    _M_dispatch_tables(mem)
    mem.append((a + 4, rng.choice([12, 12, 5, rng.randrange(19)]), 1))
    mem.append((a + 5, rng.choice([0, 1, 2, 3, 2, 3, rng.randrange(256)]), 1))
    return dict(mem=mem, args=[a, _M_rand(rng, 4)], clobber=[_M_rand(rng, 4) for _ in range(12)])


def _M_clip_state(rng):
    a = FREE + 0x6000
    mem = [(a, _M_rand(rng, 16), 16)]
    _M_dispatch_tables(mem)
    mem.append((a + 4, rng.randrange(18), 1))
    mem.append((a + 5, rng.randrange(2), 1))
    return dict(mem=mem, args=[a, _M_rand(rng, 4), _M_rand(rng, 4)], clobber=[_M_rand(rng, 4) for _ in range(12)])


def _M_dispatch_final(rng, st):
    """Final mode (NEW CE): rows 18..31 of both 32-row tables at the disc's homes; a CE id half the time."""
    st = dict(st, mem=list(st['mem']))
    for s in range(2):
        for i in range(18, 32):
            st['mem'].append((0x8005E790 + 4 * (32 * s + i), _M_EV_H + 16 * (32 * s + i), 4))
            st['mem'].append((0x8005E880 + 4 * (32 * s + i), _M_CE_H + 16 * (32 * s + i), 4))
    if rng.random() < 0.5:
        st['mem'].append((FREE + 0x6004, rng.randrange(18, 32), 1))
    return st


MISC_UNITS += [
    dict(name='Actor_SendEvent', entry=0x80030600, source=READABLE / 'actor_dispatch.c', ret=0, state=_M_event_state,
         final_extra=_M_dispatch_final, stubs=_M_DISPATCH_STUBS),
    dict(name='Actor_SendClipEvent', entry=0x800306B4, source=READABLE / 'actor_dispatch.c', ret=0,
         state=_M_clip_state, final_extra=_M_dispatch_final, stubs=_M_DISPATCH_STUBS),
]
# ---- Exe_FrameUpdateB 8002F1EC (readable/stage_visibility.c) ----------------------------------------------------------
# A fabricated stage record (n <= 0x60 objects, the root chain as long as the count) at FREE + 0x8000. The PRE / POST
# step tables (80052F44 / 80052F78, 13 kinds) are filled with distinct fake steps (stubs); kind 0's PRE step is
# Hamm's DRAW wrapper 801DB6B8 (a stub too) a third of the time, with its call word at 801DB704 right or wrong, so
# the CE cull (8004BD18, runs natively in the CE images) sees both. GTE / draw calls are stubs: RotTransPers writes
# sxy = (vx, vy), flag = -1 when vz bit 14 is set, and returns otz = vz & 0x1FFF (sometimes in 0x60..0x105F).
_M_ST = FREE + 0x8000
_M_ST_PRE, _M_ST_POST = FREE + 0x7800, FREE + 0x7A00


def _M_st_rtp(uc, regs):
    vx, vy, vz = struct.unpack('<3h', _M_rd(uc, regs[0], 6))
    _M_wr(uc, regs[1], struct.pack('<hh', vx, vy))
    _M_wr(uc, regs[2], struct.pack('<i', vz * 3))
    _M_wr(uc, regs[3], struct.pack('<i', -1 if vz & 0x4000 else 0))
    return vz & 0x1FFF


_M_ST_STUBS = {
    'Stage_BeginFrame': (0x8002FC80, (32,)), 'SetBackColor': (0x8004603C, (32, 32, 32)),
    'SetColorMatrix': (0x80045FAC, (32,)), 'SetRotMatrix': (0x80045F4C, (32,)), 'SetTransMatrix': (0x80045FDC, (32,)),
    'RotTransPers': (0x800460AC, (('mem', 6), 0, 0, 0), _M_st_rtp),
    'Stage_SetObjectMatrix': (0x80013430, (32, 32, 32)), 'Stage_DrawNodeList': (0x80029F04, (32, 32, 32)),
    'HammStage_Draw': (0x801DB6B8, ()),
}
_M_ST_STUBS.update({f'StagePre_{k:02d}': (_M_ST_PRE + 16 * k, ()) for k in range(13)})
_M_ST_STUBS.update({f'StagePost_{k:02d}': (_M_ST_POST + 16 * k, ()) for k in range(13)})


def _M_st_state(rng):
    s = _M_ST
    kind = rng.choice([0, 0, 0, 5, 5, 6, 6, 12, 12] + list(range(13)))
    n = rng.choice([0, 1, 3, 5, 8, 12, 30, 0x60, rng.randrange(0x61)])
    mem = [(s, _M_rand(rng, 0x100), 0x100), (s, kind, 1), (s + 1, n, 1)]
    bufs = dict(counts=s + 0x200, vis=s + 0x300, l16=s + 0x400, l8=s + 0x800, mats=s + 0x1000, recs=s + 0x2000)
    mem += [(s + 8, bufs['counts'], 4), (s + 0xC, bufs['vis'], 4), (s + 0x10, bufs['l16'], 4),
            (s + 0x14, bufs['l8'], 4), (s + 0x28, bufs['mats'], 4), (s + 0x30, bufs['recs'], 4)]
    mem.append((bufs['counts'], _M_rand(rng, 0x60), 0x60))
    mem.append((bufs['vis'], _M_rand(rng, 0x60), 0x60))
    mats = bytearray(_M_rand(rng, 32 * 0x60).to_bytes(32 * 0x60, 'little'))
    for i in range(0x60):
        vz = rng.choice([rng.randrange(0x60, 0x1060), rng.randrange(0x60, 0x1060), rng.randrange(0x60),
                         rng.randrange(0x1060, 0x2000), rng.randrange(0x10000)])
        if rng.random() < 0.2:
            vz |= 0x4000
        vx, vy = rng.randrange(-0x1800, 0x1800), rng.randrange(-0x1800, 0x1800)
        otz = vz & 0x1FFF
        if otz and rng.random() < 0.5:                       # on the range tests' edges
            r = (0x240000 if kind == 5 else 0xC0000) // otz
            vx = rng.choice([-r, -r + 1, r + 0x1FF, r + 0x200, vx])
            vy = rng.choice([-r, -r + 1, r + 0xEF, r + 0xF0, vy])
        struct.pack_into('<hxxhxxh', mats, i * 32 + 0x14, max(-0x8000, min(0x7FFF, vx)), max(-0x8000, min(0x7FFF, vy)),
                         vz - 0x10000 if vz >= 0x8000 else vz)
    mem.append((bufs['mats'], int.from_bytes(mats, 'little'), len(mats)))
    objs = FREE + 0xA000
    chain = n if rng.random() < 0.9 else rng.randrange(n + 1)
    mem.append((s + 0x20, objs if chain else 0, 4))
    for i in range(chain):
        mem.append((objs + 0xA0 * i + 0x9C, objs + 0xA0 * (i + 1) if i + 1 < chain else 0, 4))
    for k in range(13):
        mem.append((0x80052F44 + 4 * k, _M_ST_PRE + 16 * k, 4))
        mem.append((0x80052F78 + 4 * k, _M_ST_POST + 16 * k, 4))
    if rng.random() < 0.35:
        mem.append((0x80052F44, 0x801DB6B8, 4))
    mem.append((0x801DB704, 0x0C078859 if rng.random() < 0.7 else _M_rand(rng, 4), 4))
    mem.append((0x801E67D8, rng.choice([0, 0, 1, 0x80, rng.randrange(256)]), 1))
    mem.append((0x801E53C7, rng.choice([0, 0, 1, rng.randrange(256)]), 1))
    mem.append((0x8008A2C8, s, 4))
    mem.append((0x80060CB8, _M_rand(rng, 4), 4))
    return dict(mem=mem, args=[], rets={'Stage_DrawNodeList': [rng.randrange(40) for _ in range(7)]},
                clobber=[_M_rand(rng, 4) for _ in range(12)])


MISC_UNITS.append(dict(name='Exe_FrameUpdateB', entry=0x8002F1EC, source=READABLE / 'stage_visibility.c', ret=0,
                       state=_M_st_state, stubs=_M_ST_STUBS))
# ---- Fever_LoadStep 800313EC (readable/fever_load_step.c) -------------------------------------------------------------
# The read, the poll and the list builders are stubs (scripted poll results and counts); Archive_GetChild writes a
# child pointer (package + 0x100 * (child + 1)) through its out argument; the BIOS memcpy copies (at most 0x2000
# bytes); IsDfsMagic runs natively on the package's scripted first word. The CE costume hook (80038D64 / 8004AA70)
# runs natively in the CE images; states give costumes 0..5 and rows 20 (0x14).
_M_FV_ACT, _M_FV_COMP, _M_FV_PKG, _M_FV_CUR = FREE + 0xC000, FREE + 0xD000, FREE + 0xE000, FREE + 0x10000
_M_FV_OLDLIST, _M_FV_SHARED, _M_FV_CAMS = FREE + 0x14000, FREE + 0x15000, FREE + 0x15100


def _M_fv_child(uc, regs):
    _M_wr(uc, regs[2], struct.pack('<I', (regs[0] + 0x100 * (regs[1] + 1)) & 0xFFFFFFFF))
    return 0x40


def _M_fv_memcpy(uc, regs):
    n = min(regs[2], 0x2000)
    _M_wr(uc, regs[0], _M_rd(uc, regs[1], n))
    return regs[0]


def _M_fv_state(rng):
    mem = []
    add = lambda a, v, n: mem.append((a, v, n))
    poll = rng.choice([0, 0, 1, 1, 1])
    st = rng.choice([0, 1, 1, 1, 2, rng.randrange(256)])
    add(_M_FV_ACT, _M_rand(rng, 0x830), 0x830)
    add(_M_FV_ACT + 4, rng.choice([5, 0, rng.randrange(18)]), 1)
    add(_M_FV_ACT + 5, rng.choice([0, 1, 0, 1, 2, 3]), 1)
    add(_M_FV_ACT + 6, rng.choice([0, 1, 2, 3, 4, 5, rng.randrange(256)]), 1)
    count = rng.choice([0, 1, 10, 60, 125, 126, rng.randrange(127)])
    add(_M_FV_ACT + 0x820, count, 4)
    add(_M_FV_ACT + 0x824, _M_FV_OLDLIST, 4)
    add(_M_FV_OLDLIST, _M_rand(rng, 0x200), 0x200)
    add(_M_FV_COMP, _M_rand(rng, 0x830), 0x830)
    side = _M_FV_ACT + 5
    for s in range(4):
        add(0x80060E30 + 8 * s, _M_rand(rng, 4), 4)
        add(0x80060E34 + 8 * s, rng.choice([0, _M_FV_COMP]), 4)
    add(0x8008A2D0, st, 1)
    add(0x8008A2D4, _M_FV_PKG, 4)
    add(0x8008A30C, rng.choice([_M_FV_CUR, _M_FV_CUR + 4]), 4)
    add(0x8008A31C, _M_FV_ACT, 4)
    add(0x8005FBB0, rng.choice([1, 2, 1, 2, rng.randrange(1, 3)]), 1)
    for i in range(18):                                    # rows: 20 (BAG2 Hamm's) often
        add(0x80056704 + 4 * i, rng.choice([0x14, 0x14, rng.randrange(500)]), 2)
        add(0x80056706 + 4 * i, rng.choice([0x14, rng.randrange(500)]), 2)
    pkg = rng.choice([b'DFS_', b'DFS_', b'DFS_', b'DBI_'])
    for base in (_M_FV_PKG, _M_FV_CUR + 0x5BC, _M_FV_CUR + 0x5C0):
        add(base, int.from_bytes(pkg, 'little'), 4)
    add(_M_FV_SHARED, rng.choice([0, 3, 40, rng.randrange(200)]), 4)
    add(_M_FV_SHARED + 4, _M_FV_CAMS, 4)
    add(_M_FV_CAMS, _M_rand(rng, 0x400), 0x400)
    add(0x8005E668, _M_FV_SHARED, 4)
    return dict(mem=mem, args=[poll], rets={'Archive_PollRead': [rng.choice([0, 0, 1, 3, 0xFFFFFFFF, 0xFFFFFFFE])],
                                            'ClipList_Append': [rng.randrange(40)],
                                            'Records_IndexPointers': [rng.randrange(40)]},
                clobber=[_M_rand(rng, 4) for _ in range(12)])


def _M_fv_final(rng, st):
    """Final mode (NEW CE): CharAnimBlock rows 18..26 at the disc's home 8005F130 and a CE id half the time."""
    st = dict(st, mem=list(st['mem']))
    for i in range(18, 27):
        st['mem'].append((0x8005F130 + 4 * i, rng.choice([0x14, rng.randrange(600)]) |
                          rng.randrange(600) << 16, 4))
    if rng.random() < 0.5:
        st['mem'].append((_M_FV_ACT + 4, rng.randrange(19, 27), 1))
    return st


MISC_UNITS.append(dict(
    name='Fever_LoadStep', entry=0x800313EC, source=READABLE / 'fever_load_step.c', ret=32, state=_M_fv_state,
    final_extra=_M_fv_final,
    stubs={'Archive_StartRead': (0x8001F5E8, (16, 32)), 'Archive_PollRead': (0x8001F69C, ()),
           'Archive_GetChild': (0x8001F8CC, (32, 32, 0), _M_fv_child),
           'Memcpy_Bios': (0x8004B5BC, (32, 32, 32), _M_fv_memcpy),
           'ClipList_Append': (0x800123E8, (32, 32)), 'ClipList_BuildLengths': (0x80012418, (32,)),
           'ClipList_BuildEvents': (0x80012490, (32, 32, 32)), 'Records_IndexPointers': (0x800140EC, (32, 32))}))
# ---- Actor_BindData 80029088 (readable/actor_bind.c) -----------------------------------------------------------------
# A fabricated stage record (kind 11 = Robo-Z's stage a third of the time, scale -0x400..0x400 or 0x100), the actor's
# id / side bytes and a controller. Robo-Z's CE stage overlay ("Robo-Z Gold", the copy the CE images load at 801DB1B8)
# holds the two prelink hooks: its bytes 801DB660..801DB6A0 are loaded in every mode (retail never jumps there).
# Actor_InitControl 8002B40C is a stub recording the controller, the actor, the offset vector and the draw value.
def _M_robo_hooks():
    import sys
    sys.path.insert(0, str(ROOT / 'tools'))
    import relayout
    img = ROOT / 'BAG2_build/tests/candidate-20261126'
    mods = relayout.load({'SLUS_011.59': img / 'prelink/SLUS_011.59', 'BUST2.BIN': img / 'prelink/BUST2.BIN'})[2]
    body = next(d for n, b, d in mods if n == 'Robo-Z Gold' and b == 0x801DB1B8)
    return bytes(body[0x4A8:0x4E8])


_M_BIND_HOOKS = _M_robo_hooks()
_M_BIND_ACT, _M_BIND_CTRL, _M_BIND_STAGE = FREE + 0x16000, FREE + 0x17000, FREE + 0x17100


def _M_bind_state(rng):
    mem = []
    add = lambda a, v, n: mem.append((a, v, n))
    a = _M_BIND_ACT
    add(a, _M_rand(rng, 16), 16)
    add(_M_BIND_CTRL, _M_rand(rng, 0x50), 0x50)
    add(_M_BIND_STAGE, _M_rand(rng, 8), 8)
    add(_M_BIND_STAGE, rng.choice([11, 11, 11, rng.randrange(13)]), 1)
    add(_M_BIND_STAGE + 4, rng.choice([0x100, 0x100, rng.randrange(-0x400, 0x400) & 0xFFFF, rng.randrange(0x10000)]), 2)
    add(0x8008A2C8, _M_BIND_STAGE, 4)
    add(a + 4, rng.choice([0xFF, 6, 10, 12, 14, 16, 17, 12, 13, 15, 18, rng.randrange(19)]), 1)
    add(a + 5, rng.choice([0, 1, 2, 3, rng.randrange(4)]), 1)
    add(0x8005E6A4, rng.choice([4, 4, 1, 2, 3, 5, rng.randrange(0x10000)]), 2)
    add(0x801EA08C, rng.choice([0, 1, 0xFF, 0x80, rng.randrange(256)]), 1)
    add(0x80060CA8, _M_rand(rng, 10), 10)
    for i in range(13):
        add(0x80052C90 + i, rng.choice([0x24, rng.randrange(256)]), 1)
    actor = 0 if rng.random() < 0.03 else a
    return dict(mem=mem, bytes=[(0x801DB660, _M_BIND_HOOKS)], args=[_M_BIND_CTRL, actor],
                clobber=[_M_rand(rng, 4) for _ in range(12)])


def _M_bind_final(rng, st):
    """Final mode (NEW CE): ids 18..26 (CharDrawParam rows at its new home 80056B48, 27 rows) and, half the time, a
    random draw-offset byte table (80052C7C, ids 12..26) instead of the disc's."""
    st = dict(st, mem=list(st['mem']))
    st['mem'].append((0x80056B48 + 18, _M_rand(rng, 9), 9))
    if rng.random() < 0.5:
        st['mem'].append((0x80052C7C, _M_rand(rng, 15), 15))
    if rng.random() < 0.5:
        st['mem'].append((_M_BIND_ACT + 4, rng.randrange(18, 32), 1))
    return st


MISC_UNITS.append(dict(
    name='Actor_BindData', entry=0x80029088, source=READABLE / 'actor_bind.c', ret=0, state=_M_bind_state,
    final_extra=_M_bind_final,
    stubs={'Actor_InitControl': (0x8002B40C, (32, 32, ('mem', 12), 16))}))
# ---- Stage_BuildModel 80031740 (readable/stage_build_model.c) ---------------------------------------------------------
# A fabricated package (8 children of 0x200 bytes; each child's first word, the model's node count, is 1..40) and a
# random arena. Archive_GetChild points its out argument at the child and returns the next scripted size; the copies
# (Memcpy_Fast) and Copy32Bytes run natively. Model_BuildNodes writes a root chain (NEXT +0x9C) through the node array
# with a scripted step and returns a cursor; the other builders are stubs returning a deterministic function of their
# cursor, the counters scripted counts.
_M_SB_PKG, _M_SB_DEST, _M_SB_SIZES = FREE + 0x18000, FREE + 0x19000, FREE + 0x18F00


def _M_sb_child(uc, regs):
    k = _M_ctr(uc, 8) % 8                      # counter word at _M_AR + 0x20
    _M_wr(uc, regs[2], struct.pack('<I', (_M_SB_PKG + 0x200 * (regs[1] & 7)) & 0xFFFFFFFF))
    return struct.unpack('<I', _M_rd(uc, _M_SB_SIZES + 4 * k, 4))[0]


def _M_sb_nodes(uc, regs):
    n = struct.unpack('<I', _M_rd(uc, regs[0], 4))[0]
    step = 1 + _M_rd(uc, regs[0] + 4, 1)[0] % 3
    k = 0
    while k < n:
        nxt = k + step
        _M_wr(uc, regs[1] + 0xB0 * k + 0x9C, struct.pack('<I', regs[1] + 0xB0 * nxt if nxt < n else 0))
        k = nxt
    return (regs[1] + 0x40 * n + 0x10) & 0xFFFFFFFF


_M_SB_STUBS = {
    'Archive_GetChild': (0x8001F8CC, (32, 32, 0), _M_sb_child),
    'Model_BuildNodes': (0x80022170, (32, 32), _M_sb_nodes),
    'Model_LoadNode': (0x80022290, (32, 32, 32), lambda uc, r: (r[1] + 0x24 + (r[0] & 0xFF)) & 0xFFFFFFFF),
    'Stage_CountNodes': (0x80029FE4, (32,)),
    'Model_NodeMatrix': (0x80022578, (32, 32), lambda uc, r: (r[1] + 0x20) & 0xFFFFFFFF),
    'Records_IndexPointers': (0x800140EC, (32, 32)), 'ClipList_Append': (0x800123E8, (32, 32)),
    'Stage_InitClips': (0x800316EC, (32,)), 'ClipList_BuildEvents': (0x80012490, (32, 32, 32)),
    'Model_BindTextures': (0x8002254C, (32, 32, 32, 32), lambda uc, r: (r[2] + 8 + 4 * r[3]) & 0xFFFFFFFF),
}


def _M_sb_state(rng):
    mem = [(_M_AR, 0, 0x40)]
    pkg = bytearray(_M_rand(rng, 0x1000).to_bytes(0x1000, 'little'))
    for c in range(8):
        struct.pack_into('<I', pkg, 0x200 * c, rng.choice([1, 2, 5, 12, 30, 40, rng.randrange(1, 41)]))
    mem.append((_M_SB_PKG, int.from_bytes(pkg, 'little'), 0x1000))
    sizes = [rng.choice([4, 8, 0x13, 0x100, 0x1FF, 0x200, rng.randrange(4, 0x200)]) for _ in range(8)]
    mem.append((_M_SB_SIZES, int.from_bytes(b''.join(struct.pack('<I', s) for s in sizes), 'little'), 32))
    mem.append((_M_SB_DEST, _M_rand(rng, 0x6000), 0x6000))
    kind = rng.choice([1, 2, 1, 2, 0, 5, 11, rng.randrange(13), rng.randrange(13) | rng.choice([0, 0x100, 0x10000])])
    out = rng.choice([0x8008A2C8, FREE + 0x18FF0])
    return dict(mem=mem, args=[kind, _M_SB_DEST, out, _M_SB_PKG, rng.randrange(6)],
                rets={'Stage_CountNodes': [rng.randrange(256) for _ in range(5)],
                      'Records_IndexPointers': [rng.randrange(30)], 'ClipList_Append': [rng.randrange(60)]},
                clobber=[_M_rand(rng, 4) for _ in range(12)])


MISC_UNITS.append(dict(name='Stage_BuildModel', entry=0x80031740, source=READABLE / 'stage_build_model.c', ret=32,
                       state=_M_sb_state, stubs=_M_SB_STUBS))
# ==== MISC (end) ======================================================================================================

# ==== ACTOR (begin) ===================================================================================================
# Actor_LoadCompanion 80030704, Actor_LoadModelPackage 80030A4C, Actor_PoseAndDraw 8002BEB4
# (decomp/main_executable/readable/actor_package.c).
#
# Character overlays are not loaded: every overlay routine the tables name (CharOverlay_Init / _Setup / _HandlerA /
# _HandlerB [side][id], retail 2 x 19 rows and the disc's 32-row tables at their new homes) and every overlay routine
# called by address is a stub recording its argument. Archive_GetChild 8001F8CC runs natively (same bytes in all
# three executables) on a fabricated package. The model / clip builders are stubs with models: Model_BuildNodes
# writes the node array's NEXT (+0x9C) and sibling (+0x98) links from the child's node count, so every walk the
# loader makes runs over real links; the cursor-returning builders return a deterministic function of their cursor.
# Actor_LoadModelPackage runs the C Actor_LoadCompanion against the image's (both proven: its own unit as well).
# Actor_PoseAndDraw: GTE / draw calls are stubs; CompMatrix and MulMatrix0 write a deterministic function of their
# inputs; RotTransPers writes sxy = (vx, vy), flag = -1 when vz bit 14 is set, and returns otz = vz & 0x1FFF;
# Copy32Bytes is modelled (the copy itself) and maps the scratchpad 1F800000 (the stage-matrix path uses it);
# Pose_FromCache (8002BDE0) copies the 32 bytes its v0 points at (the caller's camera copy: a register quirk) to LOG.
import random as _A_random
from unicorn.mips_const import UC_MIPS_REG_V0 as _A_V0

_A_ACTOR, _A_OTHER, _A_PKG, _A_SLOTS, _A_CHILD = 0x80150000, 0x80164000, 0x80168000, 0x80166000, 0x80166010
_A_NODES, _A_STAGE, _A_LOG = 0x80160000, 0x80161000, 0x8016F000
_A_DANCERS = 0x80060E30


def _A_words(buf, a, n):
    return list(struct.unpack_from(f'<{n}I', buf, a - 0x80010000))


def _A_table_targets():
    """Every code address the four character overlay tables hold, retail rows and the disc's new homes."""
    import sys
    sys.path.insert(0, str(ROOT / 'tools'))
    from ce_census import exe_code
    r = exe_code((ROOT / 'extracted/USA/SLUS_011.59').read_bytes())
    out = set()
    for old in (0x80054964, 0x800549FC, 0x80052CE0, 0x80052D78):
        out.update(_A_words(r, old, 38))
    f = ROOT / 'BAG2_build/tests/candidate-20261126/files/SLUS_011.59'
    if f.exists():
        import native_tables
        native_tables.layout()
        fb = exe_code(f.read_bytes())
        for t in native_tables.TABLES:
            if t.module == 'Main Executable' and t.new is not None and t.old in (0x80054964, 0x800549FC, 0x80052CE0,
                                                                                 0x80052D78):
                out.update(_A_words(fb, t.new, t.new_size // 4))
    return sorted(a for a in out if 0x80100000 <= a < 0x80200000)


def _A_rd(uc, a, n):
    return bytes(uc.mem_read(a & 0x1FFFFFFF, n))


def _A_wr(uc, a, b):
    uc.mem_write(a & 0x1FFFFFFF, bytes(b))


def _A_build_nodes(uc, regs):
    count = min(struct.unpack('<I', _A_rd(uc, regs[0], 4))[0], 64)
    base = regs[1]
    for k in range(count):
        n = base + 0xB0 * k
        _A_wr(uc, n + 0x98, struct.pack('<II', base + 0xB0 * (k + 2) if k + 2 < count else 0,
                                        base + 0xB0 * (k + 1) if k + 1 < count else 0))
    return (base + 0x30 + count) & 0xFFFFFFFF


def _A_mix(uc, regs):                       # m2 = f(m0, m1), CompMatrix / MulMatrix0
    m0, m1 = _A_rd(uc, regs[0], 32), _A_rd(uc, regs[1], 32)
    _A_wr(uc, regs[2], bytes((x + 3 * y + i) & 0xFF for i, (x, y) in enumerate(zip(m0, m1))))
    return regs[2]


def _A_copy32(uc, regs):
    try:
        uc.mem_map(0x1F800000, 0x1000)       # the scratchpad (the stage-matrix path); mapped once per machine
    except Exception:
        pass
    _A_wr(uc, regs[0], _A_rd(uc, regs[1], 32))
    return regs[0]


def _A_rtp(uc, regs):
    vx, vy, vz = struct.unpack('<3h', _A_rd(uc, regs[0], 6))
    _A_wr(uc, regs[1], struct.pack('<hh', vx, vy))
    _A_wr(uc, regs[2], struct.pack('<i', vz * 3))
    _A_wr(uc, regs[3], struct.pack('<i', -1 if vz & 0x4000 else 0))
    return vz & 0x1FFF


def _A_from_cache(uc, regs):
    _A_wr(uc, _A_LOG, _A_rd(uc, uc.reg_read(_A_V0), 32))
    return 0


_A_MEM12, _A_MEM32 = ('mem', 12), ('mem', 32)
_A_POSE = (32, 32, _A_MEM12, 32, 32, 32)
_A_LOAD_STUBS = {
    'Clip_IndexTable': (0x800123E8, (32, 32)),
    'Clip_InitState': (0x80012418, (32,)),
    'Clip_InitTables': (0x80012490, (32, 32, 32)),
    'Model_BuildNodes': (0x80022170, (32, 32), _A_build_nodes),
    'Model_BindNode': (0x80022290, (32, 32, 32), lambda uc, r: (r[1] + 0x24 + r[2]) & 0xFFFFFFFF),
    'Model_NodeMatrix': (0x80022578, (32, 32), lambda uc, r: (r[1] + 0x20) & 0xFFFFFFFF),
    'Model_BindTextures': (0x8002254C, (32, 32, 32, 32), lambda uc, r: (r[2] + 0x10 + 4 * r[3]) & 0xFFFFFFFF),
    'Actor_AllocList': (0x80022674, (32, 32), lambda uc, r: (r[0] + 0x40) & 0xFFFFFFFF),
    'Pander_CompanionInit_P1': (0x801CF6B0, (32,)), 'Pander_CompanionInit_P2': (0x801D6D04, (32,)),
    'Columbo_CompanionInit_P1': (0x801CED3C, (32,)), 'Columbo_CompanionInit_P2': (0x801D6390, (32,)),
}
_A_DRAW_STUBS = {
    'Copy32Bytes': (0x8001F0C8, (32, 32), _A_copy32),
    'CompMatrix': (0x8004572C, (32, 32, 32), _A_mix),
    'TransposeMatrix': (0x800462FC, (_A_MEM32, 32)),
    'MulMatrix0': (0x8004561C, (32, 32, 32), _A_mix),
    'SetRotMatrix': (0x80045F4C, (_A_MEM32,)),
    'SetTransMatrix': (0x80045FDC, (_A_MEM32,)),
    'RotTransPers': (0x800460AC, (('mem', 6), 0, 0, 0), _A_rtp),
    'SetColorMatrix': (0x80045FAC, (32,)),
    'SetBackColor': (0x8004603C, (32, 32, 32)),
    'Actor_PreUpdate': (0x8002BADC, (32,)),
    'Pose_RootTree': (0x80012AE0, _A_POSE), 'Pose_Tree': (0x80012F84, _A_POSE),
    'Pose_Blend': (0x8002BB14, (32, 32)),
    'Pose_Finish': (0x80012E7C, (32, 32, _A_MEM12)),
    'Pose_FromCache': (0x8002BDE0, (32,), _A_from_cache),
    'Pose_CopyValidMatrices': (0x800135AC, (32, 32)),
    'Model_DrawTreeEntry': (0x80029D4C, (32,)),
    'Model_DrawReflection': (0x8002A46C, (32, 32, 32, 32)),
    'Actor_DrawShadow': (0x8002BBB8, (32, _A_MEM12, _A_MEM32)),
    'Actor_PostUpdate': (0x80019BA4, (32,)),
    'Columbo_PrePose_P1': (0x801D0920, (32,)), 'Columbo_PrePose_P2': (0x801D7F74, (32,)),
    'Kelly_Pose_P1': (0x801CFFFC, _A_POSE), 'Kelly_Pose_P2': (0x801D7650, _A_POSE),
    'KittyN_Pose_P1': (0x801CD734, _A_POSE), 'KittyN_Pose_P2': (0x801D4550, _A_POSE),
    'Shorty_Pigtails_P1': (0x801CFE7C, (32,)), 'Shorty_Pigtails_P2': (0x801D74D0, (32,)),
    'Comet_Draw_P1': (0x801D006C, (32,)), 'Comet_Draw2_P1': (0x801D0218, (32,)),
    'Comet_Draw_P2': (0x801D76C0, (32,)), 'Comet_Draw2_P2': (0x801D786C, (32,)),
    'Tsutomu_Draw_P1': (0x801CFB64, (32,)), 'Tsutomu_Draw_P2': (0x801D6DB0, (32,)),
    'ChichiSally_Draw_P1': (0x801CF8B4, (32,)), 'ChichiSally_Draw_P2': (0x801D6F08, (32,)),
    'ChichiSally_Draw_P1c': (0x801CFA20, (32,)), 'ChichiSally_Draw_P2c': (0x801D7074, (32,)),
    'ChichiSally_Frame_P1c': (0x801CF71C, (32,)), 'ChichiSally_Frame_P2c': (0x801D6D70, (32,)),
}
_A_TABLE = {}
for _a in _A_table_targets():
    _A_TABLE[f'CharOverlayFn_{_a:08X}'] = (_a, (32,))
_A_named = {v[0] for v in list(_A_LOAD_STUBS.values()) + list(_A_DRAW_STUBS.values())}
_A_TABLE = {k: v for k, v in _A_TABLE.items() if v[0] not in _A_named}


def _A_package(rng, put):
    """Package at _A_PKG: 8 children {offset, size}; child i's data at +0x200 * (i + 1), first word its count."""
    for i in range(8):
        put(_A_PKG + 8 + 8 * i, struct.pack('<II', 0x200 * (i + 1), rng.randrange(0x40, 0x4000)))
        body = bytearray(rng.getrandbits(8 * 0x40).to_bytes(0x40, 'little'))
        struct.pack_into('<I', body, 0, rng.choice([1, 2, 3, rng.randrange(1, 31), rng.randrange(1, 31)]))
        put(_A_PKG + 0x200 * (i + 1), body)


def _A_load_state(rng, companion):
    data = []
    put = lambda a, b: data.append((a, bytes(b)))
    put(_A_ACTOR, rng.getrandbits(8 * 0x10000).to_bytes(0x10000, 'little'))    # actors, nodes, allocations
    other = bytearray(rng.getrandbits(8 * 0x100).to_bytes(0x100, 'little'))
    other[4] = rng.choice([0, 0, rng.randrange(256)])
    put(_A_OTHER, other)
    _A_package(rng, put)
    mem = []
    add = lambda a, v, n: mem.append((a, v, n))
    add(0x8005E6A4, rng.choice([1, 1, 2, 3, 4, 5, 5]), 2)                        # g_GameType
    rets = {'Clip_IndexTable': [rng.choice([0, 1, 5, 20, 40, rng.randrange(41)]) for _ in range(3)]}
    clob = [rng.randrange(1 << 32) for _ in range(12)]
    if companion:
        side = rng.randrange(2)
        add(_A_SLOTS, _A_OTHER, 4)                                               # slots[0]: the main actor
        add(_A_SLOTS + 4, rng.randrange(1 << 32), 4)
        add(_A_CHILD, rng.randrange(4), 4)
        idv = rng.choice([6, 6, 12, 12, 10, 14, rng.randrange(19)])
        args = [rng.choice([0x80053F6C, 0x8005312C, rng.randrange(1 << 32)]), side,
                _A_ACTOR + rng.randrange(4), _A_SLOTS, rng.randrange(8) << 5 | idv, _A_PKG, _A_CHILD]
        return dict(mem=mem, bytes=data, args=args, rets=rets, clobber=clob)
    side = rng.randrange(2)
    idv = rng.choice([5, 6, 10, 14, 0x12, 0x12, 0, 3, 4, 7, 15, rng.randrange(19), rng.randrange(19)])
    if side == 0 and rng.random() < 0.15:
        idv = 22                                                                  # Gas-O (prelink hook)
    cost = rng.choice([0, 1, 4, 5, rng.randrange(8)])
    add(_A_DANCERS, _A_OTHER, 4)                                                  # [0][0]: id 0x12 tests its kind
    add(_A_DANCERS + 4, rng.randrange(1 << 32), 4)
    add(_A_DANCERS + 8, _A_OTHER, 4)
    add(_A_DANCERS + 12, rng.randrange(1 << 32), 4)
    add(0x80060E20, rng.randrange(1 << 32), 4)
    add(0x80060E28, rng.randrange(1 << 32), 4)
    # id 0x12's texture-slot record (CharTexSlots[side][18] = 800546EC on both sides): its three rows are equal in
    # the executable, so it gets random contents here, or the private copy's row order (0, 1, 2, 0, 1) would not be
    # observable
    put(0x800546EC, rng.getrandbits(8 * 0x90).to_bytes(0x90, 'little'))
    args = [cost << 5 | idv, side, _A_ACTOR, _A_DANCERS + 8 * side, _A_PKG, rng.choice([0, 0, 1, 2])]
    return dict(mem=mem, bytes=data, args=args, rets=rets, clobber=clob)


def _A_load_final(rng, st, companion):
    """Final mode (NEW CE): ids 19..26 (rows only the disc's tables have), the roster slots' template branch
    (g_TemplateBranch 80028A00 + 25 / 26) and the PropClass bytes (8005F768, final address)."""
    st = dict(st, mem=list(st['mem']), args=list(st['args']))
    if rng.random() < 0.6:
        idv = rng.choice([19, 20, 21, 22, 23, 24, 25, 25, 26, 26])
        st['args'][4 if companion else 0] = rng.randrange(8) << 5 | idv
    for slot in (25, 26):
        st['mem'].append((0x80028A00 + slot, rng.choice([5, 6, 10, 14, 4, 7, 0, slot]), 1))
    for k in range(8):
        st['mem'].append((0x8005F768 + k, (19 + k) ^ rng.choice([0, 4, 7, rng.randrange(256)]), 1))
    return st


def _A_draw_state(rng):
    data = []
    put = lambda a, b: data.append((a, bytes(b)))
    a = bytearray(rng.getrandbits(8 * 0x1600).to_bytes(0x1600, 'little'))
    pk = lambda off, fmt, v: struct.pack_into('<' + fmt, a, off, v)
    for off in (0, 1, 2):
        pk(off, 'B', rng.choice([1] * 12 + [0]))
    pk(3, 'B', rng.choice([0, 1, 1]))
    idv = rng.choice([2, 3, 4, 5, 7, 12, 14, 14, rng.randrange(19), rng.randrange(19)])
    side = rng.choice([0, 1, 0, 1, 2, 3, 0, 1, 2, 3, 4])                      # 4: no such side (draw switch end)
    pk(4, 'B', idv)
    pk(5, 'B', side)
    pk(6, 'B', rng.choice([0, 0, 1, 2]))
    pk(0x28, 'I', _A_NODES)
    pk(0x1544, 'H', rng.choice([0x1000, 0x1000, rng.randrange(0x1000), rng.randrange(0x1000, 0x10000)]))
    otz = rng.choice([0x10, 0x5F, 0x60, 0x100, 0x400, 0x800, 0x105F, 0x1060, 0x1FFF, rng.randrange(0x2000)])
    lim = 0x24000 // otz if otz else 0
    flag = rng.choice([0, 0, 0, 0, 0, 0x4000])
    pick = lambda hi: rng.choice([-lim - 1, -lim, -lim + 1, 0, 0, 0, 0, 0, 0, hi - 1, hi,
                                  rng.randrange(-0x8000, 0x8000)])
    pk(0x810, 'h', max(-0x8000, min(0x7FFF, pick(lim + 0x200))))
    pk(0x814, 'h', max(-0x8000, min(0x7FFF, pick(lim + 0xF0))))
    pk(0x818, 'h', otz | flag | rng.choice([0, 0x2000]))
    put(_A_ACTOR, a)
    nodes = bytearray(rng.getrandbits(8 * 0x300).to_bytes(0x300, 'little'))
    for k in range(4):
        struct.pack_into('<I', nodes, 0xB0 * k + 0x9C, _A_NODES + 0xB0 * (k + 1))
    put(_A_NODES, nodes)
    stage = bytearray(rng.getrandbits(8 * 0x60).to_bytes(0x60, 'little'))
    stage[0] = rng.choice([0, 5, 2, 3, 4, 6, 7, 8, 9, 10, 11, 12, 12, 1, 13, rng.randrange(256)])
    put(_A_STAGE, stage)
    put(0x8005E4D0, rng.getrandbits(256).to_bytes(32, 'little'))                 # g_CameraView
    mem = []
    add = lambda adr, v, n: mem.append((adr, v, n))
    add(0x8008A2C8, _A_STAGE, 4)
    add(0x80060CB8, rng.randrange(1 << 32), 4)                                    # g_DrawMatrixPtr
    add(0x8005E7C4, rng.choice([0, 0, 0, 1]), 1)                                  # g_PauseFlag
    add(0x8005E53C, rng.choice([-1, 0, 1, 1, 1, 5]) & 0xFFFFFFFF, 4)              # g_floor_hidden
    add(0x801E4A4C, rng.choice([0, 1]), 1)
    add(0x801E53C7, rng.choice([0, 1]), 1)
    add(0x80060E1C, rng.randrange(1 << 32), 4)
    add(0x80060E24, rng.randrange(1 << 32), 4)
    return dict(mem=mem, bytes=data, args=[_A_ACTOR], clobber=[rng.randrange(1 << 32) for _ in range(12)])


def _A_draw_final(rng, st):
    """Final mode: ids 19..26 for the main dancers (HandlerA / B rows of the disc's tables) and the template branch
    the pose selector reads (roster slots 25 / 26)."""
    st = dict(st, mem=list(st['mem']), bytes=[(adr, bytearray(d)) for adr, d in st['bytes']])
    actor = dict(st['bytes'])[_A_ACTOR]
    if rng.random() < 0.6:
        actor[4] = rng.choice([19, 20, 21, 22, 23, 24, 25, 25, 26, 26])
        actor[5] = rng.choice([0, 1, 0, 1, 2, 3])
    for slot in (25, 26):
        st['mem'].append((0x80028A00 + slot, rng.choice([4, 5, 7, 0, 2, slot]), 1))
    return st


ACTOR_UNITS += [
    dict(name='Actor_LoadCompanion', entry=0x80030704, source=READABLE / 'actor_package.c', ret=32,
         state=lambda rng: _A_load_state(rng, True), stubs={**_A_LOAD_STUBS, **_A_TABLE},
         final_extra=lambda rng, st: _A_load_final(rng, st, True)),
    dict(name='Actor_LoadModelPackage', entry=0x80030A4C, source=READABLE / 'actor_package.c', ret=32,
         state=lambda rng: _A_load_state(rng, False), stubs={**_A_LOAD_STUBS, **_A_TABLE},
         final_extra=lambda rng, st: _A_load_final(rng, st, False)),
    dict(name='Actor_PoseAndDraw', entry=0x8002BEB4, source=READABLE / 'actor_package.c', ret=0,
         state=_A_draw_state, stubs={**_A_DRAW_STUBS, **_A_TABLE}, final_extra=_A_draw_final),
]
# ==== ACTOR (end) =====================================================================================================

# ==== SCENE (begin) ===================================================================================================
# Scene_LoadStep 80033324 (decomp/main_executable/readable/scene_load_step.c), one call = one frame of a scene load.
#
# Every routine outside it is a stub (CD reads and polls, the "DFS_" check, the overlay / stage / package installers,
# the TIM uploads, the text and tile draws, the sound calls, rand); PsyQ SetSprt / SetSemiTrans / SetDrawTPage run
# natively (identical bytes in all three executables) and so do the CE hand-assembled hooks the routine reaches in
# each CE image (Studio: 800483AC, 8004A940.., 8003ACCC.., 80047DDC.., 80024114, 800240FC, 80038EBC, 80048520,
# 8002D9DC / 80048560; disc: 8002ED28 / 8005FF58 (the scene entry), 80028A20, 800483BC, 8004A940, 80047DDC,
# 8003ACCC.., 8005FE90 ...). The CE loaders they call are stubs: Hamm_Stage_Load 800403E0 (Studio), AddedStage_Load
# 8004F18C and Roster_Bind 8005FF88 (disc). Tables are the images' own data; the route table (exe data 800526AC) is
# written by the state (CE ids 19..22, on the disc also 23..26 and 32..), every global and buffer is randomized.
# Excluded (documented in the C): a route opponent >= 12 outside 19..22 in the Studio image jumps to 8005FE90, which
# only the final link fills; the states keep the Studio route table to 0..11 and 19..22.
_S_BUF1, _S_BUF2, _S_PRIM, _S_OT = 0x80150000, 0x80152000, 0x80158000, 0x80160000
_S_LOG = 0x8016E000


def _S_log_p2(uc, packed_p2):
    v = bytes(uc.mem_read(packed_p2 & 0x1FFFFFFF, 1))
    n = bytes(uc.mem_read(_S_LOG & 0x1FFFFFFF, 1))[0]
    uc.mem_write((_S_LOG + 1 + (n & 0x3F)) & 0x1FFFFFFF, v)
    uc.mem_write(_S_LOG & 0x1FFFFFFF, bytes([(n + 1) & 0xFF]))
    return 0
_S_STUBS = {
    'Archive_StartRead': (0x8001F5E8, (32, 32)),
    'Archive_PollRead': (0x8001F69C, ()),
    'Archive_LoadEntry': (0x8001F6C0, (32, 32)),
    'IsDfsMagic': (0x8001F86C, (32,)),
    'Font_DrawText': (0x8001F970, (32,) * 9),
    'Font_TextWidth': (0x8001FD40, (32, 32)),
    'Sound_CloseBanksFrom': (0x8002CE88, (32,)),
    'Sound_UpdateVoiceSlots': (0x8002CFCC, ()),
    'Sfx_Play': (0x8002D230, (32,) * 4),
    'Tile_AddRect': (0x8002E96C, (32, 32, 32)),
    'TimTable_DecompressUpload': (0x800302CC, (32, 32, 32)),
    'Scene_InstallP1Overlay': (0x8003235C, (32,)),
    'Scene_InstallP2Overlay': (0x80032508, (32,)),
    'Stage_Install': (0x800326F8, (32,)),
    'Scene_AllocStageWork': (0x800329B4, ()),
    'Scene_BuildP1': (0x80032AC0, (32, 32)),
    'Scene_BuildP2': (0x80032D34, (32, 32)),
    'Scene_InstallShared': (0x80032FBC, (32,)),
    'Scene_ClearMissingSide': (0x800330B4, ()),
    'Sprite_DrawMirrored': (0x80033188, (32,) * 13),
    'rand': (0x8004B5DC, ()),
    # Studio CE (prelink only) / final link. Both read the packed P2 byte (the CPU's identity picks an added stage):
    # the models log what they see to free RAM (compared), which also proves the VERSUS-vs-yourself identity loan.
    'Hamm_Stage_Load': (0x800403E0, (32, 32), lambda uc, r: _S_log_p2(uc, 0x8008A319)),
    'AddedStage_Load': (0x8004F18C, (32, 32), lambda uc, r: _S_log_p2(uc, 0x8008B7B9)),
    'Roster_Bind': (0x8005FF88, ()),                # final link
}
_S_ROUTE = 0x800526AC


def _S_packed(rng):
    return rng.choice([0xFF, 0xFF, 11, 13, 0x12, 0x32, 9, 10, 0x2B, rng.randrange(18), rng.randrange(18) | 0x20,
                       rng.randrange(18), 0x80, 0xA0, 0x40, 0x60, rng.randrange(0x40, 0x80), rng.randrange(19, 23),
                       rng.randrange(256)])


def _S_state(rng, ids=(19, 22)):
    mem = []
    add = lambda a, v, n: mem.append((a, v & ((1 << 8 * n) - 1), n))
    step = rng.choice([0, 0, 1, 1, 2, rng.randrange(1, 1 << 32)])
    gt = rng.choice([0, 0, 1, 1, 1, 2, 2, 2, 3, 4, 5, 5, rng.randrange(0x10000)])
    add(0x8005E6A4, gt, 2)
    add(0x8008A318, _S_packed(rng), 1)
    add(0x8008A319, _S_packed(rng), 1)
    add(0x8008A308, rng.choice([6, 6, rng.randrange(25), rng.randrange(256)]), 1)
    add(0x8008A310, _S_BUF1, 4)
    add(0x8008A314, _S_BUF2, 4)
    add(0x8008A2D8, rng.randrange(1 << 32), 4)
    add(0x8008A2DC, rng.choice([0, 1, 1, 2, 3, rng.randrange(256)]), 1)
    add(0x8008A2DD, rng.choice(list(range(15)) * 3 + [15, rng.randrange(256)]), 1)
    add(0x8008A2E0, rng.choice([_S_BUF1, _S_BUF2]), 4)
    add(0x8008A2E4, rng.randrange(1 << 32), 4)
    add(0x8008A2E8, rng.randrange(1 << 32), 4)
    slot = rng.choice([rng.randrange(24), rng.randrange(24), rng.randrange(0x10000)])
    add(0x8008A2EC, slot, 2)
    add(0x8008A2FC, rng.choice([0, 1, 2, 3, 3, 4, 5, rng.randrange(256)]), 1)
    add(0x8008A2FD, rng.randrange(256), 1)
    add(0x80052E10, _S_PRIM, 4)
    add(0x8006EE88, _S_OT, 4)
    for k in (0, 0xFFE, 0xFFF):
        add(_S_OT + 4 * k, rng.randrange(1 << 32), 4)
    add(0x8006EE8C, rng.randrange(1 << 32), 4)
    add(0x8006EE78, rng.randrange(1 << 32), 4)
    add(0x8005FBBC, rng.randrange(1 << 16), 2)
    add(0x8005E6B4, rng.randrange(1 << 32), 4)
    add(0x8006EEE8 + 8 * (slot & 0xFFFF), rng.choice([0xFFFF, 0xFFFF, 0x8001, rng.randrange(0x10000)]), 2)
    add(0x80080676, rng.randrange(0x10000), 2)
    add(0x8005E6A6, rng.randrange(4), 1)
    for k in range(17):
        add(0x8005FB78 + k, rng.choice([0, 0, 1, 2, 3, rng.randrange(256)]), 1)
    add(0x8005FB50, rng.randrange(4), 1)
    add(0x8005FC7C, rng.choice([rng.randrange(17), rng.randrange(256)]), 1)
    add(0x8005FB4E, rng.choice([0, 1, 2, 3, rng.randrange(256)]), 1)
    add(0x8005FB4F, rng.choice([0, 1, 2, 3, rng.randrange(256)]), 1)
    add(0x8005FB61, rng.choice([0, 1, 3, 5, 9, 14, 16, rng.randrange(-3, 17)]), 1)
    pool = list(range(12)) + list(range(ids[0], ids[1] + 1))
    for k in range(4 * 17):
        add(_S_ROUTE + k, rng.choice(pool), 1)
    profile = rng.random()
    if profile < 0.15:                                # an ending: P2 is the host (id 0x12)
        add(0x8005E6A4, 5, 2)
        add(0x8008A319, rng.choice([0x12, 0x32]), 1)
        add(0x8008A318, rng.choice([rng.randrange(18), rng.randrange(12, 18), rng.randrange(64), 0x40, 0x53]), 1)
    elif profile < 0.25:                              # practice / demo: game type 3
        add(0x8005E6A4, 3, 2)
    for d in (0x8005638C, 0x8005647C):                # the portraits' height (the disc's 1st Groove layout)
        if rng.random() < 0.3:
            add(d + 0x12, rng.choice([0, 0x10, 0x40, 0x80, rng.randrange(0x10000)]), 2)
    rets = {'Archive_PollRead': [rng.choice([-1, 0, 0, 1, 7]) & 0xFFFFFFFF],
            'IsDfsMagic': [rng.choice([0, 1, 1])],
            'rand': [rng.randrange(0x8000)],
            'Font_TextWidth': [rng.choice([0, 0x40, 0x1BC, 0x200, rng.randrange(1 << 32)])],
            'Archive_StartRead': [rng.randrange(1 << 32)],
            'Sfx_Play': [rng.choice([rng.randrange(24), rng.randrange(1 << 32)])],
            'TimTable_DecompressUpload': [rng.randrange(1 << 32)]}
    return dict(mem=mem, args=[step], rets=rets, clobber=[rng.randrange(1 << 32) for _ in range(12)])


def _S_final(rng, st):
    """Final mode (NEW CE): the roster ids, the final-link-only data at their disc addresses."""
    st = dict(st, mem=list(st['mem']))
    add = lambda a, v, n: st['mem'].append((a, v & ((1 << 8 * n) - 1), n))
    for side in range(2):
        if rng.random() < 0.4:
            add(0x8008B7B8 + side, rng.choice([19, 20, 21, 22, 23, 24, 25, 26, 19 | 0x20, 25 | 0x20, 0x13, 0x33,
                                               rng.randrange(19, 32)]), 1)
    for k in range(4):
        add(0x80061DA0 + k, rng.randrange(256), 1)                   # Song_Ram
    add(0x8005F770, rng.choice([0x4D, 0x53, 0x4E, 0x54, 0x55, rng.randrange(0x100)]), 2)   # VsPortraitRows
    add(0x8005F772, rng.choice([0x27, 0x2A, 0x1A, 0x1B, 7, rng.randrange(0x100)]), 2)
    for side in range(2):                                            # roster slots' portrait rows (Roster_Bind writes)
        for i in (25, 26, rng.randrange(19, 32)):
            if rng.random() < 0.5:
                add(0x8005F600 + 0x40 * side + 2 * i,
                    rng.choice([0x4D, 0x53, 0x4E, 0x54, 0x55, 0x34, 0x36, rng.randrange(0x200)]), 2)
    prof = rng.random()
    if prof < 0.15:                                                  # Frida's (id 19) ending model row
        st['args'] = [1]
        add(0x8005FB44, 5, 2)
        add(0x8008B77D, 6, 1)
        add(0x8008B7B8, rng.choice([0x13, 0x33, 0x53, 0x12, 0x40]), 1)
    elif prof < 0.45:                                                # a VERSUS start with roster / 1G ids
        st['args'] = [0]
        add(0x8005FB44, rng.choice([0, 2, 2]), 2)
        for side in range(2):
            i = rng.choice([23, 24, 25, 26, 11, 13, rng.randrange(19)])
            add(0x8008B7B8 + side, i | rng.choice([0, 0x20]), 1)
            add(0x8005F600 + 0x40 * side + 2 * i, rng.choice([0x4D, 0x53, 0x4E, 0x54, 0x55, rng.randrange(0x200)]), 2)
    add(0x8005F6B0, rng.randrange(256), 1)                           # g_Roster
    add(0x8005F6B1, rng.randrange(256), 1)
    if rng.random() < 0.5:
        for k in range(4 * 17):
            add(_S_ROUTE + k, rng.choice(list(range(12)) + list(range(19, 27)) + [rng.randrange(32, 90),
                                                                                     rng.randrange(256)]), 1)
    return st


SCENE_UNITS.append(dict(name='Scene_LoadStep', entry=0x80033324, source=READABLE / 'scene_load_step.c', ret=32,
                        state=_S_state, stubs=_S_STUBS, final_extra=_S_final))
# ==== SCENE (end) =====================================================================================================

UNITS = MISC_UNITS + ACTOR_UNITS + SCENE_UNITS
