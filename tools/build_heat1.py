"""Append BAG1 Heat's assets (native id 23) to the regenerated archive and install his song.

NEW CE port tool (2026-11-02), Gas-O's recipe (tools/build_gaso.py). His packages are BAG2 Heat's
(id 0) frames with BAG1 Heat's model, clips, textures, sounds, commands and overlay routines
(tools/heat1_assets.py; C sources in decomp/heat1). His rows reuse retail rows that are
byte-identical P2 model copies; tools/native_tables.py points their old users at the copy they
equal (ROW_ALIASES) and gives id 23 these rows and BAG2 Heat's for everything else. BAG2 Heat
(id 0) keeps all of his own rows. The stage is tools/heat1_stage.py (stage id 17, row 230). The
stage preview is tools/assets/heat1/stage_preview.png (500x320 picture of his stage supplied by the
user 2026-11-02; no BAG1 2D art), stored after the select variant package in row 212
(select_variants.attach / HEAT1_PREVIEW), so it needs no row of its own.
"""
import json
import math
import struct
from pathlib import Path
import build_frida_model as f
import heat1_assets as h
import native_tables as nt

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT/'BAG2_build/generated/heat1'
PREVIEW = ROOT/'tools/assets/heat1/stage_preview.png'
XA_SOURCE, XA_SOURCE_CHANNEL = 'extracted/BAG1_USA/XA/DANCEXA1.XA', 0   # BAG1 song 0 (Heat), USA
XA_TRACK, XA_CHANNEL, XA_SECTORS = 24, 0, 2588    # BUST2_04.XA channel 0 = track 24 (a filler Fever copy)
CHART_FIRST, CHART_FRAMES = 816, 6565             # BAG1 USA chart 800513DC[0] (heat1_stage.py)


def preview_tim():
    """His stage preview as the 186x60 8bpp TIM every stage preview uses (pinky_select)."""
    import pinky_select
    return pinky_select.stage_preview_tim(PREVIEW)


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    path = ROOT/'BAG2_build/generated/frida_model/BUST2.BIN'
    b = bytearray(path.read_bytes()); retail = f.kids(f.BAG2_BIN.read_bytes())
    assert all(retail[a] == retail[t] for a, t in nt.ROW_ALIASES.items())
    new = h.character_entries()
    import heat1_stage
    new['stage'] = heat1_stage.build()[0]
    for key, row in nt.HEAT1_ROWS.items():
        end = (len(b) + 2047) & ~2047; b += bytes(end - len(b))
        struct.pack_into('<II', b, 8 + 8 * row, end, len(new[key])); b += new[key]
    b += bytes((-len(b)) % 2048); path.write_bytes(b)
    song = install_song()
    import bag1_fever
    bag1_fever.install_xa()                   # BAG1's Fever Time for every ported stage
    (OUT/'assets.json').write_text(json.dumps(dict(
        rows=nt.HEAT1_ROWS, sizes={k: len(new[k]) for k in nt.HEAT1_ROWS}, xa=song), indent=2) + '\n')
    print('Heat (BAG1) assets appended at rows', sorted(nt.HEAT1_ROWS.values()), 'song', song)


def install_song():
    """His USA song (BAG1 USA DANCEXA1.XA channel 0, song 0 = Heat, by request) into BUST2_04.XA
    channel 0, XA track 24 (file 3 * 8 + channel; a filler Fever copy no table plays), sector for
    sector; the rest of the channel keeps its filler sectors. Duration entry 80048CB0[24] = 139 s is
    a Studio edit (tools/heat1_studio.py)."""
    import build_frida_xa as xa
    dest = ROOT/'BAG2_build/generated/frida_model/BUST2_04.XA'
    data = bytearray(dest.read_bytes())
    src = (ROOT/XA_SOURCE).read_bytes()
    sectors = [src[i:i + 2336] for i in range(0, len(src), 2336)
               if src[i + 1] == XA_SOURCE_CHANNEL and src[i + 2] & 4]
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
    return dict(source=f'BAG1 USA DANCEXA1.XA channel {XA_SOURCE_CHANNEL}', track=XA_TRACK, channel=XA_CHANNEL,
                sectors=len(sectors), duration_entry=seconds)


if __name__ == '__main__':
    main()
