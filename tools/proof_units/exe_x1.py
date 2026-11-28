"""prove_exe units, group X1 (audio, XA, memory card, pads, campaign start), NEW CE 2026-11-27.

Sources (decomp/main_executable/readable/): xa_track_map.c (Xa_Init, Xa_Play, Xa_SeekFile, Xa_Update),
xa_volume_native.c (Xa_ApplyTrackVolume), pad_read.c (Pad_Read, Pad_RecordSample, Pad_ReadPressedCheckConnected),
memcard_save.c (MemCard_Save, MemCard_Load), memcard_menu.c (the two memory card state machines 8002414C / 80024EA0),
campaign_new_run.c (Campaign_InitNewRun, CampaignMap_Load), effect_dancer_point.c, libapi_pad_patch.c (_patch_pad /
Song_Pick, _remove_ChgclrPAD), gte_dot.c (Gte_Dot 80035C48, on tools/gte_model.py: see the GTE section below).
Song_StageClear (8004BF60, disc only) is FINAL_ONLY: `python tools/proof_units/exe_x1.py --final-only`.

Hardware is never run: the CD (CdInit, CdSearchFile, CdControl, CdControlB), the SPU / CD mixer (Xa_ApplyCdMixVolume),
the memory card (LIBAPI open / lseek / read / write / close and the card event helpers), the BIOS (rand, the B0 table
call, critical sections, FlushCache) and the GTE library call ApplyMatrixSV are stubs. Models that need memory keep their state
in RAM (MODEL_RAM, compared like every other byte): CdControlB logs each command with its parameter bytes, the card
file models keep a 1 KB card image with a seek position, CdSearchFile writes the scripted CdlLOC.
"""
import struct
from pathlib import Path

import unicorn.mips_const as R

ROOT = Path(__file__).resolve().parents[2]
RD = ROOT / 'decomp/main_executable/readable'
XA, VOL, PAD, MC = RD / 'xa_track_map.c', RD / 'xa_volume_native.c', RD / 'pad_read.c', RD / 'memcard_save.c'
CAMP, EFX, LIBP = RD / 'campaign_new_run.c', RD / 'effect_dancer_point.c', RD / 'libapi_pad_patch.c'
MENU = RD / 'memcard_menu.c'

# Model state (free RAM, below the runner's stub slots at 80171000)
MODEL_RAM = 0x8016C000
SCRIPT = MODEL_RAM            # per model: counter word, then 63 scripted words (MODEL_RAM + 0x100 * slot)
LOG = 0x8016E000              # CdControlB log: count word, then 8-byte entries {com, param bytes}
CARD = 0x8016F000             # memory card file image (1 KB), CARD_POS: the file position
CARD_POS = 0x8016EFF0
W = lambda uc, a: int.from_bytes(uc.mem_read(a & 0x1FFFFFFF, 4), 'little')
PUT = lambda uc, a, v: uc.mem_write(a & 0x1FFFFFFF, struct.pack('<I', v & 0xFFFFFFFF))


def scripted(uc, slot):
    """The next word of model `slot`'s script (63 words, cycled); the counter lives in RAM."""
    base = SCRIPT + 0x100 * slot
    n = W(uc, base)
    PUT(uc, base, n + 1)
    return W(uc, base + 4 + 4 * (n % 63))


def script(mem, slot, values):
    base = SCRIPT + 0x100 * slot
    mem.append((base, 0, 4))
    for i in range(63):
        mem.append((base + 4 + 4 * i, values[i % len(values)] & 0xFFFFFFFF, 4))


def m_cdcontrolb(uc, regs):
    """CdControlB(com, param, result): log com and its parameter bytes (Setfilter 2, Setmode 1, ReadS / SeekL 4)."""
    com, p = regs[0] & 0xFF, regs[1]
    n = {0x0D: 2, 0x0E: 1, 0x1B: 4, 0x15: 4}.get(com, 0)
    k = W(uc, LOG)
    PUT(uc, LOG, k + 1)
    data = bytes([com]) + (bytes(uc.mem_read(p & 0x1FFFFFFF, n)) if n else b'')
    uc.mem_write((LOG + 4 + 8 * (k % 200)) & 0x1FFFFFFF, data.ljust(8, b'\0'))
    return scripted(uc, 0)


def m_cdsearchfile(uc, regs):
    """CdSearchFile(fp, name): the script word's low 2 bits pick 0 / -1 / found; found writes the CdlLOC."""
    v = scripted(uc, 1)
    if (v & 3) == 1:
        return 0
    if (v & 3) == 2:
        return 0xFFFFFFFF
    uc.mem_write(regs[0] & 0x1FFFFFFF, struct.pack('<I', v))
    return regs[0]


def m_open(uc, regs):
    PUT(uc, CARD_POS, 0)
    return scripted(uc, 2)


def m_lseek(uc, regs):
    v = scripted(uc, 3)
    if v != 0xFFFFFFFF:
        PUT(uc, CARD_POS, regs[1])
    return v


