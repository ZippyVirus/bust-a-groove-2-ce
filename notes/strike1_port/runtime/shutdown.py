"""Shut down emulation on the task DuckStation (2353) so a build can replace the image."""
import os, sys
from pathlib import Path
os.environ['DUCKSTATION_MCP_URL'] = 'http://127.0.0.1:2353/mcp'
HERE1 = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE1.parents[2]/'tools'))
from duckstation_http import NativeMCP
with NativeMCP(os.environ['DUCKSTATION_MCP_URL'], timeout=30) as m:
    print(m.call('get_status', {})['content'][0]['text'][:120])
    print(m.call('shutdown_system', {'save_resume_state': False})['content'][0]['text'][:120])
