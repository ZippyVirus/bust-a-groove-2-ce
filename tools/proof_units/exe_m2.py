"""prove_exe units, group M2 (NEW CE 2026-11-27, decompilation batch 10): vanilla routines CE calls or hooks around.

    python tools/prove_exe.py --units <names> --states 1000 --modes retail,ce,final

Sources (decomp/main_executable/readable/), no BAG2CE / BAG2CE_LINKED diff in any of them (CE did not change these
bytes; the final link relocates their BSS globals and, for PadJudge_ReadBar, moves the two command tables):
  sound_core.c     Sound_OpenBankGroup 8002CDF4, Sound_CloseBanksFrom 8002CE88, Sfx_StopAll 8002CF88,
                   Sound_UpdateVoiceSlots 8002CFCC, Sfx_StopVoice 8002D2DC, Sfx_SetSlotVolume 8002D3C0,
                   Sound_SetReverb 8002D494, Sound_SetMixLevel 8002D574
  xa_control.c     Xa_Stop 800356F8, Xa_ApplyCdMixVolume 800359A0, Xa_RequestFade 80035A80
  frame_core.c     Frame_Begin 8002C7F0, Frame_EndCleanup 8002C9CC, Frame_ResetGraphics 8002CA20,
                   Exe_FrameUpdateA 8001361C
  draw_helpers.c   Font_DrawNumber 8001FC48, Tile_AddRect 8002E96C, PolyFT4_DrawScaledCentered_Exe 8002D68C
  pad_judge_core.c PadJudge_OpenWindow 80011700, PadJudge_ReadBar 80011C3C, PadJudge_FinishBar 80011F00,
                   PadJudge_ResetSides 80012084

Hardware is never run. Stubs (arguments recorded with their widths): libsnd / libspu (SsVabClose, SsUtAllKeyOff,
SsUtKeyOffV, SsUtSetVVol, SsUtSetReverbType, SsUtReverbOn, SsSetRVol; SpuGetAllKeysStatus is a model writing the 24
status bytes from the state), libcd (CdControl; CdMix records the four attenuation bytes), libgpu / libgte
(SetGeomScreen, SetGeomOffset, ClearOTagR, SetDispMask, DrawSync), and the game callees outside the unit (camera
routines, Random, Sound_RegisterBankSfx, Sound_SetReverbDepth, Xa_StopNow, PrimBuffer_Reset, the two pad matchers,
Font_DrawText: a model logging the text it is given). SetPolyFT4 / SetSemiTrans (PsyQ, memory only, same bytes in
every image) run for real.
"""
import struct
from pathlib import Path

import unicorn.mips_const as R

ROOT = Path(__file__).resolve().parents[2]
RD = ROOT / 'decomp/main_executable/readable'
SOUND, XA, FRAME = RD / 'sound_core.c', RD / 'xa_control.c', RD / 'frame_core.c'
DRAW, PAD = RD / 'draw_helpers.c', RD / 'pad_judge_core.c'

FREE = 0x80150000            # fabricated records: 0x80150000..0x8016BFFF
MODEL = 0x8016C000           # model state (compared RAM): scripts, logs
LOG = 0x8016E000             # model logs: count word, then 16-byte entries


def _rd(uc, a, n):
    return bytes(uc.mem_read(a & 0x1FFFFFFF, n))


def _wr(uc, a, b):
    uc.mem_write(a & 0x1FFFFFFF, bytes(b))


def _w(uc, a):
    return int.from_bytes(_rd(uc, a, 4), 'little')


def _put(uc, a, v):
    _wr(uc, a, struct.pack('<I', v & 0xFFFFFFFF))


def _scripted(uc, slot):
    """The next word of model `slot`'s script (63 words, cycled; the counter lives in RAM)."""
    base = MODEL + 0x100 * slot
    n = _w(uc, base)
    _put(uc, base, n + 1)
    return _w(uc, base + 4 + 4 * (n % 63))


def _script(mem, slot, values):
    base = MODEL + 0x100 * slot
    mem.append((base, 0, 4))
    for i in range(63):
        mem.append((base + 4 + 4 * i, values[i % len(values)] & 0xFFFFFFFF, 4))


def _log(uc, data):
    k = _w(uc, LOG)
    _put(uc, LOG, k + 1)
    _wr(uc, LOG + 4 + 16 * (k % 64), bytes(data[:16]).ljust(16, b'\0'))


def _r(rng, n):
    return rng.getrandbits(8 * n)


def _s16(rng):
    return rng.choice([0, 1, -1, 5, 64, 127, 0x7FFF, -0x8000, rng.randrange(-300, 300), rng.randrange(0x10000)])


