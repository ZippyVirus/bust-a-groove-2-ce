import math
from collections import Counter
d = open('label_robo_raw.bin', 'rb').read()
W, H = 164, 50
px = [[(d[y*82 + x//2] >> 4) if x & 1 else d[y*82 + x//2] & 15 for x in range(W)] for y in range(H)]
fill = {(x, y) for y in range(H) for x in range(W) if px[y][x] >= 6}
comp = {}
n = 0
for p in sorted(fill, key=lambda p: (p[1], p[0])):
    if p in comp: continue
    stack = [p]; comp[p] = n
    while stack:
        x, y = stack.pop()
        for dx in (-1, 0, 1):
            for dy in (-1, 0, 1):
                q = (x+dx, y+dy)
                if q in fill and q not in comp:
                    comp[q] = n; stack.append(q)
    n += 1
for c in range(n):
    pts = [p for p, k in comp.items() if k == c]
    ys = [p[1] for p in pts]; xs = [p[0] for p in pts]
    print(c, len(pts), 'x', min(xs), max(xs), 'y', min(ys), max(ys), 'cy %.1f' % (sum(ys)/len(ys)))
