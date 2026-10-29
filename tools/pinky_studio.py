"""Guarded Studio edits that add Pinky's stage (id 15) to the Debug/VS stage ring.

Run once after exporting current Studio edits (python tools/pinky_studio.py [--apply]); every
change carries the current bytes as its guard, so a second run changes nothing. The ring grows
from 15 to 16 slots: slots 0..13 unchanged, slot 14 = Pinky's stage 15, slot 15 = RANDOM. The
picker's stage loader (tools/added_stages.py) installs her stage for marker 0x8F.

Synchronized sites (docs/PORTING_BAG1.md section 7; tools/test_ported_presentation.py):
  Character Select 800960F8 StageRing_StageIds, 80096108 inverse table, the six RANDOM-slot
  immediates, the 16 ring-bound immediates in 80091110..8009157C, the always-available stage
  bits at 80090460; row 43 random-stage helper modulo (800A8308) and stage-name pointer 15.
"""
import argparse
import json
import struct
import hamm_studio as hs

CS, ROW43, MAIN = 'Character Select', 'CE Select Assets and Hooks', 'Main Executable'
RANDOM_SITES = (0x8008FF48, 0x80090060, 0x800915EC, 0x80091690, 0x800917C0, 0x80093AE0)
PINKY_STAGE, PINKY_SLOT, RANDOM_SLOT = 15, 14, 15
PINKY_NAME = 0x800A8870          # "PINKY" after FRIDA/HAMM in row 43 (a pointer into the old
                                 # VsNames slot would be retargeted by the relink)


def make():
    p = hs.Plan()
    ring = bytearray(p.get(CS, 0x800960F8, 16))
    assert list(ring) == [0, 2, 5, 1, 10, 7, 3, 8, 4, 9, 11, 6, 13, 14, 0, 0], list(ring)
    ring[PINKY_SLOT] = PINKY_STAGE
    p.put(CS, 0x800960F8, bytes(ring), 'Ring slot 14 = Pinky stage 15; RANDOM moves to slot 15', False)
    inverse = bytearray(p.get(CS, 0x80096108, 16))
    assert list(inverse[12:16]) == [14, 12, 13, 0], list(inverse)
    inverse[12], inverse[PINKY_STAGE] = RANDOM_SLOT, PINKY_SLOT
    p.put(CS, 0x80096108, bytes(inverse), 'Inverse: RANDOM label 12 -> slot 15, stage 15 -> slot 14', False)
    for a in RANDOM_SITES:
        assert struct.unpack('<I', p.get(CS, a, 4))[0] & 0xFFFF == 14, hex(a)
        p.imm(CS, a, RANDOM_SLOT, 'RANDOM is ring slot 15')
    base, data = p.data[CS]
    for off in range(0x80091110 - base, 0x80091580 - base, 4):
        w = struct.unpack_from('<I', data, off)[0]
        if w >> 26 == 10 and w & 0xFFFF == 15:
            p.imm(CS, base + off, 16, '16 stage ring slots')
        elif w >> 26 == 9 and (w >> 21) & 31 == 0 and w & 0xFFFF == 14:
            p.imm(CS, base + off, 15, 'Last stage ring slot 15')
    assert struct.unpack('<I', p.get(CS, 0x80090460, 4))[0] == 0x34466800
    p.imm(CS, 0x80090460, 0xE800, 'Frida, Hamm and Pinky stage bits always available')
    assert struct.unpack('<I', p.get(ROW43, 0x800A8308, 4))[0] == 0x2408000E
    p.imm(ROW43, 0x800A8308, 15, 'RANDOM samples the 15 real stage slots 0..14')
    assert p.get(ROW43, PINKY_NAME, 8) == bytes(8) and p.get(ROW43, 0x800A883C, 4) == bytes(4)
    p.put(ROW43, PINKY_NAME, b'PINKY\0\0\0', 'Stage name string', False)
    p.put(ROW43, 0x800A883C, struct.pack('<I', PINKY_NAME), 'Stage name 15 = PINKY', False)
    return p


def main():
    ap = argparse.ArgumentParser(description=__doc__); ap.add_argument('--apply', action='store_true')
    a = ap.parse_args()
    p = make()
    print(json.dumps({k: len(v) for k, v in p.changes.items()}))
    if a.apply:
        for name, changes in p.changes.items():
            component = next(c for c in p.m['components'] if c['name'] == name)
            print(name, hs.request('patch_bytes', project='BAG2CE_Studio', path=component['project_path'],
                                   changes=json.dumps([{k: v for k, v in c.items() if k != 'reason'} for c in changes])))
            print(hs.request('save_program', project='BAG2CE_Studio', path=component['project_path']))


if __name__ == '__main__':
    main()