def _wide(rng, v):
    """A 16-bit argument with random upper bits (the callee narrows it)."""
    return (v & 0xFFFF) | (rng.choice([0, 0, rng.getrandbits(16)]) << 16)


def _clobber(rng):
    return [rng.getrandbits(32) for _ in range(12)]


# ==== sound (sound_core.c) =============================================================================================
SFX_TABLE, SFX_COUNT, BANK_VAB, BANK_COUNT = 0x80080678, 0x8006EE98, 0x8006EEA0, 0x8006EEE0
BANK_CURRENT, SLOTS, VSTATUS = 0x80080670, 0x8006EEE8, 0x8006EEC8
MASTER, OPTION, SOUND_MODE = 0x8006EFA8, 0x80080BA0, 0x8005E6B8
STATUS_SRC = MODEL + 0x800    # the 24 status bytes SpuGetAllKeysStatus "reads from the SPU"


def m_keys_status(uc, regs):
    """SpuGetAllKeysStatus(status): the state's 24 bytes, a different set on each call."""
    k = _w(uc, STATUS_SRC)
    _put(uc, STATUS_SRC, k + 1)
    _wr(uc, regs[0], _rd(uc, STATUS_SRC + 4 + 24 * (k % 2), 24))
    return 0


SOUND_STUBS = {
    'Sound_RegisterBankSfx': (0x8002CBE0, (32, 32, 32, 32)),
    'SsVabClose': (0x8003F27C, (16,)),
    'SsUtAllKeyOff': (0x8003B09C, (16,)),
    'SpuGetAllKeysStatus': (0x80038400, (32,), m_keys_status),
    'SsUtKeyOffV': (0x8003C0C8, (16,)),
    'SsUtSetVVol': (0x8003CD2C, (32, 32, 32)),
    'SsUtSetReverbType': (0x8003CB7C, (16,)),
    'SsUtReverbOn': (0x8003CD0C, ()),
    'Sound_SetReverbDepth': (0x8002D518, (16, 16)),
    'SsSetRVol': (0x800398DC, (32, 32)),
}


def _sound_common(rng, mem):
    count = rng.choice([0, 1, 2, 3, 5, 8, 12, 16, rng.randrange(20), rng.randrange(40)])
    mem.append((BANK_COUNT, count, 4))
    for i in range(10):                                    # 10 words: the voice status bytes follow at 8006EEC8
        mem.append((BANK_VAB + 4 * i, rng.choice([i, rng.randrange(16), rng.getrandbits(32)]), 4))
    vab, ids = 0, []
    for i in range(0x6E):                                  # SFX entries in bank order (vab ascending), some noise
        if rng.random() < 0.08:
            vab += 1
        v = rng.choice([vab] * 6 + [rng.randrange(-2, 20), rng.randrange(0x10000)])
        mem.append((SFX_TABLE + 12 * i, v & 0xFFFF, 2))
        mem.append((SFX_TABLE + 12 * i + 2, _r(rng, 10), 10))
    mem.append((SFX_COUNT, rng.choice([0, 5, 40, 109, 110, rng.randrange(111), rng.getrandbits(32)]), 4))
    mem.append((BANK_CURRENT, _r(rng, 4), 4))
    for s in range(24):
        mem.append((SLOTS + 8 * s, rng.choice([0xFFFF, 0xFFFF, 0x8001, 0x0003, 0x8000 | rng.randrange(16),
                                               rng.randrange(0x10000)]), 2))
        mem.append((SLOTS + 8 * s + 2, _r(rng, 6), 6))
    mem.append((VSTATUS, _r(rng, 24), 24))
    mem.append((MASTER, rng.choice([0, 64, 127, 0x7FFF, -1 & 0xFFFF, rng.randrange(0x10000)]), 2))
    mem.append((OPTION, rng.choice([0, 64, 127, 0x7FFF, -1 & 0xFFFF, rng.randrange(0x10000)]), 2))
    mem.append((SOUND_MODE, rng.choice([0, 0, 1, 1, 2, rng.randrange(256)]), 1))
    mem.append((STATUS_SRC, 0, 4))
    for k in range(48):
        mem.append((STATUS_SRC + 4 + k, rng.choice([0, 1, 2, 3, 0, 1, rng.randrange(256)]), 1))


def _sound_state(rng, args, rets=None):
    mem = []
    _sound_common(rng, mem)
    st = dict(mem=mem, args=args(rng), clobber=_clobber(rng))
    st['rets'] = rets(rng, st) if rets else {n: [rng.choice([0, 0, 1, -1, rng.getrandbits(32)]) for _ in range(5)]
                                              for n in SOUND_STUBS}
    return st


