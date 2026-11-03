"""Fast byte-identity check of a refactor: relink the reference image's prelink files with the current tools and
compare with its disc files. Does not replace the full build's hash, which remains the proof.
    python notes/character_capacity/research/relink_check.py [reference dir]"""
import hashlib
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT/'tools'))
import relayout

ref = Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT/'BAG2_build/tests/strike1'
names = ('SLUS_011.59', 'BUST2.BIN')
with tempfile.TemporaryDirectory() as tmp:
    relayout.apply({n: ref/'prelink'/n for n in names}, {n: Path(tmp)/n for n in names})
    ok = True
    for n in names:
        a, b = (Path(tmp)/n).read_bytes(), (ref/'files'/n).read_bytes()
        same = a == b
        ok &= same
        print(n, 'IDENTICAL' if same else 'DIFFERENT', hashlib.sha256(a).hexdigest()[:16], len(a), len(b))
        if not same:
            first = next((i for i in range(min(len(a), len(b))) if a[i] != b[i]), None)
            print('  first difference at', None if first is None else hex(first))
sys.exit(0 if ok else 1)
