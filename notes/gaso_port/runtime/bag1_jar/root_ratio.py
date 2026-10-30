"""Hip (root) height of BAG1's victim pose (clip 70) against each BAG1 character's stance (clip 60,
BAG2 clip 71's role) and basic step (clip 0): how far the bent-knee pose lowers the hips. Also BAG2's
stance root (clip 71 key 0) for the BAG2 rows of the same characters."""
import sys
from pathlib import Path
import numpy as np
ROOT = Path(__file__).resolve().parents[4]
MAIN = Path('C:/Bust a Groove 2 CE')
sys.path.insert(0, str(ROOT/'tools'))
import bag2anim as anim
import build_frida_model as f


def root(c, k=0):
    d = anim.decode_clip(c)
    return np.array(d['tracks'][-1])[k]


for p in sorted((MAIN/'extracted/BAG1_USA/PLAYER2').glob('P_*A2.DFS')):
    cl, _ = anim.clip_list(f.kids(p.read_bytes())[1])
    r70, r60 = root(cl[70]), root(cl[60])
    r0 = np.array(anim.decode_clip(cl[0])['tracks'][-1])[:, 1].mean()
    print('%-13s 70 %-18s 60 %-18s y70/y60 %.3f  y70/mean y0 %.3f' % (p.name, list(r70), list(r60), r70[1] / r60[1], r70[1] / r0))
b2 = f.kids((MAIN/'extracted/USA/BUST2.BIN').read_bytes())
for name, row in (('Heat', 129), ('Kitty-N', 135)):
    cl, _ = anim.clip_list(f.kids(b2[row])[1])
    print('BAG2', name, 'clip 71 root key0', list(root(cl[71])), 'clip 0 mean y', np.array(anim.decode_clip(cl[0])['tracks'][-1])[:, 1].mean())