def _group_state(rng):
    mem = []
    _sound_common(rng, mem)
    g = FREE
    n = rng.choice([0, 1, 2, 3, 5, 8, 0x40, rng.randrange(12), rng.randrange(0x2000)])
    words = 3 * n + rng.choice([0, 0, 0, 1, 2])            # a count that is not a multiple of 3 rounds down
    mem.append((g, _r(rng, 4), 4))
    mem.append((g + 4, words, 4))
    for i in range(min(3 * n + 70, 400)):
        mem.append((g + 8 + 4 * i, rng.choice([rng.randrange(0x40000), rng.getrandbits(32)]), 4))
    if n > 100:                                            # the entries a large group's index reads
        for t in range(3):
            for i in range(70):
                mem.append((g + 8 + 4 * (t * n + i), rng.getrandbits(32), 4))
    index = rng.choice([0, 1, n - 1, n, n + 1, rng.randrange(max(1, min(n, 64))), rng.randrange(66),
                        0xFFFFFFFF, 0x80000000]) & 0xFFFFFFFF
    if index >= 66 and index < 0x80000000:
        index = 65
    return dict(mem=mem, args=[g, index], clobber=_clobber(rng),
                rets={'Sound_RegisterBankSfx': [rng.choice([0, 3, -1, 0x7FFF, 0x8000, rng.getrandbits(32)])]})


def _close_args(rng):
    return [_wide(rng, rng.choice([0, 1, 2, 3, 4, 6, 8, 15, 16, -1, -2, rng.randrange(20), rng.randrange(-3, 40)]))]


def _slot_args(rng, k):
    slot = rng.choice([rng.randrange(24)] * 6 + [rng.randrange(-4, 30), rng.randrange(-200, 200)])
    return [_wide(rng, slot)] + [_wide(rng, _s16(rng)) for _ in range(k)]


def _reverb_rets(rng, st):
    t = (st['args'][0] & 0xFFFF)
    t = t - 0x10000 if t & 0x8000 else t
    return {'SsUtSetReverbType': [rng.choice([t, t, t, t & 0xFFFF, rng.randrange(-2, 10), rng.getrandbits(32)])],
            'SsSetRVol': [rng.getrandbits(32)], 'Sound_SetReverbDepth': [rng.getrandbits(32)]}


def _reverb_args(rng):
    return [_wide(rng, rng.choice([0, 1, 2, 3, 4, 5, 6, 7, 8, 9, -1, rng.randrange(0x10000)])),
            _wide(rng, _s16(rng)), _wide(rng, _s16(rng))]


SOUND_UNITS = [
    dict(name='Sound_OpenBankGroup', entry=0x8002CDF4, source=SOUND, ret=32, state=_group_state, stubs=SOUND_STUBS),
    dict(name='Sound_CloseBanksFrom', entry=0x8002CE88, source=SOUND, ret=0, stubs=SOUND_STUBS,
         state=lambda rng: _sound_state(rng, _close_args)),
    dict(name='Sfx_StopAll', entry=0x8002CF88, source=SOUND, ret=0, stubs=SOUND_STUBS,
         state=lambda rng: _sound_state(rng, lambda r: [])),
    dict(name='Sound_UpdateVoiceSlots', entry=0x8002CFCC, source=SOUND, ret=0, stubs=SOUND_STUBS,
         state=lambda rng: _sound_state(rng, lambda r: [])),
    dict(name='Sfx_StopVoice', entry=0x8002D2DC, source=SOUND, ret=32, stubs=SOUND_STUBS,
         state=lambda rng: _sound_state(rng, lambda r: _slot_args(r, 0))),
    dict(name='Sfx_SetSlotVolume', entry=0x8002D3C0, source=SOUND, ret=32, stubs=SOUND_STUBS,
         state=lambda rng: _sound_state(rng, lambda r: _slot_args(r, 2))),
    dict(name='Sound_SetReverb', entry=0x8002D494, source=SOUND, ret=32, stubs=SOUND_STUBS,
         state=lambda rng: _sound_state(rng, _reverb_args, _reverb_rets)),
    dict(name='Sound_SetMixLevel', entry=0x8002D574, source=SOUND, ret=32, stubs=SOUND_STUBS,
         state=lambda rng: _sound_state(rng, lambda r: [_wide(r, _s16(r)), _wide(r, _s16(r))])),
]

# ==== XA (xa_control.c) ================================================================================================
XA_STUBS = {
    'Xa_StopNow': (0x800358C8, ()),
    'CdControl': (0x80043F5C, (32, 32, 32)),
    'CdMix': (0x8004431C, (('mem', 4),)),
}


