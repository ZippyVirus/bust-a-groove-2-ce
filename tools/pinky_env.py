"""Paths for the Pinky port workspace.

The port is developed on its own branch (this checkout). The authoritative CE
tools, extracted discs, Studio and candidate live in the main checkout
(BAG2CE_MAIN, default: the folder that contains .claude/worktrees). Its tools
directory goes first on sys.path, so the shared port helpers are the main
checkout's current versions, never this branch's older copies. Every product
of the port is written under WORK/BAG2_build/generated/pinky; nothing in the main
checkout or the authoritative candidate is modified.
"""
import os
import sys
from pathlib import Path

WORK = Path(__file__).resolve().parent.parent


def _main():
    if os.environ.get('BAG2CE_MAIN'):
        return Path(os.environ['BAG2CE_MAIN'])
    for p in WORK.parents:
        if p.name == 'worktrees' and p.parent.name == '.claude':
            return p.parent.parent
    return WORK


MAIN = _main()
OUT = WORK/'BAG2_build/generated/pinky'
sys.path.insert(0, str(MAIN/'tools'))
if str(WORK/'tools') in sys.path:
    sys.path.remove(str(WORK/'tools'))
sys.path.append(str(WORK/'tools'))
