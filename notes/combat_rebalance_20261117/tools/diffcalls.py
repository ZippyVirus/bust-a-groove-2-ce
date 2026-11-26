"""Debug helper: rerun one seeded state of a differential class and show the first differing call."""
import sys, random
sys.path.insert(0, 'tools'); sys.path.insert(0, '.')
import test_match_judge_decomp as M
cls = getattr(M, sys.argv[1]); seed = int(sys.argv[2]); want = int(sys.argv[3]); entry = int(sys.argv[4], 16) if len(sys.argv) > 4 else None
cls.setUpClass()
pairs = getattr(cls, 'pairs', None) or [(cls.native, cls.compiled)]
if entry is not None:
    pairs = [p for p in pairs if p[0].entry == entry]
a, b = pairs[0]
rng = random.Random(seed)
for i in range(want + 1):
    st, rv = cls.state(rng)
ra, ca, _, _ = a.run(st, rv); rb, cb, _, _ = b.run(st, rv)
for k, (x, y) in enumerate(zip(ca, cb)):
    if x != y:
        print('first differing call', k); print(' native  ', x); print(' compiled', y); break
else:
    print('calls equal up to', min(len(ca), len(cb)), len(ca), len(cb))
lamp = [m for m in st['mem'] if 0x8009EE80 <= m[0] < 0x8009EF70]
print('state words', [(hex(a), v) for a, v, n in lamp if a in (0x8009EE80+0xEA, 0x8009EE80+0xE8)])
