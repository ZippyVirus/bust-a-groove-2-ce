"""Guarded Studio edits for Strike (BAG1)'s stage (id 18) and song, after Heat (BAG1)'s (tools/heat1_studio.py).

NEW CE port tool (2026-11-02). Run once after exporting current Studio edits
(python tools/strike1_studio.py [--apply]); every change carries the current bytes as its guard, so
a second run changes nothing (and stops at its first guard).

Stage ring 18 -> 19 slots. As for Heat, the BAG1 stage follows the same character's BAG2 stage:
slot 4 = stage 1 (Strike, BAG2), slot 5 = stage 18 (Strike, BAG1); the later stages keep their order
one slot later, RANDOM moves 17 -> 18. Stage ids do not change (only the ring order), so no saved
selection, route or table indexed by stage id moves:
  Character Select 800960F8 StageRing_StageIds: 19 entries (800960F8..8009610A; 80096109.. is the
             vacated old inverse table, unread since gaso_studio moved it)
  Character Select 80096118 Stage_RingSlotById: 19 entries, rebuilt from the new ring (stage ->
             slot; the RANDOM label id 12 -> slot 18); 80096129.. is the unread retail colour table
  row 43 800A8880 stage-name pointers: 19 words (to 800A88CC); stage 18 shows stage 1's name (STRIKE)
  row 43 800A88D0 stage -> host stage bytes: 19 entries (added stages 13..18 -> host 0)
Synchronized sites (as heat1_studio): the six RANDOM-slot immediates (17 -> 18), the ring bounds in
80091110..8009157C (slti 18 -> 19, last slot 17 -> 18), the row-43 RANDOM helper modulo (800A8308,
17 -> 18: RANDOM samples the 18 real stage slots 0..17). Stage 18's availability bit is set by
CharacterSelect_LoadUnlocks (C, select_grid.c: 0x71000).

Main Executable:
  800187B4 / 800187D0 CE_RemapRouteMarker: routes 19..24 (was 19..23) give host stage 0.
  80048CD2 XA duration of track 17 (his JP song, 2476 sectors): 1 -> ceil(2476 / 18.75) = 133 s.
  80048E81 XA level of track 17: 165 -> 251, applied separately (--volume). His JP song measures -15.52 dBFS RMS
           over 10..70 s against the native median -11.85 (method: notes/song_volume_20261026/analyze.py), so
           165 * 10^(3.67/20); peak -0.13 dBFS. Pinky's -4.4 dB song uses 255 the same way. Not checked by ear.

Readers of the reused rows in tables the relink does not move (evidence notes/strike1_port/ROW_AUDIT.md;
the moved tables are rewritten by native_tables.ROW_ALIASES):
  Main Executable 8005693A  ending P1 model table 80056910[21]: row 500 -> its twin 499
  Main Executable 80056814, 80056838  ending host table 80056808[6], [24]: row 410 -> its twin 320
  Stage Play 80099CB4.. (6)  ending props table 80099C24[12..17][0]: row 468 -> its twin 409

Studio components retired (workspace.json, retire_components): rows 161, 162 and 410 now hold his packages,
so "Capoeira - Costume 2 - P1/P2" and "Pander Ending Host" no longer name what is in them. Their code is
the same bytes as the twin's component ("Capoeira - Costume 1 - P1/P2", "Heat Ending Host"), which is what the
game now loads. None has an exported edit; their Ghidra programs stay in the project, unused.
"""
import argparse
import json
import math
import struct
import hamm_studio as hs

CS, ROW43, MAIN = 'Character Select', 'CE Select Assets and Hooks', 'Main Executable'
RANDOM_SITES = (0x8008FF48, 0x80090060, 0x800915EC, 0x80091690, 0x800917C0, 0x80093AE0)
STRIKE1_STAGE, BAG2_STRIKE_STAGE, RANDOM_LABEL = 18, 1, 12
OLD_SLOTS, SLOTS = 18, 19
RANDOM_SLOT = SLOTS - 1
RING, INVERSE, NAMES, HOSTS = 0x800960F8, 0x80096118, 0x800A8880, 0x800A88D0
REMAP_BOUNDS = (0x800187B4, 0x800187D0)
STAGE_PLAY = 'Stage Play'
# (component, address, row now his, its twin, what reads it)
READERS = ((MAIN, 0x8005693A, 500, 499, 'Ending P1 model 80056910[21]'),
           (MAIN, 0x80056814, 410, 320, 'Ending host 80056808[6] (Pander)'),
           (MAIN, 0x80056838, 410, 320, 'Ending host 80056808[24]'),
           *((STAGE_PLAY, 0x80099CB4 + 12 * i, 468, 409, f'Ending props 80099C24[{12 + i}][0]') for i in range(6)))
RETIRED = ('Capoeira - Costume 2 - P1', 'Capoeira - Costume 2 - P2', 'Pander Ending Host')
XA_TRACK, XA_SECTORS, CHART_END = 17, 2476, 920 + 6264
DURATION = 0x80048CB0 + 2 * XA_TRACK
LEVEL = 0x80048E70 + XA_TRACK