def m_read(uc, regs):
    """read(fd, buf, n): the card image from the position; script: n read (low half), bit 16 flips the byte at the
    offset in bits 20..29 (a bad read-back)."""
    v = scripted(uc, 4)
    pos, n = W(uc, CARD_POS) & 0x3FF, min(regs[2], 0x400)
    data = bytearray(uc.mem_read((CARD + pos) & 0x1FFFFFFF, n))
    if v & 0x10000 and n:
        data[(v >> 20) % n] ^= 0x5A
    uc.mem_write(regs[1] & 0x1FFFFFFF, bytes(data))
    PUT(uc, CARD_POS, pos + n)
    r = v & 0xFFFF
    return 0xFFFFFFFF if r == 0xFFFF else r


def m_write(uc, regs):
    v = scripted(uc, 5)
    pos, n = W(uc, CARD_POS) & 0x3FF, min(regs[2], 0x400)
    uc.mem_write((CARD + pos) & 0x1FFFFFFF, bytes(uc.mem_read(regs[1] & 0x1FFFFFFF, n)))
    PUT(uc, CARD_POS, pos + n)
    return 0xFFFFFFFF if v == 0xFFFF else v


def m_copy(uc, regs):
    """Memcpy_Fast(dst, src, n) -> dst + n"""
    n = regs[2] & 0xFFFF
    uc.mem_write(regs[0] & 0x1FFFFFFF, bytes(uc.mem_read(regs[1] & 0x1FFFFFFF, n)))
    return regs[0] + n


def m_apply_matrix_sv(uc, regs):
    """ApplyMatrixSV(m, v, r): a GTE stand-in, r (3 halfwords) = a function of the matrix and the vector."""
    m = uc.mem_read(regs[0] & 0x1FFFFFFF, 0x12)
    v = uc.mem_read(regs[1] & 0x1FFFFFFF, 6)
    out = bytes((m[i] ^ v[i] ^ m[i + 6] ^ m[i + 12]) & 0xFF for i in range(6))
    uc.mem_write(regs[2] & 0x1FFFFFFF, out)
    return 0


B0_TABLE = 0x80150000


def m_b0(uc, regs):
    """The BIOS B0 vector: B(57h) GetB0Table returns the table (another function number is a difference)."""
    return B0_TABLE if uc.reg_read(R.UC_MIPS_REG_T1) == 0x57 else 0xDEAD0000 | uc.reg_read(R.UC_MIPS_REG_T1)


def rnd(rng, n):
    return rng.randrange(1 << (8 * n))


def fill(mem, a, n, rng):
    mem.append((a, rnd(rng, n), n))


# ---- XA --------------------------------------------------------------------------------------------------------
XA_POS_RETAIL, XA_POS_CE = 0x8008A338, 0x80038988
XA_TRACK, XA_LOOP, XA_CLOCK = 0x8008A350, 0x8008A348, 0x8008A354
STAGE_HANDLER, BASE_CHAR0 = 0x80052F44, 0x80052684
CD = {'CdControl': (0x80043F5C, (32, 32, 32)),
      'CdControlB': (0x800441CC, (32, 32, 32), m_cdcontrolb)}


def cd_script(rng, mem):
    # never all zero: the ReadS / SeekL loops retry until the drive takes the command
    script(mem, 0, [rng.choice([1, 1, 0, rng.randrange(1, 1 << 32)]) for _ in range(rng.choice([1, 3, 7]))] + [1])
    mem.append((LOG, 0, 4))


def xa_common(rng, mem):
    fill(mem, XA_POS_RETAIL, 16, rng)
    fill(mem, XA_POS_CE, 112, rng)
    mem.append((XA_TRACK, rng.choice([0xFFFF, 0xFFFF, 0xFFFF, 0, 5, rng.randrange(0x10000)]), 2))
    fill(mem, 0x8008A34C, 4, rng)
    fill(mem, XA_CLOCK, 8, rng)
    fill(mem, 0x8008A35C, 2, rng)
    mem.append((XA_LOOP, rng.randrange(0x10000), 2))
    mem.append((STAGE_HANDLER, rng.choice([0x801DB6B8, 0x801DB214, 0x801DB214, rng.randrange(1 << 32)]), 4))
    mem.append((BASE_CHAR0, rng.choice([0, 0, 3, 19, rng.randrange(256)]), 1))
    mem.append((0x8004F687, rng.randrange(256), 1))          # prelink TWEAKS soundtrack bits (save byte)
    cd_script(rng, mem)


def xa_track(rng):
    return rng.choice([0, 0x10, 0x1C, 7, 4, 5, 2, 0x1D, rng.randrange(32), rng.randrange(32), rng.randrange(224),
                       31, 32, 223, 224, 255, 0x100 | rng.randrange(224), 0x116, rng.randrange(-3, 300), -1, -9]) & 0xFFFFFFFF


def without_retail_xa_tables(mem):
    """The retail track tables 80056B78..80056BE7 (names, lengths, levels) hold the final link's XA map stubs and name
    buffer on the disc (code): the retail-layout state must not write them there."""
    return [m for m in mem if not 0x80056B78 <= m[0] < 0x80056BE8]


