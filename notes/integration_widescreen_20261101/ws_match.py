"""Gameplay with WIDESCREEN ON on the candidate, 2346. Native menus and input; the setting bit is set in RAM after the
menu test proved the row (nothing is saved). Routes: command bar in one Normal bar, Practice, 2P VS on Comet's stage, Gas-O VS."""
import json, sys, time
from pathlib import Path
from PIL import Image
HERE = Path(__file__).resolve().parent; ROOT = HERE.parents[1]; OUT = HERE/'ws'; OUT.mkdir(exist_ok=True)
sys.path[:0] = [str(ROOT/'tools'), str(ROOT/'notes/four_beat_guidance_20261030/candidate')]
import mcp_client, runtime
runtime.OUT = OUT; runtime.IMAGE = ROOT/'BAG2_build/candidate'
FLAG, ASPECT, MAGIC = 0x8005495D, 0x800527D4, 0x800527D0
ROUTES = {'normal': (0, {}), 'practice': (0, dict(practice=True)),
          'two_comet': ((0, 0), dict(two=True, stage_moves=('Right',))),
          'gaso_vs': ((0, 2), dict(two=True, character_moves=('Down',)*5+('Right',)))}
res = {}
with mcp_client.NativeMCP('http://127.0.0.1:2346/mcp') as c:
    h = runtime.Harness(c)
    for name in sys.argv[1:] or ROUTES:
        mode, kw = ROUTES[name]
        h.cold_boot(mode, **kw)
        h.call('write_memory', address=hex(FLAG), data='%02x' % (h.raw(FLAG, 1)[0] | 0x80))
        h.call('continue'); end = time.monotonic()+50
        while not h.v(0x8005FC06, 1) or h.v(0x8005FB74, 2) % 4:
            assert time.monotonic() < end, 'commands never started'
            time.sleep(.02)
        h.call('pause')
        bar = h.v(0x8005FB74, 2)
        while h.v(0x8005FB74, 2) == bar: h.frames(1)
        bar = h.v(0x8005FB74, 2); log = []; i = 0
        while h.v(0x8005FB74, 2) == bar and i < 80:
            p = OUT/f'm_{name}_{i:02d}.png'; h.call('take_screenshot', path=str(p)); st = h.state(); log.append(dict(i=i, clock=st['clock'], beats=st['beats'])); h.frames(2); i += 1
        aspect = int.from_bytes(h.raw(ASPECT, 2), 'little'); magic = int.from_bytes(h.raw(MAGIC, 4), 'little')
        v = h.verify('ws_'+name)
        ims = []
        for r in log:
            q = OUT/f'm_{name}_{r["i"]:02d}.png'
            for _ in range(40):
                try:
                    m = Image.open(q).convert('RGB'); break
                except OSError: time.sleep(.05)
            W, H = m.size; a = H*4//3; ims.append(m.crop(((W-a)//2, 0, (W+a)//2, H)).resize((H*16//9, H)))
        b = log[0]['beats']; idx = lambda t: min(log, key=lambda r: abs(r['clock']-t))['i']
        pick = [idx(b[0]+6), idx(b[0]+18), idx(b[1]+6), idx(b[2]+6), idx(b[3]+6), idx(b[3]+18)]
        w = 480; hh = ims[0].size[1]*w//ims[0].size[0]; s = Image.new('RGB', (w*2, hh*3))
        for k, j in enumerate(pick): s.paste(ims[j].resize((w, hh)), ((k % 2)*w, (k//2)*hh))
        s.save(OUT/f'sheet_{name}.png')
        res[name] = dict(aspect=hex(aspect), magic=hex(magic), flag=hex(h.raw(FLAG, 1)[0]), stage=v['state']['stage'], verified_bytes=v['verified_bytes'], samples=len(log))
        print('RESULT', name, json.dumps(res[name]), flush=True)
        assert aspect == 0x1334 and magic == 0x4CCCCCCE, res[name]
    h.call('set_speed', speed=1); h.call('continue')
(OUT/'match_results.json').write_text(json.dumps(res, indent=2)+'\n')
