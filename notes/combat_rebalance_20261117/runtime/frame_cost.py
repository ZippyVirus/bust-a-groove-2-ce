"""Frame cost of the combat rebalance (NEW CE 2026-11-20, user spec s71): the same CPU-vs-CPU VERSUS match (both
CPU level 80, VERSUS picks P2 and the stage) under REVISED and CLASSIC, recorded with tools/frame_profile.py in
accurate mode (DuckStation's interpreter charges instruction-cache misses; neither mode is real hardware).

    python notes/combat_rebalance_20261117/runtime/frame_cost.py revised|classic [VBLANKS]
Writes runtime/frame_cost_<rules>.csv; summary: python tools/frame_profile.py --summary a.csv b.csv
"""
import os, subprocess, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
os.environ['DUCKSTATION_MCP_URL'] = os.environ.get('COMBAT_MCP_URL', 'http://127.0.0.1:2433/mcp')
os.environ.setdefault('BAG2CE_CANDIDATE', str(ROOT / 'BAG2_build/tests/combat-rebalance'))
sys.path.insert(0, str(ROOT / 'notes/gaso_port/runtime'))
import drv  # noqa: E402

rules = sys.argv[1]
vblanks = int(sys.argv[2]) if len(sys.argv) > 2 else 3600
drv.boot(speed=2)
drv.call('write_memory', address='0x800527ff', data='01' if rules == 'classic' else '00')
drv.debug_stage(0, obj=0, p1_cpu=80, p2_cpu=80)
drv.call('set_speed', speed=1)
end = time.monotonic() + 120
while time.monotonic() < end and drv.read(0x8005E7BC, 4, True) != 3:
    time.sleep(.3)
time.sleep(5)
out = HERE / f'frame_cost_{rules}.csv'
subprocess.run([sys.executable, str(ROOT / 'tools/frame_profile.py'), str(vblanks), str(out), '--accurate'],
               check=True, env=dict(os.environ))
print('wrote', out)
