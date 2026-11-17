import math
from collections import Counter, defaultdict
exec(open('comps.py', encoding='utf-8-sig').read().split('for c in range(n):')[0])
top = [p for p, k in comp.items() if k <= 5]
bot = [p for p, k in comp.items() if k >= 6]
def dist(p, pts):
    return min(math.hypot(p[0]-q[0], p[1]-q[1]) for q in pts)
hist = defaultdict(Counter)
for y in range(H):
    for x in range(W):
        v = px[y][x]
        if 1 <= v <= 5 and y < 20:
            dt = dist((x, y), top)
            if dist((x, y), bot) > 9:
                hist[v][round(dt, 1)] += 1
for v in sorted(hist):
    c = hist[v]; ds = sorted(c.elements())
    print(v, len(ds), 'min', ds[0], 'median', ds[len(ds)//2], 'max', ds[-1])
