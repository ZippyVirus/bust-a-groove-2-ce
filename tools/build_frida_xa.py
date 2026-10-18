"""EXPERIMENT (frida): Frida's BAG1 song (DANCEXA1.XA channel 2) as BAG2 XA track 29 (BUST2_04.XA channel 5), plus the
exe pieces that play it on her stage.

Why track 29 (static evidence, see the hand-off report):
  * every XA request in the exe and overlays #2-#6 was traced (0x80035760 play / 0x80035BE0 prepare): constants
    12, 13, 14, 15, 16 (prepare only), 28 (Fever Time), 30; the stage byte 0-12; overlay #2's demo list 0-11; the
    current track (loop restart); overlay #3 ending scripts (BUST2E files, tracks >= 32); overlay #6 (Dance View)
    stage + 16 only when 0x8005E6C0 is set, and the exe only ever clears that byte (0x8001EC34). Stage + 16 <= 28,
    so 29 cannot be produced by any path. 17/19/22/24-27 can (stage + 16), 16 is prepared by overlay #2.
  * its CE length entry is 1 (filler), like the other Fever Time copies; channel 5 holds an 833-sector copy of
    Fever Time inside a 3319-sector slot (the file is as long as channel 7, the credits).
Output: BAG2_build/generated/frida_model/BUST2_04.XA (ce_build --replace) and
patches/experimental/frida_stage/frida_xa_exe.patch (stub 0x8004AA44, hook 0x80035768, length entry); channel 5 = her 2790 audio sectors (channel byte 2 -> 5, EDC recomputed),
the rest of the channel-5 positions keep the original filler sectors.
"""
import struct, os, sys
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__))).replace(os.sep, '/') + '/'
sys.path.insert(0, R + 'tools')
OUT_XA = R + 'BAG2_build/generated/frida_model/BUST2_04.XA'
OUT_PATCH = R + 'patches/experimental/frida_stage/frida_xa_exe.patch'
SECTOR = 2336
SRC, SRC_CH = R + 'extracted/BAG1_USA/XA/DANCEXA1.XA', 2
DST, DST_CH = R + 'extracted/USA/XA/BUST2_04.XA', 5
TRACK = 3 * 8 + DST_CH          # file index 3 (BUST2_04) * 8 + channel = 29
LEN_TABLE, VOL_TABLE = 0x80048CB0, 0x80048E70    # CE 224-entry tables (ending_xa_tables.patch)
NEW_LEN = 145                   # 148.8 s of audio, the tables hold about length - 4 (same value as frida_song)
DRAW_WRAP = 0x801DB214          # frida_stage_ovl: stage-0 pre-draw slot value while her stage is installed
XA_STUB = 0x8004AA44            # free per coordinator (0x8004AA44..0x8004AABC)
SOUNDTRACK_STUB = 0x8002ECF0    # existing CE hook target of 0x80035768 (soundtrack_select.patch)

_T = []
for i in range(256):
    e = i
    for _ in range(8): e = (e >> 1) ^ (0xD8018001 if e & 1 else 0)
    _T.append(e)


def edc(b):
    e = 0
    for x in b: e = (e >> 8) ^ _T[(e ^ x) & 0xFF]
    return e


def audio(d, i, ch): return d[i * SECTOR + 1] == ch and d[i * SECTOR + 2] & 4


