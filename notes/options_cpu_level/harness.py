"""CPU LEVEL runtime harness: cold boot, pad input only, reads (no RAM writes)."""
from pathlib import Path
import os, sys
ROOT = Path(__file__).resolve().parents[2]
os.chdir(ROOT)
exec(open(ROOT/'notes/port_regressions_20261024/runtime.py').read().split('command=sys.argv[1]')[0])
HERE = ROOT/'notes/options_cpu_level'
_call = call
def call(tool, **args):
    if tool in ('read_memory',):
        a = int(args['address'], 16)
        if 0x8005e2e0 <= a < 0x8008d2f8: args['address'] = hex(a + 0x14a0)
    return _call(tool, **args)
def shot(name): call('take_screenshot', path=str(HERE/(name+'.png')))
def set_levels(p1, p2):
    """Options > DEBUG rows 2/3 via Left/Right from OFF; then back to the title."""
    options()
    for _ in range(4): tap('Down', .25)
    tap('Cross', 1.2)
    assert read(0x8009e58c, 1) == 3, 'not on DEBUG'
    time.sleep(1)
    for side, want in ((0, p1), (1, p2)):
        target = 0xff if want is None else want
        for _ in range(40):
            if read(0x80191ad5, 1) == 2 + side: break
            tap('Down', .3)
        for _ in range(40):
            if raw(0x800527fc, 2)[side] == target: break
            tap('Right', .3)
        assert raw(0x800527fc, 2)[side] == target, ('level', side, raw(0x800527fc, 2).hex())
    shot('debug_levels')
    lv = raw(0x800527fc, 2).hex(); print('levels', lv, flush=True)
    tap('Triangle', 1.2); tap('Triangle', 2)
    return lv
