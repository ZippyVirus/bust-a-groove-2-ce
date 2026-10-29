"""Shared build locations. BAG2CE_CANDIDATE points the port gate at a test build."""
import os
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CANDIDATE = Path(os.environ.get('BAG2CE_CANDIDATE') or ROOT / 'BAG2_build/candidate')
