"""Test build for the disc-space work (2026-11-12): the finished candidate, relinked with the archive compacted
and written without DUMMY.BIN. NEW CE tool, test only.

It does not run the generators: it takes the candidate's own prelink files (the gate checks that files/ is their
relink) and its other disc files, so the only differences from the candidate are the two changes under test.

    python tools/multi_llm.py run --resource build -- python notes/disc_compact_20261112/build_test.py snapshot
    python tools/multi_llm.py run --resource build -- python notes/disc_compact_20261112/build_test.py build

snapshot  copy the candidate's prelink/, files/, XML and BUILD.json to <test>/base, and hash every file in its image
build     relink base/prelink twice (compaction off: must equal base/files; compaction on), compare, write the image
"""
import hashlib
import json
import shutil
import struct
import subprocess
import sys
import xml.etree.ElementTree as ET
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT/'tools'))
CANDIDATE = ROOT/'BAG2_build/candidate'
TEST = ROOT/'BAG2_build/tests/disc-compact-20261112'
BASE = TEST/'base'
NAMES = ('SLUS_011.59', 'BUST2.BIN')


def sha(path):
    h = hashlib.sha256()
    with open(path, 'rb') as f:
        for block in iter(lambda: f.read(1 << 20), b''):
            h.update(block)
    return h.hexdigest()


