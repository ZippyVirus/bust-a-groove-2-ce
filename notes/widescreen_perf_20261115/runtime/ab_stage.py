"""ab.py for tools/stage_speed.py on a BUILT branch image (2026-11-15, second session): the original arm is the image as
built (mesh cull, waits), the other arm adds the stage-overlay routines by RAM patch (relocated like the relinker does).

    ab_stage.py perf  <stage> <tag> <ws 0|1> [seconds]
    ab_stage.py audit <stage> <tag> <ws 0|1> [samples] [gap]
Run with BAG2CE_CANDIDATE = the built test image. The live retail routine is checked against the relocated retail bytes
before every patch, which also checks the relocation.
"""
import sys
import ab
from ab import *
import stage_speed as SS

COMP = {2: 'Comet', 5: 'Shorty'}
PARTIAL_AT = {SS.ROUTINES[n][4] for n in SS.PARTIAL}
EDITS = None


def edits():
    global EDITS
    if EDITS is None:
        link = lambda a: R.linked(a, drv.EXE)
        import gte_waits as W
        EDITS = []
        for comp, lo, old, new, why in SS.edits_checked():
            if comp == SS.MAIN:                 # the built image already holds the GTE wait edits inside the range
                for a, o, n, why_w in W.edits(W.EXECUTABLE):
                    if lo <= a < lo + len(old):
                        old = old[:a - lo] + n + old[a - lo + 4:]
            EDITS.append((comp, lo, SS.relocate(old, lo, link), SS.relocate(new, lo, link)))
    return EDITS


def same_code(live, old):
    """Equal, except low halves that the relinker moved by its BSS shift where a pair is not adjacent (the retail
    floor grid's ordering-table load sits two words after its lui)."""
    for i in range(0, len(old), 4):
        a, b = struct.unpack_from('<I', live, i)[0], struct.unpack_from('<I', old, i)[0]
        if a != b and not (a >> 16 == b >> 16 and (a - b) & 0xFFFF == 0x14A0):
            return False
    return True


def patch(mode='cull'):
    """mode 'hide' is the control arm: each replaced routine returns at once (its effect vanishes from the picture)."""
    for comp, lo, old, new in edits():
        if comp != COMP.get(ab.STAGE) and comp != SS.MAIN:    # executable routines are live on every stage
            continue
        if mode == 'hide' and comp == SS.MAIN:  # the control arm hides stage effects only (no pose without blending)
            continue
        live = rt(lo, len(old))
        if mode == 'hide' and not same_code(live, old):
            continue                    # control arm: a routine already built in stays as built
        if mode != 'hide' and not same_code(live, old):
            diff = [(lo + i, live[i:i + 4].hex(), new[i:i + 4].hex()) for i in range(0, len(new), 4)
                    if live[i:i + 4] != new[i:i + 4]]
            # already built into this image (an earlier round): both arms have it
            assert same_code(live, new), f'{comp} {lo:08X}: live code is neither retail nor the new routine: {diff[:6]}'
            print(f'{comp} {lo:08X}: already built in ({len(diff)} relinked words differ from relocate())', flush=True)
            continue
        assert same_code(live, old), f'{comp} {lo:08X}: live code is not the relocated retail routine'
        if mode == 'hide':
            if lo in PARTIAL_AT:        # a loop inside a function: leave it as built (only whole routines vanish)
                continue
            new = bytes.fromhex('0800e00300000000') + old[8:]       # jr ra / nop
        for k in range(0, len(new), 0x200):
            call('write_memory', address=hex(lo + k), data=new[k:k + 0x200].hex())
        assert rt(lo, len(new)) == new


ab.patch = patch
if __name__ == '__main__':
    mode, stage, tag, ws = sys.argv[1], int(sys.argv[2]), sys.argv[3], int(sys.argv[4])
    if mode == 'perf':
        ab.perf(stage, tag, ws, float(sys.argv[5]) if len(sys.argv) > 5 else 80)
    else:
        ab.audit(stage, tag, ws, int(sys.argv[5]) if len(sys.argv) > 5 else 24, float(sys.argv[6]) if len(sys.argv) > 6 else 4)
