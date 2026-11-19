"""Where the candidate disc's sectors go, and what a lossless re-layout of the XA audio would save (2026-11-18).

Reads a built image (2352-byte sectors) straight from its ISO 9660 directory: nothing is built or changed.
For every XA file it counts, per channel, the audio sectors that carry sound (not all-zero ADPCM data) and the row of
the last one. A file costs 8 sectors per row for its longest channel; a channel that ends earlier, or holds nothing,
still occupies its sector in every row.

    python notes/arcade_songs_20261118/research/disc_space.py [image.bin] [out.json]
"""
import json
import struct
import sys
from pathlib import Path

RAW = 2352
DEFAULT = Path('C:/Bust a Groove 2 CE/BAG2_build/candidate/BAG2CE_USA.bin')


class Image:
    def __init__(self, path):
        self.f = open(path, 'rb')
        self.sectors = Path(path).stat().st_size // RAW

    def raw(self, lba, n=1):
        self.f.seek(lba * RAW)
        return self.f.read(n * RAW)

    def data(self, lba):                      # mode 2 form 1 user data
        return self.raw(lba)[24:24 + 2048]


def walk(img, lba, size, prefix=''):
    out = []
    blob = b''.join(img.data(lba + i) for i in range((size + 2047) // 2048))
    o = 0
    while o < size:
        n = blob[o]
        if n == 0:
            o = (o // 2048 + 1) * 2048
            continue
        ext, ln = struct.unpack_from('<I4xI', blob, o + 2)
        flags, nl = blob[o + 25], blob[o + 32]
        name = blob[o + 33:o + 33 + nl]
        if name not in (b'\0', b'\1'):
            nm = name.decode().split(';')[0]
            if flags & 2:
                out += walk(img, ext, ln, prefix + nm + '/')
            else:
                out.append((prefix + nm, ext, ln))
        o += n
    return out


def xa_channels(img, lba, sectors):
    """Per channel: [sounding sectors, row after the last sounding sector, sectors labelled with the channel]."""
    ch = {}
    for i in range(sectors):
        s = img.raw(lba + i)
        _, chan, sub, _ = s[16:20]
        c = ch.setdefault(chan, [0, 0, 0])
        c[2] += 1
        if sub & 0x04 and any(s[24:24 + 2304]):          # audio sector with a non-zero sound group
            c[0] += 1
            c[1] = i // 8 + 1
    return ch


def main():
    path = Path(sys.argv[1]) if len(sys.argv) > 1 else DEFAULT
    img = Image(path)
    pvd = img.data(16)
    root_lba, root_len = struct.unpack_from('<I4xI', pvd, 156 + 2)
    files = sorted(walk(img, root_lba, root_len), key=lambda f: f[1])
    # mixed-mode files: the directory size is sectors * 2048, the extent is whole sectors
    ends = [f[1] for f in files[1:]] + [img.sectors]
    report = {'image': str(path), 'sectors': img.sectors, 'files': [], 'xa': []}
    print(f'{path.name}: {img.sectors} sectors; 74 min free {333000 - img.sectors}, 80 min free {360000 - img.sectors}')
    tracks = []
    for (name, lba, size), nxt in zip(files, ends):
        sectors = (size + 2047) // 2048
        report['files'].append(dict(name=name, lba=lba, sectors=sectors))
        if not name.endswith('.XA'):
            print(f'  {name:18s} lba {lba:6d} sectors {sectors:6d}')
            continue
        ch = xa_channels(img, lba, sectors)
        rows = sectors // 8
        sounding = sum(c[0] for c in ch.values())
        row = dict(name=name, sectors=sectors, rows=rows, sounding=sounding,
                   channels={c: dict(sounding=v[0], end_row=v[1]) for c, v in sorted(ch.items())})
        report['xa'].append(row)
        ends_txt = ' '.join(f'{ch.get(c, [0, 0, 0])[1]:5d}' for c in range(8))
        print(f'  {name:18s} lba {lba:6d} sectors {sectors:6d} rows {rows:5d} sounding {sounding:6d} ({100 * sounding / sectors:5.1f} %)  end rows {ends_txt}')
        for c, v in ch.items():
            if v[0] and c < 8:
                tracks.append((name, c, v[1]))
    xa_total = sum(r['sectors'] for r in report['xa'])
    xa_sound = sum(r['sounding'] for r in report['xa'])
    other = sum(f['sectors'] for f in report['files'] if not f['name'].endswith('.XA'))
    print(f'XA files {xa_total} sectors, of which {xa_sound} carry sound: {xa_total - xa_sound} are silence or filler')
    print(f'other files {other} sectors; directory, system area and end guard {img.sectors - xa_total - other}')
    # Floor 1: keep whole channels starting at row 0, regroup them by length (8 a file): 8 * the longest of each group
    rows = sorted((t[2] for t in tracks), reverse=True)
    regroup = sum(8 * rows[i] for i in range(0, len(rows), 8))
    # Floor 2: every recording placed anywhere (start row per track): the recordings' own rows plus a guard each
    for guard in (0, 30, 150):
        packed = sum(r + guard for r in rows)
        print(f'recordings {len(rows)}: rows end to end with a {guard}-row guard each = {packed} sectors (saves {xa_total - packed})')
    print(f'regrouped by length, 8 channels a file, all starting at row 0 = {regroup} sectors (saves {xa_total - regroup})')
    report.update(xa_sectors=xa_total, xa_sounding=xa_sound, recordings=len(rows), regroup_sectors=regroup,
                  packed_sectors_guard30=sum(r + 30 for r in rows), track_rows=sorted(tracks, key=lambda t: -t[2]))
    if len(sys.argv) > 2:
        Path(sys.argv[2]).write_text(json.dumps(report, indent=1) + '\n')


if __name__ == '__main__':
    main()
