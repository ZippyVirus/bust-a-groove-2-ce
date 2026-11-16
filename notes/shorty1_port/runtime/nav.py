"""Interactive pad helper on the running emulator (no boot): python nav.py NAME key [key ...]; screenshot NAME."""
import sys, time
name, keys = sys.argv[1], sys.argv[2:]
sys.argv = [sys.argv[0], 'noop']
import shorty_rt as T
from shorty_rt import *            # noqa
for k in keys:
    tap(k, .8)
time.sleep(.8)
print('options page', read(0x8009E58C, 1), 'row', read(0x80191AD5, 1), 'state', read(STATE), 'bits', hex(rt(T.SAVE_BITS, 1)[0]))
T.save(name)