def _xa_state(rng, args):
    mem = []
    mem.append((0x8008A328, _r(rng, 0x38), 0x38))          # the XA block 8008A328..8008A35F
    mem.append((0x8008A350, rng.choice([0xFFFF, 0, 5, rng.randrange(0x10000)]), 2))
    mem.append((0x8008A348, rng.choice([0, 1, 2, 3, rng.randrange(0x10000)]), 2))
    mem.append((SOUND_MODE, rng.choice([0, 0, 1, 1, 2, 0x80, rng.randrange(256)]), 1))
    return dict(mem=mem, args=args(rng), clobber=_clobber(rng),
                rets={n: [rng.getrandbits(32)] for n in XA_STUBS})


def _volume(rng):
    return rng.choice([0, 1, 2, 30, 0x3C, 0x43, 0x50, 127, 128, 170, 255, 256, 0x1FF, rng.randrange(256),
                       rng.getrandbits(32)])   # CE callers: fades 30 / 0x3C / 0x43 / 0x50


XA_UNITS = [
    dict(name='Xa_Stop', entry=0x800356F8, source=XA, ret=32, stubs=XA_STUBS,
         state=lambda rng: _xa_state(rng, lambda r: [])),
    dict(name='Xa_ApplyCdMixVolume', entry=0x800359A0, source=XA, ret=32, stubs=XA_STUBS,
         state=lambda rng: _xa_state(rng, lambda r: [_volume(r)])),
    dict(name='Xa_RequestFade', entry=0x80035A80, source=XA, ret=0, stubs=XA_STUBS,
         state=lambda rng: _xa_state(rng, lambda r: [_volume(r)])),
]

# ==== frame (frame_core.c) =============================================================================================
FRAME_STUBS = {
    'SetGeomScreen': (0x8004609C, (32,)),
    'SetGeomOffset': (0x8004607C, (32, 32)),
    'ClearOTagR': (0x80048474, (32, 32)),
    'SetDispMask': (0x80047EF0, (32,)),
    'DrawSync': (0x80047F88, (32,)),
    'PrimBuffer_Reset': (0x8002D650, ()),
}
OT_A, OT_B = 0x80062E48, 0x80068E48


def _frame_common(rng, mem):
    mem.append((0x8006EE84, rng.choice([0x180, 0x100, 1, 0, -1 & 0xFFFFFFFF, rng.getrandbits(32)]), 4))
    mem.append((0x8005E7C8, rng.choice([0, 1, 0, 1, 2, 3]), 4))
    mem.append((0x8006EE68, rng.choice([OT_A, OT_B, rng.getrandbits(32)]), 4))
    mem.append((0x8006EE6C, rng.choice([OT_B, OT_A, rng.getrandbits(32)]), 4))
    for a in (0x8006EE48, 0x8005E7D0, 0x8005E698):          # top tables (32 bytes), draw heads (2 x 2 words)
        mem.append((a, _r(rng, 32), 32))
    mem.append((0x8006EE70, rng.choice([0, 1, 2, 3, 4, 5, 0xFFFFFFFF, 0xFFFFFFFE, rng.getrandbits(32)]), 4))
    for a in (0x8006EE74, 0x8006EE78, 0x8006EE80, 0x8006EE88, 0x8006EE8C, 0x8006EE90):
        mem.append((a, rng.choice([0, 0xFFFFFFFF, rng.randrange(8), rng.getrandbits(32)]), 4))
    mem.append((0x8006EE7C, _r(rng, 1), 1))
    mem.append((0x8005E6BC, rng.choice([1, 2, 3, 0, rng.getrandbits(32)]), 4))
    mem.append((0x8005E7B4, rng.choice([11, 15, 19, 23, 25, 0, 1, 2, 12, 24, rng.randrange(40), rng.getrandbits(32)]), 4))
    mem.append((0x8005E7C4, rng.choice([0, 0, 1, rng.randrange(256)]), 1))


def _frame_state(rng):
    mem = []
    _frame_common(rng, mem)
    return dict(mem=mem, args=[], clobber=_clobber(rng), rets={n: [rng.getrandbits(32)] for n in FRAME_STUBS})


