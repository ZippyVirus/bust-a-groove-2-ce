"""Run native emulator checks sequentially; stop on the first failed child."""
from pathlib import Path
import subprocess
import sys
ROOT=Path(__file__).resolve().parents[2]
steps=[['expanded_preview.py'],['render_probe.py','render_stage_lines','line'],
       ['function_runtime.py','render_restored','--y','44','--profile-age','20'],
       ['expanded_checks.py'],['render_probe.py','render_transparent_tile','tile_semi'],
       ['function_runtime.py','render_final_roster','--y','44','--profile-age','20']]
for args in steps:
    print('Running', ' '.join(args),flush=True)
    subprocess.run([sys.executable,str(ROOT/'notes/c_source'/args[0]),*args[1:]],cwd=ROOT,check=True)
print('All sequential rendering checks completed',flush=True)
