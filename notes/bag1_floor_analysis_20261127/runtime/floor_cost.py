"""Frame cost of the floor clipper (NEW CE 2026-11-27; FLOOR_CLIPPER.md). Cold boot of the harness disc, VERSUS Heat v
Kitty-N, both CPU 100, on stage STAGE (default 17); DELAY s after the dancing starts, BAG2's own frame timers are
recorded for VBLANKS vblanks with tools/frame_profile.py --accurate (debug interpreter: instruction-cache misses
charged). Run once per disc (the harness environment's disc) and compare the summaries.

    python floor_cost.py OUT.csv [--stage 17] [--delay 20] [--vblanks 600]
"""
import os, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
args = sys.argv[1:]
sys.argv = sys.argv[:1] + ['_cost']
import floor_ab as F                                   # noqa: E402  (Game, drv, T)
OUT = Path(args[0])
STAGE = int(args[args.index('--stage') + 1]) if '--stage' in args else 17
DELAY = float(args[args.index('--delay') + 1]) if '--delay' in args else 20
VBLANKS = int(args[args.index('--vblanks') + 1]) if '--vblanks' in args else 600
sys.path.insert(0, str(ROOT / 'tools'))
os.environ['DUCKSTATION_MCP_URL'] = F.T.ENV['endpoint']
import frame_profile as P                              # noqa: E402

with F.Game() as g:
    g.prepare_stage(0, 7, STAGE)
F.drv.call('set_speed', speed=1)
F.T.wait_dancing()
time.sleep(DELAY)
P.record(VBLANKS, OUT, True)
P.summary(OUT)
