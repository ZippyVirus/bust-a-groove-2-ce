"""BAG1 Japanese disc (SLPS_012.32) on the task DuckStation (2353): cold boot, real pad input, screenshots.
Reuses the Gas-O BAG1 driver with the JP cue and this port's endpoint. Addresses are JP runtime addresses."""
import os, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
os.environ['DUCKSTATION_MCP_URL'] = 'http://127.0.0.1:2353/mcp'
sys.path.insert(0, str(HERE.parents[2] / 'gaso_port/runtime/bag1_jar'))
import b1
from b1 import call, raw, read, tap, _session
b1.CUE = HERE.parents[3] / 'roms/Bust A Move (Japan)/Bust A Move (Japan).cue'


def shot(name):
    return b1.shot(name, HERE)


boot = b1.boot
