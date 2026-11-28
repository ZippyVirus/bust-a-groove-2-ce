"""Every call from a BAG2 dancer overlay into the stage-overlay window (801DB1B8..801EA098), with its gate.

NEW CE analysis tool (2026-11-27, beta report: Heat's / Tsutomu's Jammer crash on Robo-Z (1G)'s stage 25).
BAG2's stage-11 overlay exports two helpers (801E3C1C, 801E3C78: helicopter / claw events). On stage 25 the same
addresses hold BAG1 ST_ROBO code. A call is safe on stage 25 only if a REAL kind test (lbu 0(stage object) == 11)
dominates it; a call gated by a private "rider" flag that a rider-view site (+3) sets is not.

    python notes/beta_fixes_20261127/scan_stage_calls.py
"""
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import hamm_studio as hs                                    # noqa: E402
import stage11_view as sv                                   # noqa: E402

LO, HI = 0x801DB1B8, 0x801EA098


def main():
    p = hs.Plan()
    rows = sv.components(p)
    for row in sorted(r for r in rows if 87 <= r <= 122):
        name = rows[row]
        c = next(c for c in p.m['components'] if c['name'] == name)
        base, size = int(c['base'], 16), c['size']
        data = p.get(name, base, size)
        code = sv.Code(base, data)
        hits = []
        for o in range(0, size - 3, 4):
            w = struct.unpack_from('<I', data, o)[0]
            if w >> 26 == 3:
                t = (base & 0xF0000000) | (w & 0x3FFFFFF) << 2
                if LO <= t < HI:
                    hits.append((base + o, t))
        if not hits:
            continue
        print(f'== row {row} {name}')
        for a, t in hits:
            print(f'  {a:08X} jal {t:08X}')
            for k in range(14, 0, -1):
                w = code.w(a - 4 * k)
                op = w >> 26
                note = ''
                if op in (0x24, 0x20, 0x21, 0x25, 0x23):
                    note = f'   load {sv.LOADS.get(op)} r{sv.rt(w)}, {sv.imm(w):#x}(r{sv.rs(w)})'
                elif op in (4, 5):
                    note = f'   branch r{sv.rs(w)} r{sv.rt(w)} -> {sv.branch(w, a - 4 * k)[1]:08X}'
                elif op == 0x0F:
                    note = f'   lui r{sv.rt(w)}, {sv.imm(w):#06x}'
                elif op == 9:
                    note = f'   addiu r{sv.rt(w)}, r{sv.rs(w)}, {sv.imm(w):#x}'
                print(f'    {a - 4 * k:08X} {w:08X}{note}')


if __name__ == '__main__':
    main()