def build():
    src = open(SRC, 'rb').read(); dst = bytearray(open(DST, 'rb').read())
    n = len(dst) // SECTOR
    frida = [i for i in range(len(src) // SECTOR) if audio(src, i, SRC_CH)]
    old = [i for i in range(n) if audio(dst, i, DST_CH)]
    slot = list(range(DST_CH, n, 8))
    assert frida == list(range(SRC_CH, frida[-1] + 1, 8)) and old == slot[:len(old)]
    assert len(frida) <= len(slot), (len(frida), len(slot))
    assert src[frida[0] * SECTOR + 3] == dst[old[0] * SECTOR + 3] and src[frida[0] * SECTOR] == dst[old[0] * SECTOR]
    filler = [i for i in slot[len(frida):]]
    for k, pos in enumerate(slot[:len(frida)]):
        s = bytearray(src[frida[k] * SECTOR:(frida[k] + 1) * SECTOR])
        s[1] = s[5] = DST_CH
        struct.pack_into('<I', s, 2332, edc(s[:2332]))
        dst[pos * SECTOR:(pos + 1) * SECTOR] = s
    # positions after her end: the original non-audio filler (the old Fever copy ended at 833)
    for pos in slot[len(frida):]:
        if audio(dst, pos, DST_CH):
            dst[pos * SECTOR:(pos + 1) * SECTOR] = dst[(old[-1] + 8) * SECTOR:(old[-1] + 9) * SECTOR]
    out = OUT_XA
    os.makedirs(os.path.dirname(out), exist_ok=True)
    open(out, 'wb').write(dst)
    return out, len(frida), len(slot), bytes(dst)


def check(data):
    orig = open(DST, 'rb').read()
    n = len(data) // SECTOR
    ch5 = [i for i in range(n) if audio(data, i, DST_CH)]
    bad_edc = sum(1 for i in ch5 if struct.unpack_from('<I', data, i * SECTOR + 2332)[0] != edc(data[i * SECTOR:i * SECTOR + 2332]))
    others = all(data[i * SECTOR:(i + 1) * SECTOR] == orig[i * SECTOR:(i + 1) * SECTOR] for i in range(n) if i % 8 != DST_CH)
    return dict(sectors=n, same_size=len(data) == len(orig), ch5_audio=len(ch5), ch5_first=ch5[0], ch5_last=ch5[-1],
                bad_edc=bad_edc, other_channels_unchanged=others, seconds=round(len(ch5) / 18.75, 1))


def xa_stub():
    """j-target for 0x80035768: track 0 while her stage is installed -> 29, then the CE soundtrack stub."""
    from frida_extasm import ExtAssembler
    a = ExtAssembler(XA_STUB)
    a.add(f'''
    bne a0, zero, xa_go         # only track 0 (stage 0's song)
    lui t0, 0x8005
    lw t0, 0x2F44(t0)           # 0x80052F44 stage-0 pre-draw slot (the stage hook installs her draw_wrap)
    lui t1, HI({DRAW_WRAP:#x})
    addiu t1, t1, LO({DRAW_WRAP:#x})
    bne t0, t1, xa_go
    nop
    li a0, {TRACK}
xa_go:
    j {SOUNDTRACK_STUB:#x}      # move s1, a0 + JP swaps (29 is not one of them), then 0x80035770
    nop
''')
    code = a.finish()
    assert len(code) <= 0x8004AA70 - XA_STUB   # build_frida_slot.FEVER_HOOK follows
    return code


def patch_lines():
    exe = open(R + 'extracted/USA/SLUS_011.59', 'rb').read()
    off = lambda a: a - 0x80010000 + 0x800
    code = xa_stub()
    old = exe[off(XA_STUB):off(XA_STUB) + len(code)]
    jmp = struct.pack('<I', 0x08000000 | (XA_STUB >> 2) & 0x3FFFFFF)
    return [f'{XA_STUB:08X}: {old.hex(" ")} -> {code.hex(" ")} ; Frida XA stub: track 0 on her stage -> 29',
            f'80035768: 3c bb 00 08 -> {jmp.hex(" ")} ; j frida_xa (was j 0x8002ECF0, CE soundtrack stub; it continues there)',
            f'{LEN_TABLE + 2 * TRACK:08X}: 01 00 -> {struct.pack("<H", NEW_LEN).hex(" ")} ; track 29 length (CE table) 1 -> {NEW_LEN}']


if __name__ == '__main__':
    out, nf, ns, data = build()
    info = check(data)
    assert info['same_size'] and info['other_channels_unchanged'] and info['bad_edc'] == 0, info
    head = ['# name: EXPERIMENT Frida song on her stage (exe)', '# region: USA', '# file: SLUS_011.59',
            '# description: Track 0 while her stage is installed (0x80052F44 = her draw_wrap) plays XA track 29',
            '#  (BUST2_04.XA channel 5 = her BAG1 song, generated). Generated by tools/build_frida_xa.py.',
            '# tested: see notes/FRIDA_PORT_RESEARCH.md section 11']
    os.makedirs(os.path.dirname(OUT_PATCH), exist_ok=True)
    open(OUT_PATCH, 'w').write('\n'.join(head + patch_lines()) + '\n')
    print(f'Frida XA: {nf} sectors into channel {DST_CH} ({ns} positions) {info} -> {out}, {OUT_PATCH}')