def xa_final(rng, st):
    """CE-only state at its final addresses: the track map, the base character byte the chain reads (literal), the
    Fever code word, the SOUNDTRACK picks are a stub."""
    st = dict(st, mem=without_retail_xa_tables(st['mem']))
    mem = st['mem']
    fill(mem, 0x8004BBC8, 224, rng)
    mem.append((BASE_CHAR0, rng.choice([0, 0, 3, 19, rng.randrange(256)]), 1))
    mem.append((0x80013E18, rng.choice([0x0C005E94, rng.randrange(1 << 32)]), 4))
    fill(mem, 0x8004F274, 4, rng)
    return st


def xa_play_state(rng):
    mem = []
    xa_common(rng, mem)
    return dict(mem=mem, args=[xa_track(rng), rng.choice([0, 1, 3, rng.randrange(1 << 32)])],
                rets={'Song_Pick': [rng.choice([0, 2, 18, 214, 0x1C, 0xFF, rng.randrange(300)])
                                    for _ in range(3)]})


def xa_seek_state(rng):
    mem = []
    xa_common(rng, mem)
    return dict(mem=mem, args=[xa_track(rng)])


def xa_init_state(rng):
    mem = []
    xa_common(rng, mem)
    fill(mem, 0x8008A332, 1, rng)
    found = lambda: (rng.randrange(1 << 30) << 2)              # low bits 0: found, the word is the CdlLOC
    script(mem, 1, [rng.choice([found(), found(), found() | 1, found() | 2]) for _ in range(40)] + [found()])
    return dict(mem=mem, args=[], rets={'CdInit': rng.choice([[1], [0, 1], [0, 0, 0, 7]])})


def xa_update_state(rng):
    mem = []
    xa_common(rng, mem)
    mem.append((XA_TRACK, rng.choice([0xFFFF, rng.randrange(32), rng.randrange(224), rng.randrange(32)]), 2))
    mem.append((XA_CLOCK, rng.choice([0, 59, 60, 61, 3600, rng.randrange(-100000, 100000), rng.randrange(20000)])
                & 0xFFFFFFFF, 4))
    for base, n in ((0x80056B88, 32), (0x80048CB0, 224)):
        for i in range(n):
            mem.append((base + 2 * i, rng.choice([0, 1, 60, 61, rng.randrange(400), 0xFFFF]), 2))
    left = rng.choice([0, 0, 1, 2, 30, 255, rng.randrange(256)])
    mem.append((0x8008A331, left, 1))
    mem.append((0x8008A330, rng.randrange(1, 256) if left else rng.randrange(256), 1))   # no divide by zero
    return dict(mem=mem, args=[rng.choice([0, 1, 1, 2, rng.randrange(1 << 32)])],
                rets={'Song_Pick': [rng.choice([0, 2, 18, 214, 0x1C, 0xFF, rng.randrange(300)])]})


def vol_state(rng):
    mem = []
    xa_common(rng, mem)
    fill(mem, 0x80056BC8, 32, rng)
    fill(mem, 0x80048E70, 224, rng)
    fill(mem, 0x8008A332, 1, rng)
    return dict(mem=mem, args=[rng.choice([0, 0x10, 0x110, 0x1D, 0xEF, rng.randrange(256), rng.randrange(1 << 32)])])


def vol_final(rng, st):
    st = dict(st, mem=without_retail_xa_tables(st['mem']))
    st['mem'].append((BASE_CHAR0, rng.choice([0, 0, 3, 19, rng.randrange(256)]), 1))
    return st


MIX = ('Xa_ApplyCdMixVolume', (0x800359A0, (32,)))
XA_UNITS = [
    dict(name='Xa_Init', entry=0x8003564C, source=XA, ret=32, state=xa_init_state, final_extra=xa_final,
         stubs={'CdInit': (0x80040DFC, ()), 'CdSearchFile': (0x80040FCC, (32, ('mem', 18)), m_cdsearchfile),
                'Xa_Stop': (0x800356F8, ()), MIX[0]: MIX[1]}),
    dict(name='Xa_Play', entry=0x80035760, source=XA, ret=32, state=xa_play_state, final_extra=xa_final,
         stubs={**CD, 'Xa_ApplyTrackVolume': (0x80035BE0, (32,)), 'Song_Pick': (0x8004BEB4, (32,))}),
    dict(name='Xa_SeekFile', entry=0x80035930, source=XA, ret=0, state=xa_seek_state, final_extra=xa_final,
         stubs=dict(CD)),
    dict(name='Xa_Update', entry=0x80035AA8, source=XA, ret=0, state=xa_update_state,
         final_extra=xa_final,          # Xa_Play (same source) runs in both: its callees are stubs
         stubs={**CD, 'Xa_ResumeTrack': (0x800359F8, ()), 'Xa_StopNow': (0x800358C8, ()), MIX[0]: MIX[1],
                'Xa_ApplyTrackVolume': (0x80035BE0, (32,)), 'Song_Pick': (0x8004BEB4, (32,))}),
    dict(name='Xa_ApplyTrackVolume', entry=0x80035BE0, source=VOL, ret=0, state=vol_state, final_extra=vol_final,
         stubs=dict([MIX])),
]


