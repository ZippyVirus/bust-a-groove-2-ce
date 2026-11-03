"""BAG1 JP, cold boot: 2P game, Strike on P1, Heat on P2, Strike's stage from the stage list (HEAT FRIDA STRIKE:
two Downs), then screenshots through the match opening. The Japanese disc confirms with Circle; the intro video
is not skippable (72 s). Real pad input, no RAM writes."""
import sys, time
from b1jp import *
boot()
time.sleep(72)
tap('Start', 3); tap('Down', .5); tap('Circle', 9)
tap('Right', .5); tap('Right', .5); tap('Left', .5, slot=1)
tap('Circle', .8); tap('Circle', 2, slot=1)
tap('Down', .5); tap('Down', .5); shot('m5_stage_list')
tap('Circle', 2)
t0 = time.monotonic()
for i in range(int(sys.argv[1]) if len(sys.argv) > 1 else 20):
    time.sleep(3)
    shot(f'o{i:02d}')
    print(i, round(time.monotonic() - t0, 1), flush=True)
