"""Re-import the shared camera C (decomp/frida_stage/readable/camera.c) into Hamm's stage in Studio.

Hamm's stage program ('Hamm - Stage') holds camera.c compiled at HAMM_CAMERA_C, inside his camera
block's dead BAG1 event-handler range (tools/bag1_stage_presentation.py). Frida's copy is imported
by ce_c.py and Pinky's/Gas-O's are compiled by their stage builders, but Hamm's is a Studio edit:
after changing camera.c run this once, then build (test_ported_presentation checks the bytes).

    python tools/hamm_camera_import.py [--apply]

Guarded: the old bytes sent with the patch are the current Studio bytes, and everything past the
current code must still be zero up to HAMM_CAMERA_END.
"""
import argparse
import json
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import bag1_stage_presentation as shared
import hamm_studio as hs

STAGE = 'Hamm - Stage'


def plan():
    code, symbols, _ = shared.hamm_camera()   # the Fever wrapper: tools/bag1_shared_camera.py
    p = hs.Plan()
    room = shared.HAMM_CAMERA_END - shared.HAMM_CAMERA_C
    old = p.get(STAGE, shared.HAMM_CAMERA_C, room)
    used = len(old.rstrip(b'\0') + b'\0\0\0') & ~3
    span = max(used, len(code))
    new = code + bytes(span - len(code))
    if old[span:] != bytes(room - span):
        raise ValueError('unexpected bytes after the camera C in Hamm\'s block')
    return dict(address=f'0x{shared.HAMM_CAMERA_C:08X}', old=old[:span].hex(), new=new.hex(),
                disassemble=True), len(code), used


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--apply', action='store_true')
    a = ap.parse_args()
    change, size, used = plan()
    print(f'camera.c for Hamm: {size} bytes (was {used})', 'unchanged' if change['old'] == change['new'] else 'changed')
    if a.apply and change['old'] != change['new']:
        component = next(c for c in hs.Plan().m['components'] if c['name'] == STAGE)
        print(hs.request('patch_bytes', project='BAG2CE_Studio', path=component['project_path'],
                         changes=json.dumps([change])))
        print(hs.request('save_program', project='BAG2CE_Studio', path=component['project_path']))


if __name__ == '__main__':
    main()