# ---- pads ------------------------------------------------------------------------------------------------------
def pad_common(rng, mem):
    for s in range(2):
        b = 0x8005FD70 + 0x22 * s
        fill(mem, b, 0x22, rng)
        mem.append((b, rng.choice([0, 0, 0, 0xFF, rng.randrange(256)]), 1))
        mem.append((b + 1, (rng.choice([4, 7, 4, 7, 5, 8, 0xF, rng.randrange(16)]) << 4) | rng.randrange(16), 1))
    fill(mem, 0x8005FD60, 16, rng)
    fill(mem, 0x80060700, 16, rng)
    for s in range(2):
        st = rng.choice([0x4000, 0x7000, 0x4000, 0x7000, 0x4001, 0x5000, 0x73FF, rng.randrange(0x10000)])
        mem.append((0x800606FC + 2 * s, st, 2))


def pad_read_state(rng):
    mem = []
    pad_common(rng, mem)
    fill(mem, 0x80150000, 16, rng)
    mem.append((0x8005E7B4, rng.choice([7, 13, 21, 39, 45, 53, 2, 5, rng.randrange(64), rng.randrange(1 << 32)]), 4))
    return dict(mem=mem, args=[rng.choice([0x8005FD60, 0x80060700, 0x80150000])])


def pad_sample_state(rng):
    mem = []
    pad_common(rng, mem)
    fill(mem, 0x8005FDB8, 0x940, rng)
    mem.append((0x800606F8, rng.choice([0, 1, 146, 147, 148, 200, 0xFFFFFFFF, rng.randrange(148)]), 4))
    return dict(mem=mem, args=[])


def pad_check_state(rng):
    mem = []
    pad_common(rng, mem)
    fill(mem, 0x80150000, 4, rng)
    mem.append((0x8005E6A4, rng.choice([2, 2, 1, 0, 3, rng.randrange(0x10000)]), 2))
    mem.append((0x8005FBB8, rng.choice([0, 1]), 1))
    mem.append((0x8001F7DE, rng.choice([2, 2, 0, 1, rng.randrange(256)]), 1))
    return dict(mem=mem, args=[0x80150000])


PAD_UNITS = [
    dict(name='Pad_Read', entry=0x80022940, source=PAD, ret=0, state=pad_read_state),
    dict(name='Pad_RecordSample', entry=0x800229FC, source=PAD, ret=0, state=pad_sample_state,
         stubs={'ControllerRemap_Sample': (0x8004EDCC, ())}),
    dict(name='Pad_ReadPressedCheckConnected', entry=0x80035554, source=PAD, ret=32, state=pad_check_state),
]


# ---- memory card -----------------------------------------------------------------------------------------------
SAVE = 0x8004F650
CARD_IO = {'open': (0x8004B6FC, (('mem', 20), 32), m_open), 'lseek': (0x8004B70C, (32, 32, 32), m_lseek),
           'read': (0x8004B71C, (32, 32, 32), m_read), 'write': (0x8004B72C, (32, ('mem', 0x400), 32), m_write),
           'close': (0x8004B73C, (32,)),
           'MemCard_Ready': (0x800238C0, (32,)), 'MemCard_Probe': (0x80023814, (32,)),
           'MemCard_FileMissing': (0x80023978, (32,))}


def card_record(rng, valid):
    words = [rnd(rng, 4) for _ in range(63)]
    if rng.random() < 0.3:                  # disc layout: byte +0x91 = 0 is a pre-relink record (save-block migration)
        words[0x24] &= 0xFFFF00FF
    x = 0
    for w in words:
        x ^= w
    return b''.join(struct.pack('<I', w) for w in words) + struct.pack('<I', x if valid else x ^ (1 << rng.randrange(32)))


def card_state(rng, port_args=True):
    mem = []
    fill(mem, SAVE, 0x84, rng)
    image = bytearray(rnd(rng, 0x400).to_bytes(0x400, 'little'))
    image[0x200:0x300] = card_record(rng, rng.random() < 0.6)
    image[0x300:0x400] = card_record(rng, rng.random() < 0.6)
    mem.append((CARD, int.from_bytes(image, 'little'), 0x400))
    mem.append((CARD_POS, 0, 4))
    mem.append((0x8005285F, rng.choice([1, 1, 2, 0x81, rng.randrange(256)]), 1))   # header block count (signed)
    fd = lambda: rng.choice([3, 3, 3, 0, 0xFFFFFFFF])
    script(mem, 2, [fd() for _ in range(5)] + [3])
    script(mem, 3, [rng.choice([0x200, 0x200, 0xFFFFFFFF, 0])])
    script(mem, 4, [rng.choice([0x400, 0x400, 0x200, 0x200, 0x200, 0xFFFF, 0x10, 0x10400 | rng.randrange(1024) << 20,
                                0x10200 | rng.randrange(512) << 20]) for _ in range(4)])
    script(mem, 5, [rng.choice([0x400, 0x400, 0x400, 0xFFFF, 0x3FF])])
    rets = {'MemCard_Ready': [rng.choice([0, 0, 0, 1, 0xFFFFFFFF])],
            'MemCard_Probe': [rng.choice([0, 0, 0, 1, 2])],
            'MemCard_FileMissing': [rng.choice([0, 1, 0xFFFFFFFF])],
            'close': [rng.randrange(1 << 32)]}
    return dict(mem=mem, args=[rng.choice([0, 0x10, 1])], rets=rets)


