"""Experiment: Frida's song from Bust a Groove 1 on Comet's stage (step 1 of notes/FRIDA_PORT_RESEARCH.md).

Opt-in only: `python tools/ce_build.py build --experiment frida_song`. A normal build never includes it, and
ce_build refuses to publish a candidate built with an experiment.

What it generates:
  BAG2_build/generated/frida_song/BUST2_01.XA
      USA XA/BUST2_01.XA with channel 2 (track 2, Comet's US theme) replaced by BAG1 DANCEXA1.XA channel 2
      (Frida's song). Both use channel 2 in sector position 2 mod 8, 37.8 kHz stereo 4-bit, file number 1, so
      Frida's 2790 sectors are copied unchanged (subheaders included). Comet's slot is 3152 sectors; the rest of
      it gets the filler sector that follows Comet's original end (submode 0, as the disc already has there).
  patches/experimental/frida_song/frida_song.patch
      BUST2.BIN: stage 2's chart (entry 233 stage overlay, RAM 0x801E4348 = exe chart table 0x8004F280[2])
                 -> Frida's BAG1 chart (SCUS_942.63 0x800511C0) converted to BAG2's layout.
      exe:       track 2 length in the CE 224-entry length table (0x80048CB0, from ending_xa_tables.patch)
                 164 -> 145 (Frida's audio is 148.8 s; the table holds about the length minus 4).
Chart formats (Confirmed static): u16 first-beat frame, u16 frames, u16 beats, [BAG2 only: u16 intro beats],
then u16 (beats | type << 8) ... 0xFFFF. BAG1 leaves an implicit type-0 tail; BAG2 lists it.

Option --mid3: write Frida's middle break (type 0) as type 3, the BAG2 style for long sections.
"""
from pathlib import Path
import struct
import sys

ROOT = Path(__file__).resolve().parents[1]
SECTOR = 2336
BAG1_EXE = ROOT / 'extracted/BAG1_USA/SCUS_942.63'
BAG1_XA = ROOT / 'extracted/BAG1_USA/XA/DANCEXA1.XA'
BAG2_EXE = ROOT / 'extracted/USA/SLUS_011.59'
BAG2_BIN = ROOT / 'extracted/USA/BUST2.BIN'
BAG2_XA = ROOT / 'extracted/USA/XA/BUST2_01.XA'
OUT_XA = ROOT / 'BAG2_build/generated/frida_song/BUST2_01.XA'
OUT_PATCH = ROOT / 'patches/experimental/frida_song/frida_song.patch'

CHANNEL = 2                 # BAG1 Frida = DANCEXA1 ch 2; BAG2 track 2 = BUST2_01 ch 2
FRIDA_CHART = 0x800511C0    # BAG1 chart table 0x800513DC entry 2
STAGE = 2                   # Comet's stage
CHART_TABLE = 0x8004F280    # BAG2 exe: chart pointer per stage
STAGE_TABLE = 0x80056958    # BAG2 exe: BUST2.BIN entry per stage
STAGE_OVL = 0x801DB1B8      # stage overlay body load address
LEN_TABLE = 0x80048CB0      # CE 224-entry length table (ending_xa_tables.patch)
OLD_LEN, NEW_LEN = 164, 145


def exe_word(data, addr, fmt='<I'):
    return struct.unpack_from(fmt, data, addr - 0x80010000 + 0x800)[0]


def bag1_chart():
    exe = BAG1_EXE.read_bytes()
    start, frames, beats = (exe_word(exe, FRIDA_CHART + 2 * i, '<H') for i in range(3))
    secs, p = [], FRIDA_CHART + 6
    while (v := exe_word(exe, p, '<H')) != 0xFFFF:
        secs.append((v & 0xFF, v >> 8)); p += 2
    return start, frames, beats, secs


def bag2_chart(mid3):
    start, frames, beats, secs = bag1_chart()
    assert (start, frames, beats) == (625, 7896, 264), 'unexpected BAG1 chart'
    tail = beats - sum(n for n, t in secs)
    if tail > 0:
        secs.append((tail, 0))
    if mid3:
        secs = [(n, 3 if t == 0 and 0 < k < len(secs) - 1 else t) for k, (n, t) in enumerate(secs)]
    return _pack(start, frames, beats, secs)


def _pack(start, frames, beats, secs, intro_beats=None):
    assert sum(n for n, t in secs) == beats and all(n < 256 for n, t in secs)
    return struct.pack('<4H', start, frames, beats, secs[0][0] if intro_beats is None else intro_beats) + \
        b''.join(struct.pack('<H', n | t << 8) for n, t in secs) + b'\xff\xff'


INTRO_BEATS = 4             # BAG2's shortest intro section (stage 11's chart)


