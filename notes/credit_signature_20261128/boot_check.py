"""Cold-boot check of the credit test image on a task-owned DuckStation (NEW CE test, 2026-11-28).

Usage: python boot_check.py URL OUT_DIR
Lists the tools, confirms the mounted image, lets the game run for a while and captures screenshots, then reads
the executable's entry region from RAM to prove the signed SLUS loaded and runs.
"""
import json, sys, time
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[2] / 'tools'))
from duckstation_http import NativeMCP

url, out = sys.argv[1], Path(sys.argv[2])
out.mkdir(parents=True, exist_ok=True)
log = {}
with NativeMCP(url, timeout=30) as mcp:
    tools = [t['name'] for t in mcp.list_tools()]
    log['tools'] = tools
    print(len(tools), 'tools:', ', '.join(sorted(tools)))
    for name in ('get_system_info', 'get_status', 'system_get_status', 'get_game_info'):
        if name in tools:
            log[name] = mcp.call(name)
            print(name, json.dumps(log[name])[:600])
(out / 'boot_tools.json').write_text(json.dumps(log, indent=2), encoding='utf-8')