def card_final(rng, st):
    """The disc's 0x94-byte record (+0x84..+0x93 at the save block's home) and Song_Ram (flag, tail)."""
    st = dict(st, mem=list(st['mem']))
    fill(st['mem'], 0x800548CC + 0x84, 0x10, rng)
    fill(st['mem'], 0x80061DA0, 0x3C, rng)
    st['mem'].append((0x80061DA0, rng.choice([0, 0, 1, rng.randrange(256)]), 1))
    return st


MC_UNITS = [
    dict(name='MemCard_Save', entry=0x800239CC, source=MC, ret=32, state=card_state, final_extra=card_final,
         stubs=dict(CARD_IO)),
    dict(name='MemCard_Load', entry=0x80023C90, source=MC, ret=32, state=card_state, final_extra=card_final,
         stubs=dict(CARD_IO)),
]


# ---- campaign --------------------------------------------------------------------------------------------------
def campaign_state(rng):
    mem = []
    for a, n in ((0x8005FB4C, 8), (0x8005FB56, 2), (0x8005FB61, 1), (0x8005FB71, 1), (0x8005FB78, 17),
                 (0x8005FB90, 8), (0x8005FBA4, 4), (0x8005FBBC, 3), (0x8005FBD8, 1), (0x8005FC7C, 1),
                 (0x800526AC, 68), (0x8002EF8A, 68)):
        fill(mem, a, n, rng)
    rets = {'rand': [rng.choice([0, 1, 2, 3, 7, 0x7FFF, rng.randrange(0x8000), rng.randrange(-50, 0) & 0xFFFFFFFF])]}
    return dict(mem=mem, args=[], rets=rets)


def campaign_final(rng, st):
    st = dict(st, mem=list(st['mem']))
    fill(st['mem'], 0x8004F41C, 68, rng)
    return st


ARCHIVE, SPRITES, POS, DATA_DST = 0x80150000, 0x80154000, 0x80158000, 0x8015A000


def map_state(rng):
    mem = []
    n = 8
    body, table = b'', b''
    for i in range(n):
        size = rng.choice([0, 4, 8, 13, 32, 64])
        table += struct.pack('<II', 8 + 8 * n + len(body), size)
        body += bytes(rng.randrange(256) for _ in range(size)) + bytes(-size % 4)
    data = b'DFS_' + struct.pack('<I', n) + table + body
    mem.append((ARCHIVE, int.from_bytes(data, 'little'), len(data)))
    # 38 sprite tables (one per CharTexSlots row): 0x30-byte records, name pointer first, "" ends
    names = SPRITES + 0x3000
    mem.append((names, int.from_bytes(b'A\0\0\0\0\0\0\0', 'little'), 8))
    for row in range(38):
        t = SPRITES + 0x140 * row
        k = rng.choice([0, 1, 2, 3, 6])
        for r in range(k + 1):
            fill(mem, t + 0x30 * r, 0x30, rng)
            mem.append((t + 0x30 * r, names + (0 if r < k else 1), 4))
        mem.append((0x800548CC + 4 * row, t, 4))
    fill(mem, 0x8005653C, 8 * 8, rng)
    fill(mem, 0x8005623C, 0x30, rng)
    for k in range(2):
        mem.append((0x8008A318 + k, rng.choice([0xFF, 0, 3, 0x23, 19, 0x40, rng.randrange(256)]), 1))
    mem.append((0x8008A304, DATA_DST, 4))
    fill(mem, 0x8008A2F0, 8, rng)
    fill(mem, DATA_DST, 0x50, rng)
    return dict(mem=mem, args=[ARCHIVE], rets={'TimTable_DecompressUpload': [rng.randrange(1, 6) for _ in range(2)]})


def efx_state(rng):
    mem = []
    obj, model, pt, out = 0x80150000, 0x80152000, 0x80151000, 0x80151100
    fill(mem, obj, 8, rng)
    mem.append((obj, rng.choice([11, 11, 3, 0, rng.randrange(256)]), 1))
    mem.append((obj + 3, rng.choice([11, 11, 3, 0, rng.randrange(256)]), 1))
    mem.append((0x8008A2C8, obj, 4))
    for s in range(2):
        mem.append((0x80060E30 + 8 * s, model + 0x2000 * s, 4))
        fill(mem, model + 0x2000 * s + 0x14C4, 0x20, rng)
    fill(mem, pt, 8, rng)
    fill(mem, out, 8, rng)
    return dict(mem=mem, args=[pt, out, rng.choice([0, 1])])


CAMP_UNITS = [
    dict(name='Campaign_InitNewRun', entry=0x8001FE24, source=CAMP, ret=0, state=campaign_state,
         final_extra=campaign_final, stubs={'rand': (0x8004B5DC, ())}),
    dict(name='CampaignMap_Load', entry=0x8003235C, source=CAMP, ret=0, state=map_state,
         stubs={'TimTable_DecompressUpload': (0x800302CC, (32, 32, 32)), 'Dbi_Install': (0x8001F7E0, (32, 32)),
                'Sound_OpenBankGroup': (0x8002CDF4, (32, 32)), 'Memcpy_Fast': (0x8001F038, (32, 32, 32), m_copy)}),
    dict(name='Effect_DancerPoint', entry=0x8002EFFC, source=EFX, ret=0, state=efx_state,
         stubs={'ApplyMatrixSV': (0x80045D7C, (('mem', 0x20), ('mem', 8), 32), m_apply_matrix_sv)}),
]


