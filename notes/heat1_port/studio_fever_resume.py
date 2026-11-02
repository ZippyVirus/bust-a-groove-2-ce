"""Resume studio_fever_import.py after PROGRAM_BUSY in bag1_fever (Studio lock): save, export, continue."""
import sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT/'notes/heat1_port'))
sys.path.insert(0, str(ROOT/'tools'))
from studio_arrows_import import export, run  # noqa: E402
from hamm_studio import Plan, request  # noqa: E402
paths = {c['name']: c['project_path'] for c in Plan().m['components']}
for name in ('Main Executable', 'Game Flow'):
    print(name, request('save_program', project='BAG2CE_Studio', path=paths[name]), flush=True)
export()
run('tools/bag1_fever.py', '--apply')
export()
run('tools/bag1_event_camera.py', '--apply')
export()
run('tools/hamm_camera_import.py', '--apply')
export()
run('tools/campaign_icons.py', '--apply')
export()
run('tools/ce_c.py', 'sync')
export()
