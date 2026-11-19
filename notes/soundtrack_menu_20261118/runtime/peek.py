"""Quick state probe of the task emulator: status, game state, PC, a screenshot."""
import sys
from pathlib import Path
ME = Path(__file__).resolve().parent
sys.path.insert(0, str(ME.parents[2] / 'notes/gaso_port/runtime'))
from drv import *          # noqa: F401,F403
print(call('get_status'))
try:
    print('state', read(0x8005E7B4))
    print('regs', str(call('get_registers'))[:600])
except Exception as e:
    print('err', e)
print(shot(sys.argv[1] if len(sys.argv) > 1 else 'peek', ME / 'shots'))
