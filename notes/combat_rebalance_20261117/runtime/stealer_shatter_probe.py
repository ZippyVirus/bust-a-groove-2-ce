"""SHOW STEALER! break-up exit in play (NEW CE 2026-11-26; meter_hud.c shards(), tools/show_stealer.py shards()).

Cold boot of the harness disc (environment.json), VERSUS Heat vs Hiro, both CPU 100. FORCED steal as
stealer_probe.py --force (P1 MatchSide.hit_flag_b = 1 until the next solo, so P2 steals it). From the steal the
emulator steps frame by frame for HOLD_MAX + 100 frames: every 3rd frame from the end of the hold is screenshotted
(the stealer's half), and every frame the packet allocator's fill is read (g_PrimNext 80052E10 minus this frame's
packet buffer 80080BA8 + g_FrameParity x 0x4B80, buffer size 0x4B80) to compare the whole word, the shards and the
frames before the steal.

    python stealer_shatter_probe.py [--minutes 6] [--classic]
Writes stealer_shatter.gif, stealer_shatter_sheet.png and stealer_shatter.json beside this file.
"""
import json, sys, time
from pathlib import Path
from PIL import Image, ImageDraw
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import trap_probe as T
from defence_live import step
drv = T.drv

SOLO_COUNT, STOLEN, SIDE, SIDE_STRIDE = 0x8005FBA0, 0x801CC4DA, 0x8005FC18, 0x32
PRIM_NEXT, PARITY, PRIM_BASE, PRIM_SIZE = 0x80052E10, 0x8005E7C8, 0x80080BA8, 0x4B80
a = sys.argv[1:]
MINUTES = int(a[a.index('--minutes') + 1]) if '--minutes' in a else 6
CLASSIC = '--classic' in a      # 2026-11-27: COMBAT RULES = CLASSIC (rule byte 800527FF = 1), SHOW STEALER! must still show
out = dict(disc=T.ENV['disc'], forced='P1 hit_flag_b = 1, recover_bars = 2, P2 hit_flag_b = 0 until the solo',
           events=[], prim=[])


def say(*x):
    print(time.strftime('%H:%M:%S'), *x, flush=True)
    out['events'].append(' '.join(map(str, x)))


def prim_used():
    """Bytes of this frame's packet buffer in use when the emulator stopped (None if the pointer is outside both)."""
    ptr = drv.read(PRIM_NEXT, 4)
    for base in (PRIM_BASE, PRIM_BASE + PRIM_SIZE):
        if base <= ptr <= base + PRIM_SIZE:
            return ptr - base
    return None


try:
    say('boot + match (forced steal)')
    T.harness_match(0, 8, [100, 100])
    if CLASSIC:
        drv.write(0x800527FF, bytes([1]))
        out['classic'] = drv.read(0x800527FF, 1)
        say('COMBAT RULES CLASSIC, rule byte', out['classic'])
    drv.call('set_speed', speed=1)
    T.wait_dancing()
    drv.call('pause')
    before = []
    for _ in range(60):                                   # the busiest frames before any steal, as a baseline
        step()
        before.append(prim_used())
    drv.call('continue')
    out['prim_before'] = dict(max=max(v for v in before if v is not None), samples=before)
    say('packet buffer before the steal: max', out['prim_before']['max'], 'of', PRIM_SIZE)
    seen, t0 = drv.read(SOLO_COUNT, 1), time.monotonic()
    while time.monotonic() - t0 < MINUTES * 60:
        drv.write(SIDE + 0x2E, bytes([1]))
        drv.write(SIDE + 0x22, bytes([2, 0]))
        drv.write(SIDE + SIDE_STRIDE + 0x2E, bytes([0]))
        n = drv.read(SOLO_COUNT, 1)
        if n != seen:
            st = drv.read(STOLEN, 1)
            say('solo', n, 'stolen turn', st)
            seen = n
            if st:
                drv.call('pause')
                break
        time.sleep(.05)
    else:
        raise SystemExit('no stolen solo in time')
    side = drv.read(STOLEN, 1)
    frames = []
    for k in range(260):
        used = prim_used()
        out['prim'].append(used)
        if k >= 90 and k % 3 == 0 and len(frames) < 48:
            p = drv.shot(f'ss_{k:03d}', HERE)
            full = Image.open(p).convert('RGB')
            half = full.crop((full.width // 2 * (side - 1), 0, full.width // 2 * side, full.height))
            im = half.resize((half.width // 2, half.height // 2))
            ImageDraw.Draw(im).text((6, 3), f'frame {k} packets {used}', fill=(255, 255, 0))
            frames.append(im)
            Path(p).unlink()
        step()
    frames[0].save(HERE / 'stealer_shatter.gif', save_all=True, append_images=frames[1:], duration=100, loop=0)
    pick = frames[::max(1, len(frames) // 8)][:8]
    sheet = Image.new('RGB', (pick[0].width * 4, pick[0].height * 2))
    for i, im in enumerate(pick):
        sheet.paste(im, ((i % 4) * im.width, (i // 4) * im.height))
    sheet.save(HERE / 'stealer_shatter_sheet.png')
    vals = [v for v in out['prim'] if v is not None]
    out['prim_max_after_steal'] = max(vals)
    out['verdict'] = (f'{len(frames)} frames captured; packet buffer max {max(vals)} after the steal vs '
                      f'{out["prim_before"]["max"]} before, of {PRIM_SIZE}')
    drv.call('continue')
finally:
    (HERE / 'stealer_shatter.json').write_text(json.dumps(out, indent=1))
    say('done', out.get('verdict'))
