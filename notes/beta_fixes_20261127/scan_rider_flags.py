"""Rider-view picks whose rider arm sets a private flag that later gates a call into the stage-overlay window.

NEW CE analysis tool (2026-11-27, beta report: Heat's and Tsutomu's Jammer crash on Robo-Z (1G)'s stage 25).
For every kind test tools/stage11_view.py moves to the rider view (+3), collect the overlay bytes its 11-branch
stores (lui 0x801D/0x801E + offset, up to 24 instructions); then every load of such a byte in the same program that
reaches a `jal` into 801DB1B8..801EA098 within 16 instructions without a real kind test (lbu 0 of g_StageObject)
in between. Those picks would call BAG2 stage-11 overlay code that on stage 25 is BAG1 ST_ROBO code.

    python notes/beta_fixes_20261127/scan_rider_flags.py
"""
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import hamm_studio as hs                                    # noqa: E402
import stage11_view as sv                                   # noqa: E402

LO, HI = 0x801DB1B8, 0x801EA098


def ea_scan(code, start, n):
    """[(address, op, ea)] for loads/stores through a lui-loaded base in [start, start + 4n)."""
    his, out = {}, []
    for k in range(n):
        a = start + 4 * k
        w = code.w(a)
        if w is None:
            break
        op = w >> 26
        if op == 0x0F:
            his[sv.rt(w)] = sv.imm(w) << 16
            continue
        if op in (0x20, 0x24, 0x28) and sv.rs(w) in his:
            off = sv.imm(w) - 0x10000 if sv.imm(w) & 0x8000 else sv.imm(w)
            out.append((a, op, (his[sv.rs(w)] + off) & 0xFFFFFFFF))
    return out


def main():
    p = hs.Plan()
    picks, _ = sv.select(p)
    by_comp = {}
    for name, a, old, new, why in picks:
        if why.endswith('kind from +3'):
            by_comp.setdefault(name, []).append((a, int(why.split()[2].rstrip(':'), 16)))
    found = []
    for name, tests in sorted(by_comp.items()):
        if name == sv.MAIN:
            continue
        c = next(c for c in p.m['components'] if c['name'] == name)
        base, size = int(c['base'], 16), c['size']
        code = sv.Code(base, p.get(name, base, size))
        for read_at, cmp_at in tests:
            e = sv.eleven_successor(code, cmp_at)
            if not e:
                continue
            flags = {ea for a, op, ea in ea_scan(code, e[0], 24) if op == 0x28}
            for flag in sorted(flags):
                for o in range(0, size - 3, 4):
                    a = base + o
                    w = code.w(a)
                    if w >> 26 not in (0x20, 0x24) or sv.imm(w) != flag & 0xFFFF:
                        continue
                    hi = code.w(a - 4)
                    for k in range(1, 17):
                        x = code.w(a + 4 * k)
                        if x is None:
                            break
                        if x >> 26 == 0x23 and sv.imm(x) == 0xA2C8:   # lw g_StageObject: a real kind test
                            break
                        if x >> 26 == 3:
                            t = (base & 0xF0000000) | (x & 0x3FFFFFF) << 2
                            if LO <= t < HI:
                                found.append((name, read_at, cmp_at, flag, a, a + 4 * k, t))
                                print(f'{name}: kind read {read_at:08X} (test {cmp_at:08X}) sets {flag:08X}; '
                                      f'load {a:08X} -> jal {t:08X} at {a + 4 * k:08X}')
                        if x >> 26 == 0 and (x & 0x3F) == 8:
                            break
    print(len(found), 'unsafe rider-flag paths')


if __name__ == '__main__':
    main()