# ---- the old LIBAPI pad patches / Song_Pick --------------------------------------------------------------------
SONG_KEYS = [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 16, 179, 193, 200]


def patch_state(rng):
    mem = []
    fill(mem, B0_TABLE, 0x200, rng)
    mem.append((B0_TABLE + 0x16C, 0x80151000, 4))
    fill(mem, 0x80151000 + 0x580, 0x100, rng)
    fill(mem, 0x80151000 + 0x620, 0x40, rng)
    fill(mem, 0x8008F418, 0x14, rng)
    return dict(mem=mem, args=[rng.choice(SONG_KEYS + [12, 13, 0xFF, 0x100, rng.randrange(1 << 32)])],
                rets={'rand': [rng.randrange(1 << 32) for _ in range(2)],
                      'FlushCache': [rng.randrange(1 << 32)], 'EnterCriticalSection': [1],
                      'ExitCriticalSection': [1]})


def song_final(rng, st):
    """Song_Ram: the roll cache (sometimes this key's), the saved weights of the 42 registry entries (unset, explicit
    weights, zeros), and the vblank count."""
    st = dict(st, mem=list(st['mem']))
    mem, key = st['mem'], st['args'][0]
    mem.append((0x80061DA0, rnd(rng, 4), 4))
    mem.append((0x80061DA1, rng.choice([(key + 1) & 0xFF, 0, rng.randrange(256)]), 1))
    style = rng.choice(['unset', 'explicit', 'zero', 'mixed'])
    for i in range(48):
        v = {'unset': 0, 'explicit': 0x80 | rng.randrange(101), 'zero': 0x80,
             'mixed': rng.choice([0, 0x80, 0x80 | rng.randrange(128), rng.randrange(128)])}[style]
        mem.append((0x80061DA5 + i, v, 1))
    mem.append((0x80058790, rnd(rng, 4), 4))
    return st


def no_disc_entry(rng, st):
    raise SystemExit('8004BF2C is no routine entry on the disc: its words are the tail of Song_Pick (unit _patch_pad, '
                     'final) and Song_StageClear 8004BF60 (FINAL_ONLY unit); no final reference')


LIBP_STUBS = {'EnterCriticalSection': (0x8004B6DC, ()), 'ExitCriticalSection': (0x8004B6EC, ()),
              'FlushCache': (0x8004B60C, ()), 'B0': (0xB0, (), m_b0), 'rand': (0x8004B5DC, ())}
LIBP_UNITS = [
    dict(name='_patch_pad', entry=0x8004BEB4, source=LIBP, ret=0, state=patch_state, final_extra=song_final,
         stubs=LIBP_STUBS),
    dict(name='_remove_ChgclrPAD', entry=0x8004BF2C, source=LIBP, ret=0, state=patch_state, stubs=LIBP_STUBS,
         not_in=dict(final='no routine entry on the disc: the words are the tail of Song_Pick (unit _patch_pad, '
                           'final) and Song_StageClear 8004BF60 (FINAL_ONLY unit, final)')),
]


def stage_clear_state(rng):
    """Song_StageClear 8004BF60 (final only): the game type, the rolled key, the saved bytes."""
    mem = [(0x8005E6A4, rng.choice([1, 1, 2, 0]), 2)]
    return dict(mem=mem, args=[rng.choice(SONG_KEYS)])


# Song_StageClear exists only on the disc (8004BF60, inside the retail _remove_ChgclrPAD): a final-mode unit, kept out
# of UNITS (retail / prelink have no routine there). Run it with tools/proof_units/exe_x1.py --final-only.
FINAL_ONLY = [dict(name='Song_StageClear', entry=0x8004BF60, source=LIBP, ret=0, state=stage_clear_state,
                   final_extra=song_final, stubs=LIBP_STUBS)]


# ---- the memory card state machines ----------------------------------------------------------------------------
SAVE_INSTANCES = (0x8004F650, 0x80060900, 0x80060990, 0x80191B60)      # g_Save, backup A, backup B, Options snapshot
FINAL_INSTANCES = (0x800548CC, 0x80052CE0, 0x80052D78, 0x800549FC)   # their homes on the disc (tools/save_block.py)
MENU_STUBS = {
    'Sound_UpdateVoiceSlots': (0x8002CFCC, ()), 'Frame_Begin': (0x8002C7F0, ()),
    'Frame_ResetGraphics': (0x8002CA20, ()), 'Frame_EndCleanup': (0x8002C9CC, ()), 'Xa_Stop': (0x800356F8, ()),
    'MemCard_ProbeRetry': (0x80023D90, (32,)), 'MemCard_FileMissing': (0x80023978, (32,)),
    'MemCard_LoadRetry': (0x80023E90, (32,)), 'MemCard_SaveRetry': (0x80023E3C, (32,)),
    'MemCard_FormatRetry': (0x80023DE8, (32,)), 'MsgBox_ResetYesNo': (0x80026AC8, ()),
    'MsgBox_YesNo': (0x80026B28, (8,)), 'MsgBox_DrawYesNo': (0x80026D94, ()),
    'Sfx_Play': (0x8002D230, (32, 32, 32, 32)), 'Font_TextWidth': (0x8001FD40, (32, 32)),
    'Font_DrawText': (0x8001F970, (32,) * 9),
    'Options_FadeOut': (0x8009636C, ()), 'Options_FadeDone': (0x8009638C, ()),
    'Options_DrawBackground': (0x80095C6C, (32,)), 'Options_DrawFrame': (0x800963D0, ())}


