"""Same-moment A/B in Shorty's tunnel: the image as built vs every stage object in front of the camera admitted.

    force_ab.py <tag> [samples=6] [gap=2.5]

During steps 11..14 (801E67D8 set), each sample saves a state, then draws 6 frames twice from it: as built, and with
Exe_FrameUpdateB's flag and x/y range rejects removed (8002F31C bltz, 8002F340/8002F34C/8002F360/8002F36C beqz ->
nop; the depth test 8002F308 and the otz == 0 break stay). Both screenshots and the per-object visibility bytes
(stage[0xC]) are saved; differing pixels counted per band (x 0-63 / 64-447 / 448-511 of the 512 buffer).
"""
import json, sys, time
from sboot import *
from PIL import Image, ImageChops

tag = sys.argv[1]
samples = int(sys.argv[2]) if len(sys.argv) > 2 else 6
gap = float(sys.argv[3]) if len(sys.argv) > 3 else 2.5
SHOTS = MY / 'shots'; SHOTS.mkdir(exist_ok=True)
REJECTS = (0x8002F31C, 0x8002F340, 0x8002F34C, 0x8002F360, 0x8002F36C)


def vis():
    sp = int.from_bytes(raw(0x8008A2C8, 4), 'little')
    n = rt(sp + 1, 1)[0]
    p = int.from_bytes(raw(sp + 0xC, 4), 'little')
    return ''.join(str(b) for b in rt(p, n))


def frames(path):
    for _ in range(6):
        call('frame_step')
    v = vis()
    call('take_screenshot', path=str(path))
    return v


start(5, ws=True)
call('set_speed', speed=1)
while not rt(0x801E67D8, 1)[0]:
    time.sleep(.2)
orig = {a: raw(a, 4) for a in REJECTS}
out = []
for k in range(samples):
    time.sleep(gap)
    if not rt(0x801E67D8, 1)[0]:
        break
    call('pause')
    st = 9
    call('save_state', slot=st)
    a = SHOTS / f'{tag}_{k}_built.png'
    b = SHOTS / f'{tag}_{k}_forced.png'
    va = frames(a)
    call('load_state', slot=st)
    for addr in REJECTS:
        call('write_memory', address=hex(addr), data='00000000')
    vb = frames(b)
    for addr in REJECTS:
        call('write_memory', address=hex(addr), data=orig[addr].hex())
    call('load_state', slot=st)
    ia, ib = Image.open(a).convert('RGB'), Image.open(b).convert('RGB')
    d = ImageChops.difference(ia, ib).convert('L').point(lambda v: 255 if v > 24 else 0)
    w = ia.size[0]
    bands = [sum(1 for x in range(x0, x1) for y in range(0, ia.size[1], 2) if d.getpixel((x, y)))
             for x0, x1 in ((0, w // 8), (w // 8, w * 7 // 8), (w * 7 // 8, w))]
    r = dict(k=k, step=rt(0x801E4365, 1)[0], vis_built=va, vis_forced=vb, diff_bands=bands)
    out.append(r); print(r, flush=True)
    call('continue')
(SHOTS / f'{tag}.json').write_text(json.dumps(out, indent=1) + '\n')
