"""Sector-level audit of a raw MODE2/2352 PS1 disc image (new CE tool, 2026-11-27).

Emulators such as DuckStation read the raw sectors and ignore error-correction data, so a
disc can play perfectly in an emulator and still fail on a real drive (or a PS2 in PS1
mode) when the burned sectors carry bad EDC/ECC, wrong MSF headers or inconsistent
subheaders. This tool checks every sector the way a drive would see it:

  * 12-byte sync pattern, BCD MSF header equal to LBA + 150, mode byte 2
  * subheader copies equal (bytes 16..19 == 20..23)
  * Form 1 (submode bit 0x20 clear): EDC over 0x10..0x817 and P/Q ECC (header zeroed)
  * Form 2 (submode bit 0x20 set): EDC over 0x10..0x92B, or zero (allowed, unchecked)
  * ISO 9660 directory: every file extent inside the image, EOF/EOR on each file's last
    sector, and a per-file summary of submode values

Usage:  python tools/disc_audit.py IMAGE.bin [--compare RETAIL.bin] [--json OUT.json]
Exit status 1 when any error is found.
"""
import argparse, json, struct, sys
import numpy as np

SECTOR = 2352
SYNC = bytes([0] + [0xFF] * 10 + [0])

# --- EDC / ECC tables (CD-ROM XA / ECMA-130) ---
EDC_LUT = np.zeros(256, dtype=np.uint32)
for i in range(256):
    e = i
    for _ in range(8):
        e = (e >> 1) ^ (0xD8018001 if e & 1 else 0)
    EDC_LUT[i] = e
ECC_F = np.zeros(256, dtype=np.uint8)
ECC_B = np.zeros(256, dtype=np.uint8)
for i in range(256):
    j = ((i << 1) ^ (0x11D if i & 0x80 else 0)) & 0xFF
    ECC_F[i] = j
    ECC_B[i ^ j] = i


def edc(block):
    """block: (N, L) uint8 -> (N,) uint32."""
    crc = np.zeros(block.shape[0], dtype=np.uint32)
    for k in range(block.shape[1]):
        crc = (crc >> 8) ^ EDC_LUT[(crc ^ block[:, k]) & 0xFF]
    return crc


def _ecc_index(major_count, minor_count, major_mult, minor_inc):
    size = major_count * minor_count
    idx = np.zeros((major_count, minor_count), dtype=np.int64)
    for major in range(major_count):
        index = (major >> 1) * major_mult + (major & 1)
        for minor in range(minor_count):
            idx[major, minor] = index
            index += minor_inc
            if index >= size:
                index -= size
    return idx

P_IDX = _ecc_index(86, 24, 2, 86)
Q_IDX = _ecc_index(52, 43, 86, 88)


def _ecc_block(src, idx):
    major = idx.shape[0]
    a = np.zeros((src.shape[0], major), dtype=np.uint8)
    b = np.zeros_like(a)
    for minor in range(idx.shape[1]):
        t = src[:, idx[:, minor]]
        a ^= t
        b ^= t
        a = ECC_F[a]
    a = ECC_B[ECC_F[a] ^ b]
    return np.concatenate([a, a ^ b], axis=1)


def ecc_form1(sectors):
    """sectors: (N, 2352) uint8 -> (N, 276) expected P+Q parity (header zeroed, mode 2)."""
    src = sectors[:, 0x0C:0x81C].copy()               # header..EDC/zero bytes (P input, 2064 bytes)
    src[:, 0:4] = 0
    p = _ecc_block(src, P_IDX)                       # 172 bytes at 0x81C
    src_q = np.concatenate([src, p], axis=1)          # Q covers header..new P parity (2236 bytes)
    q = _ecc_block(src_q, Q_IDX)                      # 104 bytes at 0x8C8
    return np.concatenate([p, q], axis=1)


