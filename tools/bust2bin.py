"""bust2bin.py: list or extract the entries of Bust a Groove 2's BUST2.BIN archive.

Format (verified on USA and JPN discs):
    0x00  "DF2_"          magic
    0x04  u32 count       number of entries
    0x08  count x {u32 offset, u32 size}   little-endian, byte offsets into BUST2.BIN
Entries are contiguous and start on 2048-byte boundaries.

Usage:
    python tools\\bust2bin.py list    <BUST2.BIN>
    python tools\\bust2bin.py extract <BUST2.BIN> <outdir>
    python tools\\bust2bin.py compare <USA BUST2.BIN> <JPN BUST2.BIN>

This tool only reads BUST2.BIN; it never modifies it.
"""
import sys, os, struct, hashlib, collections


def read_table(data):
    if data[:4] != b'DF2_':
        raise SystemExit(f"not a DF2_ archive (magic = {data[:4]!r})")
    count = struct.unpack_from('<I', data, 4)[0]
    entries = []
    for i in range(count):
        off, size = struct.unpack_from('<II', data, 8 + 8 * i)
        entries.append((i, off, size))
    return entries


def magic(data, off):
    m = data[off:off + 4]
    return m.decode('ascii') if all(32 <= b < 127 for b in m) else m.hex()


def cmd_list(path):
    data = open(path, 'rb').read()
    entries = read_table(data)
    kinds = collections.Counter()
    print(f"{'#':>4}  {'offset':>10}  {'size':>10}  magic")
    for i, off, size in entries:
        k = magic(data, off)
        kinds[k] += 1
        print(f"{i:4d}  0x{off:08X}  {size:10d}  {k}")
    print(f"\n{len(entries)} entries. Magic counts: " + ", ".join(f"{k}={n}" for k, n in kinds.most_common()))


def cmd_extract(path, outdir):
    data = open(path, 'rb').read()
    os.makedirs(outdir, exist_ok=True)
    for i, off, size in read_table(data):
        k = magic(data, off)
        name = os.path.join(outdir, f"{i:04d}_{k}.bin")
        with open(name, 'wb') as f:
            f.write(data[off:off + size])
    print(f"extracted {len(read_table(data))} entries to {outdir}")


def cmd_compare(path_a, path_b):
    """Match entries between two archives by content hash."""
    out = []
    tables = []
    for p in (path_a, path_b):
        data = open(p, 'rb').read()
        hashes = {}
        rows = []
        for i, off, size in read_table(data):
            h = hashlib.md5(data[off:off + size]).hexdigest()
            rows.append((i, size, magic(data, off), h))
            hashes.setdefault(h, []).append(i)
        tables.append((rows, hashes))
    (ra, ha), (rb, hb) = tables
    same = sum(1 for _, _, _, h in ra if h in hb)
    print(f"A: {len(ra)} entries, B: {len(rb)} entries")
    print(f"A entries with an identical copy somewhere in B: {same}")
    print(f"A-only entries: {len(ra) - same}")
    print(f"B-only entries: {sum(1 for _, _, _, h in rb if h not in ha)}")
    print("\nA-only (first 40):")
    shown = 0
    for i, size, k, h in ra:
        if h not in hb and shown < 40:
            print(f"  A#{i:4d}  {k:6s} {size:9d} bytes")
            shown += 1


if __name__ == '__main__':
    if len(sys.argv) >= 3 and sys.argv[1] == 'list':
        cmd_list(sys.argv[2])
    elif len(sys.argv) >= 4 and sys.argv[1] == 'extract':
        cmd_extract(sys.argv[2], sys.argv[3])
    elif len(sys.argv) >= 4 and sys.argv[1] == 'compare':
        cmd_compare(sys.argv[2], sys.argv[3])
    else:
        print(__doc__)
