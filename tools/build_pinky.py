"""Append Pinky's character assets (native id 21) to the regenerated archive.

Her packages are Kelly's (BAG2 id 4) with Pinky's model, clips, textures and sounds; the
overlay routines are C (decomp/pinky/overlay/pinky_overlay.c). Her rows reuse retail rows
that are byte-identical P2 model copies; tools/native_tables.py points their old users at
the copy they equal (ROW_ALIASES) and gives id 21 these rows and Kelly's for everything
else. Not ported yet: stage, song, fever routine, tarot-card attack effect, select/VS name
lettering and select portrait (supplied art needed; no BAG1 2D art).
"""
import json
import struct
import pinky_env
import pinky_assets as p
import native_tables as nt
import pinky_stage


def main():
    p.OUT.mkdir(parents=True, exist_ok=True)
    path = pinky_env.MAIN/'BAG2_build/generated/frida_model/BUST2.BIN'
    b = bytearray(path.read_bytes()); retail = p.f.kids(p.f.BAG2_BIN.read_bytes())
    assert all(retail[a] == retail[t] for a, t in nt.ROW_ALIASES.items())
    new = p.character_entries()
    new['stage'] = pinky_stage.build()[0]
    import pinky_select
    new['preview'] = pinky_select.stage_preview_tim()   # user-supplied, row 156
    for key, row in nt.PINKY_ROWS.items():
        end = (len(b) + 2047) & ~2047; b += bytes(end - len(b))
        struct.pack_into('<II', b, 8 + 8 * row, end, len(new[key])); b += new[key]
    b += bytes((-len(b)) % 2048); path.write_bytes(b)
    song = install_song()
    (p.OUT/'assets.json').write_text(json.dumps(dict(
        rows=nt.PINKY_ROWS, sizes={k: len(new[k]) for k in nt.PINKY_ROWS}, xa=song), indent=2) + '\n')
    print('Pinky assets appended at rows', sorted(nt.PINKY_ROWS.values()), 'song', song)


def install_song():
    """Her Japanese song (BAG1 JPN DANCEXA1.XA channel 6, by request) into BUST2_04.XA channel 2,
    XA track 26 (file 3 * 8 + channel), sector for sector; the rest of the channel keeps its
    filler sectors. Duration entry 80048CB0[26] = 145 s is a Studio edit (ceil(sectors / 18.75))."""
    import math
    import build_frida_xa as xa
    src_channel, channel = 6, 2
    dest = pinky_env.MAIN/'BAG2_build/generated/frida_model/BUST2_04.XA'
    data = bytearray(dest.read_bytes())
    src = (pinky_env.MAIN/'extracted/BAG1_JPN/XA/DANCEXA1.XA').read_bytes()
    sectors = [src[i:i + 2336] for i in range(0, len(src), 2336) if src[i + 1] == src_channel and src[i + 2] & 4]
    positions = list(range(channel, len(data) // 2336, 8))
    assert len(sectors) == 2718 and len(sectors) <= len(positions)
    filler = next(data[i * 2336:(i + 1) * 2336] for i in positions if not data[i * 2336 + 2] & 4)
    for k, pos in enumerate(positions):
        sector = bytearray(sectors[k] if k < len(sectors) else filler)
        sector[1] = sector[5] = channel
        struct.pack_into('<I', sector, 2332, xa.edc(sector[:2332]))
        data[pos * 2336:(pos + 1) * 2336] = sector
    dest.write_bytes(data)
    seconds = math.ceil(len(sectors) / 18.75)
    assert seconds * 60 > 600 + 7670, 'XA must outlast her chart (first beat 600, 7670 frames)'
    return dict(source='BAG1 JPN DANCEXA1.XA channel 6', track=26, channel=channel,
                sectors=len(sectors), duration_entry=seconds)


if __name__ == '__main__':
    main()
