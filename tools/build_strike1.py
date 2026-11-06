"""Append BAG1 Strike's assets (native id 24) to the regenerated archive and install his song.

NEW CE port tool (2026-11-02), Heat (BAG1)'s recipe (tools/build_heat1.py). His packages are BAG2
Strike's (id 1) frames with BAG1 Strike's Japanese model, clips, textures, sounds, commands and
overlay routines (tools/strike1_assets.py; C sources in decomp/strike1). His rows reuse retail rows
whose readers now use a byte-identical twin (tools/native_tables.py STRIKE1_ROWS, evidence
notes/strike1_port/ROW_AUDIT.md); id 24 gets these rows and BAG2 Strike's for everything else. BAG2
Strike (id 1) keeps all of his own rows. The stage is tools/strike1_stage.py (stage id 18). The stage
preview is stored after the select variant package in row 212 (select_variants.attach), so it needs
no row of its own.
"""
import json
import math
import struct
from pathlib import Path
import build_frida_model as f
import strike1_assets as s
import native_tables as nt

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT/'BAG2_build/generated/strike1'
PREVIEW = ROOT/'tools/assets/strike1/stage_preview.png'
# BAG1 song 1 (Strike), Japanese version by request (2026-11-02)
XA_SOURCE, XA_SOURCE_CHANNEL = 'extracted/BAG1_JPN/XA/DANCEXA1.XA', 1
XA_FILE = 'BUST2_03.XA'
XA_TRACK, XA_CHANNEL, XA_SECTORS = 17, 1, 2476    # BUST2_03.XA channel 1 = track 17 (a filler Fever copy)
CHART_FIRST, CHART_FRAMES = 920, 6264             # BAG1 JP chart 8004D980[1] (SLPS_012.32 8004D748)


def preview_tim():
    """His stage preview as the 186x60 8bpp TIM every stage preview uses (pinky_select)."""
    import pinky_select
    return pinky_select.stage_preview_tim(PREVIEW)


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    path = ROOT/'BAG2_build/generated/frida_model/BUST2.BIN'
    b = bytearray(path.read_bytes()); retail = f.kids(f.BAG2_BIN.read_bytes())
    assert all(retail[a] == retail[t] for a, t in nt.ROW_ALIASES.items())
    new = s.character_entries()
    import strike1_stage
    new['stage'] = strike1_stage.build()[0]
    for key, row in nt.STRIKE1_ROWS.items():
        end = (len(b) + 2047) & ~2047; b += bytes(end - len(b))
        struct.pack_into('<II', b, 8 + 8 * row, end, len(new[key])); b += new[key]
    b += bytes((-len(b)) % 2048); path.write_bytes(b)
    song = install_song()
    (OUT/'assets.json').write_text(json.dumps(dict(
        rows=nt.STRIKE1_ROWS, sizes={k: len(new[k]) for k in nt.STRIKE1_ROWS}, xa=song), indent=2) + '\n')
    print('Strike (BAG1) assets appended at rows', sorted(nt.STRIKE1_ROWS.values()), 'song', song)


def song_sectors():
    src = (ROOT/XA_SOURCE).read_bytes()
    return [src[i:i + 2336] for i in range(0, len(src), 2336)
            if src[i + 1] == XA_SOURCE_CHANNEL and src[i + 2] & 4]


def install_song():
    """His JP song (BAG1 JP DANCEXA1.XA channel 1, song 1 = Strike) into BUST2_03.XA channel 1, XA
    track 17 (file 2 * 8 + channel; a filler Fever copy no table plays), sector for sector; the rest
    of the channel keeps its filler sectors. BUST2_03.XA is first rewritten by bag1_fever (retail plus
    BAG1's Fever Time in channel 6), so that runs here first. Duration entry 80048CB0[17] is a Studio
    edit (tools/strike1_studio.py)."""
    import bag1_fever
    import build_frida_xa as xa
    bag1_fever.install_xa()
    dest = ROOT/'BAG2_build/generated/frida_model'/XA_FILE
    data = bytearray(dest.read_bytes())
    sectors = song_sectors()
    positions = list(range(XA_CHANNEL, len(data) // 2336, 8))
    assert len(sectors) == XA_SECTORS and len(sectors) <= len(positions), len(sectors)
    filler = next(data[i * 2336:(i + 1) * 2336] for i in positions if not data[i * 2336 + 2] & 4)
    for k, pos in enumerate(positions):
        sector = bytearray(sectors[k] if k < len(sectors) else filler)
        sector[1] = sector[5] = XA_CHANNEL
        struct.pack_into('<I', sector, 2332, xa.edc(sector[:2332]))
        data[pos * 2336:(pos + 1) * 2336] = sector
    dest.write_bytes(data)
    seconds = math.ceil(len(sectors) / 18.75)
    assert seconds * 60 > CHART_FIRST + CHART_FRAMES, 'XA must outlast his chart'
    return dict(source=f'BAG1 JP DANCEXA1.XA channel {XA_SOURCE_CHANNEL}', file=XA_FILE, track=XA_TRACK,
                channel=XA_CHANNEL, sectors=len(sectors), duration_entry=seconds)


if __name__ == '__main__':
    main()
