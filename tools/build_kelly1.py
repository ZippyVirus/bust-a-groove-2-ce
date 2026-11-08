"""Append BAG1 Kelly's assets (roster id 33, "Kelly (1G)") to the regenerated archive and install her two songs.

NEW CE port tool (2026-11-07), Burger Dog's roster recipe (tools/build_bdog.py) with Strike (BAG1)'s stage and
song steps (tools/build_strike1.py). Her packages are BAG2 Kelly's (id 4) frames with BAG1 Kelly's USA model,
clips, textures, sounds, commands and overlay routines (tools/kelly1_assets.py; C sources in decomp/kelly1).
Her rows are file-only rows from 584 up (tools/bag1_ports.json `roster`), written with archive_dir.put_row; her
record (tools/roster.py, at link time) points the RAM directory's window rows at them when she binds.
The stage is tools/kelly1_stage.py (roster stage 20). The stage preview is stored after the select variant
package in row 212 (select_variants.attach, KELLY1_PREVIEW), so it needs no row of its own.

Songs (user request 2026-11-07: import both, the USA one is the default): BAG1 song 4 is DANCEXA1.XA channel 4 on
both discs, 2349 sectors each, different recordings; the charts are identical (kelly1_stage.chart). USA -> XA
track 16 (BUST2_03.XA channel 0), JP -> XA track 19 (channel 3), the last two filler channels (notes/
character_capacity/DESIGN.md s6). Her record plays 16, or 19 while TWEAKS > SOUNDTRACK "Kelly (1G)" is JP
(roster.c alt_track). Duration and level entries are Studio edits (tools/kelly1_studio.py).
BUST2_03.XA is rebuilt from retail by bag1_fever and then gets Strike (BAG1)'s channel 1 (build_strike1), so this
runs after build_strike1 and edits the generated file in place, asserting what each channel holds.
"""
import json
import math
import struct
from pathlib import Path
import archive_dir as D
import kelly1_assets as k
import port_registry as P

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT/'BAG2_build/generated/kelly1'
NAME = 'Kelly (BAG1)'
PREVIEW = ROOT/'tools/assets/kelly1/stage_preview.png'   # supplied by the user 2026-11-07 (500x320)
XA_FILE = 'BUST2_03.XA'
SONGS = (  # (region, source file, source channel, XA track, BUST2_03 channel)
    ('USA', 'extracted/BAG1_USA/XA/DANCEXA1.XA', 4, 16, 0),
    ('JP', 'extracted/BAG1_JPN/XA/DANCEXA1.XA', 4, 19, 3),
)
XA_SECTORS = 2349
CHART_END = 558 + 6633


def record():
    return next(p for p in P.ROSTER if p['name'] == NAME)


def preview_tim():
    """Her stage preview as the 186x60 8bpp TIM every stage preview uses (pinky_select)."""
    import pinky_select
    return pinky_select.stage_preview_tim(PREVIEW)


def song_sectors(source, channel):
    src = (ROOT/source).read_bytes()
    return [src[i:i + 2336] for i in range(0, len(src), 2336) if src[i + 1] == channel and src[i + 2] & 4]


def install_songs():
    import build_frida_xa as xa
    dest = ROOT/'BAG2_build/generated/frida_model'/XA_FILE
    data = bytearray(dest.read_bytes())
    import bag1_fever
    retail = (ROOT/bag1_fever.ORIGINAL).read_bytes()
    assert len(retail) == len(data)
    out = []
    for region, source, src_ch, track, channel in SONGS:
        assert track == 2 * 8 + channel, 'BUST2_03.XA is file 2: track = 16 + channel'
        sectors = song_sectors(source, src_ch)
        positions = list(range(channel, len(data) // 2336, 8))
        assert len(sectors) == XA_SECTORS and len(sectors) <= len(positions), (region, len(sectors), len(positions))
        if any(data[p * 2336:(p + 1) * 2336] != retail[p * 2336:(p + 1) * 2336] for p in positions):
            raise ValueError(f'{XA_FILE} channel {channel} does not hold its filler: another song is installed there')
        filler = next(data[i * 2336:(i + 1) * 2336] for i in positions if not data[i * 2336 + 2] & 4)
        for n, pos in enumerate(positions):
            sector = bytearray(sectors[n] if n < len(sectors) else filler)
            sector[1] = sector[5] = channel
            struct.pack_into('<I', sector, 2332, xa.edc(sector[:2332]))
            data[pos * 2336:(pos + 1) * 2336] = sector
        seconds = math.ceil(len(sectors) / 18.75)
        assert seconds * 60 > CHART_END, 'XA must outlast her chart'
        out.append(dict(region=region, source=f'BAG1 {region} DANCEXA1.XA channel {src_ch}', file=XA_FILE,
                        track=track, channel=channel, sectors=len(sectors), duration_entry=seconds))
    dest.write_bytes(data)
    return out


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    path = ROOT/'BAG2_build/generated/frida_model/BUST2.BIN'
    data = bytearray(path.read_bytes())
    rows = record()['rows']
    if record()['name_label'] != list(k.label_record()) or record()['draw_param'] != k.draw_param():
        raise ValueError('bag1_ports.json name_label / draw_param differ from the assets (kelly1_assets)')
    new = k.character_entries()
    import kelly1_stage
    new['stage'] = kelly1_stage.build()[0]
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
    songs = install_songs()
    (OUT/'assets.json').write_text(json.dumps(dict(
        rows=rows, sizes={key: len(new[key]) for key in rows}, label=list(k.label_record()),
        draw_param=k.draw_param(), xa=songs), indent=2) + '\n')
    print(f'{NAME} assets appended at rows', sorted(rows.values()), 'songs', [(s['region'], s['track']) for s in songs])


if __name__ == '__main__':
    main()
