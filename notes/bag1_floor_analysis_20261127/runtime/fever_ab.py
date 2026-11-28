"""BAG1 Fever close-ups in play (NEW CE 2026-11-27, user: "Fix what's not covered"; BAG1_CAMERA.md item 5b: BAG1's
three close-up targets, hip, head node and chest node, on BAG2's node array).

Cold boot of the harness disc, VERSUS Heat v Kitty-N, both CPU 100, on stage STAGE (default 17, Heat (1G)'s). From
START s after the dancing starts for LIMIT s (any game state, logged), every ~0.3 s: BAG2's camera pose (eye 8005E538,
target 8005E4A8), the Fever winner (8005FB89) and its hip (+0x1538), position (+0x810..) and head / chest node world y
(node array *(actor + 0x28), indices +0x80A / +0x80B, y at +0x44, stride 0xB0). A frame-exact screenshot (paused) when
the eye is within CLOSE of the target (a close-up), at most one per 0.6 s; an ordinary one every 4 s.

    python fever_ab.py NAME [--stage 17] [--start 115] [--limit 120] [--close 1400] [--state HEX] [--extras HEX] [--closeup]
"""
import json, math, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
args = sys.argv[1:]
sys.argv = sys.argv[:1] + ['_fever']
import floor_ab as F                                   # noqa: E402
from PIL import Image, ImageDraw                       # noqa: E402
drv, T = F.drv, F.T
NAME = args[0]
opt = lambda k, d: float(args[args.index(k) + 1]) if k in args else d
STAGE, START, LIMIT, CLOSE = int(opt('--stage', 17)), opt('--start', 115), opt('--limit', 120), opt('--close', 1400)
# BAG1 camera state shadow (BAG1 800612B0..) and extras of the stage's camera block (BAG2_build/generated/<port>/stage/
# stage_report.json camera.state / camera.extras; defaults: Heat (1G)'s): the Fever flag (extras +0, 0x200), the path
# counter (BAG1 8006131C) and the close-up flag (BAG1 80061320)
STATE = int(args[args.index('--state') + 1], 16) if '--state' in args else 0x801DEA7C   # Heat (1G), disc aq
EXTRAS = int(args[args.index('--extras') + 1], 16) if '--extras' in args else 0x801DF3B4
CLOSEUP = '--closeup' in args    # FORCED: BAG1's 1-in-4 close-up roll (flag BAG1 80061320 = state + 0x70) set to 1
out = dict(disc=T.ENV['disc'], stage=STAGE, forced='P1 score 8005FBE8 held at max(60000, P2 + 30000) from six beats before the chart end', rows=[],
           shots=[])


def s32(b, o=0):
    return int.from_bytes(b[o:o + 4], 'little', signed=True)


FORCED = []


def lead():
    """FORCED (recorded): from six beats before the chart's end, P1's score (8005FBE8, the combat line's score that
    g_Score follows; camera_ab.py --lead) is held at max(60,000, P2's + 30,000), so P1 wins above the Fever threshold
    (match_flow.c: hi >= threshold(scoring beats, 24000)); CPU 100 v 100 otherwise ties (a Draw, no Fever)."""
    if drv.read(0x8005E7B4) == 19 and drv.read(0x8005F7C0, 2, True) >= drv.read(0x8005FCA2, 2) - 6:
        v = max(60000, drv.read(0x8005FBEC, 4, True) + 30000)
        drv.write(0x8005FBE8, v.to_bytes(4, 'little', signed=True))
        if not FORCED:
            FORCED.append(v)


def sample():
    eye, tgt = drv.raw(0x8005E538, 12), drv.raw(0x8005E4A8, 12)
    row = dict(eye=[s32(eye, 4 * k) for k in range(3)], target=[s32(tgt, 4 * k) for k in range(3)],
               winner=drv.read(0x8005FB89, 1), state=drv.read(0x8005E7B4))
    side = (row['winner'] - 1) & 1
    actor = drv.read(0x80060E30 + 8 * side, 4)
    if 0x80000000 <= actor < 0x80200000:
        a = drv.rt(actor, 0x1540)
        nodes = int.from_bytes(a[0x28:0x2C], 'little')
        head, chest = a[0x80A], a[0x80B]
        row.update(hip=s32(a, 0x1538), stand=s32(a, 0x1528), pos=[s32(a, 0x810 + 4 * k) for k in range(3)], head=head, chest=chest)
        if 0x80000000 <= nodes < 0x80200000:
            row['head_y'] = s32(drv.rt(nodes + head * 0xB0 + 0x44, 4))
            row['chest_y'] = s32(drv.rt(nodes + chest * 0xB0 + 0x44, 4))
    row['dist'] = round(math.dist(row['eye'], row['target']))
    row['extra'] = hex(int.from_bytes(drv.rt(EXTRAS, 4), 'little'))
    sh = drv.rt(STATE + 0x6C, 8)
    row['counter'], row['closeup'] = int.from_bytes(sh[0:2], 'little'), sh[4]
    if CLOSEUP and row['extra'] == '0x200' and 0 < row['counter'] < 112 and not sh[4]:
        drv.call('write_memory', address=hex(STATE + 0x70), data='01')
        out.setdefault('forced_closeup', []).append(row['counter'])
    return row


if __name__ == '__main__':
    frames = []
    try:
        with F.Game() as g:
            g.prepare_stage(0, 7, STAGE)
        drv.call('set_speed', speed=1)
        T.wait_dancing()
        t0 = time.monotonic()
        while time.monotonic() - t0 < START:
            lead()
            time.sleep(0.5)
        last = ordinary = 0
        while time.monotonic() - t0 < START + LIMIT:
            now = time.monotonic() - t0
            lead()
            r = sample()
            r['t'] = round(now, 1)
            out['rows'].append(r)
            close = r['dist'] < CLOSE or (r['closeup'] and 113 <= r['counter'] <= 129)
            if (close and now - last > 0.3) or now - ordinary > 4:
                drv.call('pause')
                r2 = sample()
                p = drv.shot('_fv', HERE / 'shots')
                drv.call('continue')
                im = Image.open(p).convert('RGB').resize((320, 240))
                ImageDraw.Draw(im).text((4, 2), f"{now:5.1f}s d {r2['dist']} cnt {r2['counter']} tgt y {r2['target'][1]}",
                                        fill=(255, 255, 0))
                frames.append((close, im))
                out['shots'].append(dict(t=round(now, 1), close=close, **r2))
                if close:
                    last = now
                else:
                    ordinary = now
            time.sleep(0.05)
        pick = [im for c, im in frames if c][:16] or [im for _, im in frames][:16]
        if pick:
            s = Image.new('RGB', (320 * 4, 240 * ((len(pick) + 3) // 4)))
            for i, im in enumerate(pick):
                s.paste(im, ((i % 4) * 320, (i // 4) * 240))
            s.save(HERE / 'shots' / f'{NAME}_close.png')
        print(NAME, len(out['rows']), 'samples,', sum(1 for c, _ in frames if c), 'close-up shots', flush=True)
    finally:
        try:
            if drv.call('get_status').get('state') == 'paused':
                drv.call('continue')
        except Exception:
            pass
        (HERE / f'{NAME}.json').write_text(json.dumps(out, indent=1))