# Exe_FrameUpdateA ----------------------------------------------------------------------------------------------------
CAM_STUBS = dict(FRAME_STUBS, **{
    'FUN_8002F1A8': (0x8002F1A8, ()),
    'Camera_IntroStart': (0x80016BA8, ()),
    'Random': (0x80018068, ()),
    'FUN_800180E4': (0x800180E4, (32,)),
    'FUN_800183E8': (0x800183E8, ()),
    'FUN_80016E0C': (0x80016E0C, (32,)),
    'Camera_StartResultShot': (0x8001525C, (32, 32)),
    'Camera_FeverShots': (0x800156E8, (32, 32)),
    'FUN_80015BC0': (0x80015BC0, (32, 32)),
    'Camera_PlayPath': (0x8001467C, (32, 32, 32)),
    'FUN_80014628': (0x80014628, ()),
    'FUN_80014A6C': (0x80014A6C, (32, 32)),
    'FUN_80014F54': (0x80014F54, (32, 32, 32)),
    'FUN_800185AC': (0x800185AC, ()),
    'Camera_ApplyShake': (0x8001510C, ()),
    'Camera_BuildView': (0x80017A50, ()),
})
STAGE_OBJ, CURSOR = FREE, FREE + 0x100
SOLO_STAGES = 0x8004F2EC


def _cam_state(rng):
    mem = []
    add = lambda a, v, n: mem.append((a, v & ((1 << 8 * n) - 1), n))
    beat = rng.choice([0, 3, 10, 50, 100, 200, rng.randrange(-5, 400)])
    total = rng.choice([beat + 1, beat + 3, beat + 4, beat + 6, beat + 9, beat + 10, beat + 20, beat - 2,
                        rng.randrange(-5, 400)])
    add(0x8005E4CC, rng.choice([0, 0, 1, 1, 2, 2, 3, rng.getrandbits(32)]), 4)
    add(0x8005FBCC, rng.choice([beat - 1, beat, beat + 1, 8, rng.randrange(-5, 400)]), 2)    # intro beats
    add(0x8005FBDA, rng.choice([beat - 1, beat, beat + 1, rng.randrange(-5, 400)]), 2)      # beat ahead
    add(0x8005E520, rng.choice([0, 0, 1, 2, 3, 4, 5, rng.getrandbits(32)]), 4)
    for a in (0x8005E338, 0x8005E348, 0x8005E4A8, 0x8005E4F0, 0x8005E538, 0x8005E550):
        add(a, _r(rng, 16), 16)
    add(0x8005E6A4, rng.choice([0, 1, 2, 3, 4, 5, 6, 0, 0, 1, 2, rng.randrange(0x10000)]), 2)
    turn = rng.choice([0, 1, 2, 3, 0, 3, rng.randrange(256)])
    add(0x8005FB4A, turn, 1)
    add(0x8005E525, rng.choice([0, 0, 0, 1, 2, 3, rng.randrange(256)]), 1)
    add(0x8005E44E, _r(rng, 1), 1)
    add(0x8005FC44, rng.choice([0, 0, 1, rng.randrange(256)]), 1)
    add(0x8005FC76, rng.choice([0, 0, 1, rng.randrange(256)]), 1)
    kind = rng.choice([0, 1, 2, 3, 5, 11, 11, 5, 7, rng.randrange(40)])
    add(0x8008A2C8, STAGE_OBJ, 4)
    add(STAGE_OBJ, kind, 1)
    add(0x801EA08C, rng.choice([0, 0, 1, -1, rng.randrange(256)]), 1)
    add(0x8005E424, rng.choice([0, 0, 0, 1, beat, rng.randrange(0x10000)]), 2)
    add(0x8005E41C, rng.choice([turn, turn, 0, 1, 2, 3, rng.getrandbits(32)]), 4)
    add(0x8005FC02, rng.choice([0, 0, 1]), 1)
    add(0x8005FB40, rng.choice([0, 1, 1, rng.randrange(256)]), 1)
    left = rng.choice([5, 5, 4, 3, 0, 1, 8, rng.randrange(-3, 20), rng.randrange(0x10000)])
    add(0x8005FB48, left, 2)
    add(0x8005FC0D, rng.choice([0, 0, 1, 2, 3, rng.randrange(256)]), 1)
    add(0x8005FCA2, total, 2)
    add(0x8005F7C0, beat, 2)
    add(0x8005FBAC, CURSOR, 4)
    c0 = rng.choice([5 - left, 2, 0, 0x8000 | rng.randrange(0x8000), rng.randrange(0x10000)])
    add(CURSOR, (c0 & 0xFF) | (rng.choice([0, 0, rng.randrange(0x80)]) << 8), 2)
    add(CURSOR + 2, rng.choice([0x100, 0x200, 0x105, 0x203, 0x300, 0x8100, 0x8200, 0, rng.randrange(0x10000)]), 2)
    variant = rng.choice([0, 1, 2, rng.randrange(256)])
    add(0x8005E426, variant, 1)
    add(SOLO_STAGES + variant + 3 * kind, rng.choice([0, 1, 1, rng.randrange(256)]), 1)
    add(0x8005E458, _r(rng, 2), 2)
    add(0x8005E45A, rng.choice([0, 0, 1, beat, rng.randrange(0x10000)]), 2)
    add(0x8005FBCA, rng.choice([0, 0, 0, 1]), 1)
    add(0x8005FC81, rng.choice([0, 0, 0, 1]), 1)
    add(0x8005FB64, rng.choice([0, 1, 1]), 1)
    add(0x8005E3E8, rng.choice([0, 0, 1, -1]), 1)
    add(0x8005E420, rng.choice([left, left + 1, left - 1, 0, 0xFFFFFFFF, rng.getrandbits(32)]), 4)
    add(0x8005E419, rng.choice([0, 0, 1]), 1)
    add(0x8005E418, _r(rng, 1), 1)
    add(0x8005FBB0, rng.choice([0, 1, 1, 2, rng.randrange(256)]), 1)
    add(0x8005E4BC, _r(rng, 4), 4)
    add(0x8005E4C8, rng.choice([0, 1, 5, -1, rng.getrandbits(32)]), 4)
    add(0x8006EE84, rng.choice([0x180, 1, 0, -1, rng.getrandbits(32)]), 4)
    if rng.random() < 0.2:      # an attack shot to start (80013778..8001383C), stage 11 often
        for a, v, n in ((0x8005E6A4, 0, 2), (0x8005FB4A, rng.choice([0, 3]), 1), (0x8005E525, 0, 1),
                        (STAGE_OBJ, rng.choice([11, 11, 5, 0]), 1), (0x801EA08C, rng.choice([0, 1]), 1),
                        (0x8005FC44, rng.choice([0, 1]), 1), (0x8005FC76, rng.choice([0, 1]), 1)):
            add(a, v, n)
    elif rng.random() < 0.4:    # a solo-turn start: from the chart cursor (80013A0C) or before a both-sides turn (80013954)
        kind = rng.choice([0, 1, 2, 3])
        both = rng.random() < 0.4
        left = 5 if both else rng.choice([0, 1, 2, 3, 4])
        for a, v, n in ((0x8005E6A4, rng.choice([0, 1, 2]), 2), (STAGE_OBJ, kind, 1), (0x8005E424, 0, 2),
                        (0x8005FB40, 1, 1), (0x8005E525, 0, 1), (0x8005FC44, 0, 1), (0x8005FC76, 0, 1),
                        (0x8005FC0D, rng.choice([1, 2, 1, 2, 0, 3]) if both else 0, 1),
                        (0x8005FB4A, rng.choice([3, 3, 3, 0]) if both else turn, 1),
                        (0x8005FCA2, beat + rng.choice([6, 10]), 2),
                        (CURSOR + 2, rng.choice([0x100, 0x200, 0x105, 0x2FF]), 2),
                        (0x8005FB48, left + (rng.choice([0, 0, -1]) if both else 0), 2),
                        (CURSOR, 5 - left + rng.choice([0, 0, 1]), 2),
                        (SOLO_STAGES + variant + 3 * kind, rng.choice([1, 1, 0]), 1)):
            add(a, v, n)
    return dict(mem=mem, args=[], clobber=_clobber(rng),
                rets={'Random': [rng.getrandbits(32) for _ in range(3)]})