def menu_state(rng, phases):
    mem = []
    add = lambda a, v, n: mem.append((a, v & ((1 << 8 * n) - 1), n))
    for base in SAVE_INSTANCES:
        fill(mem, base, 0x84, rng)
    save = {}
    for a, v, n in mem:                                   # the bytes just written, to make equal fields
        for k in range(n):
            save[a + k] = (v >> 8 * k) & 0xFF
    snd, xa, sfx = rng.randrange(256), rng.randrange(256), rng.choice([rng.randrange(0x10000), 0xFFFF, 0x7F])
    add(0x8005E6B8, snd, 1)
    add(0x8008A332, xa, 1)
    add(0x8006EFA8, sfx, 2)
    add(SAVE_INSTANCES[0] + 0x80, rng.choice([1, 1, 0, rng.randrange(256)]), 1)
    if rng.random() < 0.5:                                # Options snapshot equal to the live settings (no save)
        snap = SAVE_INSTANCES[3]
        add(snap + 0x10, snd, 1)
        add(snap + 0x12, xa, 2)
        add(snap + 0x14, sfx, 2)
        add(snap + 0x16, save[SAVE_INSTANCES[0] + 0x16], 1)
        auto = [m for m in mem if m[0] == SAVE_INSTANCES[0] + 0x80][-1][1]
        add(snap + 0x80, auto, 1)
        if rng.random() < 0.3:                            # then one field differs
            add(snap + rng.choice([0x10, 0x12, 0x14, 0x16, 0x80]), rng.randrange(256), 1)
    add(0x8005E7B8, rng.choice(phases + [rng.randrange(0x70), 0x66, 0x65, 0xFFFFFFFF]), 4)
    fill(mem, 0x8005E7BC, 4, rng)
    fill(mem, 0x8005E7B4, 4, rng)
    fill(mem, 0x8005E6B4, 4, rng)
    add(0x80060A32, rng.randrange(0x10000), 2)
    add(0x80060A34, rng.choice([-1, -1, 0, 4, 0x13, 0x20, rng.randrange(36)]), 2)
    add(0x80060A36, rng.choice([0, 0, 1, 2, 3, 0xFFFF]), 2)
    add(0x80060A38, rng.randrange(0x10000), 2)
    add(0x80060A3A, rng.choice([0, 0, 1, 2, 0x10, 0xFFFF, rng.randrange(0x10000)]), 2)
    add(0x80060A3D, rng.choice([0, 0, 1, 1, 0xFF, 2]), 1)
    add(0x80060A14, rng.choice([0, 1, 2, 3, 4, 5, rng.randrange(256)]), 1)
    fill(mem, 0x80060984, 1, rng)
    fill(mem, 0x80060A40, 12, rng)
    fill(mem, 0x80060CC0, 8, rng)
    for a in (0x8005FD62, 0x8005FD6A):
        add(a, rng.choice([0, 0x40, rng.randrange(0x10000)]), 2)
    s16 = lambda: rng.choice([0, 1, 2, 3, 0xFFFFFFFF, rng.randrange(-3, 5) & 0xFFFFFFFF, 0x10002])
    rets = {'MemCard_ProbeRetry': [s16() for _ in range(2)], 'MemCard_FileMissing': [rng.choice([0, 1, 0x100])],
            'MemCard_SaveRetry': [rng.choice([0, 0, 1, 0xFFFFFFFF, 2])],
            'MsgBox_YesNo': [rng.choice([0xFFFFFFFF, 0, 1, 2, 0x80, 0x100])],
            'MemCard_FormatRetry': [rng.choice([0, 1])], 'Options_FadeDone': [rng.choice([0, 1])],
            'Font_TextWidth': [rng.randrange(400) for _ in range(3)],
            'Font_DrawText': [rng.choice([rng.randrange(200), rng.randrange(1 << 32)]) for _ in range(3)]}
    return dict(mem=mem, args=[], rets=rets, clobber=[rng.randrange(1 << 32) for _ in range(12)])


def menu_final(rng, st):
    """The disc's save blocks: offsets +0x31..+0x40 (cleared[18..31]) exist only there; Song_Ram's merge flag."""
    st = dict(st, mem=list(st['mem']))
    for base in FINAL_INSTANCES:
        fill(st['mem'], base + 0x31, 0x10, rng)
    st['mem'].append((0x80061DA0, rng.choice([0, 1, 0x55]), 1))
    return st


