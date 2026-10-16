"""Audit the USA character-select icon table and proposed atlas space.

Read-only with respect to the game files. Writes evidence JSON and an SVG map.
Run: python tools/bag2icons.py --out notes/icon_research
No third-party Python packages are required.
"""
import argparse
import hashlib
import json
from pathlib import Path
import struct

from bpe import decompress
from bust2inv import table

BASE = 0x8008F6C0
UV_TABLE = 0x80096A30
EXTRA_UVS = [(112, 144), (156, 144), (200, 144), (112, 172), (156, 172)]


def child(data, index):
    off, size = table(data)[index]
    return data[off:off + size]


def rects_for_tim(data, index):
    flags = struct.unpack_from('<I', data, 4)[0]
    pos = 8
    result = []
    if flags & 8:
        size, x, y, w, h = struct.unpack_from('<I4H', data, pos)
        result.append(dict(index=index, kind='clut', x=x, y=y, w=w, h=h))
        pos += size
    _, x, y, w, h = struct.unpack_from('<I4H', data, pos)
    result.append(dict(index=index, kind='pixels', x=x, y=y, w=w, h=h,
                       bpp=[4, 8, 16, 24][flags & 3]))
    return result


def overlaps(a, b):
    return (a['x'] < b['x'] + b['w'] and b['x'] < a['x'] + a['w']
            and a['y'] < b['y'] + b['h'] and b['y'] < a['y'] + a['h'])


def audit(archive):
    data = archive.read_bytes()
    entry5_off, _ = table(data)[5]
    overlay = child(data, 5)[12:]
    package = decompress(child(data, 13))
    icon_tim = child(package, 1)
    assert struct.unpack_from('<I', icon_tim, 4)[0] == 8
    uv = [list(struct.unpack_from('4B', overlay, UV_TABLE - BASE + i * 4))
          for i in range(18)]
    assert all(v == [44, 140, 44, 28] for v in uv[12:])
    rects = []
    for i in range(1, len(table(package))):
        rects.extend(rects_for_tim(child(package, i), i))
    original = next(r for r in rects if r['index'] == 1 and r['kind'] == 'pixels')
    assert [original[k] for k in ('x', 'y', 'w', 'h')] == [512, 256, 22, 224]
    slots = []
    for i, (u, v) in enumerate(EXTRA_UVS, 13):
        rect = dict(x=512 + u // 4, y=256 + v, w=11, h=28)
        hits = [r for r in rects if overlaps(rect, r)]
        assert not hits, (i, hits)
        slots.append(dict(character_id=i, uv=[u, v, 44, 28], vram=rect,
                          table_address=f'0x{UV_TABLE + i * 4:08X}',
                          archive_offset=f'0x{entry5_off + 12 + UV_TABLE - BASE + i * 4:X}'))
    expanded = dict(original, w=61)
    return dict(
        scope='USA source archive, static analysis; runtime VRAM not verified',
        source=str(archive.resolve()), source_md5=hashlib.md5(data).hexdigest(),
        overlay_entry=5, overlay_archive_offset=f'0x{entry5_off:X}',
        uv_table_address=f'0x{UV_TABLE:08X}',
        uv_table_archive_offset=f'0x{entry5_off + 12 + UV_TABLE - BASE:X}',
        original_uv_table=uv,
        proposed_uv_table=uv[:13] + [slot['uv'] for slot in slots],
        shared_slot=dict(character_id=12, uv=[44, 140, 44, 28],
                         note='Replace the artwork in the original question-mark cell.'),
        extra_slots=slots, entry13_tim_rectangles=rects,
        original_tim_bytes=len(icon_tim), proposed_tim_bytes=64 + 244 * 224 // 2,
        expanded_tim_pixel_dimensions=[244, 224],
        expanded_tim_vram=expanded,
        later_uploads_intersecting_expanded_tim=[r for r in rects
            if r['index'] != 1 and overlaps(expanded, r)],
        unpacked_entry13_bytes=len(package),
        original_compressed_entry13_bytes=len(child(data, 13)))


def write_svg(report, path):
    # Map one 4-bit page in texture-pixel coordinates, not VRAM word coordinates.
    scale = 3
    lines = ['<svg xmlns="http://www.w3.org/2000/svg" width="880" height="900" viewBox="0 0 880 900">',
             '<rect width="880" height="900" fill="#111827"/>',
             '<g font-family="sans-serif" fill="#f9fafb">',
             '<text x="24" y="30" font-size="19">Character-select texture page at VRAM (512,256)</text>',
             '<text x="24" y="53" font-size="13">Grid coordinates are texture pixels. Static TIM-header audit.</text>']
    for r in report['entry13_tim_rectangles']:
        x, y = (r['x'] - 512) * 4, r['y'] - 256
        w, h = r['w'] * 4, r['h']
        if w == 0 or h == 0 or x >= 256 or y >= 256 or x + w <= 0 or y + h <= 0:
            continue
        x0, y0 = max(0, x), max(0, y)
        w0, h0 = min(256, x + w) - x0, min(256, y + h) - y0
        color = '#475569' if r['kind'] == 'pixels' else '#92400e'
        lines.append(f'<rect x="{24+x0*scale}" y="{76+y0*scale}" width="{w0*scale}" height="{h0*scale}" fill="{color}" stroke="#94a3b8"/>')
        if w0 >= 14 and h0 >= 10:
            lines.append(f'<text x="{28+x0*scale}" y="{91+y0*scale}" font-size="12">TIM {r["index"]}</text>')
    for slot in report['extra_slots']:
        u, v, w, h = slot['uv']
        lines.append(f'<rect x="{24+u*scale}" y="{76+v*scale}" width="{w*scale}" height="{h*scale}" fill="#166534" stroke="#86efac"/>')
        lines.append(f'<text x="{29+u*scale}" y="{96+v*scale}" font-size="14">ID {slot["character_id"]}</text>')
    lines.extend(['<text x="24" y="870" font-size="14">Gray: existing pixels. Brown: palettes. Green: five proposed extra icons.</text>', '</g></svg>'])
    path.write_text('\n'.join(lines), encoding='utf-8')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--archive', type=Path, default=Path(__file__).resolve().parent.parent / 'extracted/USA/BUST2.BIN')
    parser.add_argument('--out', type=Path, required=True)
    args = parser.parse_args()
    report = audit(args.archive)
    args.out.mkdir(parents=True, exist_ok=True)
    (args.out / 'audit.json').write_text(json.dumps(report, indent=2) + '\n', encoding='utf-8')
    write_svg(report, args.out / 'vram_plan.svg')
    print(f'18 icon records at {report["uv_table_address"]}; IDs 12-17 share (44,140,44,28).')
    print('Five proposed extra slots do not overlap any entry-13 TIM pixels or palettes.')
    print(f'Proposed TIM 1: 88x224 -> 244x224; {report["original_tim_bytes"]} -> {report["proposed_tim_bytes"]} bytes.')
    print(f'Evidence written to {args.out.resolve()}')


if __name__ == '__main__':
    main()
