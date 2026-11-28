"""Real-hardware disc layout for the CE image (NEW CE, 2026-11-27; not retail logic).

Why: an SCPH-30001 PS2 (Tonyhax) could not start the opening movie from an 80-minute CD-R. Early PS2
drives (SCPH-10000..39004) seek with a table made for the PS1's designed ~71-minute density; on denser
CD-Rs long seeks overshoot outward and fail when they land past the burned area (psx80mp /
Tonyhax International docs). Retail BAG2 kept its data under 55 minutes and burned DUMMY.BIN
(13,500 sectors) plus a 150-sector gap after the last file. The 2026-11-12 compaction replaced that
with a 900-sector guard, and the movie, the last file, ended at 71:02. See
notes/disc_71min_20261127/HANDOFF.md.

Rules (docs/BUILD_WORKFLOW.md "Disc size limit"); 80-minute CD-Rs are the primary burn target (user, 2026-11-27):
  * every game file ends by 71:00:00 absolute (DATA_LIMIT_SECTORS image sectors), and
  * each image adds burned padding after the last file: the 80-minute image is padded to 79:30
    (END_80_SECTORS, at least 27,000 sectors = psx80mp's 6 minutes); the main image (emulators and
    74-minute CD-Rs) gets retail's 13,500 sectors.
  Estimate behind the 80-minute numbers (not measured): a drive that assumes standard density overshoots by up
  to the density ratio, about 80/71 = 1.13, so a seek aimed at 71:00 lands near 80:00.

Steps (tools/build.py calls arrange() on the mkpsxiso XML and finish() on the image it builds):
  1. arrange(): the STR directory (opening movie) is placed right after BUST2.BIN, so the movie's seek
     is short and lands in the best-read part of the disc. Inside XA, the files normal play reads (every
     soundtrack song and retail tracks 0..31, through the CE track map) come first and the files only the
     endings read go last, so stage music stays well inside the disc. The game finds every file with
     CdSearchFile, so the physical order is free. DUMMY.BIN and the <dummy> guard are dropped.
  2. finish(): files whose sectors are byte-identical share one extent (BUST2E23.XA and BUST2E24.XA
     are the same file); the duplicates must be the last files on the disc. Their directory records
     point at the kept copy and their sectors are cut.
  3. finish() writes the padding sectors (valid Mode 2 zero sectors, like mkpsxiso's dummy), sets the
     volume size, regenerates EDC/ECC of every changed sector, and writes the 80-minute variant.
  4. The limits above are checked; a build that breaks them fails.
"""
import hashlib, json, os, shutil, struct
import numpy as np
from disc_audit import edc, ecc_form1, SECTOR, SYNC

PREGAP = 150
DATA_LIMIT_SECTORS = 71 * 60 * 75 - PREGAP            # 319,350: last file ends by 71:00:00
END_80_SECTORS = 79 * 4500 + 30 * 75 - PREGAP         # 357,600: the 80-minute image ends at 79:30
MEDIA = {
    '74': dict(capacity=74 * 60 * 75 - PREGAP, pad=13_500, suffix=''),
    '80': dict(capacity=80 * 60 * 75 - PREGAP, pad=27_000, suffix='_80MIN', end=END_80_SECTORS),
}
DROPPED_FILES = ('DUMMY.BIN',)
INNER_DIRS = ('STR',)          # placed right after BUST2.BIN
INNER_AFTER = 'BUST2.BIN'


XA_FILES = ['BUST2_01.XA', 'BUST2_02.XA', 'BUST2_03.XA', 'BUST2_04.XA'] + [f'BUST2E{i:02d}.XA' for i in range(1, 25)]


def play_files():
    """XA files normal play reads: the physical file of every soundtrack song and of retail tracks 0..31
    (title, select, Fever Time, announcer, credits), through the CE logical -> physical track map."""
    import soundtrack_songs, xa_track_map
    table = xa_track_map.final_table()            # after the XA regroup (tools/xa_regroup.py)
    tracks = set(soundtrack_songs.tracks()) | set(range(32))
    return {XA_FILES[table[t] >> 3] for t in tracks}


