"""Screenshot + a few bytes of the running task emulator (NEW CE helper, 2026-11-25). python peek.py <name>"""
import os, sys
from pathlib import Path
ME = Path(__file__).resolve().parent
os.environ.setdefault('DUCKSTATION_MCP_URL', 'http://127.0.0.1:2481/mcp')
os.environ.setdefault('BAG2CE_CANDIDATE', str(ME.parents[2] / 'BAG2_build/tests/columbo1'))
sys.path.insert(0, str(ME.parents[2] / 'notes/gaso_port/runtime'))
import drv
name = sys.argv[1] if len(sys.argv) > 1 else 'peek'
(ME / 'shots').mkdir(exist_ok=True)
print(drv.shot(name, ME / 'shots'))
print('state', drv.read(0x8005E7B4, 1), 'page', drv.read(0x8009E58C, 1), 'row', drv.read(0x80191AD5, 1),
      'cpu', drv.read(0x800527FC, 1), drv.read(0x800527FD, 1))
