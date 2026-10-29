"""List or export the music files on the arcade HDD (MAME set bam2, Sony ZN-1 + IDE disk).

The disk holds one FAT32 partition (LBA 63) with files 000.4-038.4: raw 16-bit stereo 44.1 kHz PCM,
each track stored 4 times back to back. Export writes one copy per track, trailing silence trimmed.

  chdman extracthd -i roms\\...\\bam2.chd -o bam2.img
  python tools\\bam2hdd.py list   bam2.img
  python tools\\bam2hdd.py export bam2.img BAG2_decoded\\ARCADE_HDD
"""
import array
import mmap
import os
import struct
import sys
import wave

RATE = 44100 * 4  # bytes per second


def open_fat32(path):
    f = open(path, 'rb')
    m = mmap.mmap(f.fileno(), 0, access=mmap.ACCESS_READ)
    part = struct.unpack_from('<I', m, 0x1C6)[0] * 512
    bps, spc, res, nfat = struct.unpack_from('<HBHB', m, part + 11)
    spf = struct.unpack_from('<I', m, part + 36)[0]
    root = struct.unpack_from('<I', m, part + 44)[0]
    fat = part + res * bps
    data = fat + nfat * spf * bps
    return m, fat, data, bps * spc, root


def root_files(m, fat, data, cs, root):
    """Root directory short-name entries (the disk has no subdirectories)."""
    raw, c = b'', root
    while 2 <= c < 0x0FFFFFF8:
        raw += m[data + (c - 2) * cs:data + (c - 1) * cs]
        c = struct.unpack_from('<I', m, fat + 4 * c)[0] & 0x0FFFFFFF
    out = []
    for i in range(0, len(raw), 32):
        e = raw[i:i + 32]
        if e[0] == 0:
            break
        if e[0] == 0xE5 or e[11] & 0x18 or e[11] == 0x0F:
            continue
        name = e[:8].decode('ascii').strip() + '.' + e[8:11].decode('ascii').strip()
        clus = (struct.unpack_from('<H', e, 20)[0] << 16) | struct.unpack_from('<H', e, 26)[0]
        size = struct.unpack_from('<I', e, 28)[0]
        out.append((name, data + (clus - 2) * cs, size))  # files are contiguous on this disk
    return out


def one_copy(m, off, size):
    seg = m[off:off + size // 4 // 4 * 4]
    a = array.array('h', seg)
    end = len(a)
    while end > 0 and abs(a[end - 1]) < 64:
        end -= 1
    return seg[:(end + 1) // 2 * 4]


def main():
    if len(sys.argv) < 3 or sys.argv[1] not in ('list', 'export'):
        sys.exit(__doc__)
    m, fat, data, cs, root = open_fat32(sys.argv[2])
    if sys.argv[1] == 'export':
        os.makedirs(sys.argv[3], exist_ok=True)
    for name, off, size in root_files(m, fat, data, cs, root):
        pcm = one_copy(m, off, size)
        print('%s  %10d bytes  one copy %6.1f s' % (name, size, len(pcm) / RATE))
        if sys.argv[1] == 'export':
            with wave.open(os.path.join(sys.argv[3], name.split('.')[0] + '.wav'), 'wb') as w:
                w.setnchannels(2)
                w.setsampwidth(2)
                w.setframerate(44100)
                w.writeframes(pcm)


if __name__ == '__main__':
    main()