FRAME_UNITS = [
    dict(name='Frame_Begin', entry=0x8002C7F0, source=FRAME, ret=0, stubs=FRAME_STUBS, state=_frame_state),
    dict(name='Frame_EndCleanup', entry=0x8002C9CC, source=FRAME, ret=32, stubs=FRAME_STUBS, state=_frame_state),
    dict(name='Frame_ResetGraphics', entry=0x8002CA20, source=FRAME, ret=32, stubs=FRAME_STUBS, state=_frame_state),
    dict(name='Exe_FrameUpdateA', entry=0x8001361C, source=FRAME, ret=0, stubs=CAM_STUBS, state=_cam_state),
]

# ==== drawing (draw_helpers.c) =========================================================================================
PRIM_NEXT, PRIMS, OT = 0x80052E10, FREE + 0x1000, FREE + 0x3000


def m_draw_text(uc, regs):
    """Font_DrawText(r, g, b, x, y, palette, semi, font, text): logs the text (up to its NUL, 12 bytes at most) and
    returns the next scripted width."""
    sp = uc.reg_read(R.UC_MIPS_REG_SP)
    p = _w(uc, sp + 0x20)
    data = _rd(uc, p, 12)
    _log(uc, data[:data.index(0) + 1] if 0 in data else data)
    return _scripted(uc, 0)


DRAW_STUBS = {'Font_DrawText': (0x8001F970, (32,) * 9, m_draw_text)}   # full words: the narrowing is the routine's


