"""prove_exe units: the character overlays' Setup routines (decomp/character_overlays/setup/*.c), NEW CE 2026-11-27.

One C per character, compiled at each copy's base (P1 801CC510, P2 801D3B64; costume 1 and 2 copies alike). The
overlay's own callees are stubs at base + offset; CE copies run the effect-module stub first, which the C states as
FX_REGISTER() (fx_register.h; the runner passes FX_SIDE / FX_HEADER of the copy it runs).
"""
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SETUP = ROOT / 'decomp/character_overlays/setup'
BASES = (0x801CC510, 0x801D3B64)
FXTAG, FXMOD = 0x80090EA4, 0x80098EE4      # placeholders overwritten from the image's pool symbols at run time

# character: (source, symbol, Setup offset, {callee: (offset, arg widths)}, copies)
CHARACTERS = {
    'Columbo': ('columbo_setup.c', 'Columbo_Setup', 0x1748,
                {'Columbo_InitPose': (0x11F0, (32, 32)), 'Columbo_InitProps': (0x1574, (32, 32)),
                 'Columbo_InitStage': (0xA4, ())}, ('Columbo - Costume 1',)),
}


def state(rng):
    import json
    from prove_exe import DEFAULT_IMAGE
    pool = json.loads((DEFAULT_IMAGE / 'imported_symbols.json').read_text())['symbols']
    mem = [(pool['CE_FxModTag'], rng.choice([0x47584D46, 0x47584D46, 0, rng.randrange(1 << 32)]), 4),
           (pool['CE_FxMod'], rng.randrange(1 << 32), 4), (pool['CE_FxMod'] + 4, rng.randrange(1 << 32), 4)]
    mem += [(0x80150000 + 4 * k, rng.randrange(1 << 32), 4) for k in range(0, 0x800, 7)]
    return dict(mem=mem, args=[0x80150000 + 4 * rng.randrange(0x200)], rets={})


UNITS = []
for char, (src, sym, off, calls, copies) in CHARACTERS.items():
    for copy in copies:
        for side, base in enumerate(BASES):
            UNITS.append(dict(name=f'{sym}_{copy.split(" - ")[-1].replace("Costume ", "C")}_P{side + 1}',
                              symbol=sym, entry=base + off, source=SETUP / src, ret=0, state=state,
                              overlay=f'{copy} - P{side + 1}', ovl_base=base,
                              stubs={n: (base + o, w) for n, (o, w) in calls.items()}))
