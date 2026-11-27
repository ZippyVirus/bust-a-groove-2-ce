"""BAG1 camera deviations 1 and 2 tested in play (NEW CE 2026-11-27, user: "go ahead and test for both";
notes/bag1_floor_analysis_20261127/BAG1_CAMERA.md).

Cold boot of the combat harness disc (notes/combat_rebalance_20261117/harness/environment.json), VERSUS Heat v Kitty-N
(select objects), both CPU 100, on stage STAGE (default 16, Gas-O's stage: the stage of the retail BAG1 recording
shots/gaso_sheet_*.png). Once dancing, with --bag1 the loaded stage overlay is patched in RAM (FORCED, recorded):
  - the eye clamp of bag1_camera_pose.h (compiled `lw rt,4(eye); slti rt,rt,0x80; beqz; addiu rt,zero,0x80; sw rt,4(eye)`):
    the slti immediate becomes -0x8000, so the store of 128 is always skipped and the eye keeps BAG1's spline value;
  - the score cap of tools/bag1_camera_policy.py: its six immediates back to BAG1's +-12288 (0x2902e800 -> 0x2902d000,
    0x29021801 -> 0x29023001, 0x2408e800 -> 0x2408d000, 0x24081800 -> 0x24083000).
Then a screenshot every INTERVAL s for the song, with the rendered eye Y logged, as contact sheets.

    python camera_ab.py NAME [--bag1] [--stage 16] [--seconds 150] [--lead N]
"""
import json, os, struct, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
sys.path.insert(0, str(ROOT / 'notes/combat_rebalance_20261117/runtime'))
import trap_probe as T
drv = T.drv
sys.path.insert(0, str(ROOT / 'notes/combat_rebalance_20261117/harness'))
import harness
from PIL import Image, ImageDraw

a = sys.argv[1:]
NAME = a[0]
BAG1 = '--bag1' in a
STAGE = int(a[a.index('--stage') + 1]) if '--stage' in a else 16
SECONDS = float(a[a.index('--seconds') + 1]) if '--seconds' in a else 150
LEAD = int(a[a.index('--lead') + 1]) if '--lead' in a else 0     # FORCED: P1's score held LEAD above P2's
LO, HI = 0x801C0000, 0x801EA000
CAP = {0x2902e800: 0x2902d000, 0x29021801: 0x29023001, 0x2408e800: 0x2408d000, 0x24081800: 0x24083000}
out = dict(disc=T.ENV['disc'], stage=STAGE, bag1=BAG1, lead=LEAD, patches=[], eye=[])


class Game(harness.Game):
    def prepare_stage(self, p1, p2, stage):
        self.boot()
        self.tap('Down'); self.tap('Cross', wait=1)
        end = time.monotonic() + 20
        while self.val(0x8005E7B4) != 13:
            if time.monotonic() > end:
                raise RuntimeError('VS select timeout')
            time.sleep(.1)
        time.sleep(.5)
        self.choose(p1, 0); self.tap('Right', slot=1); self.choose(p2, 1)
        for side in (0, 1):
            self.tap('Cross', slot=side, wait=.5)
            self.tap('Cross', slot=side, wait=.6)
        time.sleep(1)
        ring = list(self.raw(0x800960F8, 32))
        slot = ring.index(stage)
        for _ in range(40):
            if self.val(0x80096F56, 1) == slot:
                break
            self.tap('Right')
        assert self.val(0x80096F56, 1) == slot
        self.call('press_button', button='Cross', slot=0, duration_frames=3)


def patch_bag1():
    mem = b''.join(drv.rt(a, 0x1000) for a in range(LO, HI, 0x1000))   # small reads (large ones time out)
    words = struct.unpack(f'<{len(mem) // 4}I', mem)
    for i, w in enumerate(words):
        addr = LO + 4 * i
        if w in CAP:
            drv.call('write_memory', address=hex(addr), data=struct.pack('<I', CAP[w]).hex())
            out['patches'].append(('cap', hex(addr), hex(w), hex(CAP[w])))
        elif w & 0xFC00FFFF == 0x28000080 and i + 3 < len(words):   # slti rt, rs, 0x80 (bag1_camera_pose.h)
            rt = w >> 16 & 31
            # lw rt, 4(base); slti rt, rt, 0x80; beqz rt, +2; addiu rt, zero, 0x80; sw rt, 4(base): the eye Y clamp
            if words[i + 2] == 0x24000080 | rt << 16 and words[i + 3] >> 26 == 0x2B and words[i + 3] & 0xFFFF == 4:
                new = (w & 0xFFFF0000) | 0x8000               # eye < -32768: never, the store is skipped
                drv.call('write_memory', address=hex(addr), data=struct.pack('<I', new).hex())
                out['patches'].append(('clamp', hex(addr), hex(w), hex(new)))


try:
    with Game() as g:
        g.prepare_stage(0, 7, STAGE)
    drv.call('set_speed', speed=1)
    T.wait_dancing()
    if BAG1:
        drv.call('pause')
        patch_bag1()
        drv.call('continue')
        print('patches', out['patches'], flush=True)
    frames, t0 = [], time.monotonic()
    while time.monotonic() - t0 < SECONDS and drv.read(0x8005E7B4) == 19:
        eye = drv.read(0x8005E53C, 4, True)
        if LEAD:
            drv.write(0x8005FBE8, (drv.read(0x8005FBEC, 4, True) + LEAD).to_bytes(4, 'little', signed=True))
        p = drv.shot('_ab', HERE / 'shots')
        im = Image.open(p).convert('RGB')
        im = im.crop((0, im.height * 15 // 100, im.width, im.height * 85 // 100)).resize((320, 230))
        ImageDraw.Draw(im).text((4, 2), f'{time.monotonic() - t0:5.1f}s eye y {eye}', fill=(255, 255, 0))
        frames.append(im)
        out['eye'].append((round(time.monotonic() - t0, 1), eye))
        time.sleep(0.9)
    for k in range(0, len(frames), 24):
        s = Image.new('RGB', (320 * 6, 230 * 4))
        for i, im in enumerate(frames[k:k + 24]):
            s.paste(im, ((i % 6) * 320, (i // 6) * 230))
        s.save(HERE / 'shots' / f'{NAME}_sheet_{k // 24}.png')
    out['eye_min'] = min(e for _, e in out['eye'])
    print(NAME, len(frames), 'frames, eye y min', out['eye_min'], flush=True)
finally:
    (HERE / f'{NAME}.json').write_text(json.dumps(out, indent=1))
