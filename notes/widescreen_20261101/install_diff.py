"""Relink a candidate's prelink files with this worktree's tools and check that the only
differences from that candidate's disc files are the WIDESCREEN install regions.
Usage: python install_diff.py [candidate-dir]
"""
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import relayout  # noqa: E402
import widescreen  # noqa: E402

cand = Path(sys.argv[1] if len(sys.argv) > 1 else r'C:\Bust a Groove 2 CE\BAG2_build\candidate')
names = ('SLUS_011.59', 'BUST2.BIN')
with tempfile.TemporaryDirectory() as tmp:
    relayout.apply({n: cand / 'prelink' / n for n in names}, {n: Path(tmp) / n for n in names})
    new = {n: (Path(tmp) / n).read_bytes() for n in names}
old = {n: (cand / 'files' / n).read_bytes() for n in names}
print('BUST2.BIN identical:', new['BUST2.BIN'] == old['BUST2.BIN'])
symbols = {k: int(v, 16) for k, v in widescreen.receipt()['symbols'].items()}
regions = [(lo, hi) for lo, hi, _ in widescreen.SLOTS.values()]
regions += [(a, a + len(n)) for a, _, n, _ in widescreen.exe_edits(symbols)]
off = lambda a: a - 0x80010000 + 0x800
diff = [i for i in range(len(old['SLUS_011.59'])) if old['SLUS_011.59'][i] != new['SLUS_011.59'][i]]
outside = [i - 0x800 + 0x80010000 for i in diff if not any(off(a) <= i < off(b) for a, b in regions)]
print('SLUS_011.59 differing bytes', len(diff), 'outside the widescreen regions:',
      [f'{a:08X}' for a in outside[:20]] or 'none')
(ROOT / 'BAG2_build/generated/widescreen/relinked_SLUS_011.59').write_bytes(new['SLUS_011.59'])
