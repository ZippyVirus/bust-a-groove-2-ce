"""Append BAG1 Robo-Z's assets (roster id 38, "Robo-Z (1G)") to the regenerated archive and provide his song.

NEW CE port tool (2026-11-13), Kitty-N (1G)'s recipe (tools/build_kittyn1.py). His packages are BAG2 Robo-Z Gold's
(id 11) frames with BAG1 Robo-Z's USA model, clips, textures, sounds, commands and overlay routines
(tools/robo1_assets.py); the stage is tools/robo1_stage.py (roster stage 25). His rows are file-only rows from 624 up
(tools/bag1_ports.json `roster`), written with archive_dir.put_row. Decisions: notes/robo1_port/PLAN.md.

Song (user answer 2026-11-13: US only): BAG1 song 11 is DANCEXA2.XA channel 3, USA "FLY'N TO YOUR SOUL" 2479
audio sectors (132.21 s). The JP recording differs (57 equal sectors) and is not imported. Chart USA 800513DC[11] =
8005128C (the JP chart 8004D830 is equal): first beat 818, 6768 frames, 264 beats, 15 sections.

  USA -> XA track 198 = BUST2E21.XA channel 6

Why BUST2E21 channel 6: Kitty-N (1G) extended BUST2E21 to 8 x 3000 rows (24,000 sectors) for her channels 1/3 and
left channel 6 eligible (xa_extend.py channels; not a channel 2/4/5/7 an ending soundtrack move lands on, not an
ending-theme channel). 2479 sectors fit its 3000 rows: no disc growth.

The song file is written by tools/xa_extend.py (generate(), PORT_SONGS); this module only names the placement
(song_placements()). Duration and level entries are Studio edits (tools/robo1_studio.song_edits()).

    python tools/build_robo1.py songs    # check the source, chart and level; print the song report
"""
import json
import math
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))

OUT = ROOT / 'BAG2_build/generated/robo1'
NAME = 'Robo-Z (BAG1)'
PREVIEW = ROOT / 'tools/assets/robo1/stage_preview.png'     # supplied by the user 2026-11-13 (500x320)

# ------------------------------------------------------------------------------------------------
# Songs
BAG1_ID = 11
XA_FILE = 'BUST2E21.XA'
SONGS = (  # (region, source file, source channel, sectors, target file, target channel)
    ('USA', 'extracted/BAG1_USA/XA/DANCEXA2.XA', 3, 2479, XA_FILE, 6),
)
TRACK = 198                                 # file index 24 (BUST2E21) * 8 + channel 6
CHARTS = {  # region: (exe, chart table, chart [BAG1_ID], (first beat, frames, beats))
    'USA': ('extracted/BAG1_USA/SCUS_942.63', 0x800513DC, 0x8005128C, (818, 6768, 264)),
}
SECTIONS = [(32, 0), (16, 1), (16, 2), (8, 1), (8, 2), (8, 1), (8, 2), (64, 0), (8, 2), (8, 1), (8, 2), (8, 1), (32, 0),
            (16, 1), (16, 2)]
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
    """xa_extend.PORT_SONGS hook: his song with its target file and channel."""
    out = []
    for region, source, src_ch, count, name, channel in SONGS:
        sectors = song_sectors(source, src_ch)
        if len(sectors) != count:
            raise ValueError(f'{region}: {len(sectors)} audio sectors in {source} channel {src_ch}, expected {count}')
        seconds = math.ceil(count / 18.75)
        if seconds * 60 <= chart_end(region):
            raise ValueError(f'{region}: the XA ({seconds} s) must outlast his chart ({chart_end(region)} frames)')
        out.append(dict(file=name, channel=channel, label=f'Robo-Z (1G) {region}', sectors=sectors))
    assert [track_of(r) for r in ('USA',)] == [TRACK]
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
    """His chart (USA; the JP table entry is equal), packed as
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
    return dict(chart=charts['USA'], charts=charts, songs=out)


# ------------------------------------------------------------------------------------------------
# Assets and stage (Kitty-N (1G)'s recipe; tools/robo1_assets.py, tools/robo1_overlay.py, tools/robo1_stage.py).
def preview_tim():
    """His stage preview as the 186x60 8bpp TIM every stage preview uses (pinky_select), stored in row 212 at
    select_variants.ROBO1_PREVIEW."""
    import pinky_select
    return pinky_select.stage_preview_tim(PREVIEW)


def record():
    import port_registry as P
    return next(p for p in P.ROSTER if p['name'] == NAME)


def install_assets():
    import archive_dir as D
    import robo1_assets as k
    import robo1_stage
    path = ROOT / 'BAG2_build/generated/frida_model/BUST2.BIN'
    data = bytearray(path.read_bytes())
    rows = record()['rows']
    if record()['name_label'] != list(k.label_record()) or record()['draw_param'] != k.draw_param():
        raise ValueError('bag1_ports.json name_label / draw_param differ from the assets (robo1_assets)')
    new = k.character_entries()
    new['stage'] = robo1_stage.build()[0]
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
    import robo1_assets as k
    rows, new = install_assets()
    report = song_report()
    (OUT / 'assets.json').write_text(json.dumps(dict(
        rows=rows, sizes={key: len(new[key]) for key in rows}, label=list(k.label_record()),
        draw_param=k.draw_param(), xa=report['songs'], chart=report['chart']), indent=2) + '\n')
    print(f'{NAME} assets appended at rows', sorted(rows.values()),
          'songs (written by tools/xa_extend.py)', [(s['region'], s['track']) for s in report['songs']])


if __name__ == '__main__':
    main()
