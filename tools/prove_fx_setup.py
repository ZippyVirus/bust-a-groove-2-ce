"""Prove the combat effect-module registration on every patched overlay copy (NEW CE, 2026-11-27).

For each character overlay copy that tools/combat/fx_modules.py patched (found by the stub's magic-constant pair,
`lui v0, 0x4758; ori v0, v0, 0x4D46`, in the copy as shipped), two machines run from the copy's Setup entry to
Setup + 8, where the vanilla Setup body continues:

  reference  the shipped copy (its Setup entry `j stub`; the stub: guard, store, the two moved words, `j Setup + 8`);
  C          the same copy with Setup's first two words back to the moved (retail) ones, entered at
             decomp/combat_fx/fx_setup_prologue.c FxSetup_Entry, which tail-calls Setup.

Both must arrive with the same RAM outside the stack (Setup's first 8 bytes excepted: they are the patch), the same
a0..a3, s0..s8, sp and ra. Modes: ce (prelink/, Studio layout) and final (files/, the relinked disc: the pool symbols
are Game Flow addresses, which the relink does not move). retail: the same C with BAG2CE 0 beside the untouched copy
(a sanity check of the tail call; the prologue is CE-only).

    python tools/prove_fx_setup.py [--states 300] [--out notes/ce_census_20261126/proof_fx_setup.json]
"""
import argparse
import json
import random
import struct
import sys
import tempfile
from pathlib import Path

import numpy as np
from unicorn import UC_HOOK_CODE
import unicorn.mips_const as R

sys.path.insert(0, str(Path(__file__).resolve().parent))
import prove_exe as P  # noqa: E402
import relayout as RL  # noqa: E402

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / 'decomp/combat_fx/fx_setup_prologue.c'
BASES = {0x801CC510: 0, 0x801D3B64: 1}
MAGIC_HI, MAGIC_LO = 0x3C024758, 0x34424D46
REGS = [R.UC_MIPS_REG_A0, R.UC_MIPS_REG_A1, R.UC_MIPS_REG_A2, R.UC_MIPS_REG_A3] + P.SAVED + \
       [R.UC_MIPS_REG_SP, R.UC_MIPS_REG_RA]


def stubs_in(name, base, body):
    """[(setup, header, w0, w1, stub address)] of the stubs in one overlay copy."""
    out = []
    W = struct.unpack_from(f'<{len(body) // 4}I', body)
    for i in range(2, len(W) - 10):
        if W[i] == MAGIC_HI and W[i + 1] == MAGIC_LO:
            s = i - 2                                  # lui v1 / lw t9 come first
            hi_, lo_ = W[s + 6], W[s + 7]
            header = ((hi_ & 0xFFFF) << 16) + (((lo_ & 0xFFFF) ^ 0x8000) - 0x8000)
            w0, w1, j = W[s + 9], W[s + 10], W[s + 11]
            setup = ((base + 4 * (s + 11)) & 0xF0000000 | (j & 0x3FFFFFF) << 2) - 8
            out.append((setup, header & 0xFFFFFFFF, w0, w1, base + 4 * s))
    return out


def copies(image_dir, which):
    files = image_dir / which if which == 'files' else {'SLUS_011.59': image_dir / 'prelink/SLUS_011.59',
                                                        'BUST2.BIN': image_dir / 'prelink/BUST2.BIN'}
    _, _, mods = RL.load(image_dir if which == 'files' else files)
    return [(n, b, d) for n, b, d in mods if b in BASES]


class Stop(P.Machine):
    """Machine that ends at `stop` (Setup + 8) and reports the registers there."""
    def __init__(self, image, entry, stop):
        super().__init__(image, entry, {})
        self.stop = stop
        self.uc.hook_add(UC_HOOK_CODE, self.on_stop, begin=stop, end=stop)

    def on_stop(self, uc, a, size, _):
        self.regs = tuple(uc.reg_read(r) for r in REGS)
        self.done = True
        uc.emu_stop()

    def run(self, state):
        self.regs = None
        out = super().run(state)
        out['regs'] = self.regs
        return out


def state(rng, header, side):
    tag = rng.choice([0x47584D46, 0x47584D46, 0, rng.randrange(1 << 32)])
    mem = [(STATE_TAG, tag, 4), (STATE_FXMOD, rng.choice([0, header, rng.randrange(1 << 32)]), 4),
           (STATE_FXMOD + 4, rng.choice([0, rng.randrange(1 << 32)]), 4)]
    # Setup is called with an actor (a word-aligned RAM pointer); its first words may load through a0..a3
    ptr = lambda: 0x80150000 + 4 * rng.randrange(0x4000)
    mem += [(0x80150000 + 4 * k, rng.randrange(1 << 32), 4) for k in range(0, 0x4000, 97)]
    return dict(mem=mem, args=[ptr() for _ in range(4)])