def _draw_common(rng, mem):
    mem.append((PRIM_NEXT, PRIMS + 4 * rng.randrange(16), 4))
    mem.append((PRIMS, _r(rng, 0x100), 0x100))
    mem.append((OT, _r(rng, 64), 64))
    mem.append((LOG, 0, 4))
    _script(mem, 0, [rng.choice([0, 8, 40, -1, 0x12345, rng.getrandbits(32)]) for _ in range(3)])


def _number_state(rng):
    mem = []
    _draw_common(rng, mem)
    value = rng.choice([0, 1, 5, 9, 10, 11, 99, 100, 12345, 999999999, 1000000000, 0x7FFFFFFF, -1, -9, -10, -100,
                        -0x7FFFFFFF, -0x80000000, rng.randrange(-100000, 100000), rng.getrandbits(32)])
    args = [_r(rng, 4), _r(rng, 4), _r(rng, 4), _r(rng, 4), _r(rng, 4), _r(rng, 4), _r(rng, 4), _r(rng, 4),
            value & 0xFFFFFFFF]
    return dict(mem=mem, args=args, clobber=_clobber(rng))


def _ft4_state(rng):
    mem = []
    _draw_common(rng, mem)
    scale = rng.choice([0x1000, 0x800, 0x1800, 0x2000, 0x10, 0, -0x1000, rng.randrange(0x4000), rng.getrandbits(32)])
    semi = rng.choice([0, 0, 1, 2, 3, 4, rng.getrandbits(32)])
    args = [_r(rng, 4), _r(rng, 4), _r(rng, 4), _wide(rng, _s16(rng)), _wide(rng, _s16(rng)), _r(rng, 4), _r(rng, 4),
            _r(rng, 4), _wide(rng, rng.choice([8, 16, 31, 32, 64, 255, 256, rng.randrange(-40, 300)])),
            _wide(rng, rng.choice([8, 16, 31, 32, 64, 255, 256, rng.randrange(-40, 300)])), _r(rng, 4),
            scale & 0xFFFFFFFF, semi, OT + 4 * rng.randrange(16)]
    return dict(mem=mem, args=args, clobber=_clobber(rng))


def _tile_state(rng):
    mem = []
    _draw_common(rng, mem)
    rect, col = FREE + 0x800, FREE + 0x810
    mem.append((rect, _r(rng, 8), 8))
    mem.append((col, _r(rng, 3) | rng.choice([0xFF, 0xFF, 0, 1, 2, 3, rng.randrange(256)]) << 24, 4))
    return dict(mem=mem, args=[rect, col, OT + 4 * rng.randrange(16)], clobber=_clobber(rng))


DRAW_UNITS = [
    dict(name='Font_DrawNumber', entry=0x8001FC48, source=DRAW, ret=32, stubs=DRAW_STUBS, state=_number_state),
    dict(name='Tile_AddRect', entry=0x8002E96C, source=DRAW, ret=0, state=_tile_state),
    dict(name='PolyFT4_DrawScaledCentered_Exe', entry=0x8002D68C, source=DRAW, ret=0, state=_ft4_state),
]

# ==== pad judgement (pad_judge_core.c) =================================================================================
JUDGE, CLOCK, STEP, HIST_INDEX, HIST = 0x8005E2E8, 0x8008A354, 0x8006EE8C, 0x800606F8, 0x8005FDB8
ACTORS, MODE, BAR_START, JUDGE_OFFSET, PERFECT = 0x80060E30, 0x8005FBBC, 0x8005FC0E, 0x8005F7CA, 0x8005FB4B
PAD_STUBS = {
    'PadJudge_CountCommandSteps': (0x80011758, (32,) * 8),
    'PadJudge_RecognizeCommand': (0x80011A04, (32,) * 5),
}
ACTOR_REC = FREE + 0x2000
BUTTONS = [0x1000, 0x2000, 0x4000, 0x8000, 0x10, 0x20, 0x40, 0x80, 0x01, 0x02, 0x04, 0x08]


