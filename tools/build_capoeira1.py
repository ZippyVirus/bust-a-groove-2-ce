"""Append BAG1 Capoeira's assets (roster id 37, "Capoeira (1G)") to the regenerated archive and provide his two songs.

NEW CE port tool (2026-11-13), Kitty-N (1G)'s recipe (tools/build_kittyn1.py). His packages are BAG2 Capoeira's
(id 10) frames with BAG1 Capoeira's USA model (both aliens), clips, textures, sounds, commands and overlay routines
(tools/capoeira1_assets.py); the stage is tools/capoeira1_stage.py (roster stage 24). His rows are file-only rows from
616 up (tools/bag1_ports.json `roster`), written with archive_dir.put_row. Decisions: notes/capoeira1_port/PLAN.md.

Songs (user request 2026-11-13: "Port both American and Japanese tracks"; US the default, as the earlier ports):
BAG1 song 10 is DANCEXA2.XA channel 2 on both discs: USA "Capoeira" 3231 audio sectors (172.32 s), JP "Uwasa no
Capoeira" 3139 (167.41 s). **One chart**: USA 800513DC[10] = 80051274 and JP 8004D980[10] = 8004D818 hold the same
chart (first beat 650, 8355 frames, 256 beats, eight sections + tail), so the JP track needs no chart switch.

  USA -> XA track 179 = BUST2E19.XA channel 3 (default)
  JP  -> XA track 182 = BUST2E19.XA channel 6 (TWEAKS > SOUNDTRACK "CAPOEIRA (1G)" JP; record alt_track)

Why BUST2E19: a 173 s song needs ceil(173 * 18.75) + 150 = 3394 rows. BUST2E21's free channel 6 has 3000 rows (24,000
sectors), too short for the USA song. Of the files with two or more eligible channels (xa_extend.py channels:
E19 3/6, E20 0/3/6, E22/E23/E24 three each, E21 one free) every one grows to 8 x 3394 = 27,152 sectors; E19 (3152
sectors) has exactly two eligible channels, so it costs +24,000 and leaves E20's three channels and E21 ch 6 for later
songs. Channels 3 and 6 are not moved by the ending music lists (2/4/5/7), and the ending-theme report does not list
them.

The song files are written by tools/xa_extend.py (generate(), PORT_SONGS); this module only names the placements
(song_placements()). Duration and level entries are Studio edits (tools/capoeira1_studio.song_edits()).

    python tools/build_capoeira1.py songs    # check the sources, chart and levels; print the song report
"""
import json
import math
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))

OUT = ROOT / 'BAG2_build/generated/capoeira1'
NAME = 'Capoeira (BAG1)'
PREVIEW = ROOT / 'tools/assets/capoeira1/stage_preview.png'   # supplied by the user 2026-11-13 (500x320)

# ------------------------------------------------------------------------------------------------
# Songs
BAG1_ID = 10
XA_FILE = 'BUST2E19.XA'
SONGS = (  # (region, source file, source channel, sectors, target file, target channel)
    ('USA', 'extracted/BAG1_USA/XA/DANCEXA2.XA', 2, 3231, XA_FILE, 3),
    ('JP', 'extracted/BAG1_JPN/XA/DANCEXA2.XA', 2, 3139, XA_FILE, 6),
)
TRACK, ALT_TRACK = 179, 182                 # USA (default) / JP: file index 22 (BUST2E19) * 8 + channel
CHARTS = {  # region: (exe, chart table, chart [BAG1_ID], (first beat, frames, beats)); the two are equal
    'USA': ('extracted/BAG1_USA/SCUS_942.63', 0x800513DC, 0x80051274, (650, 8355, 256)),
    'JP': ('extracted/BAG1_JPN/SLPS_012.32', 0x8004D980, 0x8004D818, (650, 8355, 256)),
}
SECTIONS = [(64, 0), (16, 1), (16, 2), (32, 0), (16, 2), (16, 1), (8, 2), (8, 1)]
LEVEL_WINDOW = (10, 70)                     # seconds, as notes/song_volume_20261026/analyze.py
NATIVE_LEVEL = 165                          # the native default XA level (80048E70)
LEVEL_KEEP_DB = 0.5                         # within this of the native median: keep the native default


def chart_end(region):
    start, frames, _ = CHARTS[region][3]
    return start + frames


