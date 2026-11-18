"""Matrix: SOUNDTRACK save. Private task card only (memcards/soundtrack_private.mcd, restored from its backup first);
the persistent card is never mounted. Steps: set Comet US (slot 0) to 0 in the bar, leave (exit-fade save), cold boot,
read Song_Ram, then three Debug Stage Select matches on Comet's stage (ring slot 2): all must play JP track 18."""
import hashlib, json, shutil, sys, time
from pathlib import Path
sys.path.insert(0, __import__('os').path.dirname(__file__))
import st
from st import *   # noqa
import pick_rt

CARD = Path(r'C:\workspace\ds_soundtrack_menu_20261118\memcards\soundtrack_private.mcd')
BACKUP = Path(r'C:\Users\NinSe\AppData\Local\Temp\claude\dc100521c8a1db3d\432a1e9a-136c-44b4-b105-7fa8c67661f5'
              r'\scratchpad\soundtrack_private.orig.mcd')
R = {}


def sha(p):
    return hashlib.sha256(p.read_bytes()).hexdigest()


def hold(button, seconds):
    call('press_button', button=button, slot=0, duration_frames=int(seconds * 60))
    time.sleep(seconds + .1)
    call('release_button', button=button, slot=0)
    time.sleep(.3)


if call('get_status').get('state') != 'shutdown':
    call('shutdown_system', save_resume_state=False)
shutil.copyfile(BACKUP, CARD)
log(R, 'card_start', sha=sha(CARD))
boot()
log(R, 'boot_ram', song_ram=song_ram().hex())
to_sound_options(0)
open_soundtrack()
choose(2)
tap('Cross', 1.2)                 # Comet list, focus 0 = MAGIC TOWER (US), slot 0
tap('Cross', .8)                  # bar
hold('Left', 4.0)                 # to 0
tap('Cross', .6)                  # back to the list
log(R, 'after_bar', tail=song_ram()[4:10].hex(), **{k: st_state()[k] for k in ('ui', 'value')})
tap('Triangle', 1.2)              # close
tap('Triangle', .1)               # leave: the exit fade saves
time.sleep(6)
for _ in range(30):
    if read(STATE, 4) == 21:
        break
    time.sleep(.5)
time.sleep(2)
log(R, 'after_leave', state=read(STATE, 4), song_ram=song_ram().hex())
call('shutdown_system', save_resume_state=False)
time.sleep(1)
log(R, 'card_after_leave', sha=sha(CARD), changed=sha(CARD) != R['card_start']['sha'])
boot()                            # cold boot: the card load unpacks the tail
log(R, 'cold_boot_ram', song_ram=song_ram().hex())
picks = []
for n in range(3):
    if n:
        boot()
    picks.append(pick_rt.debug_match(2, {}))
log(R, 'comet_matches', picks=picks)
json.dump(R, open(st.ME / 'rt_save.json', 'w'), indent=1)
