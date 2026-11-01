"""Append Gas-O's assets (native id 22) to the regenerated archive and install his song.

His packages are Bi-O's (BAG2 id 9) frames with Gas-O's model, prop, clips, textures, sounds,
commands and overlay routines (tools/gaso_assets.py; C sources in decomp/gaso). His rows reuse
retail rows that are byte-identical P2 model copies; tools/native_tables.py points their old users
at the copy they equal (ROW_ALIASES) and gives id 22 these rows and Bi-O's for everything else.
The stage is tools/gaso_stage.py; the stage preview is tools/assets/gaso/stage_preview.png (500x320
picture of his stage supplied by the user 2026-10-30; no BAG1 2D art).
"""
import json
import math
import struct
from pathlib import Path
import build_frida_model as f
import gaso_assets as g
import native_tables as nt

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT/'BAG2_build/generated/gaso'
PREVIEW = ROOT/'tools/assets/gaso/stage_preview.png'


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    path = ROOT/'BAG2_build/generated/frida_model/BUST2.BIN'
    b = bytearray(path.read_bytes()); retail = f.kids(f.BAG2_BIN.read_bytes())
    assert all(retail[a] == retail[t] for a, t in nt.ROW_ALIASES.items())
    new = g.character_entries()
    import gaso_stage
    new['stage'] = gaso_stage.build()[0]
    import pinky_select
    import gaso_select
    new['preview'] = gaso_select.preview_row(pinky_select.stage_preview_tim(PREVIEW))   # + select label
    import select_variants          # + the character-select variant package (row 212 = select extras)
    new['preview'] = select_variants.attach(new['preview'])
    assert len(new['preview']) <= 0x800F8CF8 - 0x800C7800, 'preview must fit its load buffer'
    for key, row in nt.GASO_ROWS.items():
        end = (len(b) + 2047) & ~2047; b += bytes(end - len(b))
        struct.pack_into('<II', b, 8 + 8 * row, end, len(new[key])); b += new[key]
    b += bytes((-len(b)) % 2048); path.write_bytes(b)
    song = install_song()
    (OUT/'assets.json').write_text(json.dumps(dict(
        rows=nt.GASO_ROWS, sizes={k: len(new[k]) for k in nt.GASO_ROWS}, xa=song), indent=2) + '\n')
    print('Gas-O assets appended at rows', sorted(nt.GASO_ROWS.values()), 'song', song)


def install_song():
    """His USA song (BAG1 USA DANCEXA2.XA channel 1, by request) into BUST2_04.XA channel 1, XA
    track 25 (file 3 * 8 + channel; a filler Fever copy no table plays), sector for sector; the rest
    of the channel keeps its filler sectors. Duration entry 80048CB0[25] = 153 s is a Studio edit
    (tools/gaso_studio.py)."""
    import build_frida_xa as xa
    src_channel, channel = 1, 1
    dest = ROOT/'BAG2_build/generated/frida_model/BUST2_04.XA'
    data = bytearray(dest.read_bytes())
    src = (ROOT/'extracted/BAG1_USA/XA/DANCEXA2.XA').read_bytes()
    sectors = [src[i:i + 2336] for i in range(0, len(src), 2336) if src[i + 1] == src_channel and src[i + 2] & 4]
    positions = list(range(channel, len(data) // 2336, 8))
    assert len(sectors) == 2867 and len(sectors) <= len(positions)
    filler = next(data[i * 2336:(i + 1) * 2336] for i in positions if not data[i * 2336 + 2] & 4)
    for k, pos in enumerate(positions):
        sector = bytearray(sectors[k] if k < len(sectors) else filler)
        sector[1] = sector[5] = channel
        struct.pack_into('<I', sector, 2332, xa.edc(sector[:2332]))
        data[pos * 2336:(pos + 1) * 2336] = sector
    dest.write_bytes(data)
    seconds = math.ceil(len(sectors) / 18.75)
    assert seconds * 60 > 612 + 8204, 'XA must outlast his chart (first beat 612, 8204 frames)'
    return dict(source='BAG1 USA DANCEXA2.XA channel 1', track=25, channel=channel,
                sectors=len(sectors), duration_entry=seconds)


if __name__ == '__main__':
    main()
