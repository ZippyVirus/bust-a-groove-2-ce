"""SHOW STEALER! in play (NEW CE 2026-11-26; meter_hud.c stealer(), tools/show_stealer.py).

Cold boot of the harness disc, VERSUS Heat vs Hiro, both CPU 100 (or as given). Waits for a stolen solo: the first solo
after a both section that starts with g_StolenTurn set (match_frame.c), seen as g_SoloSectionCount rising with
g_StolenTurn != 0. --force writes P1's MatchSide.hit_flag_b = 1 every polled step until the next solo begins (FORCED,
recorded; drv.write translates Studio addresses through the relink, as drv.read does) so P2 steals it; without it the steal must come from a real hit. On the steal the emulator pauses and every
3rd frame is kept for 66 frames (about one bar and a bit), then a GIF and a JSON are written.

    python stealer_probe.py [--force] [--p1 0] [--p2 8] [--minutes 6]
Writes stealer_<natural|forced>.gif / .json beside this file.
"""
import json, struct, sys, time
from pathlib import Path
from PIL import Image, ImageDraw
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import trap_probe as T
from defence_live import step
drv = T.drv

SOLO_COUNT, STOLEN, SIDE, SIDE_STRIDE = 0x8005FBA0, 0x801CC4DA, 0x8005FC18, 0x32
a = sys.argv[1:]
FORCE = '--force' in a
arg = lambda k, d: int(a[a.index(k) + 1]) if k in a else d
P1, P2, MINUTES = arg('--p1', 0), arg('--p2', 8), arg('--minutes', 6)
kind = 'forced' if FORCE else 'natural'
out = dict(kind=kind, p1=P1, p2=P2, disc=T.ENV['disc'], forced='P1 hit_flag_b = 1, recover_bars = 2, P2 hit_flag_b = 0 until the solo' if FORCE else None,
           events=[])


def say(*x):
    print(time.strftime('%H:%M:%S'), *x, flush=True)
    out['events'].append(' '.join(map(str, x)))


try:
    say('boot + match', kind)
    T.harness_match(P1, P2, [100, 100])
    drv.call('set_speed', speed=1)
    T.wait_dancing()
    seen, t0 = drv.read(SOLO_COUNT, 1), time.monotonic()
    say('dancing; solo count', seen)
    while time.monotonic() - t0 < MINUTES * 60:
        if FORCE:
            drv.write(SIDE + 0x2E, bytes([1]))     # hit_flag_b
            drv.write(SIDE + 0x22, bytes([2, 0]))   # recover_bars: the judge keeps the flag
            drv.write(SIDE + SIDE_STRIDE + 0x2E, bytes([0]))   # P2 not hit: one side only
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
    # NEW 2026-11-26: the crowd cheer (SFX 0x19, tools/show_stealer_cheer.py) in the SFX voice slots
    # (g_SfxSlots 8006EEE8: 24 x {vab | 0x8000, program, pitch, id}) and the VAB header heap's fill
    # (cursor 80080670 from base 8006EFB0, limit 0x116C0; Sound_RegisterBankSfx 8002CBE0)
    slots = lambda: [struct.unpack_from('<4H', drv.raw(0x8006EEE8, 192), 8 * i) for i in range(24)]
    heap = lambda: drv.read(0x80080670, 4) - drv.R.linked(0x8006EFB0, drv.EXE)
    cheer = [i for i, s in enumerate(slots()) if s[3] == 0x19 and s[0] != 0xFFFF]
    out['cheer_slots_at_steal'] = cheer
    out['vab_header_heap'] = dict(used=heap(), limit=0x116C0)
    say('cheer 0x19 in slots', cheer, '| VAB header heap', heap(), 'of', 0x116C0)
    # --inject (NEW 2026-11-26, FORCED): a combo word on the stealer's side while SHOW STEALER! shows, to see it hidden
    # (meter_hud.c words()). g_HudPopups 8009EF70, HudPopupSide 0x226 bytes, popup 0 of the stealer's side: state 1
    # (layout), type 0 (the 3-streak word: PopupNextState 0, it never flies, so no lamp changes). Letter scales are read
    # back each frame (+0x10 of each 0x20-byte glyph; 0 = hidden).
    INJECT = '--inject' in a
    pop = 0x8009EF70 + 0x226 * (drv.read(STOLEN, 1) - 1)
    if INJECT:
        drv.write(pop + 0x104, bytes([1, 0, 0]))          # state 1, type 0, miss 0
        drv.write(pop + 0x110, bytes([0, 0]))             # jitter_tick
        out['forced'] = (out['forced'] or '') + '; a type-0 combo word injected on the stealer\'s side'
        out['injected_word'] = []
    frames = []
    for k in range(66):
        if INJECT:
            raw = drv.raw(pop, 0x112)
            out['injected_word'].append(dict(frame=k, state=raw[0x104], step_time=struct.unpack_from('<h', raw, 0x102)[0],
                                             scales=[struct.unpack_from('<h', raw, 0x20 * i + 0x10)[0] for i in range(6)]))
        if k % 3 == 0:
            p = drv.shot(f'st_{kind}_{k:02d}', HERE)
            im = Image.open(p).convert('RGB').crop((0, 297, 1278, 1015)).resize((640, 360))
            ImageDraw.Draw(im).text((6, 3), f'SHOW STEALER! {kind}: P{drv.read(STOLEN, 1)} stole the solo, frame {k}',
                                    fill=(255, 255, 0))
            frames.append(im)
            if k in (0, 30):
                im.save(HERE / f'stealer_{kind}_{k:02d}.png')
            if k in (0, 15, 30, 45):                # full-resolution crop of the stealer's half (seams, overlaps)
                full = Image.open(p).convert('RGB')
                full.crop((full.width // 2, full.height * 50 // 100, full.width, full.height * 85 // 100)).save(
                    HERE / f'stealer_{kind}_full_{k:02d}.png')
            Path(p).unlink()
        step()
    frames[0].save(HERE / f'stealer_{kind}.gif', save_all=True, append_images=frames[1:], duration=100, loop=0)
    out['verdict'] = f'captured {len(frames)} frames'
    drv.call('continue')
finally:
    (HERE / f'stealer_{kind}.json').write_text(json.dumps(out, indent=1))
    say('done', out.get('verdict'))
