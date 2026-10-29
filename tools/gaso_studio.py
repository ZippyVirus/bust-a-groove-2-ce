"""Guarded Studio edits for Gas-O's stage (id 16) and song, after Pinky's (tools/pinky_studio.py).

Run once after exporting current Studio edits (python tools/gaso_studio.py [--apply]); every change
carries the current bytes as its guard, so a second run changes nothing.

Stage ring 16 -> 17 slots: slots 0..14 unchanged, slot 15 = Gas-O's stage 16, slot 16 = RANDOM.
A 17-entry ring no longer fits before the inverse table, and stage id 16 no longer fits the two
row-43 stage tables, so three tables move to proven-free space (no reader left at the old place):
  Character Select 800960F8 StageRing_StageIds: grows in place to 17 entries (800960F8..80096108)
  Character Select 80096108 -> 80096118 Stage_RingSlotById (17 entries), into the retail panel
             colour table, which nothing reads since Select Extension moved the colours (800A2E80);
             its two readers 8008FF0C / 8009002C are repointed
  row 43 800A8800 -> 800A8880 stage-name pointers (17 words, + "GAS-O" at 800A88E8): reader 80093B14
  row 43 800A8840 -> 800A88D0 stage -> host stage byte map (17 bytes; added stages -> 0): reader 80091794
The new homes are inside the zero gap 800A8875..800A8A00 (no references, scanned 2026-10-29).
Synchronized sites as pinky_studio: the six RANDOM-slot immediates (15 -> 16), the ring bounds in
80091110..8009157C (slti 16 -> 17, last slot 15 -> 16), the row-43 RANDOM helper modulo
(800A8308, 15 -> 16). Stage 16's availability bit cannot be ORed at 80090460 (16-bit immediate);
CharacterSelect_LoadUnlocks (C, select_grid.c) sets it in stage_mask.

Main Executable:
  800187B4 / 800187D0 CE_RemapRouteMarker: routes 19..22 (was 19..20) give host stage 0. Route 22
             would otherwise read 80052E14[22 - 12], a byte of the next table (12).
  80048CE2 XA duration of track 25 (his USA song, 2867 sectors): 1 -> ceil(2867 / 18.75) = 153 s.
"""
import argparse
import json
import math
import struct
import hamm_studio as hs

CS, ROW43, MAIN = 'Character Select', 'CE Select Assets and Hooks', 'Main Executable'
RANDOM_SITES = (0x8008FF48, 0x80090060, 0x800915EC, 0x80091690, 0x800917C0, 0x80093AE0)
GASO_STAGE, GASO_SLOT, RANDOM_SLOT, SLOTS = 16, 15, 16, 17
RING, OLD_INVERSE, INVERSE = 0x800960F8, 0x80096108, 0x80096118
INVERSE_READERS = (0x8008FF0C, 0x8009002C)
OLD_NAMES, NAMES, OLD_HOSTS, HOSTS, GASO_NAME = 0x800A8800, 0x800A8880, 0x800A8840, 0x800A88D0, 0x800A88E8
NAME_READER, HOST_READER = 0x80093B14, 0x80091794
REMAP_BOUNDS = (0x800187B4, 0x800187D0)
XA_TRACK, XA_SECTORS = 25, 2867
DURATION = 0x80048CB0 + 2 * XA_TRACK


def lo(address):
    return address & 0xFFFF


