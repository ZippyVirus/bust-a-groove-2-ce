"""Decode a retail camera-path list (stage item: Heat /234/12, Shorty /242/11, Comet /233/9; Fever package child 1).
Format read from the retail exe: list builder 800140EC (u32 size, data, aligned to 4, terminated by size 0) and
Path_ReadKey 80014124: u16 key_count; u16 w (low 12 bits: GTE H written to 8006EE84 when nonzero; bits 14..15 = fmt);
fmt bit0 (word bit30) clear -> fixed target s16 x,y,z at +4, keys at +0xA; set -> keys at +4.
fmt 0: key = pos(3 s16) [6 B]; 1: pos+target [12 B]; 2: pos+roll [8 B]; 3: pos+target+roll [14 B].
usage: paths.py <file> [--keys]"""
import sys, struct, hashlib
STRIDE = {0: 6, 1: 12, 2: 8, 3: 14}
def parse(d):
    out, o = [], 0
    while o + 4 <= len(d):
        size = struct.unpack_from('<I', d, o)[0]; o += 4
        if size == 0: break
        out.append((o, d[o:o + size])); o += (size >> 2) << 2
    return out
def decode(p):
    n, w = struct.unpack_from('<HH', p, 0)
    fmt = (w >> 14) & 3; H = w & 0xFFF
    tgt = None; k = 4
    if not (fmt & 1):
        tgt = struct.unpack_from('<3h', p, 4); k = 0xA
    keys = []
    for i in range(n):
        q = k + i * STRIDE[fmt]
        if q + STRIDE[fmt] > len(p): break
        v = struct.unpack_from('<%dh' % (STRIDE[fmt] // 2), p, q)
        pos = v[0:3]; t = v[3:6] if fmt in (1, 3) else tgt
        roll = v[3] if fmt == 2 else (v[6] if fmt == 3 else 0)
        keys.append((pos, t, roll))
    return n, fmt, H, tgt, keys
if __name__ == '__main__':
    d = open(sys.argv[1], 'rb').read()
    print('file', sys.argv[1], 'size 0x%X sha256 %s' % (len(d), hashlib.sha256(d).hexdigest()))
    for i, (o, p) in enumerate(parse(d)):
        n, fmt, H, tgt, keys = decode(p)
        print('slot %2d @0x%05X size 0x%04X keys %3d fmt %d H %4s fixed_target %-20s first %s last %s' % (
            i, o, len(p), n, fmt, H or '-', tgt, keys[0][:2] if keys else None, keys[-1][:2] if keys else None))
        if '--keys' in sys.argv:
            for j, kk in enumerate(keys): print('     ', j, kk)