def prove(name, base, body, setup, header, w0, w1, mode, image_dir, states, work, syms):
    side = BASES[base]
    ram = P.base_image('retail' if mode == 'retail' else mode, image_dir)
    ram[base & 0x1FFFFF:(base & 0x1FFFFF) + len(body)] = body
    ref = bytes(ram)
    struct.pack_into('<2I', ram, setup & 0x1FFFFF, w0, w1)
    defines = ['-DBAG2CE=0'] if mode == 'retail' else ['-DBAG2CE=1']
    defines += [f'-DFX_SIDE={side}', f'-DFX_HEADER=0x{header:08X}u', f'-DFX_SETUP=0x{setup:08X}u']
    blob, csyms = P.compile_unit(SRC, defines, work / f'{name.replace(" ", "_")}_{mode}', extra_symbols=syms)
    ram[P.BLOB & 0x1FFFFF:(P.BLOB & 0x1FFFFF) + len(blob)] = blob
    stop = setup + 8
    if w0 >> 26 == 2:                         # a moved `j` (a CE trampoline): the copy continues at its target
        stop = (setup & 0xF0000000) | (w0 & 0x3FFFFFF) << 2
    a = Stop(ref, setup, stop)
    b = Stop(bytes(ram), csyms['FxSetup_Entry'], stop)
    mask = np.ones(0x200000, dtype=bool)
    for lo, hi in (P.STACK, (P.BLOB, P.BLOB_END), (P.SLOTS, P.SLOTS + 0x400), (setup, setup + 8)):
        mask[lo & 0x1FFFFF:hi & 0x1FFFFF] = False
    rng = random.Random(20261127 ^ setup ^ side)
    for i in range(states):
        st = state(rng, header, side)
        x, y = a.run(st), b.run(st)
        if x['regs'] is None or y['regs'] is None:
            return f'state {i}: Setup + 8 not reached (reference {x["regs"] is not None}, C {y["regs"] is not None})'
        if x['regs'] != y['regs']:
            return f'state {i}: registers differ at Setup + 8: {[hex(v) for v in x["regs"]]} / {[hex(v) for v in y["regs"]]}'
        diff = np.nonzero((x['ram'] != y['ram']) & mask)[0]
        if len(diff):
            return f'state {i}: {len(diff)} bytes differ, first at ' + ', '.join(
                f'{0x80000000 | int(k):08X} ({x["ram"][k]:02X}/{y["ram"][k]:02X})' for k in diff[:6])
    return None


STATE_TAG = STATE_FXMOD = None


def main():
    global STATE_TAG, STATE_FXMOD
    ap = argparse.ArgumentParser()
    ap.add_argument('--image', type=Path, default=P.DEFAULT_IMAGE)
    ap.add_argument('--states', type=int, default=300)
    ap.add_argument('--modes', default='ce,final')
    ap.add_argument('--out', type=Path)
    a = ap.parse_args()
    shipped = json.loads((a.image / 'imported_symbols.json').read_text())['symbols']
    syms = {'CE_FxModTag': shipped['CE_FxModTag'], 'CE_FxMod': shipped['CE_FxMod']}
    STATE_TAG, STATE_FXMOD = syms['CE_FxModTag'], syms['CE_FxMod']
    work = Path(tempfile.mkdtemp(prefix='prove_fx_'))
    out = dict(image=str(a.image), states=a.states, module='character overlays', copies={})
    for mode in a.modes.split(','):
        which = 'files' if mode == 'final' else 'prelink'
        found = 0
        for name, base, body in copies(a.image, which):
            for setup, header, w0, w1, at in stubs_in(name, base, body):
                found += 1
                try:
                    problem = prove(name, base, body, setup, header, w0, w1, mode, a.image, a.states, work, syms)
                except Exception as ex:         # noqa: BLE001
                    problem = f'error: {type(ex).__name__}: {ex}'
                row = out['copies'].setdefault(name, dict(setup=f'{setup:08X}', header=f'{header:08X}',
                                                          stub=f'{at:08X}'))
                row[mode] = 'pass' if problem is None else 'fail'
                if problem:
                    row[f'{mode}_detail'] = problem[:1000]
                print(f'{mode:5} {name:40} Setup {setup:08X} {"pass" if problem is None else "FAIL " + problem[:200]}',
                      flush=True)
        print(f'{mode}: {found} patched copies')
    if a.out:
        a.out.write_bytes((json.dumps(out, indent=1) + '\n').encode())


if __name__ == '__main__':
    main()
