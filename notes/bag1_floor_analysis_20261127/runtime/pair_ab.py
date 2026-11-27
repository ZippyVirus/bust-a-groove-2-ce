"""Capoeira (1G)'s pair-midpoint framing in play (NEW CE 2026-11-27, user: "Fix what's not covered"; BAG1_CAMERA.md
items 6/7: BAG1 frames the alien pair's midpoint, BAG1 80016B80).

Cold boot of the harness disc, VERSUS P1 Capoeira (1G) (select object 10, R1 twice: variant 03) v P2 Kitty-N, both
CPU 100, on stage 24 (his). Once dancing, the shared offset helper (tools/frida_camera.py, in the stage's dead mode-3
range) is found in the loaded overlay by its code, and an execute breakpoint on its store (`sw t0, 0(a1)`) pauses
the game HITS times. At each stop with a0 = a Capoeira (1G) actor (id byte +4 = 37): the helper's result t0..t2 and
BAG1's midpoint computed here from RAM, (2 * source + companion +0x810 - main +0x810) >> 1, source = +0x1524 (or +0x810
during Fever). Then screenshots every 2.5 s for SECONDS as a contact sheet.

    python pair_ab.py NAME [--hits 40] [--seconds 60]
"""
import json, struct, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
args = sys.argv[1:]
sys.argv = sys.argv[:1] + ['_pair']
import floor_ab as F                                   # noqa: E402
from PIL import Image, ImageDraw                       # noqa: E402
drv, T = F.drv, F.T
NAME = args[0]
HITS = int(args[args.index('--hits') + 1]) if '--hits' in args else 40
WINDOW = float(args[args.index('--window') + 1]) if '--window' in args else 150
SECONDS = float(args[args.index('--seconds') + 1]) if '--seconds' in args else 60
LO, HI = 0x801DB1B8, 0x801EA000
CAPO, STAGE = 37, 24
out = dict(disc=T.ENV['disc'], hits=[], shots=[])


class Game(F.Game):
    def prepare_capo(self):
        self.boot()
        self.tap('Down'); self.tap('Cross', wait=1)
        end = time.monotonic() + 20
        while self.val(0x8005E7B4) != 13:
            if time.monotonic() > end:
                raise RuntimeError('VS select timeout')
            time.sleep(.1)
        time.sleep(.5)
        self.choose(10, 0)
        for _ in range(2):
            self.tap('R1', slot=0, wait=.5)
        self.tap('Right', slot=1); self.choose(7, 1)
        for side in (0, 1):
            self.tap('Cross', slot=side, wait=.5)
            self.tap('Cross', slot=side, wait=.6)
        time.sleep(1)
        ring = list(self.raw(0x800960F8, 32))
        slot = ring.index(STAGE)
        for _ in range(40):
            if self.val(0x80096F56, 1) == slot:
                break
            self.tap('Right')
        assert self.val(0x80096F56, 1) == slot
        self.call('press_button', button='Cross', slot=0, duration_frames=3)


def regs():
    r = drv.call('read_registers')
    g = r.get('gpr', r)
    return {k.lower().lstrip('$'): int(str(v), 16) for k, v in g.items()}


def word(a, signed=True):
    return struct.unpack('<i' if signed else '<I', drv.rt(a, 4))[0]


def find_store():
    mem = b''.join(drv.rt(a, 0x1000) for a in range(LO, HI, 0x1000))
    w = struct.unpack(f'<{len(mem) // 4}I', mem)
    for i in range(len(w) - 40):
        if w[i] == 0x240C000E and w[i + 1] == 0x356B0004:      # li t4, 14; ori t3, t3, 4 (the pair test)
            for j in range(i, i + 40):
                if w[j] == 0xACA80000:                          # sw t0, 0(a1): offset_store
                    return LO + 4 * j
    raise SystemExit('offset helper not found in the loaded stage overlay')


try:
    with Game() as g:
        g.prepare_capo()
    drv.call('set_speed', speed=1)
    T.wait_dancing()
    store = find_store()
    out['store'] = hex(store)
    print('offset helper store', hex(store), flush=True)
    drv.call('breakpoint', action='clear')
    drv.call('breakpoint', action='add', type='execute', address=hex(store))
    t0, seen = time.monotonic(), 0
    while len(out['hits']) < HITS and time.monotonic() - t0 < WINDOW and drv.read(0x8005E7B4) == 19:
        st = drv.call('get_status')
        if st.get('state') != 'paused':
            time.sleep(0.02)
            continue
        r = regs()
        a0 = r['a0']
        if r.get('pc') == store and 0x80000000 <= a0 < 0x80200000:
            seen += 1
            cid = drv.rt(a0 + 4, 2)
            out.setdefault('stops', []).append((st.get('frame_number'), hex(a0), cid[0], cid[1]))
            if True:
                comp = struct.unpack('<I', drv.raw(0x80060E34 + 8 * cid[1], 4))[0]
                main = [word(a0 + 0x810 + 4 * k) for k in range(3)]
                spawn = [word(a0 + 0x1524 + 4 * k) for k in range(3)]
                live = main
                other = [word(comp + 0x810 + 4 * k) for k in range(3)] if 0x80000000 <= comp < 0x80200000 else None
                got = [((r[f't{k}'] ^ 0x80000000) - 0x80000000) for k in range(3)]
                exp_spawn = [(2 * s + o - m) >> 1 for s, o, m in zip(spawn, other, main)] if other else None
                exp_live = [(2 * s + o - m) >> 1 for s, o, m in zip(live, other, main)] if other else None
                out['hits'].append(dict(frame=st.get('frame_number'), actor=hex(a0), id=cid[0], branch=drv.raw(0x80028A00 + cid[0], 1)[0],
                                        side_byte=cid[1], companion=hex(comp),
                                        main=main, companion_pos=other, spawn=spawn, got=got,
                                        midpoint_spawn=exp_spawn, midpoint_live=exp_live,
                                        equals=('spawn' if got == exp_spawn else 'live' if got == exp_live else
                                                'source' if got in (spawn, live) else 'other')))
        drv.call('continue')
    drv.call('breakpoint', action='clear')
    if drv.call('get_status').get('state') == 'paused':
        drv.call('continue')
    out['stops_seen'] = seen
    kinds = [h['equals'] for h in out['hits']]
    out['summary'] = {k: kinds.count(k) for k in set(kinds)}
    print('hits', len(out['hits']), 'of', seen, 'stops:', out['summary'], flush=True)
    for h in out['hits'][:3]:
        print(h, flush=True)
    frames, t1 = [], time.monotonic()
    while time.monotonic() - t1 < SECONDS and drv.read(0x8005E7B4) == 19:
        p = drv.shot('_pair', HERE / 'shots')
        im = Image.open(p).convert('RGB').resize((320, 240))
        ImageDraw.Draw(im).text((4, 2), f'{time.monotonic() - t1:5.1f}s', fill=(255, 255, 0))
        frames.append(im)
        time.sleep(2.5)
    if frames:
        s = Image.new('RGB', (320 * 6, 240 * ((len(frames[:24]) + 5) // 6)))
        for i, im in enumerate(frames[:24]):
            s.paste(im, ((i % 6) * 320, (i // 6) * 240))
        s.save(HERE / 'shots' / f'{NAME}_sheet.png')
finally:
    try:
        drv.call('breakpoint', action='clear')
        if drv.call('get_status').get('state') == 'paused':
            drv.call('continue')
    except Exception:
        pass
    (HERE / f'{NAME}.json').write_text(json.dumps(out, indent=1))
