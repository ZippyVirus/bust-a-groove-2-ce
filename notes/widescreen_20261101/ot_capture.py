"""Capture one frame's ordering table at DrawOTagEnv (Game_Main 8001EB0C).

Research tool for the widescreen option: saves main RAM and GPRs at the moment
the finished ordering table is handed to the GPU. ot_walk.py classifies it.
Usage: python ot_capture.py <out-stem> [mcp-url]
"""
import json
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / 'tools'))
from duckstation_http import NativeMCP

OUT = Path(sys.argv[1] if len(sys.argv) > 1 else 'ot_frame')
URL = sys.argv[2] if len(sys.argv) > 2 else 'http://127.0.0.1:2346/mcp'
DRAW_CALL = '0x8001EB0C'


def text(result):
    for item in result.get('content', []):
        if item.get('type') == 'text':
            return item['text']
    return json.dumps(result)


with NativeMCP(URL, timeout=60) as mcp:
    bp = {'type': 'execute', 'address': DRAW_CALL}
    mcp.call('breakpoint', {'action': 'add', **bp})
    while '"running"' in text(mcp.call('wait_for_pause', {})):
        time.sleep(0.05)
    regs = text(mcp.call('read_registers', {'group': 'gpr'}))
    mcp.call('breakpoint', {'action': 'remove', **bp})
    ram = OUT.with_suffix('.ram').resolve()
    mcp.call('read_memory', {'address': '0x80000000', 'size': 0x200000, 'path': str(ram)})
    mcp.call('continue', {})
OUT.with_suffix('.regs.json').write_text(regs)
print(regs[:600])
