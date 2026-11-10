"""Undo the SHORTY (1G) JP save on the persistent card in-game: from the data loaded at this boot, set SHORTY (1G) to US
and SAVE DATA (YES). Leaves Options."""
import sys, time
sys.argv = [sys.argv[0], 'noop']
import shorty_rt as T
from shorty_rt import *            # noqa
boot(speed=2)
print("bits loaded", hex(rt(T.SAVE_BITS, 1)[0]), flush=True)
T.soundtrack_page()
tap('Cross', .6); tap('Right', .5); tap('Cross', .6)          # page 2
tap('Down', .35); tap('Down', .35)                           # SHORTY (1G)
tap('Cross', 1.0); tap('Up', .5); tap('Cross', 1.0)          # US
print('bits', hex(rt(T.SAVE_BITS, 1)[0]), flush=True)
for _ in range(4):
    if read(0x8009E58C, 1) == 0:
        break
    tap('Triangle', 1.2)
tap('Up', .6); tap('Up', .6); tap('Cross', 1.0)              # MEMORY CARD (from TWEAKS, row 3)
tap('Cross', 1.5)                                             # SAVE DATA
T.save('revert_01_prompt')
tap('Up', .6); tap('Cross', 1.0)                             # YES
time.sleep(6)
T.save('revert_02_result')
tap('Cross', 1.0)
print('bits after save', hex(rt(T.SAVE_BITS, 1)[0]), flush=True)
