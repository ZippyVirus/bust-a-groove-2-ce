"""Real defences in play (NEW CE 2026-11-22): no staged RAM writes. Cold boot, VERSUS, P1 and P2 both CPU (the
CPU answers incoming attacks with R2 / R1 by itself, match_judge.c). The emulator is stepped frame by frame; when P1
or P2 defends (CombatSide.tint turns non-zero: Block, Dodge, Counter or Reflect; bit 7 = Counter) the next FRAMES
frames are captured (every STEP-th), with that side's CombatSide.tint (the Counter's guard timer) and MeterView.aura (the
blue collecting glow: orbs flying to that side) logged per frame.

    python notes/combat_rebalance_20261117/runtime/defence_live.py [P1_OBJ] [P2_OBJ] [--events 4] [--frames 60]
Writes runtime/defence_live_<p1>_<p2>.gif / .json.
"""
import json, sys, time
from pathlib import Path
from PIL import Image, ImageDraw
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import trap_probe as T
drv = T.drv
SA, VIEW, COMBAT = 0x8005E2E8, T.SYM['View'], T.COMBAT
NAMES = {0xAA: 'Block, Dodge or Reflect', 0xAB: 'Counter'}


def step():
    """One frame. Thousands of short HTTP calls can use up Windows' local ports (WinError 10048, 2026-11-22):
    wait for them to free and retry."""
    for _ in range(30):
        try:
            return drv.call('frame_step')
        except OSError:
            time.sleep(5)
    raise RuntimeError('emulator unreachable')


def side_info(s):
    v = drv.rt(VIEW + 12 * s, 12)          # MeterView: 3 x u16, then shake wave slosh aura flashed pad
    c = drv.rt(COMBAT + 16 * s, 16)
    return dict(aura=v[9], tint=c[15], meter=c[0] | c[1] << 8)


def main(p1, p2, events, frames, every):
    T.harness_match(p1, p2, [100, 100])
    drv.call('set_speed', speed=1)
    T.wait_dancing()
    drv.call('pause')
    out, log, seen, prev = [], [], 0, [1, 1]
    for _ in range(9000):
        step()
        raw = drv.rt(COMBAT, 32)                     # CombatSide.tint (+15): set by every defence since 2026-11-22
        now = [raw[16 * s + 15] for s in (0, 1)]
        hit = [s for s in (0, 1) if now[s] and not prev[s]]  # a new defence: the timer rises from 0
        prev = now
        if not hit:
            continue
        s = hit[0]
        tint = raw[16 * s + 15]
        clips = [0xAB if tint & 0x80 else 0xAA] * 2   # label: Counter (swirl bit) or another defence
        ev = dict(side=s, clip=hex(clips[s]), frames=[])
        for k in range(frames):
            info = side_info(s)
            ev['frames'].append(info)
            if k % every == 0:
                p = drv.shot(f'live_{seen}_{k:03d}', HERE)
                im = Image.open(p).convert('RGB')
                im = im.crop((0, 297, im.width, 1015)).resize((480, 270))
                d = ImageDraw.Draw(im)
                d.rectangle((0, 0, 480, 18), fill=(0, 0, 0))
                d.text((6, 3), f'P{s + 1} {NAMES[clips[s]]}  tint {info["tint"]} aura {info["aura"]}',
                       fill=(255, 255, 255))
                out.append(im)
                Path(p).unlink()
            step()
        log.append(ev)
        prev = [1, 1]                                  # wait for both timers to run out again
        print(json.dumps(dict(side=s, clip=ev['clip'], tint=[f['tint'] for f in ev['frames'][:12]],
                              aura=[f['aura'] for f in ev['frames'][:40]])), flush=True)
        seen += 1
        if seen >= events:
            break
    drv.call('continue')
    if out:
        out[0].save(HERE / f'defence_live_{p1}_{p2}.gif', save_all=True, append_images=out[1:], duration=33 * every,
                    loop=0)
    (HERE / f'defence_live_{p1}_{p2}.json').write_text(json.dumps(dict(p1=p1, p2=p2, events=log), indent=1))


if __name__ == '__main__':
    a = sys.argv[1:]
    opt = lambda k, d: int(a[a.index(k) + 1]) if k in a else d
    pos = [int(x) for x in a if not x.startswith('--') and (a.index(x) == 0 or not a[a.index(x) - 1].startswith('--'))]
    main(pos[0] if pos else 0, pos[1] if len(pos) > 1 else 7, opt('--events', 4), opt('--frames', 60),
         opt('--step', 3))
