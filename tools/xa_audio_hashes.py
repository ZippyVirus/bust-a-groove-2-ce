"""Hash every XA track's audio payload on a built disc image (NEW CE tool, 2026-11-12, for tools/xa_track_map.py).

A track is what the game plays: logical track t -> physical track (file * 8 + channel) through the map the image's
executable carries (identity unless the pair list says otherwise) -> that channel's audio sectors in
BUST2_01..04.XA / BUST2E01..E24.XA. The hash covers each sector's 2304 audio bytes in order, so a track that moved
hashes the same as before if and only if its audio is bit for bit unchanged (subheader file/channel bytes and the
EDC legitimately change when a channel moves and are not part of the payload).

    python tools/xa_audio_hashes.py IMAGE.bin [--json OUT.json]      # print a summary / write every hash
    python tools/xa_audio_hashes.py compare BEFORE.bin AFTER.bin     # every logical track must match
"""
import hashlib
import json
import struct
import sys
from pathlib import Path

RAW, USER = 2352, 2048
FILES = [f'BUST2_0{i}.XA' for i in range(1, 5)] + [f'BUST2E{i:02d}.XA' for i in range(1, 25)]
EXE_AT = lambda a: 0x800 + a - 0x80010000


class Image:
    def __init__(self, path):
        import mmap
        self.f = open(path, 'rb')
        self.m = mmap.mmap(self.f.fileno(), 0, access=mmap.ACCESS_READ)

    def sector(self, lba):
        return self.m[lba * RAW:(lba + 1) * RAW]

    def user(self, lba):                                           # Mode 2 Form 1: 2048 bytes after the 8-byte subheader
        return self.sector(lba)[24:24 + USER]

    def read(self, lba, size):
        out = b''
        for i in range((size + USER - 1) // USER):
            out += self.user(lba + i)
        return out[:size]

    def dir_entries(self, lba, size):
        data, out, pos = self.read(lba, size), {}, 0
        while pos < len(data):
            n = data[pos]
            if n == 0:
                pos = (pos // USER + 1) * USER
                continue
            ext, length = struct.unpack_from('<I', data, pos + 2)[0], struct.unpack_from('<I', data, pos + 10)[0]
            flags, ident = data[pos + 25], data[pos + 33:pos + 33 + data[pos + 32]]
            name = ident.decode('ascii', 'replace').split(';')[0]
            if name not in ('\x00', '\x01'):
                out[name] = (ext, length, bool(flags & 2))
            pos += n
        return out

    def find(self, path):
        pvd = self.read(16, USER)
        ext, size = struct.unpack_from('<I', pvd, 156 + 2)[0], struct.unpack_from('<I', pvd, 156 + 10)[0]
        entry = (ext, size, True)
        for part in path.split('/'):
            entry = self.dir_entries(entry[0], entry[1])[part]
        return entry

    def xa_file(self, name):
        """The 2336-byte sectors of an XA file (subheader onward), as list of bytes."""
        ext, size, _ = self.find('XA/' + name) if 'XA' in self.dir_entries(*self._root()) else self.find(name)
        n = size // USER
        return [self.sector(ext + i)[16:16 + 2336] for i in range(n)]

    def _root(self):
        pvd = self.read(16, USER)
        return struct.unpack_from('<I', pvd, 158)[0], struct.unpack_from('<I', pvd, 166)[0]

    def exe(self):
        ext, size, _ = self.find('SLUS_011.59')
        return self.read(ext, size)


def pair_list(exe):
    """(logical, physical) for every track the executable's map moves, or [] for a retail-layout exe. Reads the full
    224-byte map (2026-11-18, xa_track_map.MAP_AT); the 2026-11-12 pair-list layout is no longer built."""
    import xa_track_map as M
    hook = struct.unpack_from('<I', exe, EXE_AT(0x800357D0))[0]
    if hook == 0x32230007:                                          # unpatched Xa_Play (andi v1, s1, 7): identity
        return []
    table = exe[EXE_AT(M.MAP_AT):EXE_AT(M.MAP_AT) + M.TRACKS]
    return [(t, p) for t, p in enumerate(table) if t != p]


def track_hashes(image_path):
    img = Image(image_path)
    pairs = dict(pair_list(img.exe()))
    files = {}
    for index, name in enumerate(FILES):
        files[index] = img.xa_file(name)
    out = {}
    for logical in range(224):
        phys = pairs.get(logical, logical)
        file, ch = phys >> 3, phys & 7
        sectors = [s for s in files[file] if s[1] == ch and s[2] & 4]
        h = hashlib.sha256()
        for s in sectors:
            h.update(s[8:8 + 2304])
        out[logical] = dict(physical=phys, file=FILES[file], channel=ch, sectors=len(sectors),
                            sha256=h.hexdigest() if sectors else None)
    return out, len(img.m) // RAW


def main():
    if sys.argv[1:2] == ['compare']:
        a, na = track_hashes(sys.argv[2])
        b, nb = track_hashes(sys.argv[3])
        audible = [t for t in range(224) if a[t]['sha256']]
        bad = [t for t in audible if a[t]['sha256'] != b[t]['sha256'] or a[t]['sectors'] != b[t]['sectors']]
        silent_before = [t for t in range(224) if not a[t]['sha256'] and b[t]['sha256']]
        print('silent before, audible after (natural slots that now hold a moved clip or a new song; no request reaches '
              'them, see xa_extend.reserved_logical):', silent_before)
        print(f'{sys.argv[2]}: {na} sectors, {len(audible)} tracks with audio')
        print(f'{sys.argv[3]}: {nb} sectors ({nb - na:+d})')
        moved = [t for t in range(224) if a[t]['physical'] != b[t]['physical']]
        print('tracks that moved:', {t: (a[t]['file'], a[t]['channel'], '->', b[t]['file'], b[t]['channel']) for t in moved})
        print('mismatching tracks:', bad)
        if bad:
            raise SystemExit(1)
        print(f'all {len(audible)} audible tracks hash the same before and after')
        return
    hashes, n = track_hashes(sys.argv[1])
    if '--json' in sys.argv:
        Path(sys.argv[sys.argv.index('--json') + 1]).write_text(json.dumps(hashes, indent=1))
    print(sys.argv[1], n, 'sectors,', sum(1 for h in hashes.values() if h['sha256']), 'tracks with audio')


if __name__ == '__main__':
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    main()
