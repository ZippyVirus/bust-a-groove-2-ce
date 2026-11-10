"""Append BAG1 Shorty's assets (roster id 34, "Shorty (1G)") to the regenerated archive and provide her two songs.

NEW CE port tool (2026-11-09), Kelly (1G)'s recipe (tools/build_kelly1.py). Her packages are BAG2 Shorty's
(id 5) frames with BAG1 Shorty's USA model, clips, textures, sounds, commands and overlay routines
(tools/shorty1_assets.py); the stage is tools/shorty1_stage.py (roster stage 21). Her rows are file-only rows
from 592 up (tools/bag1_ports.json `roster`), written with archive_dir.put_row.

Songs (user request 2026-11-08: port the US and JP versions of her song, the US one the default): BAG1 song 5
is DANCEXA1.XA channel 5 on both discs (notes/shorty1_port/RESEARCH.md s3): USA 2907 audio sectors (155.04 s),
JP 2834 (151.15 s), different recordings, one chart for both (USA 800513DC[5] = 800511FC, JP 8004D980[5] =
8004D7A0, identical bytes; song_chart() asserts it). Tracks 16 and 19, the last free filler channels, went to
Kelly (1G), so these are the first port songs in extended ending files (tools/xa_extend.py,
notes/character_capacity/DESIGN.md s6):

  USA -> XA track 200 = BUST2E22.XA channel 0 (default)
  JP  -> XA track 203 = BUST2E22.XA channel 3 (TWEAKS > SOUNDTRACK "SHORTY (1G)" JP; record alt_track)

Why BUST2E22: of the ending files only channels 0/1/3/6 may take a port song (xa_extend.eligible), and two
songs in one file cost one extension (the file grows to 2907 rows x 8 sectors whatever its channels hold), so
the larger of the files with two of channels 0/1/3 free is the cheapest: BUST2E22 (3008 sectors, channels 0, 3
and 6 eligible; channel 6 stays free for a later song at no extra disc space). Its one clip, channel 1 (track
201, Bi-O's backstory, ending_themes) and the JP theme copies on channels 5/7 keep their sectors. No ending
music list requests track 200 or 203 (all 18 lists read), and no soundtrack move can land on channel 0 or 3.

The song files are written by tools/xa_extend.py (generate(), after tools/ending_themes.py, on top of its
output); this module only names the placements (song_placements()). Duration and level entries are Studio
edits (tools/shorty1_studio.song_edits()).

    python tools/build_shorty1.py songs    # check the sources, chart and levels; print the song report
"""
import json
import math
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))

OUT = ROOT / 'BAG2_build/generated/shorty1'
NAME = 'Shorty (BAG1)'
PREVIEW = ROOT / 'tools/assets/shorty1/stage_preview.png'   # supplied by the user 2026-11-08 (500x320)

# ------------------------------------------------------------------------------------------------
# Songs
BAG1_ID = 5
XA_FILE = 'BUST2E22.XA'
SONGS = (  # (region, source file, source channel, sectors, target file, target channel)
    ('USA', 'extracted/BAG1_USA/XA/DANCEXA1.XA', 5, 2907, XA_FILE, 0),
    ('JP', 'extracted/BAG1_JPN/XA/DANCEXA1.XA', 5, 2834, XA_FILE, 3),
)
TRACK, ALT_TRACK = 200, 203                 # USA (default) / JP: file index 25 (BUST2E22) * 8 + channel
CHART_TABLE, CHART = 0x800513DC, 0x800511FC        # USA SCUS_942.63, table [BAG1_ID]
JP_CHART_TABLE, JP_CHART = 0x8004D980, 0x8004D7A0  # JP SLPS_012.32
CHART_TIMING = (871, 7953, 292)                     # first beat, frames, beats (RESEARCH.md s3)
CHART_END = 871 + 7953
LEVEL_WINDOW = (10, 70)                     # seconds, as notes/song_volume_20261026/analyze.py
NATIVE_LEVEL = 165                          # the native default XA level (80048E70)
LEVEL_KEEP_DB = 0.5                         # within this of the native median: keep the native default


def track_of(region):
    import xa_extend
    _, _, _, _, name, channel = next(s for s in SONGS if s[0] == region)
    return xa_extend.track_of(name, channel)


