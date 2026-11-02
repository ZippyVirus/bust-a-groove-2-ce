"""Every frame from before the first beat: which shades do the six green pieces emit?
Private emulator (2351), test image. Native menus and input only. Writes shades.json."""
import importlib.util, json, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
sys.path[:0] = [str(HERE), str(ROOT/'tools'), str(ROOT/'notes/four_beat_guidance_20261030/candidate')]
import mcp_client, runtime
spec = importlib.util.spec_from_file_location('combined_fill', ROOT/'notes/command_bar_fill_20261101/fill_runtime.py')
fill = importlib.util.module_from_spec(spec); sys.modules['combined_fill'] = fill; spec.loader.exec_module(fill)
OUT = HERE/'shades'; OUT.mkdir(exist_ok=True)
runtime.OUT = fill.OUT = OUT
runtime.IMAGE = ROOT/'BAG2_build/tests/integration-flash'
BP = 0x800981D4
out = {}
with mcp_client.NativeMCP('http://127.0.0.1:2351/mcp') as c:
    h = runtime.Harness(c)
    for name, mode in (('normal', 0), ('easy', 2), ('mix', 1)):
        h.cold_boot(mode)
        rows = []
        h.call('breakpoint', action='add', type='execute', address=hex(BP))
        deadline = time.monotonic() + 170
        try:
            h.call('continue')
            while True:
                while h.call('get_status')['state'] != 'paused':
                    assert time.monotonic() < deadline, 'timeout'
                    time.sleep(.01)
                regs = h.call('read_registers')
                assert int(regs['pc'], 16) == BP
                st = h.state(); side = int(regs['a3'], 16); start = h.v(0x80052E10); ret = int(regs['ra'], 16)
                h.call('breakpoint', action='disable', type='execute', address=hex(BP))
                h.call('breakpoint', action='add', type='execute', address=hex(ret))
                h.call('continue')
                while h.call('get_status')['state'] != 'paused':
                    assert time.monotonic() < deadline
                    time.sleep(.002)
                h.call('breakpoint', action='remove', type='execute', address=hex(ret))
                sprites = [p for p in fill.decode(h.raw(start, h.v(0x80052E10) - start)) if p['k'] == 's'][:6]
                b = st['beats']
                rows.append(dict(side=side, clock=st['clock'], started=st['started'], bar=st['bar'], beats=b,
                                 green=[(p['shade'], p['clut']) for p in sprites]))
                # Stop after three complete bars once commands have started.
                if st['started']:
                    first_bar = next(r['bar'] for r in rows if r['started'])
                    if st['bar'] >= first_bar + 12:
                        break
                h.call('breakpoint', action='enable', type='execute', address=hex(BP))
                h.call('continue')
        finally:
            h.call('breakpoint', action='remove', type='execute', address=hex(BP))
            h.call('pause')
        guided = mode != 1
        for side in (0, 1):
            d = [r for r in rows if r['side'] == side]
            sigs = {}
            for r in d:
                z = not r['started'] or r['clock'] < r['beats'][0]
                sigs.setdefault('zero' if z else 'after', set()).update(map(tuple, r['green']))
            zero, after = sigs.get('zero', set()), sigs.get('after', set())
            dark = {(0x7f, fill.GREEN)}
            if guided:
                assert zero == dark, (name, side, zero)
                assert after == dark | {(0xF8, fill.GREEN_FLASH)}, (name, side, after)
            out[f'{name}_side{side}'] = dict(rows=len(d), zero_beat_rows=sum(not r['started'] or r['clock'] < r['beats'][0] for r in d),
                                             zero=sorted(zero), after=sorted(after),
                                             first_started=next((dict(clock=r['clock'], bar=r['bar'], beats=r['beats'], green=r['green']) for r in d if r['started']), None))
            print('PASS' if guided else 'INFO', name, side, json.dumps(out[f'{name}_side{side}']), flush=True)
    h.call('set_speed', speed=1)
    h.call('continue')
(OUT/'shades.json').write_text(json.dumps(out, indent=2)+'\n')
