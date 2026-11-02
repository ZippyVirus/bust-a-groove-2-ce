"""One Studio transaction: guarded C import (tools/ce_c.py sync), then export (Ghidra lock)."""
import sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT/'notes/heat1_port'))
from studio_arrows_import import export, run  # noqa: E402
run('tools/ce_c.py', 'sync')
export()