def _pad_common(rng, mem, chars=range(18)):
    add = lambda a, v, n: mem.append((a, v & ((1 << 8 * n) - 1), n))
    clock = rng.choice([1000, 5000, 60, rng.randrange(200, 100000)])
    add(CLOCK, clock, 4)
    add(STEP, rng.choice([0, 1, 1, 2, 2, 3, 4, 8, rng.randrange(20), -1]), 4)
    add(HIST_INDEX, rng.choice([0, 1, 2, 147, 146, rng.randrange(148), rng.randrange(148), 150]), 4)
    dens = rng.choice([0.05, 0.2, 0.5])
    hist = bytearray()
    for i in range(2 * 148):
        hist += _r(rng, 2).to_bytes(2, 'little')
        b = 0
        if rng.random() < dens:
            for _ in range(rng.choice([1, 1, 2])):
                b |= rng.choice(BUTTONS)
            if rng.random() < 0.1:
                b = rng.getrandbits(16)
        hist += b.to_bytes(2, 'little') + _r(rng, 4).to_bytes(4, 'little')
    mem.append((HIST, int.from_bytes(hist, 'little'), len(hist)))
    for side in range(2):
        j = JUDGE + 0x24 * side
        add(j, clock - rng.choice([0, 1, 5, 20, 60, -1, -3, rng.randrange(-20, 200)]), 4)
        add(j + 4, _r(rng, 4), 4)
        add(j + 8, rng.choice([-1, -1, 0, 30, rng.randrange(0x10000)]), 2)
        add(j + 0xA, _r(rng, 10), 10)
        add(j + 0x14, rng.choice([-1, 0, 5, rng.randrange(0x10000)]), 2)
        add(j + 0x16, _r(rng, 14), 14)
        a = ACTOR_REC + 0x10 * side
        add(ACTORS + 8 * side, a, 4)
        add(ACTORS + 8 * side + 4, _r(rng, 4), 4)
        add(a, _r(rng, 16), 16)
        add(a + 4, rng.choice(list(chars)), 1)
        add(a + 5, rng.choice([side, side, 0, 1]), 1)
        add(MODE + side, rng.choice([0, 1, 2, 0, 1, 2, 3]), 1)
    add(BAR_START, clock - rng.choice([0, 3, 10, 30, 60, 100, -2, rng.randrange(-10, 300)]), 2)
    add(JUDGE_OFFSET, rng.choice([24, 30, 32, 45, rng.randrange(0x10000)]), 2)
    add(PERFECT, rng.choice([2, 3, 4, 6, 0, -1, rng.randrange(256)]), 1)


def _command(rng):
    return rng.choice([0, 1, 5, 20, 42, 43, 49, 50, 60, 80, 81, 0x6E, 0xAA, rng.randrange(100), -1, rng.getrandbits(32)])


def _pad_state(rng, args):
    mem = []
    _pad_common(rng, mem)
    return dict(mem=mem, args=args(rng), clobber=_clobber(rng),
                rets={'PadJudge_CountCommandSteps': [rng.choice([0, 1, 2, 3, -1, 0x1FF, rng.getrandbits(32)])
                                                     for _ in range(4)],
                      'PadJudge_RecognizeCommand': [rng.choice([0, 0x6E, 0xAA, 5, 60, 0x1FFFF, rng.getrandbits(32)])
                                                    for _ in range(2)]})


def _pad_final(rng, st):
    """CE character rows (ids 18..26) of the moved command tables (the actors are in FREE, which the relink does not
    move). Both tables have 27 rows on the disc: the short table's rows 27..31 would be the long table's first rows,
    the long table's rows 27.. other data (no character id >= 27 reaches the matcher: roster slots 25 / 26 hold
    the other ports)."""
    if rng.random() < 0.5:
        mem = list(st['mem'])
        for side in range(2):
            if rng.random() < 0.7:
                mem.append((ACTOR_REC + 0x10 * side + 4, rng.randrange(18, 27), 1))
        st = dict(st, mem=mem)
    return st


PAD_UNITS = [
    dict(name='PadJudge_OpenWindow', entry=0x80011700, source=PAD, ret=0, stubs=PAD_STUBS,
         state=lambda rng: _pad_state(rng, lambda r: [r.choice([0, 5, 4, 1, -1, r.getrandbits(32)])])),
    dict(name='PadJudge_ReadBar', entry=0x80011C3C, source=PAD, ret=0, stubs=PAD_STUBS, final_extra=_pad_final,
         state=lambda rng: _pad_state(rng, lambda r: [r.choice([0, 1]), _command(r),
                                                      r.choice([0, 1000, 5000, r.getrandbits(32)])])),
    dict(name='PadJudge_FinishBar', entry=0x80011F00, source=PAD, ret=0, stubs=PAD_STUBS,
         state=lambda rng: _pad_state(rng, lambda r: [r.choice([0, 1]), _command(r)])),
    dict(name='PadJudge_ResetSides', entry=0x80012084, source=PAD, ret=0, stubs=PAD_STUBS,
         state=lambda rng: _pad_state(rng, lambda r: [])),
]

UNITS = SOUND_UNITS + XA_UNITS + FRAME_UNITS + DRAW_UNITS + PAD_UNITS
