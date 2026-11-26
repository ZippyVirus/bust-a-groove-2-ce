"""Compare two builds' relinked files component by component (Studio manifest spans), plus the archive layout.

    python notes/gfx_studio_20261125/compare_builds.py BAG2_build/tests/gfx-base BAG2_build/tests/gfx-studio-a

Expected for the 2026-11-25 registration: every code/data component equal; the extension equal to the old
post-relink link (padding only added); Game Flow's entry at the archive tail in both; directory sectors of rows
after Game Flow's old place shifted because its old sectors are now compacted away.
"""
import json
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import ce_ghidra as g
import game_flow_extension as X

a, b = (Path(p) for p in sys.argv[1:3])
files = {k: {n: (k / 'files' / n).read_bytes() for n in ('SLUS_011.59', 'BUST2.BIN')} for k in (a, b)}
m = json.loads(g.MANIFEST.read_text())
same, diff = 0, []
for c in m['components']:
    try:
        if c['locator']['kind'] == 'packed':
            x = g.read_packed(files[a][c['file']], c['locator']); y = g.read_packed(files[b][c['file']], c['locator'])
        else:
            o, n = g.span(files[a][c['file']], c['locator']); x = files[a][c['file']][o:o + n]
            o, n = g.span(files[b][c['file']], c['locator']); y = files[b][c['file']][o:o + n]
    except ValueError as e:
        diff.append((c['name'], f'unspannable: {e}')); continue
    if x == y:
        same += 1
    else:
        words = sum(1 for i in range(0, min(len(x), len(y)), 4) if x[i:i + 4] != y[i:i + 4])
        diff.append((c['name'], f'{len(x)} vs {len(y)} bytes, {words} words differ'))
print(f'{same} components equal; {len(diff)} differ')
for name, why in diff:
    print(f'  {name}: {why}')


def rows(data):
    n = struct.unpack_from('<I', data, 4)[0]
    return [struct.unpack_from('<II', data, 8 + 8 * i) for i in range(n)]


ra, rb = rows(files[a]['BUST2.BIN']), rows(files[b]['BUST2.BIN'])
moved = [(i, x[0] // 2048, y[0] // 2048) for i, (x, y) in enumerate(zip(ra, rb)) if x[0] != y[0]]
sized = [(i, x[1], y[1]) for i, (x, y) in enumerate(zip(ra, rb)) if x[1] != y[1]]
print(f'archive: {len(ra)} vs {len(rb)} rows, {len(files[a]["BUST2.BIN"]) // 2048} vs '
      f'{len(files[b]["BUST2.BIN"]) // 2048} sectors; {len(moved)} rows moved, sizes differ: {sized}')
shift = {y - x for i, x, y in moved if i != X.GF_ENTRY}
print(f'  sector shift of moved rows (Game Flow excluded): {sorted(shift)[:6]}; Game Flow '
      f'{[r for r in moved if r[0] == X.GF_ENTRY]}')
ea, eb = files[a]['SLUS_011.59'], files[b]['SLUS_011.59']
w = [0x80010000 + i - 0x800 for i in range(0x800, min(len(ea), len(eb)), 4) if ea[i:i + 4] != eb[i:i + 4]]
print(f'executable: {len(ea)} vs {len(eb)} bytes, {len(w)} words differ'
      + (f' ({w[0]:08X} .. {w[-1]:08X})' if w else ''))
for f in ('GFX_INSTALL.json',):
    ja, jb = (json.loads((k / f).read_text()) for k in (a, b))
    print(f'{f}: used {ja["extension"]["used"]} vs {jb["extension"]["used"]}; image '
          f'{ja["extension"]["image_sha256"][:12]} vs {jb["extension"]["image_sha256"][:12]}; '
          f'entry sectors {ja["entry"]["sectors"]} vs {jb["entry"]["sectors"]}')
