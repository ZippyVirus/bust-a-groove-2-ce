"""What keeps the WIDESCREEN edge bands from showing the scenery, on any stage (2026-11-18, read-only).

    diag.py <stage> <tag> [samples=8] [gap=6]

Debug Stage Select match on <stage>, WIDESCREEN on, P1 CPU 80. At each sample the CPU stops in Game_Main after VSync,
a state is saved, and from that one moment:
  built   6 frames as built
  objects 6 frames with Exe_FrameUpdateB's flag and x/y range rejects removed (every stage object in front of the
          camera admitted; the depth window 8002F300 and the otz == 0 break stay)
  boxes   6 frames with CE_MeshBoxCull answering "draw" for every mesh
  both    objects + boxes
and once, the ordering table at DrawOTagEnv is walked: polygons the PS1 GPU drops (>1023 px across, >511 down) and
the pixels of the edge bands / 4:3 area they would have covered.
Differing pixels per band (buffer x 0-63 / 64-447 / 448-511) against `built` go to shots/<tag>.json.
"""
import json, struct, sys, time
from sboot import *
sys.path.insert(0, str(MY.parents[1] / 'widescreen_perf_20261115/runtime'))
sys.path.insert(0, str(MY.parents[3] / 'tools'))
from ab import wait_paused, sync_pause
from gpu_survey import CALL, clip_area
from tunnel_prims_walk import polys
from PIL import Image, ImageChops
import mesh_draw_skip as M

SHOTS = MY / 'shots'; SHOTS.mkdir(exist_ok=True)
REJECTS = (0x8002F31C, 0x8002F340, 0x8002F34C, 0x8002F360, 0x8002F36C)
BOX_AT = M.BOX_CULL + 6 * 4
BOX_DRAW = struct.pack('<2I', 0x03E00008, 0xAFA00000 | M.NODE_FLAG)   # after the three ctc2: jr ra / sw zero,0x1c(sp)


def vis():
    sp = int.from_bytes(raw(0x8008A2C8, 4), 'little')
    n = rt(sp + 1, 1)[0]
    p = int.from_bytes(raw(sp + 0xC, 4), 'little')
    return ''.join(str(b) for b in rt(p, n))


def frames(path):
    for _ in range(6):
        call('frame_step'); wait_paused()
    v = vis()
    call('take_screenshot', path=str(path))
    return v


def bands(a, b):
    ia, ib = Image.open(a).convert('RGB'), Image.open(b).convert('RGB')
    d = ImageChops.difference(ia, ib).convert('L').point(lambda v: 255 if v > 24 else 0)
    w, h = ia.size
    px = d.load()
    return [sum(1 for x in range(x0, x1) for y in range(0, h, 2) if px[x, y])
            for x0, x1 in ((0, w // 8), (w // 8, w * 7 // 8), (w * 7 // 8, w))]


def dropped():
    tmp = MY / f'{tag}_tmp.ram'
    call('breakpoint', action='add', type='execute', address=hex(CALL))
    call('continue'); wait_paused()
    call('breakpoint', action='remove', type='execute', address=hex(CALL))
    regs = call('read_registers')
    head, env = int(regs['a0'], 16), int(regs['a1'], 16) + int(regs['s0'], 16) - 0x18
    call('dump_ram', path=str(tmp))
    ps, off = polys(tmp.read_bytes(), head, env)
    tmp.unlink(missing_ok=True)
    out = []
    for p in ps:
        xs, ys = [v[0] - off[0] for v in p['v']], [v[1] - off[1] for v in p['v']]
        if max(xs) - min(xs) > 1023 or max(ys) - min(ys) > 511:
            tri = list(zip(xs, ys))
            bs = [round(clip_area(tri[:3], x0, 0, x1, 239) + (clip_area([tri[1], tri[3], tri[2]], x0, 0, x1, 239)
                                                             if len(tri) == 4 else 0))
                  for x0, x1 in ((0, 63), (64, 447), (448, 511))]
            clamp = any(abs(x) >= 1023 for x in xs) or any(abs(y) >= 1023 for y in ys)
            out.append(dict(a=f"{p['a']:08X}", code=p['code'], xs=xs, ys=ys, clamp=clamp, bands=bs))
    return len(ps), out


if __name__ == '__main__':
    stage, tag = int(sys.argv[1]), sys.argv[2]
    samples = int(sys.argv[3]) if len(sys.argv) > 3 else 8
    gap = float(sys.argv[4]) if len(sys.argv) > 4 else 6
    start(stage, ws=True)
    call('set_speed', speed=1)
    time.sleep(3)
    orig = {a: raw(a, 4) for a in REJECTS}
    box_orig = rt(BOX_AT, 8)
    print('box cull bytes', box_orig.hex(), flush=True)
    rows = []


    def arm(name, k, objects, boxes):
        call('load_state', slot=9)
        for a in REJECTS:
            call('write_memory', address=hex(a), data='00000000' if objects else orig[a].hex())
        call('write_memory', address=hex(BOX_AT), data=(BOX_DRAW if boxes else box_orig).hex())
        p = SHOTS / f'{tag}_{k}_{name}.png'
        return p, frames(p)


    for k in range(samples):
        time.sleep(gap)
        sync_pause()
        call('save_state', slot=9)
        pa, va = arm('built', k, False, False)
        row = dict(k=k, beat=read(0x8005F7C0, 2), vis_built=va)
        for name, o, b in (('objects', 1, 0), ('boxes', 0, 1), ('both', 1, 1)):
            p, v = arm(name, k, o, b)
            row[name] = dict(vis=v, diff=bands(pa, p))
        arm('built', k, False, False)
        call('load_state', slot=9)
        n, d = dropped()
        row['polys'] = n
        row['dropped'] = len(d)
        row['dropped_px'] = [sum(x['bands'][i] for x in d) for i in range(3)]
        row['dropped_detail'] = d
        rows.append(row)
        print({kk: vv for kk, vv in row.items() if kk != 'dropped_detail'}, flush=True)
        call('continue')
    (SHOTS / f'{tag}.json').write_text(json.dumps(rows, indent=1) + '\n')
