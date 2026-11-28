"""Frida and Hamm onto the shared BAG1 port camera and BAG1's own stage rendering (NEW CE 2026-11-27).

User: "Implement the bag1 camera system and rendering to all 1st Groove stages. Ensure that Frida and Hamm uses this
shared behavior rather than their own manual implementation." Evidence: notes/bag1_floor_analysis_20261127
(BAG1_STAGE_DRAW.md, BAG1_CAMERA.md, runtime/camera_ab.py).

The generated stages (Pinky, Gas-O and the 1st Groove ports) compile decomp/frida_stage/readable/camera.c at build
time, so they follow camera.c, bag1_camera_pose.h and tools/bag1_camera_policy.py by themselves. Frida's and Hamm's
stages are Studio components; this guarded, one-time plan brings their stored bytes to the same behaviour:

  Hamm - Stage
    - camera.c recompiled into HAMM_CAMERA_C (the shared wrapper: no eye clamp, the Fever centre);
    - his own pose helper Bag1Stage_CameraAngle at 801DB804 (a second copy of the eye clamp) cleared back to its
      zero baseline; the director's pose stub 801DF4BC now jumps to camera.c's FridaCamera_Angle, as every other
      port's director does;
    - the director's six score-cap words back to BAG1's +-12288 (bag1_camera_policy.capped_words);
    - his own floor clipper (tools/hamm_floor.py: entry, eye test, depth glue, near clipper, far reject, the two
      patched sites) back to the baseline: BAG1's floor routine runs unchanged, as on every other port.
  Frida - Stage
    - the director's six score-cap words back to BAG1's (her camera.c copy follows through tools/ce_c.py compile +
      the C import, like any ce_c function).
  Main Executable
    - CE_HammStageCull (notes/hamm_despawn_20261119/stage_cull_edit.py: the hook at 8002F314 and its routine in
      FUN_8004BD18) back to retail: Hamm's stage objects are culled by the same retail origin test as every port.

Every change is guarded by the bytes the plan expects there now; a second run changes nothing.

    python tools/bag1_shared_camera.py              # plan and print
    python tools/bag1_shared_camera.py --offline    # write into this checkout's patches/ghidra/edits.json
"""
import argparse
import json
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
ROOT = Path(__file__).resolve().parents[1]
import bag1_stage_presentation as shared    # noqa: E402
import bag1_camera_policy as policy          # noqa: E402
import hamm_studio as hs                     # noqa: E402
import hamm_floor                            # noqa: E402

HAMM, FRIDA, MAIN = 'Hamm - Stage', 'Frida - Stage', 'Main Executable'
ANGLE_STUB = 0x801DF4BC                      # Hamm's director: `j 801DB804` (his own pose helper)
ANGLE_ROOM = 0xB4                            # the helper's slot (bag1_stage_presentation .angle)
CULL_HOOK, CULL_HOOK_END = 0x8002F314, 0x8002F320
CULL_ROUTINE, CULL_END = 0x8004BD18, 0x8004BD90


def baseline(name):
    m = json.loads(hs.g.MANIFEST.read_text())
    c = next(x for x in m['components'] if x['name'] == name)
    return int(c['base'], 16), Path(c['baseline']).read_bytes()


def restore(p, name, lo, hi, why):
    base, b = baseline(name)
    p.put(name, lo, b[lo - base:hi - base], why)


def j(target):
    return struct.pack('<I', 0x08000000 | (target >> 2) & 0x3FFFFFF)


