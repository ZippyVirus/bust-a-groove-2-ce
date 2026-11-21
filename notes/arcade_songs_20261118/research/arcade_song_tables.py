"""Arcade song tables of "Bust A Move 2 Dance Tengoku Mix" (MAME set bam2), read-only research (2026-11-18).

Reads the cold-boot RAM dump of the arcade program (notes/arcade_debug_20261028/ram.bin, made by dump.lua there) and
the flash ROM u19, and writes arcade_songs.json next to this file's parent: for each of the four song sets the
hard-disk file, the program's stop time and level byte, and the chart (console format) of every character slot.

Program tables (RAM addresses of the 1999/07/17 program, all Confirmed by the code quoted in PLAN.md section 2):
  80065834  u8 [region][25]      sound-test list -> track id (console XA numbering: 0..11 characters, 16+c = "NEO" c)
  80065868  char* [region][25]   sound-test names (NEO BIO ...)
  80069C10  u8 [mode][region][32] track id -> hard-disk file number + 1 (0 = none); mode = byte 8007F538
  80069C90  u16 [region][32]     track id -> stop time in seconds
  80069D10  u8 [region][32]      track id -> level
  8005E390  chart* [4][16]       chart per character slot (index 12 = Fever): JP main, JP NEO, KR main, KR NEO
The chart pointers aim at the stage overlay (8031xxxx), which is not loaded at cold boot; the overlays are stored
unpacked in u19 in alphabetical stage order, so the charts are read from u19 and matched by the pointer spacing.

    python notes/arcade_songs_20261118/research/arcade_song_tables.py
"""
import json
import struct
import wave
from pathlib import Path

MAIN = Path('C:/Bust a Groove 2 CE')                 # ROMs, RAM dump and WAVs live in the primary checkout only
RAM = MAIN / 'notes/arcade_debug_20261028/ram.bin'
U19 = MAIN / 'roms/Windy Fairy - BAM2 MAME/roms/bam2/u19'
WAVS = MAIN / 'BAG2_decoded/ARCADE_HDD'
OUT = Path(__file__).resolve().parents[1] / 'arcade_songs.json'

CH = ['HEAT', 'STRIKE', 'COMET', 'TUTOMU', 'KELLY', 'SHORTY', 'PANDER', 'KITTY', 'HIRO', 'BIO', 'CAPOEIRA', 'ROBOZ']
ALPHA = sorted(range(12), key=lambda i: CH[i])       # u19 overlay order
SETS = [('jp_main', 0x8005E390, 0, 0, 0), ('jp_neo', 0x8005E3D0, 0, 0, 16),
        ('kr_main', 0x8005E410, 1, 1, 0), ('kr_neo', 0x8005E450, 1, 1, 16)]   # name, chart table, mode, region, track base

ram = RAM.read_bytes()
u19 = U19.read_bytes()


def rb(a, n):
    return ram[a & 0x3FFFFF:(a & 0x3FFFFF) + n]


def u32(a):
    return struct.unpack('<I', rb(a, 4))[0]


def chart_at(blob, o):
    """Chart record at o, or None: s16 first beat frame, duration frames, beats, intro beats; u16 sections .. FFFF."""
    start, dur, beats, intro = struct.unpack_from('<4h', blob, o)
    if not (0 <= start <= 3000 and 600 <= dur <= 12000 and 16 <= beats <= 432 and 0 <= intro <= 64):
        return None
    q, secs = o + 8, []
    while q + 2 <= len(blob) and len(secs) < 96:
        w = struct.unpack_from('<H', blob, q)[0]; q += 2
        if w == 0xFFFF:
            if secs and sum(s & 0xFF for s in secs) == beats:
                return dict(u19_offset=o, first_beat_frame=start, duration_frames=dur, beats=beats, intro_beats=intro,
                            sections=[f'{s:04X}' for s in secs], bytes=q - o, hex=blob[o:q].hex())
            return None
        if (w & 0xFF) == 0 or (w >> 8) > 15:
            return None
        secs.append(w)
    return None


def u19_chart_groups():
    """Runs of chart records in u19 that follow each other (one run per stage overlay)."""
    found, o = [], 0
    while o + 12 < len(u19):
        c = chart_at(u19, o)
        if c:
            found.append(c); o += c['bytes']
        else:
            o += 2
    groups = []
    for c in found:
        if groups and c['u19_offset'] - (groups[-1][-1]['u19_offset'] + groups[-1][-1]['bytes']) in (0, 2):
            groups[-1].append(c)
        else:
            groups.append([c])
    return groups


def wav_seconds(n):
    with wave.open(str(WAVS / f'{n:03d}.wav')) as w:
        return w.getnframes() / w.getframerate()


def main():
    groups = [g for g in u19_chart_groups() if len(g) in (2, 3)]
    assert len(groups) == 12, [len(g) for g in u19_chart_groups()]
    stage_charts = dict(zip(ALPHA, groups))          # character slot -> its overlay's charts, in address order
    out = {'about': __doc__.split('\n')[0], 'sets': {}}
    base = {c: u32(0x8005E390 + 4 * c) for c in range(12)}
    for name, table, mode, region, add in SETS:
        rows = []
        for c in range(12):
            ptr = u32(table + 4 * c)
            # the chart inside the stage overlay: pointer distance from the JP main chart = offset distance in u19
            want = stage_charts[c][0]['u19_offset'] + ptr - base[c]
            chart = next((g for g in stage_charts[c] if g['u19_offset'] == want), None)
            assert chart, (name, CH[c], hex(ptr))
            track = c + add
            f = rb(0x80069C10 + mode * 64 + region * 32 + track, 1)[0]
            row = dict(slot=CH[c], track=track, chart_pointer=f'{ptr:08X}', same_chart_as_jp_main=ptr == base[c],
                       bpm=round(chart['beats'] * 3600 / chart['duration_frames'], 3),
                       last_beat_seconds=round((chart['first_beat_frame'] + chart['duration_frames']) / 60, 2), chart=chart)
            if f:
                secs = wav_seconds(f - 1)
                row.update(hdd_file=f'{f - 1:03d}.4', wav_seconds=round(secs, 2), xa_sectors=-(-int(secs * 18.75 * 100) // 100),
                           stop_seconds=struct.unpack('<H', rb(0x80069C90 + region * 64 + track * 2, 2))[0],
                           level=rb(0x80069D10 + region * 32 + track, 1)[0])
            rows.append(row)
        out['sets'][name] = rows
    OUT.write_text(json.dumps(out, indent=1) + '\n')
    for name, rows in out['sets'].items():
        print('==', name)
        for r in rows:
            c = r['chart']
            print(f"  {r['slot']:9s} track {r['track']:2d} file {r.get('hdd_file', '  -  ')} wav {r.get('wav_seconds', 0):6.1f}s stop {r.get('stop_seconds', 0):3d}s "
                  f"level {r.get('level', 0):02X} | first {c['first_beat_frame']:4d} dur {c['duration_frames']:5d} beats {c['beats']:3d} intro {c['intro_beats']:2d} "
                  f"bpm {r['bpm']:7.3f} last beat {r['last_beat_seconds']:6.1f}s {'(JP main chart)' if r['same_chart_as_jp_main'] and name != 'jp_main' else ''}")
    print('wrote', OUT)


if __name__ == '__main__':
    main()
