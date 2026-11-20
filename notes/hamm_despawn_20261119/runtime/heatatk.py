"""Heat (BAG2, P1 CPU 80) vs Comet: whenever P1's attack_state (8005FC44) turns non-zero, screenshots over the next
~1.5 s.   heatatk.py <tag> <stage> [seconds=150] [attacks=3]   (image: env BAG2CE_CANDIDATE)"""
import sys, time
from sboot import *
tag, stage = sys.argv[1], int(sys.argv[2])
secs = float(sys.argv[3]) if len(sys.argv) > 3 else 150
want = int(sys.argv[4]) if len(sys.argv) > 4 else 3
start(stage, ws=False, p2_cpu=80); call('set_speed', speed=1)
t0, n = time.monotonic(), 0
while time.monotonic() - t0 < secs and n < want and read(0x8005FC06, 1):
    a = read(0x8005FC44, 1) | read(0x8005FC76, 1) << 8
    if a:
        for k in range(6):
            shot(f'{tag}_{n}_{k}', MY / 'shots'); time.sleep(.25)
        print('attack', n, 'state', a, 'beat', read(0x8005F7C0, 2), flush=True)
        n += 1
        while read(0x8005FC44, 1) or read(0x8005FC76, 1): time.sleep(.2)
    time.sleep(.05)
print('attacks', n)
