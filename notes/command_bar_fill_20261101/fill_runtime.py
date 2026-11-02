"""Cold-boot verification of the full-height command fill. Private emulator only (client.json).
Native menus and controller input; no save states; no gameplay/timing/score writes.
Usage: fill_runtime.py route [route...]
"""
import json, struct, sys, time
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
sys.path[:0] = [str(HERE), str(ROOT / 'tools'), str(ROOT / 'notes/four_beat_guidance_20261030')]
import mcp_client, runtime
from relayout import linked

OUT = HERE / 'evidence'
OUT.mkdir(exist_ok=True)
runtime.OUT = OUT
runtime.IMAGE = ROOT / 'BAG2_build/tests/command-bar-fill-fix'
GREEN, GREEN_FLASH, RED, RED_FLASH = 0x10FE, 0x10BE, 0x117E, 0x113E
ROUTES = {
    'normal': (0, {}), 'easy': (2, {}), 'mix': (1, {}),
    'two_normal': ((0, 0), dict(two=True, stage_moves=('Right',))),
    'two_mixed': ((2, 1), dict(two=True, stage_moves=('Right', 'Right'))),
    'practice': (0, dict(practice=True)),
    'gaso_vs': ((0, 2), dict(two=True, character_moves=('Down',) * 5 + ('Right',))),
}


def decode(p):
    out = []
    i = 0
    while i < len(p):
        n = ((struct.unpack_from('<I', p, i)[0] >> 24) + 1) * 4
        assert n >= 8 and i + n <= len(p)
        q = p[i:i + n]
        i += n
        if q[7] == 0x66:
            out.append(dict(k='s', shade=q[4], x=struct.unpack_from('<h', q, 8)[0], y=struct.unpack_from('<h', q, 10)[0],
                            clut=struct.unpack_from('<H', q, 14)[0], w=struct.unpack_from('<h', q, 16)[0],
                            h=struct.unpack_from('<h', q, 18)[0]))
        elif q[7] == 0x64:
            out.append(dict(k='i', x=struct.unpack_from('<h', q, 8)[0], y=struct.unpack_from('<h', q, 10)[0], shade=q[4]))
        elif q[7] & 0xfc == 0x2c:
            xy = [struct.unpack_from('<hh', q, o) for o in (8, 16, 24, 32)]
            xs = [a for a, _ in xy]
            ys = [b for _, b in xy]
            out.append(dict(k='q', clut=struct.unpack_from('<H', q, 14)[0], w=max(xs) - min(xs), h=max(ys) - min(ys),
                            cx=(max(xs) + min(xs)) / 2, cy=(max(ys) + min(ys)) / 2))
    return out


def check(st, side, pk):
    """Every assertion is about packets the game actually emitted for that side this frame."""
    mode = st['modes'][side]
    b = st['beats']
    clock = st['clock']
    frame = [p for p in pk if p['k'] == 's']
    filled = [p for p in frame if p['shade'] != 0x7f]
    quads = [p for p in pk if p['k'] == 'q']
    st['fill'] = fill = sum(p['w'] for p in filled)
    age = clock - b[3]
    if mode == 1:
        assert not filled and not quads, st
        assert all(p['clut'] in (GREEN, GREEN_FLASH, RED, RED_FLASH) for p in frame)
        return
    ages = [clock - t for t in b[:3] if 0 <= clock - t < 8]
    want = 56 * sum(clock >= t for t in b[:3]) if ages else 0  # nothing lit between flashes
    assert fill == want, (fill, want, clock, b)
    shade = 0xF8  # one flash level: no fade, no remnant
    for p in filled:
        assert p['clut'] == GREEN_FLASH and p['h'] == 17 and p['shade'] == shade, (p, shade, st)
    for p in frame:
        if p['shade'] == 0x7f and p['clut'] not in (RED, RED_FLASH):
            assert p['clut'] == GREEN and p['h'] == 17, p
    if 0 <= age < 8:
        assert not any(p['clut'] == RED for p in frame), 'red flash not held during bounce'
        if st['popup'][side]:
            assert not quads
        else:
            assert len(quads) == 1 and quads[0]['clut'] == RED_FLASH and quads[0]['w'] <= 36 and quads[0]['h'] <= 22, quads
    else:
        assert not quads, (age, quads)


def shot_key(st):
    age = st['clock'] - st['beats'][3]
    f = st['fill']
    if 0 <= age < 2:
        return 'bounce'
    if 0 <= st['clock'] - st['beats'][1] < 2:
        return 'beat2'
    if 0 <= st['clock'] - st['beats'][2] < 2:
        return 'beat3'
    if f == 56 and st['clock'] - st['beats'][0] >= 2:
        return 'seg1'
    if f == 112 and st['clock'] - st['beats'][1] >= 2:
        return 'seg2'
    if f == 168 and age < 0 and st['clock'] - st['beats'][2] >= 2:
        return 'seg3'
    if st['clock'] - st['beats'][0] < 2:
        return 'begin'
    if f == 0 and age < 0 and st['clock'] - st['beats'][0] >= 8:
        return 'between'
    return 'hold' if age >= 9 else None


