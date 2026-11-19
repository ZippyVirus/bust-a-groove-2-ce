"""Title check only: start the forced arcade song, then a burst of screenshots through the intro (arcade_rt cases)."""
import sys, time
from pathlib import Path
ME = Path(__file__).resolve().parent
sys.path.insert(0, str(ME))
import arcade_rt as A
for name in sys.argv[1:]:
    slot, weights, want = A.CASES[name]
    A.boot(speed=3)
    A.start_match(slot, weights)
    t = A.song_started()
    for i in range(10):
        A.shot(f'{name}_title_{i}', ME / 'shots')
        time.sleep(.6)
    print(name, 'track', t)
