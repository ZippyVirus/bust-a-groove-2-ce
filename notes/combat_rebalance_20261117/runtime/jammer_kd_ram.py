"""(NEW CE 2026-11-24) JAMMER hint vs the opponent's knockdown, read from RAM. Cold boot, VERSUS Heat (P1 human, idle) vs Hiro (CPU 100); pauses; P1's stock held at 2
(FORCED); 20 frames with P2's CombatSide.kd_bars held 0, 30 with it held 3 (FORCED), 30 released. Prints P1's
CE_ActionHints entry (word, fade[1] = the JAMMER/PARRY word's brightness) every 5 frames."""
import sys, time
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))


def say(*a):
    print(time.strftime('%H:%M:%S'), *a, flush=True)


say('import')
import trap_probe as T
from defence_live import step
drv = T.drv
HINT, STOCK, KD2 = T.SYM['CE_ActionHints'], 0x8005FC33, T.COMBAT + 16 + 9
say('boot + match')
T.harness_match(0, 8, [None, 100])   # P1 human, idle: no launches of its own
drv.call('set_speed', speed=1)
say('wait dancing')
T.wait_dancing()
time.sleep(6)
say('mode', drv.read(0x8005E7BC, 4))
drv.call('pause')
say('step until the JAMMER word is lit (P2 kd 0, stock held 2)')
for i in range(900):
    drv.call('write_memory', address=hex(STOCK), data='02')
    step()
    h = drv.rt(HINT, 6)
    if h[3] == 6 and h[5] == 128:
        say('lit after', i + 1, 'frames')
        break
else:
    say('never lit in 900 frames')
for phase, kd, n in (('P2 kd held 3', 3, 30), ('released', 0, 30)):
    for i in range(n):
        drv.call('write_memory', address=hex(KD2), data='%02x' % kd)
        drv.call('write_memory', address=hex(STOCK), data='02')
        step()
        if i % 5 == 4:
            h = drv.rt(HINT, 6)
            say(phase, 'frame', i + 1, 'word', h[3], 'fade', h[5], 'attack_state', drv.read(0x8005FC00 + 0x1A, 1))
drv.call('continue')
say('done')
