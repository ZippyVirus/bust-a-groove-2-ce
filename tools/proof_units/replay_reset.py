"""prove_exe unit: Match_ReplayReset 80031E70 (decomp/main_executable/readable/replay_reset.c), NEW CE 2026-11-26.

The character overlays and stage overlays are not loaded: every distinct overlay address in CharOverlay_Setup
(800549FC, 2 x 19) and g_StageInitTable (80055F98) is a stub recording its argument (both tables are identical in the
USA and the shipped CE executable). Executable callees: Frame_ResetGraphics, Actor_ResetPoseB, Stage_ResetObjects and
Stage_ResetObject are stubs; Model_ResetRowScale (80031E50) runs.
"""
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SRC = ROOT / 'decomp/main_executable/readable/replay_reset.c'
_EXE = (ROOT / 'extracted/USA/SLUS_011.59').read_bytes()[0x800:]
_word = lambda a: struct.unpack_from('<I', _EXE, a - 0x80010000)[0]
SETUP = [_word(0x800549FC + 4 * i) for i in range(38)]
STAGE_INIT = []
for _i in range(32):                                             # the table: word-aligned code addresses, then other data
    _a = _word(0x80055F98 + 4 * _i)
    if not (_a == 0 or (0x80010000 <= _a < 0x80200000 and _a % 4 == 0)):
        break
    STAGE_INIT.append(_a)
OVERLAY = lambda a: 0x80100000 <= a < 0x80200000
STAGE_KINDS = [k for k, a in enumerate(STAGE_INIT) if a]          # kinds whose INIT exists
ACT, COMP, MODEL, STAGE_OBJ = 0x80100000, 0x80104000, 0x80110000, 0x80120000

STUBS = {'Frame_ResetGraphics': (0x8002CA20, ()), 'Actor_ResetPoseB': (0x80019D18, (32,)),
         'Stage_ResetObjects': (0x80031C1C, ()), 'Stage_ResetObject': (0x8002F0E8, (32,))}
# the disc's table (tools/native_tables.py: new home, 32 ids per side, CE rows) adds its own targets
_A = ROOT.parent / 'readme-execution-905386/BAG2_build/tests/combat-rebalance-af/files/SLUS_011.59'
if _A.exists():
    import sys
    sys.path.insert(0, str(ROOT / 'tools'))
    import native_tables
    native_tables.layout()
    _t = next(t for t in native_tables.TABLES if t.name == 'CharOverlay_Setup')
    _F = _A.read_bytes()[0x800:]
    SETUP += [struct.unpack_from('<I', _F, _t.new - 0x80010000 + 4 * i)[0] for i in range(64)]
for a in sorted({a for a in SETUP if OVERLAY(a)}):
    STUBS[f'CharOverlay_Setup_{a:08X}'] = (a, (32,))
for a in sorted({a for a in STAGE_INIT if a}):            # 80010D54 (executable) reaches the BIOS: a stub too
    STUBS[f'StageInit_{a:08X}'] = (a, (32,))


def state(rng):
    mem = []
    add = lambda a, v, n: mem.append((a, v, n))
    for s in range(2):
        a, c, m = ACT + 0x2000 * s, COMP + 0x2000 * s, MODEL + 0x8000 * s
        add(a, rng.randrange(1 << (8 * 0x1560)), 0x1560)                 # the whole record, then the read fields
        add(c, rng.randrange(1 << (8 * 0x1560)), 0x1560)
        add(m, rng.randrange(1 << (8 * 0x1200)), 0x1200)
        add(a + 4, rng.choice([8, 11, 13, 17, 0xFF, rng.randrange(19)]), 1)
        add(a + 5, rng.choice([s, s, s ^ 1]), 1)                           # the side byte
        add(a + 0x80A, rng.randrange(16), 1)
        add(a + 0x28, m, 4)
        add(c + 0x80A, rng.randrange(16), 1)
        add(c + 0x28, MODEL + 0x8000 * s + 0x2000, 4)
        add(MODEL + 0x8000 * s + 0x2000, rng.randrange(1 << (8 * 0xB00)), 0xB00)
        add(0x80060E30 + 8 * s, a, 4)
        add(0x80060E34 + 8 * s, rng.choice([0, c, c]), 4)
    add(STAGE_OBJ, rng.choice(STAGE_KINDS), 1)
    add(0x8008A2C8, STAGE_OBJ, 4)
    add(0x8008A300, rng.randrange(1 << 32), 4)
    add(0x8005E6CC, rng.randrange(1 << 32), 4)
    add(0x8005F7C8, rng.randrange(256), 1)
    return dict(mem=mem, args=[])


def final_extra(rng, st):
    """Final mode (NEW CE): CE character ids 19..26 (their CharOverlay_Setup rows exist only on the disc)."""
    st = dict(st, mem=list(st['mem']))
    for s in range(2):
        if rng.random() < 0.5:
            st['mem'].append((ACT + 0x2000 * s + 4, rng.choice(range(19, 27)), 1))
    return st


UNITS = [dict(name='Match_ReplayReset', entry=0x80031E70, source=SRC, ret=0, state=state, stubs=STUBS,
              final_extra=final_extra)]
