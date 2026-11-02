"""Guarded Studio edits for Heat (BAG1)'s stage (id 17) and song, after Gas-O's (tools/gaso_studio.py).

NEW CE port tool (2026-11-02). Run once after exporting current Studio edits
(python tools/heat1_studio.py [--apply]); every change carries the current bytes as its guard, so a
second run changes nothing (and stops at its first guard).

Stage ring 17 -> 18 slots. The user's order puts Heat's BAG1 stage immediately after Heat's BAG2
stage: slot 0 = stage 0 (Heat, BAG2), slot 1 = stage 17 (Heat, BAG1), the other stages keep their
order one slot later, RANDOM moves 16 -> 17. Stage ids do not change (only the ring order), so no
saved selection, route or table indexed by stage id moves:
  Character Select 800960F8 StageRing_StageIds: 18 entries (800960F8..80096109; 80096109 is the
             vacated old inverse table, unread since gaso_studio moved it)
  Character Select 80096118 Stage_RingSlotById: 18 entries, rebuilt from the new ring (stage ->
             slot; the RANDOM label id 12 -> slot 17); 80096129 is the unread retail colour table
  row 43 800A8880 stage-name pointers: 18 words; stage 17 shows stage 0's name (HEAT)
  row 43 800A88D0 stage -> host stage bytes: 18 entries (added stages 13..17 -> host 0)
Synchronized sites (as gaso_studio): the six RANDOM-slot immediates (16 -> 17), the ring bounds in
80091110..8009157C (slti 17 -> 18, last slot 16 -> 17), the row-43 RANDOM helper modulo (800A8308,
16 -> 17: RANDOM samples the 17 real stage slots 0..16). Stage 17's availability bit is set by
CharacterSelect_LoadUnlocks (C, select_grid.c: 0x31000).

Main Executable:
  800187B4 / 800187D0 CE_RemapRouteMarker: routes 19..23 (was 19..22) give host stage 0.
  80048CE0 XA duration of track 24 (his USA song, 2588 sectors): 1 -> ceil(2588 / 18.75) = 139 s.
"""
import argparse
import json
import math
import struct
import hamm_studio as hs

CS, ROW43, MAIN = 'Character Select', 'CE Select Assets and Hooks', 'Main Executable'
RANDOM_SITES = (0x8008FF48, 0x80090060, 0x800915EC, 0x80091690, 0x800917C0, 0x80093AE0)
HEAT1_STAGE, HEAT1_SLOT, RANDOM_LABEL = 17, 1, 12
OLD_SLOTS, SLOTS = 17, 18
RANDOM_SLOT = SLOTS - 1
RING, INVERSE, NAMES, HOSTS = 0x800960F8, 0x80096118, 0x800A8880, 0x800A88D0
REMAP_BOUNDS = (0x800187B4, 0x800187D0)
XA_TRACK, XA_SECTORS, CHART_END = 24, 2588, 816 + 6565
DURATION = 0x80048CB0 + 2 * XA_TRACK


def make():
    p = hs.Plan()
    ring = list(p.get(CS, RING, OLD_SLOTS))
    assert ring == [0, 2, 5, 1, 10, 7, 3, 8, 4, 9, 11, 6, 13, 14, 15, 16, 0], ring
    ring = ring[:HEAT1_SLOT] + [HEAT1_STAGE] + ring[HEAT1_SLOT:]
    p.put(CS, RING, bytes(ring), 'Ring: slot 1 = Heat (BAG1) stage 17 after Heat (BAG2) stage 0; RANDOM slot 17 '
          '(18 slots)', False)
    inverse = list(p.get(CS, INVERSE, OLD_SLOTS))
    assert inverse == [0, 3, 1, 6, 8, 2, 11, 5, 7, 9, 4, 10, 16, 12, 13, 14, 15], inverse
    new = [0] * SLOTS
    for slot, stage in enumerate(ring[:RANDOM_SLOT]):
        new[stage] = slot
    new[RANDOM_LABEL] = RANDOM_SLOT
    p.put(CS, INVERSE, bytes(new), 'Stage_RingSlotById, 18 entries (stage 17 -> slot 1, RANDOM label 12 -> 17)', False)
    for a in RANDOM_SITES:
        assert struct.unpack('<I', p.get(CS, a, 4))[0] & 0xFFFF == 16, hex(a)
        p.imm(CS, a, RANDOM_SLOT, 'RANDOM is ring slot 17')
    base, data = p.data[CS]
    bounds = 0
    for off in range(0x80091110 - base, 0x80091580 - base, 4):
        w = struct.unpack_from('<I', data, off)[0]
        if w >> 26 == 10 and w & 0xFFFF == OLD_SLOTS:
            p.imm(CS, base + off, SLOTS, '18 stage ring slots'); bounds += 1
        elif w >> 26 == 9 and (w >> 21) & 31 == 0 and w & 0xFFFF == OLD_SLOTS - 1:
            p.imm(CS, base + off, SLOTS - 1, 'Last stage ring slot 17'); bounds += 1
    assert bounds == 17, bounds                          # the 17 sites gaso_studio moved from 16/15
    assert struct.unpack('<I', p.get(ROW43, 0x800A8308, 4))[0] == 0x24080010
    p.imm(ROW43, 0x800A8308, SLOTS - 1, 'RANDOM samples the 17 real stage slots 0..16')
    names = list(struct.unpack('<18I', p.get(ROW43, NAMES, 72)))
    assert names[OLD_SLOTS] == 0 and names[16] == 0x800A88E8, [hex(n) for n in names]
    p.put(ROW43, NAMES + 4 * HEAT1_STAGE, struct.pack('<I', names[0]),
          'Stage 17 name = stage 0 name (HEAT); the 1st Groove label marks it (select_variants)', False)
    hosts = list(p.get(ROW43, HOSTS, SLOTS))
    assert hosts == list(range(13)) + [0] * 5, hosts
    for a in REMAP_BOUNDS:
        assert struct.unpack('<I', p.get(MAIN, a, 4))[0] == 0x2C210004, hex(a)
        p.imm(MAIN, a, 5, 'Routes 19..23 (Frida, Hamm, Pinky, Gas-O, Heat (BAG1)) give host stage 0')
    seconds = math.ceil(XA_SECTORS / 18.75)
    assert struct.unpack('<H', p.get(MAIN, DURATION, 2))[0] == 1
    assert seconds * 60 > CHART_END, 'XA must outlast his chart (first beat 816, 6565 frames)'
    p.put(MAIN, DURATION, struct.pack('<H', seconds), f'XA track {XA_TRACK} (Heat (BAG1), USA) lasts {seconds} s', False)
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