def capture(h, prefix, cycles=4):
    if not h.v(0x8005FC06, 1):
        h.call('continue')
        end = time.monotonic() + 40
        while not h.v(0x8005FC06, 1):
            assert time.monotonic() < end, 'commands never started'
            time.sleep(.1)
        h.call('pause')
    bp = 0x800981D4
    h.call('breakpoint', action='add', type='execute', address=hex(bp))
    rows = []
    seen = set()
    last = None
    bars = 0
    deadline = time.monotonic() + 170
    try:
        h.call('continue')
        while bars < cycles:
            while h.call('get_status')['state'] != 'paused':
                assert time.monotonic() < deadline, ('capture timeout', bars)
                time.sleep(.01)
            regs = h.call('read_registers')
            assert int(regs['pc'], 16) == bp
            st = h.state()
            side = int(regs['a3'], 16)
            start = h.v(0x80052E10)
            ret = int(regs['ra'], 16)
            h.call('breakpoint', action='disable', type='execute', address=hex(bp))
            h.call('breakpoint', action='add', type='execute', address=hex(ret))
            h.call('continue')
            while h.call('get_status')['state'] != 'paused':
                assert time.monotonic() < deadline
                time.sleep(.002)
            h.call('breakpoint', action='remove', type='execute', address=hex(ret))
            pk = decode(h.raw(start, h.v(0x80052E10) - start))
            st.update(side=side, packets=pk)
            if st['started'] and st['bar'] >= 4:
                check(st, side, pk)
                rows.append(st)
                if st['bar'] != last:
                    last = st['bar']
                    bars += 1
                    print('BAR', prefix, st['bar'], st['beats'], flush=True)
                key = shot_key(st)
                if key and (side, key) not in seen:
                    h.frames(1)
                    h.call('take_screenshot', path=str(OUT / f'{prefix}_side{side}_{key}.png'))
                    seen.add((side, key))
            h.call('breakpoint', action='enable', type='execute', address=hex(bp))
            h.call('continue')
    finally:
        h.call('breakpoint', action='remove', type='execute', address=hex(bp))
        h.call('pause')
        (OUT / f'{prefix}_rows.json').write_text(json.dumps(rows) + '\n')
    return rows, sorted(seen)


def summarize(rows, mode):
    res = {}
    for side in (0, 1):
        d = [r for r in rows if r['side'] == side]
        assert d, ('side never drawn', side)
        sel = mode[side] if isinstance(mode, tuple) else mode
        q = [p for r in d for p in r['packets'] if p['k'] == 'q']
        res[side] = dict(samples=len(d), native_mode=d[0]['modes'][side], human_flag=d[-1]['human'][side],
                         min_fill=min(r['fill'] for r in d), max_fill=max(r['fill'] for r in d),
                         shades=sorted({p['shade'] for r in d for p in r['packets'] if p['k'] == 's' and p['shade'] != 0x7f}),
                         bounce_rows=len(q), bounce_w=sorted({p['w'] for p in q}),
                         popup_rows=sum(r['popup'][side] for r in d),
                         arrow_rows=sum(any(p['k'] == 'i' for p in r['packets']) for r in d))
        assert d[0]['modes'][side] == sel
        if sel == 1:
            assert res[side]['max_fill'] == 0 and not q
        else:
            assert res[side]['max_fill'] == 168 and q and res[side]['shades'] == [0xF8]
            assert {r['fill'] for r in d} <= {0, 56, 112, 168}, sorted({r['fill'] for r in d})
            assert any(r['fill'] == 0 and r['clock'] >= r['beats'][0] + 8 for r in d), 'never dark between flashes'
    return res


if __name__ == '__main__':
    with mcp_client.NativeMCP() as c:
        h = runtime.Harness(c)
        assert c.url == mcp_client.CLIENT['url']
        for name in sys.argv[1:]:
            mode, kw = ROUTES[name]
            h.cold_boot(mode, **kw)
            rows, seen = capture(h, name, cycles=4 if kw.get('two') else 3)
            v = h.verify(name)
            s = dict(summary=summarize(rows, mode) if name != 'practice' else 'see rows', shots=seen,
                     verified_bytes=v['verified_bytes'], build=v['build'], stage=v['state']['stage'],
                     dancers=list(h.raw(linked(0x8005FB90), 8)), game_type=h.v(0x8005E6A4, 2))
            (OUT / f'{name}_summary.json').write_text(json.dumps(s, indent=2) + '\n')
            print(name, json.dumps(s), flush=True)
        h.call('set_speed', speed=1)
        h.call('continue')
