import math
from PIL import Image
exec(open('comps.py', encoding='utf-8-sig').read().split('for c in range(n):')[0])
top = [p for p, k in comp.items() if k <= 5]
bot = [p for p, k in comp.items() if k >= 6]
def dist(p, pts):
    return min(math.hypot(p[0]-q[0], p[1]-q[1]) for q in pts)
def prof(d):
    for lim, v in ((2.2, 5), (2.8, 4), (3.3, 3), (3.8, 2), (4.3, 1)):
        if d <= lim: return v
    return 0
out = [[0]*W for _ in range(H)]
for y in range(H):
    for x in range(W):
        v = px[y][x]
        if not v: continue
        if (x, y) in comp:
            out[y][x] = v if comp[(x, y)] <= 5 else 0; continue
        dt, db = dist((x, y), top), dist((x, y), bot)
        if db > 5.5:
            out[y][x] = v if dt <= db else 0
        else:
            out[y][x] = min(v, prof(dt)) if dt <= db + 1.5 else 0
rows = max(y for y in range(H) if any(out[y]))+1
print('rows', rows)
pal=[(0,0,0)]+[(40+i*13,20+i*10,20) for i in range(1,6)]+[(255,200+i*5,0) for i in range(10)]
im=Image.new('RGB',(164,H))
for y in range(H):
  for x in range(W): im.putpixel((x,y),pal[out[y][x]])
im.resize((164*6,H*6),Image.NEAREST).save('label_clean_view.png')
open('label_clean.bin','wb').write(bytes((out[y][2*i] | out[y][2*i+1] << 4) for y in range(rows) for i in range(82)))