def plan():
    p = hs.Plan()
    # Hamm: his floor clipper back to the baseline (BAG1's floor routine), first: the Fever wrapper reuses its block
    for lo, hi in ((hamm_floor.EYE, hamm_floor.EYE_END), (hamm_floor.PRE, hamm_floor.PRE_END),
                   (hamm_floor.LOW, hamm_floor.LOW_END), (hamm_floor.BLOCK, hamm_floor.BLOCK_END)):
        restore(p, HAMM, lo, hi, 'Hamm-only floor clipper removed (BAG1 floor routine)')
    # the far piece sat in a dead, unreferenced copy of BAG1 camera code just below the disc cut (stage_overlay_limit
    # HAMM_CUT 801E95F0); that copy's `j 801E95F8` would point into the cut tail, so the range is zeroed, not restored
    p.put(HAMM, hamm_floor.FAR, bytes(hamm_floor.FAR_END - hamm_floor.FAR), 'former floor far piece cleared (dead range)')
    for at, (old_bytes, why) in hamm_floor.SITES.items():
        restore(p, HAMM, at, at + len(old_bytes), f'BAG1 site restored: {why}')
        if p.get(HAMM, at, len(old_bytes)) != old_bytes:
            raise ValueError(f'{at:08X}: baseline differs from the recorded BAG1 bytes')
    # Hamm: the shared camera.c, and its Fever-centre wrapper in the freed floor block
    code, sym, fever = shared.hamm_camera()
    room = shared.HAMM_CAMERA_END - shared.HAMM_CAMERA_C
    old = p.get(HAMM, shared.HAMM_CAMERA_C, room)
    used = len(old.rstrip(bytes(1)) + bytes(3)) & ~3
    span = max(used, len(code))
    if old[span:] != bytes(room - span):
        raise ValueError("unexpected bytes after the camera C in Hamm's block")
    p.put(HAMM, shared.HAMM_CAMERA_C, code + bytes(span - len(code)), 'shared camera.c (BAG1 camera, 2026-11-27)')
    if p.get(HAMM, shared.HAMM_FEVER, len(fever)) not in (bytes(len(fever)), fever):
        raise ValueError('the Fever wrapper slot is not free')
    p.put(HAMM, shared.HAMM_FEVER, fever, 'shared Fever-centre wrapper (camera.c Bag1Camera_DirectCE)')
    # Hamm: the director's pose stub to camera.c's Angle; his own helper cleared
    stub = p.get(HAMM, ANGLE_STUB, 4)
    target = (struct.unpack('<I', stub)[0] & 0x3FFFFFF) << 2 | 0x80000000
    if struct.unpack('<I', stub)[0] >> 26 != 2 or not (target == shared.ANGLE or
                                                      shared.HAMM_CAMERA_C <= target < shared.HAMM_CAMERA_END):
        raise ValueError(f'801DF4BC holds {stub.hex()}, not j 801DB804')
    p.put(HAMM, ANGLE_STUB, j(sym['FridaCamera_Angle']), "director pose stub -> camera.c FridaCamera_Angle (shared)")
    restore(p, HAMM, shared.ANGLE, shared.ANGLE + ANGLE_ROOM, 'Hamm-only pose helper removed (zero baseline)')
    # score cap words back to BAG1 (Hamm and Frida)
    for stage in (HAMM, FRIDA):
        for at, bag1, capped in policy.capped_words(stage):
            now = p.get(stage, at, 4)
            if now not in (bag1, capped):
                raise ValueError(f'{stage} {at:08X}: {now.hex()} is neither the BAG1 nor the capped word')
            p.put(stage, at, bag1, "director score gap: BAG1's +-12288 (cap removed)")
    # Main Executable: CE_HammStageCull back to retail
    restore(p, MAIN, CULL_HOOK, CULL_HOOK_END, 'CE_HammStageCull hook removed (retail origin test)')
    restore(p, MAIN, CULL_ROUTINE, CULL_END, 'CE_HammStageCull routine removed (retail FUN_8004BD18)')
    return p, len(code), sym


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--offline', action='store_true')
    a = ap.parse_args()
    p, size, sym = plan()
    print(f'Hamm camera.c {size} bytes, FridaCamera_Angle {sym["FridaCamera_Angle"]:08X}')
    for name, changes in p.changes.items():
        print(name, len(changes), 'changes,', sum(len(c['new']) // 2 for c in changes), 'bytes')
    if a.offline and p.changes:
        import widescreen
        widescreen.write_offline(p)
        print('wrote patches/ghidra/edits.json (offline)')


if __name__ == '__main__':
    main()