def arrange(directory_tree):
    """Reorder one mkpsxiso <directory_tree> in place (see module notes)."""
    dt = directory_tree
    for child in [c for c in dt if c.tag == 'file' and c.get('name') in DROPPED_FILES]:
        dt.remove(child)
    for child in [c for c in dt if c.tag == 'dummy']:
        dt.remove(child)
    anchor = next(c for c in dt if c.tag == 'file' and c.get('name') == INNER_AFTER)
    for name in reversed(INNER_DIRS):
        d = next(c for c in dt if c.tag == 'dir' and c.get('name') == name)
        dt.remove(d)
        dt.insert(list(dt).index(anchor) + 1, d)
    xa = next(c for c in dt if c.tag == 'dir' and c.get('name') == 'XA')
    play = play_files()
    kids = list(xa)
    names = [c.get('name') for c in kids]
    assert sorted(names) == sorted(XA_FILES) and play <= set(names), (names, play)
    for c in kids:
        xa.remove(c)
    for c in [c for c in kids if c.get('name') in play] + [c for c in kids if c.get('name') not in play]:
        xa.append(c)


def _bcd(v):
    return ((v // 10) << 4) | (v % 10)


def _header(lba):
    a = lba + PREGAP
    return bytes([_bcd(a // 4500), _bcd(a // 75 % 60), _bcd(a % 75), 2])


def _reencode_form1(sector):
    """sector: bytearray(2352) of a Mode 2 Form 1 sector; recompute EDC and P/Q ECC in place."""
    s = np.frombuffer(bytes(sector), dtype=np.uint8).reshape(1, SECTOR)
    sector[0x818:0x81C] = struct.pack('<I', int(edc(s[:, 0x10:0x818])[0]))
    s = np.frombuffer(bytes(sector), dtype=np.uint8).reshape(1, SECTOR)
    sector[0x81C:0x930] = ecc_form1(s)[0].tobytes()


def _pad_block(first_lba, count):
    out = np.zeros((count, SECTOR), dtype=np.uint8)
    out[:, :12] = np.frombuffer(SYNC, dtype=np.uint8)
    for i in range(count):
        out[i, 12:16] = np.frombuffer(_header(first_lba + i), dtype=np.uint8)
    return out.tobytes()


def _walk(f):
    """ISO 9660 walk: [(path, lba, size, record_sector_lba, record_offset)]."""
    def user(lba):
        f.seek(lba * SECTOR + 24)
        return f.read(2048)
    pvd = user(16)
    assert pvd[1:6] == b'CD001', 'no primary volume descriptor at sector 16'
    out = []

    def walk(lba, size, prefix):
        for s in range((size + 2047) // 2048):
            d = user(lba + s)
            p = 0
            while p < 2048 and d[p]:
                ln = d[p]
                ext, dsz = struct.unpack_from('<I', d, p + 2)[0], struct.unpack_from('<I', d, p + 10)[0]
                flags, nl = d[p + 25], d[p + 32]
                name = d[p + 33:p + 33 + nl]
                if name not in (b'\x00', b'\x01'):
                    name = name.decode('ascii').split(';')[0]
                    if flags & 2:
                        walk(ext, dsz, prefix + name + '/')
                    else:
                        out.append((prefix + name, ext, dsz, lba + s, p))
                p += ln
    walk(struct.unpack_from('<I', pvd, 158)[0], struct.unpack_from('<I', pvd, 166)[0], '')
    return out


def _file_digest(f, lba, n):
    h = hashlib.sha256()
    for i in range(n):
        f.seek((lba + i) * SECTOR + 16)       # subheader onward: independent of the sector address
        h.update(f.read(SECTOR - 16))
    return h.hexdigest()


def _rewrite_sector(f, lba, edit):
    f.seek(lba * SECTOR)
    sec = bytearray(f.read(SECTOR))
    assert sec[0x12] & 0x20 == 0, f'sector {lba} is not Form 1'
    edit(sec)
    _reencode_form1(sec)
    f.seek(lba * SECTOR)
    f.write(sec)


def _set_volume_size(f, total):
    def edit(sec):
        struct.pack_into('<I', sec, 24 + 80, total)
        struct.pack_into('>I', sec, 24 + 84, total)
    _rewrite_sector(f, 16, edit)


def finish(image, cue, out_dir):
    """Share duplicate files, pad, write the 80-minute variant, check the limits. Returns the receipt."""
    with open(image, 'r+b') as f:
        entries = _walk(f)
        files = sorted(entries, key=lambda e: e[1])
        groups = {}
        for path, lba, size, rs, ro in files:
            n = (size + 2047) // 2048
            groups.setdefault((size, _file_digest(f, lba, n)), []).append((path, lba, size, rs, ro))
        shared = []
        for same in groups.values():
            keep = same[0]
            for dup in same[1:]:
                shared.append((dup, keep))
        cut_from = min((d[1] for d, _ in shared), default=None)
        data_end = max(lba + (size + 2047) // 2048 for path, lba, size, rs, ro in files)
        if shared:
            dup_lbas = sorted((d[1], d[1] + (d[2] + 2047) // 2048) for d, _ in shared)
            pos = dup_lbas[0][0]
            for a, b in dup_lbas:
                assert a == pos, 'shared duplicates must be the last files on the disc'
                pos = b
            assert pos == data_end, 'shared duplicates must be the last files on the disc'
            for (path, lba, size, rs, ro), (kpath, klba, ksize, krs, kro) in shared:
                def edit(sec, ro=ro, klba=klba):
                    struct.pack_into('<I', sec, 24 + ro + 2, klba)
                    struct.pack_into('>I', sec, 24 + ro + 6, klba)
                _rewrite_sector(f, rs, edit)
            data_end = cut_from
        if data_end > DATA_LIMIT_SECTORS:
            raise SystemExit(
                f'disc layout: game data ends at sector {data_end:,}, past the 71:00 limit '
                f'({DATA_LIMIT_SECTORS:,}) by {data_end - DATA_LIMIT_SECTORS:,} sectors. Real PS1/PS2 drives '
                f'need the data inside 71 minutes plus burned padding (docs/BUILD_WORKFLOW.md "Disc size limit"). '
                f'Free space before adding content; never shrink the padding to make room.')
        f.truncate(data_end * SECTOR)
        pad = MEDIA['74']['pad']
        f.seek(data_end * SECTOR)
        f.write(_pad_block(data_end, pad))
        _set_volume_size(f, data_end + pad)
    receipt = {'data_end_sectors': data_end, 'data_limit_sectors': DATA_LIMIT_SECTORS,
               'data_headroom_sectors': DATA_LIMIT_SECTORS - data_end,
               'shared_extents': {d[0]: k[0] for d, k in shared},
               'inner_dirs': list(INNER_DIRS),
               'order': [path for path, lba, size, rs, ro in files if path not in {d[0] for d, _ in shared}],
               'play_files_end_sectors': max(lba + (size + 2047) // 2048 for path, lba, size, rs, ro in files
                                             if not path.startswith('XA/') or path[3:] in play_files()),
               'images': {}}
    for media, spec in MEDIA.items():
        if spec.get('end'):
            spec = dict(spec, pad=max(spec['pad'], spec['end'] - data_end))
        total = data_end + spec['pad']
        if total > spec['capacity']:
            raise SystemExit(f'disc layout: {media}-minute image is {total:,} sectors, '
                             f'over its {spec["capacity"]:,}-sector disc')
        base = os.path.splitext(os.path.basename(image))[0] + spec['suffix']
        path = os.path.join(out_dir, base + '.bin')
        cue_path = os.path.join(out_dir, base + '.cue')
        if spec['suffix']:
            shutil.copyfile(image, path)
            with open(path, 'r+b') as f:
                extra = spec['pad'] - MEDIA['74']['pad']
                assert extra >= 0
                f.seek(0, os.SEEK_END)
                f.write(_pad_block(data_end + MEDIA['74']['pad'], extra))
                _set_volume_size(f, total)
            with open(cue, encoding='ascii') as src, open(cue_path, 'w', encoding='ascii', newline='') as dst:
                dst.write(src.read().replace(os.path.basename(image), base + '.bin'))
        size = os.path.getsize(path) // SECTOR
        assert size == total, (path, size, total)
        receipt['images'][media] = {'bin': os.path.basename(path), 'cue': os.path.basename(cue_path),
                                    'sectors': total, 'pad_sectors': spec['pad'],
                                    'minutes': round((total + PREGAP) / 4500, 2),
                                    'capacity_sectors': spec['capacity']}
    with open(os.path.join(out_dir, 'DISC_LAYOUT.json'), 'w') as fh:
        json.dump(receipt, fh, indent=2)
        fh.write('\n')
    print(f"disc layout: data ends at {data_end:,} sectors "
          f"({DATA_LIMIT_SECTORS - data_end:,} below the 71:00 limit); "
          + ', '.join(f"{m}-min image {r['sectors']:,}" for m, r in receipt['images'].items()))
    return receipt