def image_files(path):
    """{name: (lba, sectors, sha256 of its raw 2352-byte sectors' user area)} of a raw mode-2 image."""
    out = {}
    with open(path, 'rb') as f:
        def sector(lba, raw=False):
            f.seek(lba * 2352 + (16 if raw else 24))
            return f.read(2336 if raw else 2048)

        def walk(lba, size, prefix):
            data = b''.join(sector(lba + i) for i in range((size + 2047) // 2048))
            i = 0
            while i < len(data):
                n = data[i]
                if not n:
                    i = (i // 2048 + 1) * 2048
                    continue
                rec = data[i:i + n]
                i += n
                name = rec[33:33 + rec[32]]
                if name in (b'\0', b'\1'):
                    continue
                at, length = struct.unpack_from('<I', rec, 2)[0], struct.unpack_from('<I', rec, 10)[0]
                label = prefix + name.decode().split(';')[0]
                if rec[25] & 2:
                    walk(at, length, label + '/')
                else:
                    h = hashlib.sha256()
                    count = (length + 2047) // 2048
                    for k in range(count):              # subheader + data: covers XA/STR form-2 sectors too
                        h.update(sector(at + k, raw=True))
                    out[label] = (at, count, h.hexdigest())
        root = sector(16)[156:190]
        walk(struct.unpack_from('<I', root, 2)[0], struct.unpack_from('<I', root, 10)[0], '')
    return out


def snapshot():
    receipt = json.loads((CANDIDATE/'BUILD.json').read_text())
    before = sha(CANDIDATE/'BAG2CE_USA.bin')
    if receipt['BAG2CE_USA.bin'] != before:
        raise SystemExit('candidate image does not match its BUILD.json: a build is running or failed')
    for sub in ('prelink', 'files'):
        (BASE/sub).mkdir(parents=True, exist_ok=True)
        for n in NAMES:
            shutil.copyfile(CANDIDATE/sub/n, BASE/sub/n)
    for n in ('BAG2CE_USA.xml', 'BUILD.json', 'MANIFEST.txt'):
        shutil.copyfile(CANDIDATE/n, BASE/n)
    files = image_files(CANDIDATE/'BAG2CE_USA.bin')
    if sha(CANDIDATE/'BAG2CE_USA.bin') != before:
        raise SystemExit('candidate changed while it was copied')
    (BASE/'IMAGE_FILES.json').write_text(json.dumps(dict(bin_sha256=before, files=files), indent=1))
    print('snapshot of candidate', before[:16], 'sectors', (CANDIDATE/'BAG2CE_USA.bin').stat().st_size // 2352)


def relink(compact, out):
    import archive_dir
    import relayout
    real = archive_dir.compact
    if not compact:
        archive_dir.compact = lambda data: 0
    try:
        out.mkdir(parents=True, exist_ok=True)
        relayout.apply({n: BASE/'prelink'/n for n in NAMES}, {n: out/n for n in NAMES})
    finally:
        archive_dir.compact = real


def compare_archives(old, new):
    """Every row's sector span must be the same bytes; record rows may differ only in directory entries."""
    import archive_dir as D
    import roster
    oc, orows = D.read_header(old)
    nc, nrows = D.read_header(new)
    if oc != nc:
        raise SystemExit(f'row count {oc} -> {nc}')
    span = lambda size: (size + 2047) & ~2047
    records = range(roster.RECORD_FIRST_ROW, roster.RECORD_FIRST_ROW + roster.RECORD_ROWS)
    covered, same, changed = 0, 0, []
    for row, ((oo, osz), (no, nsz)) in enumerate(zip(orows, nrows)):
        if osz != nsz:
            raise SystemExit(f'row {row}: size {osz} -> {nsz}')
        if not osz:
            if (oo, osz) != (no, nsz):
                raise SystemExit(f'row {row}: empty entry changed')
            continue
        covered += span(nsz)
        a, b = old[oo:oo + span(osz)], new[no:no + span(nsz)]
        a += bytes(span(osz) - len(a))
        if a == b:
            same += 1
        elif row in records:
            changed.append(row)
        else:
            raise SystemExit(f'row {row}: bytes differ')
    # a record: same header fields and blocks, except the 4-byte directory entries (stage, window rows)
    window = range(D.DIR_START + roster.WINDOW * 4, D.DIR_START + D.RAM_ROWS * 4)
    for row in changed:
        (oo, osz), (no, _) = orows[row], nrows[row]
        ohead, oblocks = roster.parse_record(old[oo:oo + osz])
        nhead, nblocks = roster.parse_record(new[no:no + osz])
        if {k: v for k, v in ohead.items() if k != 'stage'} != {k: v for k, v in nhead.items() if k != 'stage'}:
            raise SystemExit(f'record row {row}: header differs')
        for side in range(2):
            if len(oblocks[side]) != len(nblocks[side]):
                raise SystemExit(f'record row {row}: block count differs')
            for (od, ob), (nd, nb) in zip(oblocks[side], nblocks[side]):
                if od != nd or len(ob) != len(nb) or (ob != nb and od not in window):
                    raise SystemExit(f'record row {row}: block {od:08X} differs outside the window rows')
                if ob != nb:                    # entries: u16 sector, u16 size; only sectors may move
                    for k in range(0, len(ob), 4):
                        if ob[k + 2:k + 4] != nb[k + 2:k + 4]:
                            raise SystemExit(f'record row {row}: a window entry changed size')
    ends = max(o + span(s) for o, s in nrows if s)
    if ends != len(new) or covered + D.HEADER_ROOM != len(new):
        raise SystemExit(f'gaps remain: rows cover {covered}, header {D.HEADER_ROOM}, file {len(new)}')
    return dict(rows=oc, identical_rows=same, record_rows_with_moved_sectors=changed,
                old_sectors=len(old) // 2048, new_sectors=len(new) // 2048)


def build():
    import build as B
    plain, packed = TEST/'relink_plain', TEST/'files'
    relink(False, plain)
    for n in NAMES:
        if (plain/n).read_bytes() != (BASE/'files'/n).read_bytes():
            raise SystemExit(f'{n}: this worktree does not reproduce the candidate relink; compare the sources first')
    print('baseline: relink without compaction equals the candidate files')
    shutil.rmtree(plain)
    relink(True, packed)
    if (packed/'SLUS_011.59').read_bytes() != (BASE/'files/SLUS_011.59').read_bytes():
        raise SystemExit('the executable changed')
    report = compare_archives((BASE/'files/BUST2.BIN').read_bytes(), (packed/'BUST2.BIN').read_bytes())
    print('archive:', report)
    (TEST/'prelink').mkdir(exist_ok=True)
    for n in NAMES:
        shutil.copyfile(BASE/'prelink'/n, TEST/'prelink'/n)
    # every other file comes from where the candidate took it
    copies = {}
    tree = ET.parse(BASE/'BAG2CE_USA.xml')

    def walk(node, rel):
        for child in node:
            if child.tag == 'file':
                copies[rel + child.get('name')] = child.get('source')
            elif child.tag == 'dir':
                walk(child, rel + child.get('name') + '/')
    for dt in tree.getroot().iter('directory_tree'):
        walk(dt, '')
    for n in NAMES:
        copies[n] = str(packed/n)
    src = ROOT/'extracted/USA'
    B.write_xml(str(ROOT/'extracted/USA.xml'), 'USA', str(src), copies, str(TEST/'BAG2CE_USA.xml'), slim=True)
    out_bin, out_cue = TEST/'BAG2CE_USA.bin', TEST/'BAG2CE_USA.cue'
    subprocess.run([str(ROOT/'mkpsxiso.exe'), '-y', '-q', '-o', str(out_bin), '-c', str(out_cue),
                    str(TEST/'BAG2CE_USA.xml')], check=True)
    base = json.loads((BASE/'IMAGE_FILES.json').read_text())
    now = image_files(out_bin)
    gone = sorted(set(base['files']) - set(now))
    differ = sorted(n for n in now if n not in base['files'] or base['files'][n][2] != now[n][2])
    if gone != ['DUMMY.BIN'] or differ != ['BUST2.BIN']:
        raise SystemExit(f'image files: missing {gone}, different {differ}')
    sectors = out_bin.stat().st_size // 2352
    report.update(base_bin_sha256=base['bin_sha256'], bin_sha256=sha(out_bin), image_sectors=sectors,
                  base_image_sectors=(max(a + c for a, c, _ in base['files'].values()) + 150),
                  files_identical_to_base=len(now) - 1, removed_files=gone,
                  last_file=max(now.items(), key=lambda kv: kv[1][0])[0],
                  free_74min=333000 - sectors, free_80min=360000 - sectors)
    (TEST/'DISC_COMPACT.json').write_text(json.dumps(report, indent=2) + '\n')
    print(json.dumps(report, indent=2))


if __name__ == '__main__':
    {'snapshot': snapshot, 'build': build}[sys.argv[1]]()
