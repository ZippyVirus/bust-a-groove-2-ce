"""SHORTY (1G) JP through a card save and a cold boot (private card copy): step 'set' sets JP, opens MEMORY CARD and
screenshots each step; step 'check' cold-boots and reads g_Save+0x3B."""
import sys, time, struct
step = sys.argv[1]
sys.argv = [sys.argv[0], 'noop']
import shorty_rt as T
from shorty_rt import *            # noqa
if step == 'set':
    boot(speed=2)
    T.set_shorty_jp()
    print('bits after set', hex(rt(T.SAVE_BITS, 1)[0]), flush=True)
    for _ in range(4):
        if read(0x8009E58C, 1) == 0:
            break
        tap('Triangle', 1.2)
    T.save('card_00_main')
elif step == 'check':
    boot(speed=2)
    time.sleep(25)
    print('after cold boot: g_Save+0x3B =', hex(rt(T.SAVE_BITS, 1)[0]), flush=True)
    T.save('card_10_after_boot')
