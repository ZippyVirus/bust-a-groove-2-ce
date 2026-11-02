"""One canonical Studio transaction for the 2026-11-02 Fever, win/lose camera, pool and map-icon work.

    python tools/multi_llm.py run --resource ghidra -- python notes/heat1_port/studio_fever_import.py

Plan() reads patches/ghidra/edits.json, so every step exports before the next plans. Stops at the
first failure; every step guards the bytes it replaces. Before touching anything it checks that live
Studio equals the export.
"""
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT/'notes/heat1_port'))
from studio_arrows_import import EDITS, export, request, run  # noqa: E402


def main():
    state = request('project_job')
    if state.get('state') not in (None, 'complete', 'failed', 'error', 'cancelled', 'idle'):
        raise SystemExit(f'Studio busy: {state}')
    before = json.loads(EDITS.read_text(encoding='utf8'))
    export()
    if json.loads(EDITS.read_text(encoding='utf8')) != before:
        raise SystemExit('Live Studio differs from edits.json: reconcile before importing')
    print('live Studio equals edits.json', flush=True)
    run('tools/ce_c.py', 'sync')                  # select_pool, camera.c in Frida, fever_hooks
    export()
    run('tools/bag1_fever.py', '--apply')         # XA table entries, FeverTime_Begin's three calls
    export()
    run('tools/bag1_event_camera.py', '--apply')  # BAG1 win/lose/Fever handlers: Frida, Hamm
    export()
    run('tools/hamm_camera_import.py', '--apply') # camera.c in Hamm
    export()
    run('tools/campaign_icons.py', '--apply')     # route value 23 on the map
    export()
    run('tools/ce_c.py', 'sync')                  # receipts: nothing should be left to change
    export()


if __name__ == '__main__':
    main()
