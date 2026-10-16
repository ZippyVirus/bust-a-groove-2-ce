"""bag2endings.py: evidence for how the US build of Bust a Groove 2 skips the character endings.

Reproduces the findings in ENDINGS.md (static analysis, no emulator needed):
  1. The JPN ending set-up (overlay entry #4, 0x8009269C) picks 10 script pointers per character
     from 10 tables of 18 pointers at 0x8009A1CC.
  2. The USA ending set-up (overlay entry #3, 0x80092450) ignores its own copy of those tables
     (still present at 0x80099EAC, nothing references them) and hard-codes
     "character 6 ? character 6's scripts : the no-ending scripts".
  3. Every USA table pointer points at the same script data as the JPN pointer (checked byte for byte).
  4. Prints each character's ending music list (XA track = file * 8 + channel).

Usage:  python tools\\bag2endings.py extracted\\USA extracted\\JPN
"""
import sys, os, struct, importlib.util

_here = os.path.dirname(os.path.abspath(__file__))
_spec = importlib.util.spec_from_file_location('inv', os.path.join(_here, 'bust2inv.py'))
inv = importlib.util.module_from_spec(_spec); _spec.loader.exec_module(inv)

# Region facts (see ENDINGS.md). base = RAM address the DBI_ body is copied to.
R = {
    'USA': dict(exe='SLUS_011.59', ovl='/3', ovl_base=0x8008F6C0, p1_base=0x801CC510, p2_base=0x801D3B64,
                st_base=0x801DB1B8, p1_table=0x80056778, host='/320/0', stage='/245/0',
                tables=0x80099EAC, init=0x80092450),
    'JPN': dict(exe='SLPM_862.19', ovl='/4', ovl_base=0x8008F890, p1_base=0x801CC090, p2_base=0x801D37D0,
                st_base=0x801DAF10, p1_table=0x80055180, host='/286/0', stage='/211/0',
                tables=0x8009A1CC, init=0x8009269C),
}
SLOTS = ['music', 's1', 's2', 's3', 's4', 's5', 'host A', 'host B', 'sound?', 's9']   # JPN table order


def load(region, folder):
    r = R[region]
    rows = []
    inv.walk(open(os.path.join(folder, 'BUST2.BIN'), 'rb').read(), '', rows)
    items = {p: b for p, k, s, b in rows}
    exe = open(os.path.join(folder, r['exe']), 'rb').read()[0x800:]
    p1 = struct.unpack_from('<18H', exe, r['p1_table'] - 0x80010000)
    ovl = items[r['ovl']][12:]

    def regions(char):
        e = p1[char]
        k = [x for x in (f'/{e}/0', f'/{e}/1') if items.get(x, b'')[:4] == b'DBI_'][0]
        return [(r['ovl_base'], ovl, 'game overlay ' + r['ovl']), (r['p1_base'], items[k][12:], 'char overlay ' + k),
                (r['p2_base'], items[r['host']][12:], 'host overlay ' + r['host']),
                (r['st_base'], items[r['stage']][12:], 'stage-12 overlay ' + r['stage'])]

    def read(char, addr, n):
        for base, body, name in regions(char):
            if base <= addr < base + len(body):
                return body[addr - base:addr - base + n], name
        return None, '?'

    def table(t, char):
        return struct.unpack_from('<I', ovl, r['tables'] + t * 0x48 + char * 4 - r['ovl_base'])[0]
    return read, table, ovl


def music(read, char, ptr):
    d, _ = read(char, ptr, 8 * 32)
    out = []
    for i in range(0, len(d) - 7, 8):
        t, tr = struct.unpack_from('<ii', d, i)
        if t < 0:
            break
        f, ch = divmod(tr, 8)
        name = f'BUST2_0{f + 1}' if f < 4 else f'BUST2E{f - 3:02d}'
        out.append(f'{t / 60:6.1f}s {tr:3d}={name} ch{ch}')
    return out


def main():
    if len(sys.argv) < 3:
        print(__doc__); return
    ur, ut, uovl = load('USA', sys.argv[1])
    jr, jt, jovl = load('JPN', sys.argv[2])
    # 1. code references (lui + addiu pair) to the pointer tables
    for reg, ovl in (('JPN', jovl), ('USA', uovl)):
        lo = R[reg]['tables']; hi = lo + 10 * 0x48
        refs = 0
        for i in range(0, len(ovl) - 7, 4):
            w0, w1 = struct.unpack_from('<II', ovl, i)
            if w0 >> 26 == 0x0F and w1 >> 26 == 0x09:
                val = ((w0 & 0xFFFF) << 16) + struct.unpack('<h', struct.pack('<H', w1 & 0xFFFF))[0]
                refs += lo <= val < hi
        print(f'{reg} ending pointer tables 0x{lo:08X}-0x{hi - 1:08X}: {refs} code references')
    # 2/3. compare every pointer's target data
    same = total = 0
    for c in range(18):
        for t in range(10):
            jd, _ = jr(c, jt(t, c), 64)
            ud, _ = ur(c, ut(t, c), 64)
            total += 1
            same += jd is not None and jd == ud
    print(f'USA table entries whose target data equals the JPN target (64 bytes): {same}/{total}')
    # 4. music lists
    for c in range(13):
        tag = 'chars 12-17 (no ending)' if c == 12 else f'char {c}'
        p = ut(0, c)
        _, where = ur(c, p, 1)
        print(f'\n{tag}: music list USA 0x{p:08X} ({where})')
        for line in music(ur, c, p):
            print('   ', line)


if __name__ == '__main__':
    main()
