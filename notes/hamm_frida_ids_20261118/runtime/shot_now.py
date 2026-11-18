"""Shots of whatever is on screen (NEW CE test helper, 2026-11-18).  python shot_now.py <tag> [n] [gap]"""
import os, sys, time
from pathlib import Path
MINE = Path(__file__).resolve().parent; ROOT = MINE.parents[2]
os.environ.setdefault('DUCKSTATION_MCP_URL', 'http://127.0.0.1:2421/mcp')
os.environ['BAG2CE_CANDIDATE'] = str(ROOT / 'BAG2_build/tests' / os.environ.get('FIX_IMAGE', 'hamm-frida-ids-20261118'))
sys.path.insert(0, str(ROOT / 'notes/gaso_port/runtime'))
import drv
tag, n, gap = sys.argv[1], int(sys.argv[2]) if len(sys.argv) > 2 else 3, float(sys.argv[3]) if len(sys.argv) > 3 else 2
for k in range(n):
    time.sleep(gap); print(drv.shot(f'{tag}_{k}', MINE / 'shots'))
