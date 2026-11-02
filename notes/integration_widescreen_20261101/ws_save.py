"""Does WIDESCREEN survive SAVE DATA and a cold boot, in both directions? Private emulator 2351 and its private card, candidate image."""
import os, sys
os.environ['DUCKSTATION_MCP_URL'] = 'http://127.0.0.1:2351/mcp'
from ws_common import *
import hashlib
CARD = ROOT/'.claude/worktrees/command-bar-fill-fix/BAG2_build/tests/command-bar-fill-fix/runtime/memcards/BAG2CE_private.mcd'
sha = lambda: hashlib.sha256(CARD.read_bytes()).hexdigest()[:16]
def setting(on):
    drv.options(); drv.options_row(3); drv.tap('Cross', 1.0); assert drv.read(0x8009E58C, 1) == 1
    drv.options_row(3); drv.tap('Cross', .8); drv.tap('Down' if on else 'Up', .3); drv.tap('Cross', .6)
    assert bool(flag() & 0x80) == on, hex(flag())
    drv.tap('Triangle', 1.0)
def save(tag):
    drv.options_row(1); drv.tap('Cross', 1.5); assert drv.read(0x80191AD5, 1) == 1, drv.read(0x80191AD5, 1)
    drv.tap('Cross', 1.5); snap(f'{tag}_prompt'); drv.tap('Up', .4); snap(f'{tag}_yes'); drv.tap('Cross', 1.0)
    time.sleep(6); snap(f'{tag}_done'); drv.tap('Cross', 1.5); drv.tap('Triangle', 1.0)
res = {}
call('set_speed', speed=2) if False else None
drv.boot(speed=2); res['start'] = dict(flag=hex(flag()), card=sha()); print(res, flush=True)
assert not flag() & 0x80
setting(True); save('50_on'); time.sleep(2); res['saved_on'] = dict(flag=hex(flag()), card=sha()); print(res['saved_on'], flush=True)
drv.boot(speed=2); res['boot_after_on'] = hex(flag()); print('after reboot', res['boot_after_on'], flush=True); snap('52_title_after_reboot_on')
assert flag() & 0x80, 'ON did not survive save and reboot'
setting(False); save('53_off'); time.sleep(2); res['saved_off'] = dict(flag=hex(flag()), card=sha()); print(res['saved_off'], flush=True)
drv.boot(speed=2); res['boot_after_off'] = hex(flag()); print('after reboot', res['boot_after_off'], flush=True); snap('55_title_after_reboot_off')
assert not flag() & 0x80, 'OFF did not survive save and reboot'
(OUT/'save_results.json').write_text(json.dumps(res, indent=2)+'\n')
sheet(['50_on_prompt','50_on_yes','50_on_done','52_title_after_reboot_on','53_off_done','55_title_after_reboot_off'], 'sheet_save', cols=3, w=320)
call('set_speed', speed=1)
print('PASS', flush=True)