def make():
    p = hs.Plan()
    ring = bytearray(p.get(CS, RING, SLOTS))
    assert list(ring) == [0, 2, 5, 1, 10, 7, 3, 8, 4, 9, 11, 6, 13, 14, 15, 0, 0], list(ring)
    ring[GASO_SLOT], ring[RANDOM_SLOT] = GASO_STAGE, 0
    p.put(CS, RING, bytes(ring), 'Ring slot 15 = Gas-O stage 16; RANDOM moves to slot 16 (17 slots)', False)
    inverse = bytearray(p.get(CS, OLD_INVERSE, 16)) + bytes(1)
    assert list(inverse[12:16]) == [15, 12, 13, 14], list(inverse)
    inverse[12], inverse[GASO_STAGE] = RANDOM_SLOT, GASO_SLOT
    p.put(CS, INVERSE, bytes(inverse), 'Stage_RingSlotById, 17 entries, in the unread retail colour table: '
          'RANDOM label 12 -> slot 16, stage 16 -> slot 15', False)
    for a in INVERSE_READERS:
        w = struct.unpack('<I', p.get(CS, a, 4))[0]
        assert w >> 26 == 9 and w & 0xFFFF == lo(OLD_INVERSE), hex(a)
        p.imm(CS, a, lo(INVERSE), 'Stage_RingSlotById moved to 80096118')
    for a in RANDOM_SITES:
        assert struct.unpack('<I', p.get(CS, a, 4))[0] & 0xFFFF == 15, hex(a)
        p.imm(CS, a, RANDOM_SLOT, 'RANDOM is ring slot 16')
    base, data = p.data[CS]
    for off in range(0x80091110 - base, 0x80091580 - base, 4):
        w = struct.unpack_from('<I', data, off)[0]
        if w >> 26 == 10 and w & 0xFFFF == 16:
            p.imm(CS, base + off, SLOTS, '17 stage ring slots')
        elif w >> 26 == 9 and (w >> 21) & 31 == 0 and w & 0xFFFF == 15:
            p.imm(CS, base + off, SLOTS - 1, 'Last stage ring slot 16')
    assert struct.unpack('<I', p.get(ROW43, 0x800A8308, 4))[0] == 0x2408000F
    p.imm(ROW43, 0x800A8308, SLOTS - 1, 'RANDOM samples the 16 real stage slots 0..15')
    # Row-43 stage tables, rebuilt one entry longer in the zero gap after the PINKY string.
    assert p.get(ROW43, NAMES, 0x800A8A00 - NAMES) == bytes(0x800A8A00 - NAMES)
    names = p.get(ROW43, OLD_NAMES, 64) + struct.pack('<I', GASO_NAME)
    hosts = p.get(ROW43, OLD_HOSTS, 16)
    assert list(hosts) == list(range(13)) + [0, 0, 0], list(hosts)
    hosts += bytes(1)                       # stage 16 is an added stage on host stage 0
    p.put(ROW43, NAMES, names, 'Stage names, 17 pointers (16 = GAS-O)', False)
    p.put(ROW43, HOSTS, hosts, 'Stage -> host stage, 17 entries (added stages 13..16 -> 0)', False)
    p.put(ROW43, GASO_NAME, b'GAS-O\0\0\0', 'Stage name string', False)
    for a, old, new, why in ((NAME_READER, OLD_NAMES, NAMES, 'stage-name pointers'),
                             (HOST_READER, OLD_HOSTS, HOSTS, 'stage -> host stage bytes')):
        w = struct.unpack('<I', p.get(CS, a, 4))[0]
        assert w >> 26 == 9 and w & 0xFFFF == (old - 0x800B0000) & 0xFFFF, hex(a)
        p.imm(CS, a, (new - 0x800B0000) & 0xFFFF, f'{why} moved to {new:08X} (lui 0x800B unchanged)')
    for a in REMAP_BOUNDS:
        assert struct.unpack('<I', p.get(MAIN, a, 4))[0] == 0x2C210002, hex(a)
        p.imm(MAIN, a, 4, 'Routes 19..22 (Frida, Hamm, Pinky, Gas-O) give host stage 0')
    seconds = math.ceil(XA_SECTORS / 18.75)
    assert struct.unpack('<H', p.get(MAIN, DURATION, 2))[0] == 1
    assert seconds * 60 > 612 + 8204, 'XA must outlast his chart (first beat 612, 8204 frames)'
    p.put(MAIN, DURATION, struct.pack('<H', seconds), f'XA track {XA_TRACK} (Gas-O, USA) lasts {seconds} s', False)
    return p


def main():
    ap = argparse.ArgumentParser(description=__doc__); ap.add_argument('--apply', action='store_true')
    a = ap.parse_args()
    p = make()
    print(json.dumps({k: len(v) for k, v in p.changes.items()}))
    if a.apply:
        import time
        for name, changes in p.changes.items():
            component = next(c for c in p.m['components'] if c['name'] == name)
            print(name, hs.request('patch_bytes', project='BAG2CE_Studio', path=component['project_path'],
                                   changes=json.dumps([{k: v for k, v in c.items() if k != 'reason'} for c in changes])))
            for attempt in range(10):
                try:
                    print(hs.request('save_program', project='BAG2CE_Studio', path=component['project_path']))
                    break
                except RuntimeError as error:
                    if 'PROGRAM_BUSY' not in str(error) or attempt == 9:
                        raise
                    time.sleep(1)


if __name__ == '__main__':
    main()
