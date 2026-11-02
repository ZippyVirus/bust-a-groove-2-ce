"""Heat (BAG1) port: the task-owned DuckStation instance (portable copy in the session scratchpad,
PID recorded in notes/heat1_port/PORTING_LOG.md, MCP port 2351, private copy of the completed card).
Never the shared 2346 instance. Reuses the Gas-O driver with the endpoint fixed here."""
import os, sys
from pathlib import Path
os.environ.setdefault('DUCKSTATION_MCP_URL', 'http://127.0.0.1:2351/mcp')
sys.path.insert(0, str(Path(__file__).resolve().parents[2]/'gaso_port/runtime'))
from drv import *  # noqa