def song_sectors(source, channel):
    """The source channel's audio sectors in file order (build_kelly1.song_sectors)."""
    import xa_extend
    return xa_extend.channel_audio((ROOT / source).read_bytes(), channel)


def song_placements():
    """xa_extend.PORT_SONGS hook: her two songs, each with its target file and channel."""
    out = []
    for region, source, src_ch, count, name, channel in SONGS:
        sectors = song_sectors(source, src_ch)
        if len(sectors) != count:
            raise ValueError(f'{region}: {len(sectors)} audio sectors in {source} channel {src_ch}, expected {count}')
        seconds = math.ceil(count / 18.75)
        if seconds * 60 <= CHART_END:
            raise ValueError(f'{region}: the XA ({seconds} s) must outlast her chart ({CHART_END} frames)')
        out.append(dict(file=name, channel=channel, label=f'Shorty (1G) {region}', sectors=sectors))
    assert [track_of(r) for r in ('USA', 'JP')] == [TRACK, ALT_TRACK]
    return out


def raw_chart(exe, table, address):
    """(first beat, frames, beats, sections) of a BAG1 chart; table[BAG1_ID] must point at address
    (notes/shorty1_port/research/charts.py; kelly1_stage.raw_chart)."""
    m = (ROOT / exe).read_bytes()
    word = lambda a, fmt='<I': struct.unpack_from(fmt, m, a - 0x80010000 + 0x800)[0]
    if word(table + 4 * BAG1_ID) != address:
        raise ValueError(f'{exe}: chart table [{BAG1_ID}] is {word(table + 4 * BAG1_ID):08X}, not {address:08X}')
    start, frames, beats = (word(address + 2 * k, '<H') for k in range(3))
    sections, q = [], address + 6
    while (v := word(q, '<H')) != 0xFFFF:
        sections.append((v & 0xFF, v >> 8))
        q += 2
    return start, frames, beats, sections


def song_chart():
    """Her chart (the USA one, which is the JP one too: asserted), packed as kelly1_stage.chart packs Kelly's:
    the implicit tail is a type-0 section, BAG1 type 0 -> BAG2 type 3, no intro beats. Returns (0x40 bytes,
    (start, frames, beats, sections)). The stage module (tools/shorty1_stage.py) may use this."""
    start, frames, beats, sections = raw_chart('extracted/BAG1_USA/SCUS_942.63', CHART_TABLE, CHART)
    if raw_chart('extracted/BAG1_JPN/SLPS_012.32', JP_CHART_TABLE, JP_CHART) != (start, frames, beats, sections):
        raise ValueError('JP chart differs: the alternate track needs its own chart')
    if (start, frames, beats) != CHART_TIMING:
        raise ValueError(f'chart timing {(start, frames, beats)} != {CHART_TIMING}')
    tail = beats - sum(n for n, t in sections)
    if tail:
        sections.append((tail, 0))
    from build_frida_song import _pack
    data = _pack(start, frames, beats, [(n, 3 if t == 0 else t) for n, t in sections], intro_beats=0)
    assert len(data) <= 0x40
    return data + bytes(0x40 - len(data)), (start, frames, beats, sections)


def native_median():
    """Median RMS (dBFS, 10..70 s) of the twelve native dance songs (tracks 0..11), from the measured table
    notes/song_volume_20261026/levels.json."""
    import statistics
    rows = json.loads((ROOT / 'notes/song_volume_20261026/levels.json').read_text())
    return statistics.median(r['rms_dbfs'] for r in rows if r['track'] < 12)


def measure(sectors):
    """RMS and peak (dBFS) of the decoded song over LEVEL_WINDOW (analyze.py's method)."""
    import numpy as np
    from xa_split import decode_sector
    state, parts = [[0, 0], [0, 0]], []
    rate = 37800
    for s in sectors:
        assert s[3] == 1, 'expected 4-bit stereo 37.8 kHz'
        if len(parts) * 2016 >= rate * LEVEL_WINDOW[1]:
            break
        left, right = decode_sector(s[8:2312], True, state)
        parts.append(np.stack((left, right), axis=1).astype(np.int16))
    pcm = np.concatenate(parts).astype(np.float64) / 32768
    pcm = pcm[rate * LEVEL_WINDOW[0]:rate * LEVEL_WINDOW[1]]
    return 20 * math.log10(float(np.sqrt(np.mean(pcm ** 2)))), 20 * math.log10(float(np.max(np.abs(pcm))))


