"""Character-select unlock mask with and without DEBUG > UNLOCK ALL (cold boots, empty card). NEW CE driver."""
import json, sys
from debug_rt import *       # noqa: F401,F403

out = {}
for unlock in (False, True):
    boot(speed=2)
    if unlock:
        debug_page(); to_page(1); drv.options_row(1); tap('Cross', .8)
        tap('Triangle', 1.0); tap('Triangle', 1.5)
    one_player(); time.sleep(1.5)
    out[f'unlock_{int(unlock)}'] = dict(unlocked_mask=hex(int.from_bytes(drv.rt(SELECT + 0x10, 4), 'little')), save=save_bytes(),
                                        shot=shot(f'mask_{int(unlock)}', SH).name)
    print(unlock, out[f'unlock_{int(unlock)}'], flush=True)
RESULTS['mask'] = out
OUT.write_text(json.dumps(RESULTS, indent=1) + '\n', newline='\n')
