"""Strike (1G) puts his guns away when a new clip starts, as in BAG1 (NEW CE, 2026-11-27).

Beta report 2026-11-27 (two-player match on real hardware): "BaG1 Strike keeps his guns out for the whole stage after
he does a dance involving pulling them out".

Decompiled (Main Executable, clip start 8002B018..8002B168; readable C in
decomp/main_executable/readable/clip_start_props.c): when a dancer (side < 2, not in the +0xD state) starts a clip,
BAG2 sends its overlay the events 1 and 4 (default hands) and 0x12D, then the character's own prop resets through a
17-entry jump table 80010CE0 (ids 0..16). BAG2 Strike (id 1) gets 0x44D / 0x44F (both guns out of his hands) and
0x457 / 0x459 (palettes back). BAG1's clip start (USA 80031DA4..80031E3C) is the same code with BAG1's ids: Strike
(BAG1 id 1) gets the same four codes, Hamm and Burger Dog (BAG1 ids 3 / 13) 0x514 / 0x516. Strike (1G) is native id
24, outside the table, so nothing put his guns away: his clips 43, 46, 50, 56, 63 and 77 draw them (0x44C / 0x44E)
and never drop them, relying on that reset (notes/strike1_port/research/clip_events.py).

Change: the table's range test branches ids >= 17 to a five-word stub in the retired anchor guard 8002DA08..8002DA1B
(zeroed since 2026-10-29, docs/PORTING_BAG1.md s4; no references; tools/bag1_movement.py now checks only its last
word as free) that sends id 24 to Strike's case 8002B090 and every other id to the old skip 8002B164. Burger Dog (roster id 32, dancing as slot 25/26) would need a roster lookup here;
his only hot-dog clip (62) shows and hides it itself, so he is left as is.

    python tools/port_clip_reset.py             # print the plan
    python tools/port_clip_reset.py --offline   # write it into this checkout's patches/ghidra/edits.json
    python tools/port_clip_reset.py --apply     # canonical Studio (integration only, under the Studio lock)
"""
import argparse
import json
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))

MAIN = 'Main Executable'
RANGE_BRANCH = 0x8002B06C          # beqz v0, 8002B164 (id >= 17: no prop reset)
SKIP = 0x8002B164
STRIKE_CASE = 0x8002B090           # 0x44D, 0x44F, 0x457, 0x459, then j 8002B168
STUB = 0x8002DA08                  # retired anchor guard, 6 zero words
STRIKE1 = 24                       # native id of Strike (1G) (tools/bag1_ports.json)


def b(op, rs, rt, at, target):
    return op << 26 | rs << 21 | rt << 16 | ((target - at - 4) >> 2) & 0xFFFF


def j(target):
    return 0x08000000 | (target >> 2) & 0x3FFFFFF


RETAIL_BRANCH = b(4, 2, 0, RANGE_BRANCH, SKIP)              # 0x1040003D
NEW_BRANCH = b(4, 2, 0, RANGE_BRANCH, STUB)
STUB_WORDS = [0x24020000 | STRIKE1,                          # li v0, 24          (v1 = the dancer's id, +4)
              b(5, 3, 2, STUB + 4, SKIP),                    # bne v1, v0, 8002B164
              0x00000000,                                    # nop
              j(STRIKE_CASE),                                # j 8002B090          Strike's prop reset
              0x00000000]                                    # nop


def words(ws):
    return b''.join(struct.pack('<I', w) for w in ws)


def edits(p):
    """Guarded: retail branch and a zero stub area, or this change already."""
    have_b = struct.unpack('<I', p.get(MAIN, RANGE_BRANCH, 4))[0]
    have_s = p.get(MAIN, STUB, 4 * len(STUB_WORDS))
    if have_b == NEW_BRANCH and have_s == words(STUB_WORDS):
        return
    assert have_b == RETAIL_BRANCH, f'{RANGE_BRANCH:08X}: {have_b:08X}, not the retail range branch'
    assert have_s == bytes(len(have_s)), f'{STUB:08X}: {have_s.hex()}, the stub area is not free'
    why = 'clip start: Strike (1G) (id 24) takes Strike\'s prop reset (NEW CE port_clip_reset.py 2026-11-27)'
    p.put(MAIN, STUB, words(STUB_WORDS), why, True)
    p.put(MAIN, RANGE_BRANCH, struct.pack('<I', NEW_BRANCH), why, True)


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
