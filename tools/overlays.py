"""overlays.py: find, place and extract the code overlays (DBI_ blocks) inside BUST2.BIN.

For every DBI_ block (found recursively, including inside DFS_ and compressed BPE_ entries) it:
  - detects the RAM address the overlay body is loaded at, by finding the base where the overlay's
    own 'jal' targets land on its own function prologues (addiu sp,sp,-N). The score is printed;
    a high score means a confident base.
  - optionally writes the body to a file you can import into Ghidra as Raw Binary at that base.

Usage:
    python tools\\overlays.py <BUST2.BIN>                      list overlays + detected base + score
    python tools\\overlays.py <BUST2.BIN> --extract <outdir>   write <path>_<base>.bin files
    python tools\\overlays.py <BUST2.BIN> --calls 800441CC     which overlays call this address
                                                               (e.g. a main-executable function)
Import in Ghidra: Raw Binary, MIPS:LE:32:default, Base Address = the base in the file name.
The detected base is evidence (Likely), not proof. Confirm in DuckStation's memory view.
"""
import sys, os, struct, importlib.util

HDR = 12        # DBI_ header size: "DBI_", u32 body size, u32 (unknown)
_here = os.path.dirname(os.path.abspath(__file__))
_spec = importlib.util.spec_from_file_location('inv', os.path.join(_here, 'bust2inv.py'))
inv = importlib.util.module_from_spec(_spec); _spec.loader.exec_module(inv)


def words(body):
    return [struct.unpack_from('<I', body, i)[0] for i in range(0, len(body) - 3, 4)]


def detect_base(body, lo=0x80080000, hi=0x800C0000):
    W = words(body)
    prologues = {4 * i for i, w in enumerate(W) if (w & 0xFFFF8000) == 0x27BD8000}
    jals = [0x80000000 | ((w & 0x3FFFFFF) << 2) for w in W if w >> 26 == 3]
    if not prologues or not jals:
        return None, 0, len(jals)
    # candidate bases: every (jal target - prologue offset) inside the search window
    votes = {}
    for t in jals:
        for p in prologues:
            b = t - p
            if lo <= b < hi:
                votes[b] = votes.get(b, 0) + 1
    if not votes:
        return None, 0, len(jals)
    base = max(votes, key=votes.get)
    return base, votes[base], len(jals)


def overlays(binpath):
    rows = []
    inv.walk(open(binpath, 'rb').read(), '', rows)
    for p, k, size, b in rows:
        if k == 'DBI_':
            body = b[HDR:]
            base, score, njal = detect_base(body)
            yield p, b, body, base, score, njal


def main():
    if len(sys.argv) < 2:
        print(__doc__); return
    path = sys.argv[1]
    if '--calls' in sys.argv:
        target = int(sys.argv[sys.argv.index('--calls') + 1], 16)
        enc = 0x0C000000 | ((target & 0x0FFFFFFF) >> 2)
        for p, b, body, base, score, njal in overlays(path):
            hits = [i * 4 for i, w in enumerate(words(body)) if w == enc]
            if hits:
                where = ', '.join(f'{base + h:08X}' if base and score >= 10 else f'body+0x{h:X}' for h in hits[:8])
                print(f'{p:14s} {len(hits)} call(s) at {where}')
        return
    outdir = sys.argv[sys.argv.index('--extract') + 1] if '--extract' in sys.argv else None
    if outdir:
        os.makedirs(outdir, exist_ok=True)
    print(f"{'path':14s} {'size':>7s}  {'base':8s}  score/jals")
    for p, b, body, base, score, njal in overlays(path):
        if not base or score < 10:
            # Too few self-calls to place it. Small nested overlays mostly call the main exe or
            # another overlay, so this method can't find their base: find it at run time instead.
            base = None
        btxt = f'{base:08X}' if base else '????????'
        print(f'{p:14s} {len(body):7d}  {btxt}  {score}/{njal}' + ('' if base else '   (base unknown)'))
        if outdir:
            name = p.strip('/').replace('/', '_') + f'_{btxt}.bin'
            open(os.path.join(outdir, name), 'wb').write(body)


if __name__ == '__main__':
    main()
