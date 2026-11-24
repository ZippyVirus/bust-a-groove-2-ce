"""Shut down emulation on the task-owned DuckStation (so a build can rewrite the mounted image)."""
import os, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
os.environ['DUCKSTATION_MCP_URL'] = os.environ.get('COMBAT_MCP_URL', 'http://127.0.0.1:2433/mcp')
os.environ.setdefault('BAG2CE_CANDIDATE', str(ROOT / 'BAG2_build/tests/combat-rebalance-y'))
sys.path.insert(0, str(ROOT / 'notes/gaso_port/runtime'))
import drv
if drv.call('get_status').get('state') != 'shutdown':
    drv.call('shutdown_system', save_resume_state=False)
print(drv.call('get_status').get('state'))
