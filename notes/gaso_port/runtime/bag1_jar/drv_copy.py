"""The main checkout's notes/gaso_port/runtime/drv.py on a private copy of a candidate (env
BAG2CE_CANDIDATE: a folder with BAG2CE_USA.cue and files/SLUS_011.59), never BAG2_build/candidate,
which another session may be rebuilding; DuckStation on port 2347 unless DUCKSTATION_MCP_URL says
otherwise. Use: `from drv_copy import *` (same names as drv)."""
import os
import sys

os.environ.setdefault('BAG2CE_CANDIDATE', 'C:/Users/NinSe/AppData/Local/Temp/claude/C--Bust-a-Groove-2-CE/'
                      '823ed480-8d1b-44b8-b474-9c64b9badb3e/scratchpad/cand_ff36e10')
os.environ.setdefault('DUCKSTATION_MCP_URL', 'http://127.0.0.1:2347/mcp')
sys.path.insert(0, 'C:/Bust a Groove 2 CE/notes/gaso_port/runtime')
from drv import *  # noqa: E402,F401,F403
import drv as _drv  # noqa: E402
assert 'BAG2_build' not in str(_drv.CUE), _drv.CUE