def level_for(rms, median):
    """XA level entry: the native default within LEVEL_KEEP_DB of the native median (Kelly's USA song),
    else 165 scaled by the difference, capped at 255 (Pinky's, Hamm's and Kelly's JP rule)."""
    diff = median - rms
    if abs(diff) < LEVEL_KEEP_DB:
        return NATIVE_LEVEL
    return min(255, round(NATIVE_LEVEL * 10 ** (diff / 20)))


def song_report():
    """Everything the Studio song edits and the handoff need, measured from the sources."""
    median = native_median()
    _, timing = song_chart()
    out = []
    for region, source, src_ch, count, name, channel in SONGS:
        sectors = song_sectors(source, src_ch)
        rms, peak = measure(sectors)
        out.append(dict(region=region, source=f'BAG1 {region} DANCEXA1.XA channel {src_ch}', file=name,
                        channel=channel, track=track_of(region), sectors=len(sectors),
                        seconds=round(len(sectors) / 18.75, 2), duration_entry=math.ceil(len(sectors) / 18.75),
                        rms_dbfs=round(rms, 2), peak_dbfs=round(peak, 2), native_median_dbfs=round(median, 2),
                        level=level_for(rms, median)))
    return dict(chart=dict(first_beat=timing[0], frames=timing[1], beats=timing[2], sections=timing[3],
                           end=CHART_END), songs=out)


# ------------------------------------------------------------------------------------------------
# Assets and stage (Kelly's recipe; the modules tools/shorty1_assets.py and tools/shorty1_stage.py are built
# by the main port session).
def preview_tim():
    """Her stage preview as the 186x60 8bpp TIM every stage preview uses (pinky_select), stored in row 212 at
    select_variants.SHORTY1_PREVIEW."""
    import pinky_select
    return pinky_select.stage_preview_tim(PREVIEW)


def record():
    import port_registry as P
    return next(p for p in P.ROSTER if p['name'] == NAME)


def install_assets():
    import archive_dir as D
    import shorty1_assets as k
    import shorty1_stage
    path = ROOT / 'BAG2_build/generated/frida_model/BUST2.BIN'
    data = bytearray(path.read_bytes())
    rows = record()['rows']
    if record()['name_label'] != list(k.label_record()) or record()['draw_param'] != k.draw_param():
        raise ValueError('bag1_ports.json name_label / draw_param differ from the assets (shorty1_assets)')
    new = k.character_entries()
    new['stage'] = shorty1_stage.build()[0]
    if set(new) != set(rows):
        raise ValueError(f'assets {sorted(new)} != registry rows {sorted(rows)}')
    D.reserve(data)
    _, have = D.read_header(data)
    for key, row in rows.items():
        if row < D.RAM_ROWS:
            raise ValueError(f"{key}: a roster character's rows start at {D.RAM_ROWS}")
        if row < len(have) and have[row][1]:
            raise ValueError(f'{key}: row {row} is already used')
        D.put_row(data, row, new[key])
    path.write_bytes(data)
    return rows, new


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    if len(sys.argv) > 1 and sys.argv[1] == 'songs':
        report = song_report()
        (OUT / 'songs.json').write_text(json.dumps(report, indent=2) + '\n')
        print(json.dumps(report, indent=2))
        return
    import shorty1_assets as k
    rows, new = install_assets()
    report = song_report()
    (OUT / 'assets.json').write_text(json.dumps(dict(
        rows=rows, sizes={key: len(new[key]) for key in rows}, label=list(k.label_record()),
        draw_param=k.draw_param(), xa=report['songs'], chart=report['chart']), indent=2) + '\n')
    print(f'{NAME} assets appended at rows', sorted(rows.values()),
          'songs (written by tools/xa_extend.py)', [(s['region'], s['track']) for s in report['songs']])


if __name__ == '__main__':
    main()
