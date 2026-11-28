"""Retail-disc driver for this task (2026-11-28): the vanilla-render vdrv.py pointed at this task's DuckStation
(C:/workspace/ds_robocam_20261128, MCP 2753). Retail runs boot with no memory card (the CE card is moved aside)."""
import os, sys
os.environ.setdefault('VANILLA_DS_PORT', '2753')
sys.path.insert(0, 'C:/workspace/vanilla-render-20261125/notes/vanilla_stage_render_20261125/runtime')
import vdrv
from vdrv import *            # noqa
from pathlib import Path
vdrv.DS = Path('C:/workspace/ds_robocam_20261128')
