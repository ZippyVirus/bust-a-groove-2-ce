"""BAG1 clip 70 (Gas-O victim pose, state 0x7B) for every BAG1 character: size, frames, tracks,
byte-identical groups, and pose distance to Heat's. Also the sanity reference: BAG1 Heat clip 60 (pre-song
stance) vs BAG2 Heat clip 71 (stance), the pair role_map() equates."""
import sys, hashlib
from pathlib import Path
import numpy as np
ROOT = Path(__file__).resolve().parents[4]
MAIN = Path('C:/Bust a Groove 2 CE')
sys.path.insert(0, str(ROOT/'tools'))
import bag2anim as anim
import build_frida_model as f

wrap = lambda a: (a + 2048) % 4096 - 2048


def pose(clip, k=0):
    d = anim.decode_clip(clip)
    return {t: np.array(v)[k] for t, v in d['tracks'].items()}, d


ref = None
for p in sorted((MAIN/'extracted/BAG1_USA/PLAYER2').glob('P_*A2.DFS')):
    clips, _ = anim.clip_list(f.kids(p.read_bytes())[1])
    c = clips[70]
    k, d = pose(c)
    if ref is None:
        ref = k
    dist = np.mean([np.abs(wrap(k[t] - ref[t])).mean() for t in k if t != -1 and t in ref])
    print('%-14s clips %3d  clip70 %4d B  frames %d step %d tracks %2d  md5 %s  root %s  vs first %.1f' % (
        p.name, len(clips), len(c), d['frames'], d['step'], len(k) - 1, hashlib.md5(c).hexdigest()[:8],
        list(k[-1]), dist))

b1 = anim.clip_list(f.kids((MAIN/'extracted/BAG1_USA/PLAYER2/P_HEATA2.DFS').read_bytes())[1])[0]
b2 = anim.clip_list(f.kids(f.kids((MAIN/'extracted/USA/BUST2.BIN').read_bytes())[129])[1])[0]
k60, _ = pose(b1[60]); k71, _ = pose(b2[71])
print('sanity: BAG1 Heat 60 vs BAG2 Heat 71 key0 %.1f' % np.mean([np.abs(wrap(k60[t] - k71[t])).mean() for t in k60 if t != -1]))
k0a, _ = pose(b1[0]); k0b, _ = pose(b2[0])
print('sanity: BAG1 Heat 0 vs BAG2 Heat 0 key0 %.1f' % np.mean([np.abs(wrap(k0a[t] - k0b[t])).mean() for t in k0a if t != -1]))
