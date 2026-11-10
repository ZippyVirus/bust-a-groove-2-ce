"""Hiro's character-select grid icon: find it in USA, JPN and the built candidate (BPE-compressed row, 44x28 cell)."""
import json, struct, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT/'tools'))
import hiro_jp as H
from bpe import decompress
EX = Path(H.ROOT)/'extracted'
us, jp = (EX/'USA/BUST2.BIN').read_bytes(), (EX/'JPN/BUST2.BIN').read_bytes()
exe_us = (EX/'USA/SLUS_011.59').read_bytes()
def bpe_rows(data, limit=60):
    toc = H.table(data); out = {}
    for i in range(limit):
        blob = H.entry(data, toc, i)
        if blob[:4] != b'BPE_': continue
        try: out[(i, 0)] = decompress(blob)
        except Exception as e: print('bad', i, e)
    return out
def tims(raw):
    kids = H.children(raw) if raw[:4] == b'DFS_' else None
    return kids
U, J = bpe_rows(us), bpe_rows(jp)
print('USA', [(k, len(v), v[:4]) for k, v in U.items()]); print('JPN', [(k, len(v), v[:4]) for k, v in J.items()])
def icon_tim(rows):
    for k, raw in rows.items():
        kids = tims(raw)
        if not kids: continue
        for n, t in enumerate(kids):
            if t[:4] == b'\x10\0\0\0' and struct.unpack_from('<I', t, 4)[0] == 8:
                pos = 8+struct.unpack_from('<I', t, 8)[0]
                x, y, w, h = struct.unpack_from('<4H', t, pos+4)
                if (w, h) == (22, 224): return k, n, t
for name, rows in (('USA', U), ('JPN', J)):
    r = icon_tim(rows); print(name, 'icon TIM', r[:2] if r else None)
us_t = icon_tim(U); jp_t = icon_tim(J)
ua, ub = us_t[2], jp_t[2]
print('same size', len(ua), len(ub), 'identical', ua == ub)
start, stride, h = H.tim_pixels(ua)
diff_rows = [y for y in range(h) if ua[start+y*stride:start+(y+1)*stride] != ub[start+y*stride:start+(y+1)*stride]]
print('differing rows', diff_rows[:5], '..', diff_rows[-5:] if diff_rows else None, len(diff_rows))
cols = sorted({x for y in diff_rows for x in range(stride) if ua[start+y*stride+x] != ub[start+y*stride+x]})
print('byte columns', cols[:3], cols[-3:] if cols else None, 'pal differ', ua[8:start] != ub[8:start])
uv = 0x80096A30
print('USA CSS overlay table Hiro record offset guess: table in entry 5 body')
b = H.entry(us, H.table(us), 5)
print(b[:4], [tuple(b[12+uv-0x8008F6C0+i*4:12+uv-0x8008F6C0+i*4+4]) for i in range(18)])
json.dump({'rows': diff_rows, 'cols': cols}, open(Path(__file__).parent/'css_icon_diff.json', 'w'))
Path(sys.argv[1]).mkdir(exist_ok=True)
(Path(sys.argv[1])/'jp_icons.tim').write_bytes(ub); (Path(sys.argv[1])/'us_icons.tim').write_bytes(ua)