ENABLE_PHASES = [0, 1, 2, 3, 4, 5, 20, 21, 22, 23, 24, 90, 91, 100, 101, 7, 50]
RUN_PHASES = [0, 1, 2, 3, 4, 5, 6, 10, 11, 12, 13, 20, 21, 22, 23, 24, 30, 31, 100, 8, 60]
MENU_UNITS = [
    dict(name='AutoSave_Enable', entry=0x8002414C, source=MENU, ret=0, stubs=MENU_STUBS, final_extra=menu_final,
         state=lambda rng: menu_state(rng, ENABLE_PHASES)),
    dict(name='AutoSave_Run', entry=0x80024EA0, source=MENU, ret=0, stubs=MENU_STUBS, final_extra=menu_final,
         state=lambda rng: menu_state(rng, RUN_PHASES)),
]


# ---- the GTE dot product 80035C48 (gte_dot.c) ------------------------------------------------------------------
# Unicorn has no COP2: like tools/proof_units/exe_x2.py (whose harness this mirrors without sharing state), this module
# wraps prove_exe's Machine so that, for an entry in X1_GTE, the reference gets tools/gte_model.py on the routine's COP2
# instructions and the C on BLOB's; both start from the state's GTE registers and append ('GTE', every command with
# the register file it ran on, the final register file) to the compared calls.
import sys as _sys                                                     # noqa: E402
_sys.path.insert(0, str(ROOT / 'tools'))
import gte_model                                                       # noqa: E402

X1_GTE = {0x80035C48: [(0x80035C48, 0x80035C9C)]}
_X1_PENDING = [None]
BLOB, BLOB_END = 0x801A0000, 0x801B0000


def _x1_patch(M):
    if getattr(M.Machine, '_x1_gte', False):
        return
    init0, run0 = M.Machine.__init__, M.Machine.run

    def init(self, image, entry, stubs):
        init0(self, image, entry, stubs)
        ranges = None
        if entry in X1_GTE:
            ranges = X1_GTE[entry]
            _X1_PENDING[0] = ranges
        elif BLOB <= entry < BLOB_END and _X1_PENDING[0] is not None:
            _X1_PENDING[0] = None
            ranges = [(BLOB, BLOB_END)]
        self.x1_gte = None
        if ranges is None:
            return
        self.x1_gte = gte_model.GTE()
        delay = set()
        for lo, hi in ranges:
            sites = gte_model.cop2_sites(self.image, 0x80000000, lo, hi, delay)
            self.x1_gte.attach(self.uc, lo, hi, sites=sites, delay_slots=delay)

    def run(self, state):
        g = getattr(self, 'x1_gte', None)
        if g is None:
            return run0(self, state)
        g.__init__()
        g.trace = True
        for r, w in state.get('gte_c', ()):
            g.ctc2(r, w)
        for r, w in state.get('gte_d', ()):
            g.mtc2(r, w)
        res = run0(self, state)
        res['calls'].append(('GTE', tuple(g.log), g.state()))
        return res

    M.Machine.__init__, M.Machine.run, M.Machine._x1_gte = init, run, True


def _x1_install():
    main = _sys.modules.get('__main__')
    if main is not None and Path(getattr(main, '__file__', '') or '').name == 'prove_exe.py':
        _x1_patch(main)
    import prove_exe
    _x1_patch(prove_exe)


_x1_install()


def gte_dot_state(rng):
    mem = []
    a, b = 0x80150000, 0x80150100
    for base in (a, b):
        for k in range(3):
            mem.append((base + 4 * k, rng.choice([rng.randrange(1 << 32), rng.randint(-0x1000, 0x1000) & 0xFFFFFFFF,
                                                  0x7FFF, 0x8000, 0xFFFF]), 4))
    c = [(r, rng.randrange(1 << 32)) for r in range(32) if r != 31]
    d = [(r, rng.randrange(1 << 32)) for r in list(range(0, 15)) + list(range(16, 29)) + [30]]
    return dict(mem=mem, args=[a, b], gte_c=c, gte_d=d)


GTE_UNITS_X1 = [dict(name='Gte_Dot', entry=0x80035C48, source=RD / 'gte_dot.c', ret=32, state=gte_dot_state)]

UNITS = XA_UNITS + PAD_UNITS + MC_UNITS + MENU_UNITS + CAMP_UNITS + LIBP_UNITS + GTE_UNITS_X1


if __name__ == '__main__':          # python tools/proof_units/exe_x1.py --final-only [--states N]
    import argparse
    import sys
    import tempfile
    sys.path.insert(0, str(ROOT / 'tools'))
    import prove_exe
    ap = argparse.ArgumentParser()
    ap.add_argument('--final-only', action='store_true')
    ap.add_argument('--states', type=int, default=1000)
    a = ap.parse_args()
    work = Path(tempfile.mkdtemp(prefix='prove_x1_'))
    for u in FINAL_ONLY:
        problem = prove_exe.run_unit(u, 'final', prove_exe.DEFAULT_IMAGE, a.states, work)
        print(f'final  {u["name"]:24} {u["entry"]:08X} {"pass" if problem is None else "FAIL " + problem[:300]}')
