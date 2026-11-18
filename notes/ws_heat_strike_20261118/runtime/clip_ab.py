"""Same-moment A/B of Heat's near-plane clipper on the built image (2026-11-18).

    clip_ab.py <tag> [samples=12] [gap=3] [ws=1]

Debug Stage Select match on stage 0. At each sample (state saved in Game_Main after VSync), 6 frames are drawn twice:
  clip   as built (801E51F4 = jal CE_HeatClip_Post)
  retail the hook word set back to retail's jal 801DC2D4 (the clipper does not run)
Screenshots shots/<tag>_<k>_clip.png / _retail.png; differing pixels per band (x 0-63 / 64-447 / 448-511); and, at the
last of the 6 frames of each arm, the band pixels the GPU drops (polygons over 1023 x 511 in the list at DrawOTagEnv).
With ws=0 (WIDESCREEN off) both arms must be identical.
"""
import json, sys, time
from sboot import *
sys.path.insert(0, str(MY.parents[1] / 'widescreen_perf_20261115/runtime'))
from ab import wait_paused, sync_pause
from gpu_survey import CALL, clip_area
from tunnel_prims_walk import polys
from diag import bands

tag = sys.argv[1]
samples = int(sys.argv[2]) if len(sys.argv) > 2 else 12
gap = float(sys.argv[3]) if len(sys.argv) > 3 else 3
ws = bool(int(sys.argv[4])) if len(sys.argv) > 4 else True
SHOTS = MY / 'shots'
HOOK, RETAIL, CLIP = 0x801E51F4, 0x0C0770B5, 0x0C079C6A


def dropped_band_px():
    tmp = MY / f'{tag}_tmp.ram'
    call('breakpoint', action='add', type='execute', address=hex(CALL))
    call('continue'); wait_paused()
    call('breakpoint', action='remove', type='execute', address=hex(CALL))
    regs = call('read_registers')
    head, env = int(regs['a0'], 16), int(regs['a1'], 16) + int(regs['s0'], 16) - 0x18
    call('dump_ram', path=str(tmp))
    ps, off = polys(tmp.read_bytes(), head, env)
    tmp.unlink(missing_ok=True)
    tot = [0, 0, 0]
    for p in ps:
        xs, ys = [v[0] - off[0] for v in p['v']], [v[1] - off[1] for v in p['v']]
        if (0, -1024) in zip(xs, ys) and (0, 1023) in zip(xs, ys):
            continue                    # an original the clipper redrew and neutralised (its pieces follow it)
        if max(xs) - min(xs) > 1023 or max(ys) - min(ys) > 511:
            tri = list(zip(xs, ys))
            for b, (x0, x1) in enumerate(((0, 63), (64, 447), (448, 511))):
                tot[b] += round(clip_area(tri[:3], x0, 0, x1, 239) + (clip_area([tri[1], tri[3], tri[2]], x0, 0, x1, 239)
                                                                      if len(tri) == 4 else 0))
    return tot, len(ps)


def arm(name, k, word):
    call('load_state', slot=9)
    call('write_memory', address=hex(HOOK), data=word.to_bytes(4, 'little').hex())
    for _ in range(5):
        call('frame_step'); wait_paused()
    drop, n = dropped_band_px()
    call('frame_step'); wait_paused()
    p = SHOTS / f'{tag}_{k}_{name}.png'
    call('take_screenshot', path=str(p))
    return p, drop, n


start(0, ws=ws)
call('set_speed', speed=1)
GUARD_LIMIT = __import__('os').environ.get('GUARD_LIMIT')     # optional: the frame-time guard by RAM patch (801E7300)
if GUARD_LIMIT:
    assert int.from_bytes(rt(0x801E7300, 4), 'little') >> 16 == 0x3405
    call('write_memory', address='0x801e7300', data=(0x34050000 | (int(GUARD_LIMIT) + 1)).to_bytes(4, 'little').hex())
time.sleep(3)
assert int.from_bytes(rt(HOOK, 4), 'little') == CLIP, hex(int.from_bytes(rt(HOOK, 4), 'little'))
rows = []
for k in range(samples):
    time.sleep(gap)
    sync_pause()
    # Game_Main calls rand() once per pass of its wait for the GPU (8001EBC0): the arms draw different amounts, so
    # the random sequence (dancer moves) would differ. Both arms run with that call removed (ab.py, 2026-11-15).
    assert rt(0x8001EBC0, 4) == bytes.fromhex('772d010c'), rt(0x8001EBC0, 4).hex()
    call('write_memory', address=hex(0x8001EBC0), data='00000000')
    call('save_state', slot=9)
    pc, dc, nc = arm('clip', k, CLIP)
    pr, dr, nr = arm('retail', k, RETAIL)
    call('load_state', slot=9)
    call('write_memory', address=hex(HOOK), data=CLIP.to_bytes(4, 'little').hex())
    call('write_memory', address=hex(0x8001EBC0), data='772d010c')
    row = dict(k=k, beat=read(0x8005F7C0, 2), diff=bands(pr, pc), dropped_clip=dc, dropped_retail=dr, polys=(nc, nr))
    rows.append(row); print(row, flush=True)
    call('continue')
(SHOTS / f'{tag}.json').write_text(json.dumps(rows, indent=1) + '\n')