def bag2_chart_both():
    """Her chart with BAG1's meaning kept. BAG1 lists only the solos (type 1 / 2); type 0, including the implicit
    tail after the list, is both players dancing to commands (attract-demo log: both request moves on the same
    frames). BAG2's type 0 is "no commands" and type 3 is both dancing, so BAG1 0 -> BAG2 3. The first measure
    remains playable, with zero non-playable intro beats in the BAG2 header."""
    start, frames, beats, secs = bag1_chart()
    assert (start, frames, beats) == (625, 7896, 264), 'unexpected BAG1 chart'
    tail = beats - sum(n for n, t in secs)
    if tail > 0:
        secs.append((tail, 0))
    secs = [(n, 3 if t == 0 else t) for n, t in secs]
    assert secs[0][1] == 3 and secs[0][0] > INTRO_BEATS
    # BAG1's first measure is playable. A BAG2 type-0 measure made Ready/Go
    # arrive on the second command group even though the XA remained in sync.
    chart = _pack(start, frames, beats, secs, intro_beats=0)
    # Preserve the allocated chart span and every following stage hook address.
    assert len(chart) <= 28
    return chart + bytes(28 - len(chart))


def chart_offset():
    """BUST2.BIN file offset of stage STAGE's chart, and the length of the chart there."""
    exe = BAG2_EXE.read_bytes()
    entry = exe_word(exe, STAGE_TABLE + 2 * STAGE, '<H')
    addr = exe_word(exe, CHART_TABLE + 4 * STAGE)
    b = BAG2_BIN.read_bytes()
    eo = struct.unpack_from('<I', b, 8 + 8 * entry)[0]
    co = struct.unpack_from('<I', b, eo + 8)[0]
    assert b[eo:eo + 4] == b'DFS_' and b[eo + co:eo + co + 4] == b'DBI_'
    off = eo + co + 12 + addr - STAGE_OVL
    end = off + 8
    while struct.unpack_from('<H', b, end)[0] != 0xFFFF:
        end += 2
    return off, b[off:end + 2]


def is_audio(d, i, ch):
    return d[i * SECTOR + 1] == ch and d[i * SECTOR + 2] & 4


def build_xa():
    src = BAG1_XA.read_bytes()
    dst = bytearray(BAG2_XA.read_bytes())
    frida = [i for i in range(len(src) // SECTOR) if is_audio(src, i, CHANNEL)]
    slot = [i for i in range(len(dst) // SECTOR) if is_audio(dst, i, CHANNEL)]
    assert frida == list(range(CHANNEL, frida[-1] + 1, 8)) and slot == list(range(CHANNEL, slot[-1] + 1, 8))
    assert len(frida) <= len(slot)
    assert src[frida[0] * SECTOR:frida[0] * SECTOR + 4] == dst[slot[0] * SECTOR:slot[0] * SECTOR + 4]
    filler = bytes(dst[(slot[-1] + 8) * SECTOR:(slot[-1] + 9) * SECTOR])
    assert filler[2] == 0, 'expected a non-audio filler sector after the original channel end'
    for k, pos in enumerate(slot):
        data = src[frida[k] * SECTOR:(frida[k] + 1) * SECTOR] if k < len(frida) else filler
        dst[pos * SECTOR:(pos + 1) * SECTOR] = data
    OUT_XA.parent.mkdir(parents=True, exist_ok=True)
    OUT_XA.write_bytes(dst)
    return len(frida), len(slot)


def main():
    mid3 = '--mid3' in sys.argv
    new = bag2_chart(mid3)
    off, old = chart_offset()
    assert len(new) <= len(old), 'Frida chart longer than the stage chart it replaces'
    nf, ns = build_xa()
    lines = [
        '# name: EXPERIMENT Frida song on Comet stage',
        '# region: USA',
        '# file: BUST2.BIN',
        '# description: Generated by tools/build_frida_song.py (opt-in experiment, never published).',
        f'#  Stage {STAGE} chart (BUST2.BIN 0x{off:X}) -> BAG1 Frida chart{" (--mid3)" if mid3 else ""}; '
        'audio swap in BAG2_build/generated/frida_song/BUST2_01.XA.',
        '# tested: see notes/FRIDA_PORT_RESEARCH.md',
        f'@0x{off:X}: {old[:len(new)].hex(" ")} -> {new.hex(" ")}',
    ]
    exe_patch = [
        '# name: EXPERIMENT Frida song length (track 2)',
        '# region: USA',
        '# file: SLUS_011.59',
        '# description: Generated by tools/build_frida_song.py. CE length table entry for track 2, 164 -> 145.',
        '#  Needs ending_xa_tables.patch (applied first: experiment patches run after patches/).',
        '# tested: see notes/FRIDA_PORT_RESEARCH.md',
        f'{LEN_TABLE + 2 * 2:08X}: {struct.pack("<H", OLD_LEN).hex(" ")} -> {struct.pack("<H", NEW_LEN).hex(" ")}',
    ]
    OUT_PATCH.parent.mkdir(parents=True, exist_ok=True)
    OUT_PATCH.write_text('\n'.join(lines) + '\n')
    OUT_PATCH.with_name('frida_song_length.patch').write_text('\n'.join(exe_patch) + '\n')
    print(f'chart {len(new)} bytes over {len(old)} at BUST2.BIN 0x{off:X}: {new.hex(" ")}')
    print(f'XA: {nf} Frida sectors into a {ns}-sector slot -> {OUT_XA}')


if __name__ == '__main__':
    main()