def track_of(region):
    import xa_extend
    _, _, _, _, name, channel = next(s for s in SONGS if s[0] == region)
    return xa_extend.track_of(name, channel)


def song_sectors(source, channel):
    """The source channel's audio sectors in file order (build_kelly1.song_sectors)."""
    import xa_extend
    return xa_extend.channel_audio((ROOT / source).read_bytes(), channel)


def song_placements():
    """xa_extend.PORT_SONGS hook: his two songs, each with its target file and channel."""
    out = []
    for region, source, src_ch, count, name, channel in SONGS:
        sectors = song_sectors(source, src_ch)
        if len(sectors) != count:
            raise ValueError(f'{region}: {len(sectors)} audio sectors in {source} channel {src_ch}, expected {count}')
        seconds = math.ceil(count / 18.75)
        if seconds * 60 <= chart_end(region):
            raise ValueError(f'{region}: the XA ({seconds} s) must outlast his chart ({chart_end(region)} frames)')
        out.append(dict(file=name, channel=channel, label=f'Capoeira (1G) {region}', sectors=sectors))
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


def song_chart(region='USA'):
    """His chart of one region (the regions' charts are identical: song_report asserts it), packed as
    kelly1_stage.chart packs Kelly's: the implicit tail is a type-0 section, BAG1 type 0 -> BAG2 type 3, no intro
    beats. Returns (0x40 bytes, (start, frames, beats, sections))."""
    exe, table, address, timing = CHARTS[region]
    start, frames, beats, sections = raw_chart(exe, table, address)
    if (start, frames, beats) != timing or sections != SECTIONS:
        raise ValueError(f'{region} chart {(start, frames, beats, sections)} != {timing} {SECTIONS}')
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
    out, charts = [], {}
    for region, source, src_ch, count, name, channel in SONGS:
        sectors = song_sectors(source, src_ch)
        rms, peak = measure(sectors)
        _, timing = song_chart(region)
        charts[region] = dict(first_beat=timing[0], frames=timing[1], beats=timing[2], sections=timing[3],
                              end=chart_end(region))
        out.append(dict(region=region, source=f'BAG1 {region} DANCEXA2.XA channel {src_ch}', file=name,
                        channel=channel, track=track_of(region), sectors=len(sectors),
                        seconds=round(len(sectors) / 18.75, 2), duration_entry=math.ceil(len(sectors) / 18.75),
                        rms_dbfs=round(rms, 2), peak_dbfs=round(peak, 2), native_median_dbfs=round(median, 2),
                        level=level_for(rms, median)))
    assert charts['USA'] == charts['JP'], 'one chart for both songs'
    return dict(chart=charts['USA'], charts=charts, songs=out)


# ------------------------------------------------------------------------------------------------
# Assets and stage (Kitty-N's recipe; tools/capoeira1_assets.py, tools/capoeira1_overlay.py, tools/capoeira1_stage.py).
def preview_tim():
    """His stage preview as the 186x60 8bpp TIM every stage preview uses (pinky_select), stored in row 212 at
    select_variants.CAPOEIRA1_PREVIEW."""
    import pinky_select
    return pinky_select.stage_preview_tim(PREVIEW)


def record():
    import port_registry as P
    return next(p for p in P.ROSTER if p['name'] == NAME)


def install_assets():
    import archive_dir as D
    import capoeira1_assets as k
    import capoeira1_stage
    path = ROOT / 'BAG2_build/generated/frida_model/BUST2.BIN'
    data = bytearray(path.read_bytes())
    rows = record()['rows']
    if record()['name_label'] != list(k.label_record()) or record()['draw_param'] != k.draw_param():
        raise ValueError('bag1_ports.json name_label / draw_param differ from the assets (capoeira1_assets)')
    new = k.character_entries()
    new['stage'] = capoeira1_stage.build()[0]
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
    import capoeira1_assets as k
    rows, new = install_assets()
    report = song_report()
    (OUT / 'assets.json').write_text(json.dumps(dict(
        rows=rows, sizes={key: len(new[key]) for key in rows}, label=list(k.label_record()),
        draw_param=k.draw_param(), xa=report['songs'], chart=report['chart']), indent=2) + '\n')
    print(f'{NAME} assets appended at rows', sorted(rows.values()),
          'songs (written by tools/xa_extend.py)', [(s['region'], s['track']) for s in report['songs']])


if __name__ == '__main__':
    main()
