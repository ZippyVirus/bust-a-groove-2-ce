"""Which BAG2 clip is BAG1's Gas-O victim pose (BAG1 state 0x7B -> clip 70, table 800558B3)?

    python pose_match.py [BAG1_FILE BAG2_ROW]      default Heat: PLAYER2/P_HEATA2.DFS, BAG2 row 129

Decodes the victim's BAG1 clip 70 and every clip of the same character in BAG2 (bag2anim: both games
share the clip format and the joint numbering, tools/build_frida_model.py role_map) and ranks the BAG2
clips by mean absolute joint-angle difference to BAG1 clip 70 (all bone tracks, every key of the BAG2
clip; best key reported). Angles: 4096 = 360 degrees.
"""
import sys
from pathlib import Path
import numpy as np
ROOT = Path(__file__).resolve().parents[4]
MAIN = Path('C:/Bust a Groove 2 CE')
sys.path.insert(0, str(ROOT/'tools'))
import bag2anim as anim
import build_frida_model as f

bag1_file = sys.argv[1] if len(sys.argv) > 1 else 'PLAYER2/P_HEATA2.DFS'
bag2_row = int(sys.argv[2]) if len(sys.argv) > 2 else 129
b1 = f.kids((MAIN/'extracted/BAG1_USA'/bag1_file).read_bytes())
c1, _ = anim.clip_list(b1[1])
b2 = f.kids((MAIN/'extracted/USA/BUST2.BIN').read_bytes())
c2, _ = anim.clip_list(f.kids(b2[bag2_row])[1])


def keys(clip):
    d = anim.decode_clip(clip)
    if not d:
        return None, None
    tr = {t: np.array(v) for t, v in d['tracks'].items() if t != -1}
    return d, tr


def wrap(a):
    return (a + 2048) % 4096 - 2048


d70, t70 = keys(c1[70])
print('BAG1 clip 70: frames', d70['frames'], 'step', d70['step'], 'keys', len(next(iter(t70.values()))))
k0 = {t: v[0] for t, v in t70.items()}
k1 = {t: v[-1] for t, v in t70.items()}
print('  key0 vs last key, mean |d| =', np.mean([np.abs(wrap(k0[t] - k1[t])).mean() for t in k0]))
# BAG1 clip 0 (the step the victim was dancing): how far is the pose from the basic step?
d0, t0 = keys(c1[0])
print('  vs BAG1 clip 0 key0, mean |d| =', np.mean([np.abs(wrap(k0[t] - t0[t][0])).mean() for t in k0 if t in t0]))
rank = []
for i, c in enumerate(c2):
    d, tr = keys(c)
    if not d:
        continue
    common = [t for t in k0 if t in tr]
    n = len(next(iter(tr.values())))
    errs = [np.mean([np.abs(wrap(k0[t] - tr[t][k])).mean() for t in common]) for k in range(n)]
    best = int(np.argmin(errs))
    rank.append((errs[best], i, best, n, d['frames'], len(common)))
rank.sort()
print('BAG2 clips nearest to BAG1 clip 70 key 0 (err, clip, best key, keys, frames, tracks):')
for r in rank[:12]:
    print('  %7.1f  clip %3d  key %3d / %3d  frames %4d  tracks %d' % r)
for want in (71, 78):
    print('BAG2 clip', want, [r for r in rank if r[1] == want])
