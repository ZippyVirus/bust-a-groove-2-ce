"""Summary table over perf_*.json: where slow frames come from (CPU done or GPU done past the two-vblank limit)."""
import json, sys, glob, statistics
from pathlib import Path
MY = Path(__file__).resolve().parent
LIM = 137000
print(f"{'tag':22} {'frames':>6} {'cpu mean':>8} {'p95':>7} {'max':>7} {'gpu mean':>8} {'p95':>7} {'max':>7} {'vis':>5} {'slow%':>6} {'cpu>lim%':>8} {'gpu>lim%':>8}")
for f in sorted(glob.glob(str(MY / 'perf_*.json')) if len(sys.argv) < 2 else sys.argv[1:]):
    d = json.load(open(f)); s = d['summary']; rows = d['rows']
    n = len(rows)
    c = sum(1 for r in rows if r[1] > LIM); g = sum(1 for r in rows if r[2] > LIM)
    print(f"{s['tag']:22} {n:6} {s['cpu_mean']:8} {s['cpu_p95']:7} {s['cpu_max']:7} {s['gpu_mean']:8} {s['gpu_p95']:7} {s['gpu_max']:7} {s['vis_mean']:5} {s['slow_pct']:6} {100*c/n:8.1f} {100*g/n:8.1f}")
