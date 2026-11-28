"""Ported winners stand on the studio floor in the secret (credits) ending (NEW CE, 2026-11-27).

Beta report 2026-11-27: in the 1st Groove / ported characters' ending the credits rolled over a black screen
(Frida, Columbo (1G)) or the winner was a shadow far below a pulled-out camera (Gas-O).

Decompiled (Stage Play 800931CC..800932EC, the per-frame ending actor-script step, readable C in
decomp/endings/readable/ending_identity.c `Ending_ActorRecord`): when a script record is copied for actor slot
0 or 2, the record's Y gets a per-character height offset
    rec.y += g_EndingHeight[g_PlayerCharacter[g_ActiveSide]];          (u16 table, Stage Play 8009A17C)
g_EndingHeight has 18 entries: 0 for ids 0..11 (their match-scale ending models stand on the floor) and
-80/-90/-150/-30/-240/-140 for the hidden characters 12..17, whose ending-only models (rows 471..) need lifting.
Ported characters take id 12's scripts but keep their own id (Frida 19, Hamm 20, Pinky 21, Gas-O 22, Heat (1G) 23,
Strike (1G) 24, roster slots 25/26), so the index read past the table into the following pointer table: Frida
-32759, Hamm +32008, Gas-O +5508, roster slots -32739 (0x801D, runtime 2026-11-27 on the candidate:
notes/beta_fixes_20261127). The camera follows the winner, so the shots showed empty space.

Ports dance in their own match models (CE_EndingModelGameType), which stand on the floor like ids 0..11, so the
rule is: ids >= 18 add nothing. One guarded rewrite of the eleven words 800932A8..800932D0 (no new space): the\nretail slot test (beqz s0 / li v0, 2 / bne s0, v0) becomes one ndi v0, s0, 0xFFFD, which frees the two words for\nsltiu v0, v1, 18 + eqz v0 before the retail add; the add keeps its load-delay gap (v0 is reloaded at 800932DC,\na1 is dead until 800931DC / 80093320).

    python tools/ending_height.py             # print the plan
    python tools/ending_height.py --offline   # write it into this checkout's patches/ghidra/edits.json
    python tools/ending_height.py --apply     # canonical Studio (integration only, under the Studio lock)
"""
import argparse
import json
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))

COMPONENT = 'Stage Play'
SITE = 0x800932A8
HEIGHT_TABLE = 0x8009A17C
FIRST_PORTED = 18
# retail words 800932A8..800932D0 (11 words)
RETAIL = [0x12000003, 0x24020002, 0x16020008, 0x00000000, 0x00031040, 0x004C1021, 0x94E30008, 0x94440000,
          0x00000000, 0x00641821, 0xA4E30008]
NEW = [0x3202FFFD,                    # andi v0, s0, 0xFFFD   zero iff the slot is 0 or 2 (the retail beqz/li/bne)
       0x14400009,                    # bnez v0, 800932D4
       0x2C620000 | FIRST_PORTED,     # sltiu v0, v1, 18       (delay slot; v1 = the winner's id from 800932A4)
       0x10400007,                    # beqz v0, 800932D4      ids >= 18: keep the record's Y
       0x00031040,                    # sll v0, v1, 1          (delay slot, harmless when skipping)
       0x004C1021,                    # addu v0, v0, t4        t4 = g_EndingHeight
       0x94440000,                    # lhu a0, 0(v0)
       0x94E50008,                    # lhu a1, 8(a3)          a1 is dead here (rewritten at 800931DC / 80093320)
       0x00000000,                    # nop                    (load delay)
       0x00A42821,                    # addu a1, a1, a0
       0xA4E50008]                    # sh a1, 8(a3)

def words(ws):
    return b''.join(struct.pack('<I', w) for w in ws)


def edits(p):
    """Guarded: the site must hold the retail words (or this rewrite already)."""
    have = p.get(COMPONENT, SITE, 4 * len(RETAIL))
    if have == words(NEW):
        return
    assert have == words(RETAIL), f'{COMPONENT} {SITE:08X}: {have.hex()} is neither retail nor this rewrite'
    p.put(COMPONENT, SITE, words(NEW), 'ending: ported winners (ids >= 18) add no hidden-character height '
          '(g_EndingHeight 8009A17C has 18 entries; NEW CE ending_height.py 2026-11-27)', True)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--offline', action='store_true')
    ap.add_argument('--apply', action='store_true')
    a = ap.parse_args()
    import hamm_studio as hs
    p = hs.Plan()
    edits(p)
    print(json.dumps(p.changes, indent=1))
    if a.offline and p.changes:
        import widescreen
        widescreen.write_offline(p)
        print('wrote patches/ghidra/edits.json (offline)')
    if a.apply and p.changes:
        import robo1_studio
        for name, changes in p.changes.items():
            path = next(c['project_path'] for c in p.m['components'] if c['name'] == name)
            print(name, hs.request('patch_bytes', project='BAG2CE_Studio', path=path,
                                   changes=json.dumps(robo1_studio.merged(changes))))
            print(hs.request('save_program', project='BAG2CE_Studio', path=path))


if __name__ == '__main__':
    main()
