"""Retail Heat portrait fallback for BAG1 characters without custom artwork."""
from pathlib import Path
from bag2font import children

ROOT = Path(__file__).resolve().parents[1]

def select_portrait():
    entries = children((ROOT / 'extracted/USA/BUST2.BIN').read_bytes())
    return children(entries[13])[11]
