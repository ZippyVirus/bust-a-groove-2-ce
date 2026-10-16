"""Read-only USA title-logo and proposed subtitle-panel audit.

Run: python tools/bag2title.py --out notes/title_research
Uses only the Python standard library and existing project parsers.
"""
import argparse
import json
from pathlib import Path
import struct

from bag2icons import child, overlaps, rects_for_tim
from bust2inv import table


def audit(path):
    raw = path.read_bytes()
    overlay = child(raw, 2)[12:]
    base = 0x8008F6C0
    assert struct.unpack_from('<H', overlay, 0x8009C788 - base)[0] == 14
    title = child(raw, 14)
    assert len(table(title)) == 7
    rects = []
    # Include common menu/font banks conservatively, without asserting that all
    # are resident simultaneously on the title screen.
    for entry in [0, 7, 8, 14]:
        data = child(raw, entry)
        for i in range(len(table(data))):
            tim = child(data, i)
            if tim[:4] == b'\x10\0\0\0':
                rects.extend(dict(r, entry=entry) for r in rects_for_tim(tim, i))
    panels = [dict(x=704, y=184, w=44, h=50),
              dict(x=768, y=184, w=44, h=50)]
    palettes = [dict(x=768, y=240, w=16, h=1),
                dict(x=768, y=241, w=16, h=1)]
    proposed = panels + palettes
    for i, rect in enumerate(proposed):
        assert not any(overlaps(rect, other) for other in rects), rect
        assert not any(overlaps(rect, other) for other in proposed[:i]), rect
    for panel in panels:
        assert (panel['x'] % 64) * 4 + 176 <= 256
        assert panel['y'] + panel['h'] <= 256
    expected = {0x800991DC: '32001024', 0x8009A264: '32001324',
                0x8009A3C0: '32001024'}
    for address, value in expected.items():
        assert overlay[address - base:address - base + 4].hex() == value
    source = []
    for i in [2, 3]:
        tim = child(title, i)
        source.append(dict(child=i, byte_length=len(tim),
                           rectangles=rects_for_tim(tim, i)))
    return dict(scope='Static source-file audit; runtime unverified',
                source=str(path.resolve()), existing_logo=source,
                drawn_logo=dict(left=[105, 25, 176, 50],
                                right=[281, 25, 135, 50],
                                note='Settled title draw path; animated paths also exist.'),
                first_menu_y=104, new_panel_pixel_dimensions=[176, 50],
                proposed_vram_word_rectangles=panels,
                proposed_clut_rectangles=palettes,
                checked_archive_entries=[0, 7, 8, 14],
                checked_rectangles=rects,
                two_new_tims_bytes=2 * (64 + 176 * 50 // 2),
                dfs_table_growth_bytes=16,
                proposed_entry14_growth_bytes=8944,
                entry14_padding_bytes=table(raw)[15][0] - sum(table(raw)[14]))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--archive', type=Path,
                        default=Path(__file__).resolve().parent.parent / 'extracted/USA/BUST2.BIN')
    parser.add_argument('--out', type=Path, required=True)
    args = parser.parse_args()
    result = audit(args.archive)
    args.out.mkdir(parents=True, exist_ok=True)
    (args.out / 'audit.json').write_text(json.dumps(result, indent=2) + '\n', encoding='utf-8')
    print('Verified original title source and three logo-height constants.')
    print('Two proposed 176x50 uploads and two palettes clear TIMs in banks 0,7,8,14.')
    print('Settled logo: y=25..74. First menu item: y=104. Usable gap: 29 pixels.')
    print('Adding two TIMs grows entry 14 by 8944 bytes before any extra code/data.')
    print('Runtime VRAM, loader hooks, drawing hooks, and transitions still require verification.')


if __name__ == '__main__':
    main()
