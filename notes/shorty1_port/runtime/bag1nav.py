"""BAG1 USA disc on the task emulator: python bag1nav.py boot | python bag1nav.py NAME key...  (screenshot NAME)."""
import os, sys, time
from pathlib import Path
os.environ['DUCKSTATION_MCP_URL'] = 'http://127.0.0.1:2373/mcp'
ROOT = Path(__file__).resolve().parents[3]
os.environ.setdefault('BAG2CE_CANDIDATE', str(ROOT / 'BAG2_build/tests/shorty1'))
sys.path.insert(0, str(ROOT / 'notes/gaso_port/runtime'))
import drv
SHOTS = Path(__file__).resolve().parent / 'shots'
if sys.argv[1] == 'boot':
    if drv.call('get_status').get('state') != 'shutdown':
        drv.call('shutdown_system', save_resume_state=False)
    drv.call('boot_game', path=r'C:\Bust a Groove 2 CE\roms\Bust A Groove (USA)\Bust A Groove (USA).cue', fast_boot=True)
    drv.call('set_speed', speed=2); time.sleep(20); name = 'bag1_00_boot'
else:
    name = sys.argv[1]
    for k in sys.argv[2:]:
        if k.startswith('w'):
            time.sleep(float(k[1:])); continue
        drv.tap(k, .7)
    time.sleep(1)
drv.call('take_screenshot', path=str(SHOTS / f'{name}.png')); print(name)