def make():
    p = hs.Plan()
    ring = list(p.get(CS, RING, OLD_SLOTS))
    assert ring == [0, 17, 2, 5, 1, 10, 7, 3, 8, 4, 9, 11, 6, 13, 14, 15, 16, 0], ring
    slot = ring.index(BAG2_STRIKE_STAGE) + 1
    ring = ring[:slot] + [STRIKE1_STAGE] + ring[slot:]
    p.put(CS, RING, bytes(ring), f'Ring: slot {slot} = Strike (BAG1) stage 18 after Strike (BAG2) stage 1; '
          'RANDOM slot 18 (19 slots)', False)
    inverse = list(p.get(CS, INVERSE, OLD_SLOTS))
    assert inverse == [0, 4, 2, 7, 9, 3, 12, 6, 8, 10, 5, 11, 17, 13, 14, 15, 16, 1], inverse
    new = [0] * SLOTS
    for s, stage in enumerate(ring[:RANDOM_SLOT]):
        new[stage] = s
    new[RANDOM_LABEL] = RANDOM_SLOT
    p.put(CS, INVERSE, bytes(new), f'Stage_RingSlotById, 19 entries (stage 18 -> slot {slot}, RANDOM label 12 -> 18)',
          False)
    for a in RANDOM_SITES:
        assert struct.unpack('<I', p.get(CS, a, 4))[0] & 0xFFFF == OLD_SLOTS - 1, hex(a)
        p.imm(CS, a, RANDOM_SLOT, 'RANDOM is ring slot 18')
    base, data = p.data[CS]
    bounds = 0
    for off in range(0x80091110 - base, 0x80091580 - base, 4):
        w = struct.unpack_from('<I', data, off)[0]
        if w >> 26 == 10 and w & 0xFFFF == OLD_SLOTS:
            p.imm(CS, base + off, SLOTS, '19 stage ring slots'); bounds += 1
        elif w >> 26 == 9 and (w >> 21) & 31 == 0 and w & 0xFFFF == OLD_SLOTS - 1:
            p.imm(CS, base + off, SLOTS - 1, 'Last stage ring slot 18'); bounds += 1
    assert bounds == 17, bounds                          # the 17 sites heat1_studio moved from 17/16
    assert struct.unpack('<I', p.get(ROW43, 0x800A8308, 4))[0] == 0x24080011
    p.imm(ROW43, 0x800A8308, SLOTS - 1, 'RANDOM samples the 18 real stage slots 0..17')
    names = list(struct.unpack('<19I', p.get(ROW43, NAMES, 76)))
    assert names[OLD_SLOTS] == 0 and names[17] == names[0], [hex(n) for n in names]
    p.put(ROW43, NAMES + 4 * STRIKE1_STAGE, struct.pack('<I', names[BAG2_STRIKE_STAGE]),
          'Stage 18 name = stage 1 name (STRIKE); the 1st Groove label marks it (select_variants)', False)
    hosts = list(p.get(ROW43, HOSTS, SLOTS))
    assert hosts == list(range(13)) + [0] * 6, hosts
    for a in REMAP_BOUNDS:
        assert struct.unpack('<I', p.get(MAIN, a, 4))[0] == 0x2C210005, hex(a)
        p.imm(MAIN, a, 6, 'Routes 19..24 (Frida, Hamm, Pinky, Gas-O, Heat (BAG1), Strike (BAG1)) give host stage 0')
    seconds = math.ceil(XA_SECTORS / 18.75)
    assert struct.unpack('<H', p.get(MAIN, DURATION, 2))[0] == 1
    assert seconds * 60 > CHART_END, 'XA must outlast his chart (first beat 920, 6264 frames)'
    p.put(MAIN, DURATION, struct.pack('<H', seconds), f'XA track {XA_TRACK} (Strike (BAG1), JP) lasts {seconds} s', False)
    for name, address, row, twin, what in READERS:
        assert struct.unpack('<H', p.get(name, address, 2))[0] == row, hex(address)
        p.put(name, address, struct.pack('<H', twin), f'{what}: row {row} holds Strike (BAG1), read its twin {twin}', False)
    return p


def volume():
    """The level byte of his song, as its own transaction (make() had already been applied)."""
    p = hs.Plan()
    assert p.get(MAIN, LEVEL, 1)[0] == 165
    p.put(MAIN, LEVEL, bytes([251]), f'XA track {XA_TRACK} (Strike (BAG1), JP): -3.67 dB against the native median', False)
    return p


def retire_components():
    """Take the components of the reused rows out of workspace.json (generated, not in Git), after
    checking they carry no exported edit. A second run changes nothing."""
    import ce_ghidra as g
    m = json.loads(g.MANIFEST.read_text())
    edited = {c['name'] for c in (g.read_edits() or {}).get('components', [])}
    if edited & set(RETIRED):
        raise ValueError(f'exported edits on a component to retire: {edited & set(RETIRED)}')
    kept = [c for c in m['components'] if c['name'] not in RETIRED]
    gone = len(m['components']) - len(kept)
    if gone:
        m['components'] = kept
        temporary = g.MANIFEST.with_suffix('.json.tmp')
        temporary.write_text(json.dumps(m, indent=2) + chr(10))
        temporary.replace(g.MANIFEST)
    return gone


def main():
    ap = argparse.ArgumentParser(description=__doc__); ap.add_argument('--apply', action='store_true')
    ap.add_argument('--volume', action='store_true', help='only the song level byte (implies --apply)')
    a = ap.parse_args()
    if a.apply and not a.volume:
        print('retired components:', retire_components())
    p = volume() if a.volume else make()
    a.apply = a.apply or a.volume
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
