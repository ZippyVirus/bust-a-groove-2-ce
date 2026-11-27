"""The BAG1 ports' floor routines and the extension's hook table (NEW CE tool, 2026-11-27).

User (2026-11-27): "Fix what's not covered" -- the black wedge at the bottom of the picture on Heat (1G)'s stage when a
camera sits just above the floor. The clipper is decomp/ports/bag1_floor.c (+ bag1_floor_glue.S) in the Game Flow
Extension; its Floor_Hook writes `jal GFX_ENTRY(GFX_E_FLOOR)` into each loaded port floor routine at run time, at the
addresses of its table `floor_at`. Studio and the disc keep BAG1's bytes, because the stage overlays are also drawn in
modes without the extension (Dance View), where a call into 801FA000 would run whatever is there.

This tool proves the table: it scans every stage overlay of a BUST2.BIN (stage base 801DB1B8) for BAG1's floor routine
(BAG1_STAGE_DRAW.md: prologue `sw ra, 0x44(sp)` at +0xC, grid origin `addiu a1, zero, imm` at +0x5C, pitch
`addiu a1, a1, imm` at +0x6C, the one-corner depth test at +0x14C followed by its `nop`, in one of its three register
forms: `lw v0, 0x150(t0)` (Hamm, Gas-O, Heat/Kelly/Capoeira (1G)), `lw v0, 0x150(a3)` (Shorty (1G) / Columbo (1G)),
`lw v0, 0x130(t0)` (Kitty-N (1G))) and requires the (address, depth-test word) pairs found to equal floor_at exactly.
Called by tools/game_flow_extension.install (extension builds) on the prelink BUST2.BIN. The other stages draw no
BAG1 floor.

    python tools/port_floor.py [BUST2.BIN]     # report rows, routine addresses and grid constants
"""
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import stage_overlay_limit as S          # noqa: E402

SOURCE = ROOT / 'decomp/ports/bag1_floor.c'
SITE = 0x14C
TESTS = {0x8D020150: 'A', 0x8CE20150: 'B', 0x8D020130: 'C'}      # BAG1's depth test per variant (bag1_floor_glue.S)


def signature(body, k):
    """True when the stage body holds BAG1's floor routine at offset k (unhooked or hooked by Floor_Hook)."""
    if k + 0x154 > len(body):
        return False
    w = lambda o: struct.unpack_from('<I', body, k + o)[0]
    return (w(0xC) == 0xAFBF0044 and w(0x5C) >> 16 == 0x2405 and w(0x6C) >> 16 == 0x24A5 and w(SITE + 4) == 0 and
            w(SITE) in TESTS)


def scan(archive):
    """{row: [(address, grid origin, pitch, depth-test word)]} of every stage overlay holding the routine."""
    out = {}
    for row, end, body, bss in S.stage_overlays(archive):
        toc = S.table(archive)
        off, _ = toc[row]
        kids = S.table(archive[off:off + toc[row][1]])
        dbi = archive[off + kids[0][0]:off + kids[0][0] + kids[0][1]]
        code = dbi[12:12 + body]
        hits = []
        for k in range(0, len(code) - 0x154, 4):
            if signature(code, k):
                g0 = struct.unpack_from('<h', code, k + 0x5C)[0]
                step = struct.unpack_from('<h', code, k + 0x6C)[0]
                hits.append((S.STAGE_BASE + k, g0, step, struct.unpack_from('<I', code, k + SITE)[0]))
        if hits:
            out[row] = hits
    return out


def table():
    """floor_at from decomp/ports/bag1_floor.c: sorted (address, depth-test word) pairs."""
    text = SOURCE.read_text()
    body = text[text.index('floor_at[][3]'):]
    body = body[:body.index('};')]
    return sorted((int(a, 16), int(w, 16)) for a, w in re.findall(r'\{\s*0x([0-9A-Fa-f]+)u,\s*0x([0-9A-Fa-f]+)u,', body))


def check(archive, log=print):
    found = scan(archive)
    addresses = sorted({(a, t) for hits in found.values() for a, _, _, t in hits})
    want = table()
    if addresses != want:
        raise SystemExit(f'port_floor: BAG1 floor routines on the disc {[f"{a:08X}/{t:08X}" for a, t in addresses]} != '
                         f'bag1_floor.c floor_at {[f"{a:08X}/{t:08X}" for a, t in want]}; update the table')
    log(f'  port_floor: {sum(len(h) for h in found.values())} BAG1 floor routines in {len(found)} stage rows, '
        f'all in Floor_Hook\'s table')
    return found


if __name__ == '__main__':
    path = Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / 'extracted/USA/BUST2.BIN'
    for row, hits in sorted(scan(path.read_bytes()).items()):
        for a, g0, step, t in hits:
            print(f'row {row:3d}  routine {a:08X}  variant {TESTS[t]}  grid origin {g0}  pitch {step}')
    print('table', [f'{a:08X}/{t:08X}' for a, t in table()])
