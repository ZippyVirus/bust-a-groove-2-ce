"""Frames of a stage with the polygons the PS1 GPU drops outlined (2026-11-18, read-only).

    dropshots.py <stage> <tag> [want=8] [gap=1.0] [max_tries=120]

Stops at DrawOTagEnv (8001EB0C, the list about to be drawn), walks it (tunnel_prims_walk.polys) and keeps the frame
when a dropped polygon (more than 1023 px across or 511 down) covers at least 300 px of an edge band. The picture of
that list is taken at the NEXT DrawOTagEnv stop (PutDispEnv 8001EAC8 has shown it by then) and the dropped
polygons are drawn on it in green (clamped corner: a vertex at the GTE's +-1024). Log: shots/<tag>.json.
"""
import json, sys, time
from sboot import *
sys.path.insert(0, str(MY.parents[1] / 'widescreen_perf_20261115/runtime'))
from ab import wait_paused
from gpu_survey import CALL, clip_area
from tunnel_prims_walk import polys
from PIL import Image, ImageDraw

stage, tag = int(sys.argv[1]), sys.argv[2]
want = int(sys.argv[3]) if len(sys.argv) > 3 else 8
gap = float(sys.argv[4]) if len(sys.argv) > 4 else 1.0
tries = int(sys.argv[5]) if len(sys.argv) > 5 else 120
SHOTS = MY / 'shots'


def stop():
    call('breakpoint', action='add', type='execute', address=hex(CALL))
    call('continue'); wait_paused()
    call('breakpoint', action='remove', type='execute', address=hex(CALL))


def picture(path):
    im = Image.open(path).convert('RGB')
    w, h = im.size
    px = im.load()
    rows = [y for y in range(h) if any(sum(px[x, y]) > 30 for x in range(0, w, 16))]
    return im.crop((0, rows[0], w, rows[-1] + 1)).resize((1024, 480))


start(stage, ws=True)
call('set_speed', speed=1)
time.sleep(3)
tmp = MY / f'{tag}_tmp.ram'
rows, kept = [], 0
for t in range(tries):
    if kept >= want:
        break
    time.sleep(gap)
    call('pause'); wait_paused()
    stop()
    regs = call('read_registers')
    head, env = int(regs['a0'], 16), int(regs['a1'], 16) + int(regs['s0'], 16) - 0x18
    call('dump_ram', path=str(tmp))
    ps, off = polys(tmp.read_bytes(), head, env)
    drop = []
    for p in ps:
        xs, ys = [v[0] - off[0] for v in p['v']], [v[1] - off[1] for v in p['v']]
        if max(xs) - min(xs) > 1023 or max(ys) - min(ys) > 511:
            tri = list(zip(xs, ys))
            bs = [round(clip_area(tri[:3], x0, 0, x1, 239) + (clip_area([tri[1], tri[3], tri[2]], x0, 0, x1, 239)
                                                             if len(tri) == 4 else 0))
                  for x0, x1 in ((0, 63), (64, 447), (448, 511))]
            clamp = any(abs(x) >= 1023 for x in xs) or any(abs(y) >= 1023 for y in ys)
            drop.append(dict(a=f"{p['a']:08X}", code=f"{p['code']:02X}", xs=xs, ys=ys, clamp=clamp, bands=bs))
    band = sum(d['bands'][0] + d['bands'][2] for d in drop)
    if band < 300:
        call('continue'); continue
    stop()                                   # the analysed list is on screen now
    path = SHOTS / f'{tag}_{kept:02d}.png'
    call('take_screenshot', path=str(path))
    im = picture(path)
    d = ImageDraw.Draw(im)
    for x in (128, 896):
        d.line([(x, 0), (x, 479)], fill=(255, 0, 255))
    for p in drop:
        if not sum(p['bands']):
            continue
        pts = [(x * 2, y * 2) for x, y in zip(p['xs'], p['ys'])]
        if len(pts) == 4:
            pts = [pts[0], pts[1], pts[3], pts[2]]
        d.line(pts + [pts[0]], fill=(0, 255, 0), width=3)
    d.text((6, 4), f'{tag}_{kept:02d} beat {read(0x8005F7C0, 2)}: dropped band px {band}', fill=(255, 255, 0))
    im.save(SHOTS / f'{tag}_{kept:02d}_marked.png')
    rows.append(dict(k=kept, beat=read(0x8005F7C0, 2), band_px=band, dropped=drop))
    print(kept, band, len(drop), flush=True)
    kept += 1
    call('continue')
tmp.unlink(missing_ok=True)
(SHOTS / f'{tag}.json').write_text(json.dumps(dict(tries=t + 1, kept=rows), indent=1) + '\n')
print('tries', t + 1, 'kept', kept)