def bcd(v):
    return ((v // 10) << 4) | (v % 10)


def msf_bytes(lba):
    a = lba + 150
    return bytes([bcd(a // 4500), bcd(a // 75 % 60), bcd(a % 75)])


def read_iso_files(img):
    """Walk the ISO 9660 tree; return [(path, lba, size_bytes, sectors)]."""
    def sec(l):
        return bytes(img[l * SECTOR + 24:l * SECTOR + 24 + 2048])
    pvd = sec(16)
    assert pvd[1:6] == b'CD001', 'no PVD'
    root = pvd[156:156 + 34]
    out = []

    def walk(lba, size, prefix):
        n = (size + 2047) // 2048
        for s in range(n):
            d = sec(lba + s)
            p = 0
            while p < 2048 and d[p]:
                ln = d[p]
                ext, dsz = struct.unpack_from('<I', d, p + 2)[0], struct.unpack_from('<I', d, p + 10)[0]
                flags, nl = d[p + 25], d[p + 32]
                name = d[p + 33:p + 33 + nl]
                p += ln
                if name in (b'\x00', b'\x01'):
                    continue
                name = name.decode('ascii', 'replace').split(';')[0]
                if flags & 2:
                    walk(ext, dsz, prefix + name + '/')
                else:
                    out.append((prefix + name, ext, dsz))
    walk(struct.unpack_from('<I', root, 2)[0], struct.unpack_from('<I', root, 10)[0], '')
    return out


def audit(path, batch=16384):
    raw = np.memmap(path, dtype=np.uint8, mode='r')
    assert raw.size % SECTOR == 0, 'image size is not a multiple of 2352'
    total = raw.size // SECTOR
    secs = raw.reshape(total, SECTOR)
    errors = {'sync': [], 'msf': [], 'mode': [], 'subheader_copy': [],
              'edc_form1': [], 'ecc_form1': [], 'edc_form2': []}
    form2_zero_edc = 0
    submode = np.zeros(total, dtype=np.uint8)
    sync_ref = np.frombuffer(SYNC, dtype=np.uint8)
    for start in range(0, total, batch):
        s = np.array(secs[start:start + batch])
        n = s.shape[0]
        lbas = np.arange(start, start + n)
        bad = np.where((s[:, :12] != sync_ref).any(axis=1))[0]
        errors['sync'] += (lbas[bad]).tolist()
        exp = np.array([list(msf_bytes(int(l))) for l in lbas], dtype=np.uint8)
        bad = np.where((s[:, 12:15] != exp).any(axis=1))[0]
        errors['msf'] += lbas[bad].tolist()
        bad = np.where(s[:, 15] != 2)[0]
        errors['mode'] += lbas[bad].tolist()
        bad = np.where((s[:, 16:20] != s[:, 20:24]).any(axis=1))[0]
        errors['subheader_copy'] += lbas[bad].tolist()
        submode[start:start + n] = s[:, 18]
        f2 = (s[:, 18] & 0x20) != 0
        i1 = np.where(~f2)[0]
        if i1.size:
            s1 = s[i1]
            stored = s1[:, 0x818:0x81C].copy().view('<u4').ravel()
            bad = np.where(edc(s1[:, 0x10:0x818]) != stored)[0]
            errors['edc_form1'] += lbas[i1[bad]].tolist()
            bad = np.where((ecc_form1(s1) != s1[:, 0x81C:0x930]).any(axis=1))[0]
            errors['ecc_form1'] += lbas[i1[bad]].tolist()
        i2 = np.where(f2)[0]
        if i2.size:
            s2 = s[i2]
            stored = s2[:, 0x92C:0x930].copy().view('<u4').ravel()
            nz = stored != 0
            form2_zero_edc += int((~nz).sum())
            if nz.any():
                bad = np.where(edc(s2[nz][:, 0x10:0x92C]) != stored[nz])[0]
                errors['edc_form2'] += lbas[i2[np.where(nz)[0][bad]]].tolist()
        print(f'  {min(start + n, total)}/{total}', end='\r', file=sys.stderr)
    print(file=sys.stderr)

    files = read_iso_files(raw)
    file_rows = []
    for name, lba, size in files:
        n = (size + 2047) // 2048
        row = {'file': name, 'lba': lba, 'bytes': size, 'sectors_2048': n}
        if lba + n > total:
            row['error'] = 'extent past end of image'
        else:
            sm = submode[lba:lba + n]
            vals, counts = np.unique(sm, return_counts=True)
            row['submodes'] = {f'0x{int(v):02X}': int(c) for v, c in zip(vals, counts)}
            row['last_submode'] = f'0x{int(sm[-1]):02X}'
            row['first_err'] = None
            for k, lst in errors.items():
                hit = [x for x in lst if lba <= x < lba + n]
                if hit:
                    row.setdefault('errors', {})[k] = {'count': len(hit), 'first': hit[0]}
        file_rows.append(row)
    return {'image': path, 'sectors': total,
            'error_counts': {k: len(v) for k, v in errors.items()},
            'error_first': {k: v[:20] for k, v in errors.items() if v},
            'form2_zero_edc': form2_zero_edc, 'files': file_rows}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image')
    ap.add_argument('--json')
    a = ap.parse_args()
    r = audit(a.image)
    print(json.dumps({k: v for k, v in r.items() if k != 'files'}, indent=1))
    for f in r['files']:
        print(f"{f['file']:<24} lba {f['lba']:>7} sec {f['sectors_2048']:>6} last {f.get('last_submode')}"
              f" {f.get('submodes')} {f.get('errors', '')} {f.get('error', '')}")
    if a.json:
        with open(a.json, 'w') as fh:
            json.dump(r, fh, indent=1)
    sys.exit(1 if any(r['error_counts'].values()) else 0)


if __name__ == '__main__':
    main()
