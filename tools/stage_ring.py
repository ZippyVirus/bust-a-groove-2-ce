"""The stage ring, derived from the registry at link time. NEW CE tool (2026-11-02).

Each port used to re-guard the same synchronized sites by hand (tools/gaso_studio.py, heat1_studio.py,
strike1_studio.py). `stage_ring` in tools/bag1_ports.json is now the source, and this writes what it implies into
the relinked modules. With the ring Studio already holds, nothing changes, which the byte-identical build proves, and
Studio stays the owner of those bytes. A longer ring needs no Studio edit:

  Character Select 800960F8  StageRing_StageIds, one byte per slot, 32 bytes of room up to the inverse table
  Character Select 80096118  Stage_RingSlotById (stage -> slot; the RANDOM label id -> the last slot), 32 of room
                             (the rest of the retail colour table it overlaps has been unread since gaso_studio)
  the six RANDOM-slot immediates, the 17 ring bounds in 80091110..8009157C, the row-43 RANDOM modulo 800A8308
  row 43 stage-name pointers and stage -> host stage bytes: 19 fit in place; a longer ring moves both to
  800A8900 / 800A8980 (free room before the Burger Dog helper at 800A8A00, checked here) and updates their readers.

A ring of 19 slots or fewer stays in place. Stage ids stop at 31 because the availability mask is a u32.
"""
import struct
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import port_registry

CS, ROW43 = 'Character Select', 'CE Select Assets and Hooks'
RANDOM_SITES = (0x8008FF48, 0x80090060, 0x800915EC, 0x80091690, 0x800917C0, 0x80093AE0)
# Sites inside routines that are compiled C (tools/ce_c_functions.py IN_PLACE): their C takes the
# RANDOM slot from the registry at compile time (-DSTAGE_RING_RANDOM_SLOT), so the relink leaves them.
C_OWNED_SITES = {0x8008FF48: 'SelectCursors_Setup', 0x80090060: 'SelectCursors_Setup'}
RING, INVERSE = 0x800960F8, 0x80096118
BOUNDS = (0x80091110, 0x80091580)
RANDOM_MODULO = 0x800A8308
RANDOM_LABEL = 12
NAMES, HOSTS = 0x800A8880, 0x800A88D0
NEW_NAMES, NEW_HOSTS, NEW_END = 0x800A8900, 0x800A8980, 0x800A89A0
NAMES_READER = (0x80093B10, 0x80093B14)
HOSTS_READER = (0x80091790, 0x80091794)
STUDIO_SLOTS = 19
MAX_SLOTS = 32


def inverse_of(ring):
    """Stage_RingSlotById for a ring: the ring ends with the RANDOM slot, whose stage byte is a placeholder."""
    out = [0] * max(MAX_SLOTS if len(ring) > STUDIO_SLOTS else STUDIO_SLOTS, 0)
    for slot, stage in enumerate(ring[:-1]):
        out[stage] = slot
    out[RANDOM_LABEL] = len(ring) - 1
    return out[:len(ring)] if len(ring) <= STUDIO_SLOTS else out


def _word(body, base, address):
    return struct.unpack_from('<I', body, address - base)[0]


def _imm(body, base, address, value):
    w = _word(body, base, address)
    struct.pack_into('<I', body, address - base, (w & 0xFFFF0000) | (value & 0xFFFF))


def _hi_lo(address):
    hi = (address + 0x8000) >> 16
    return hi, (address - (hi << 16)) & 0xFFFF


def name_stage(stage):
    """Whose name a stage shows: a roster stage's record says so; otherwise its own."""
    for p in port_registry.characters():
        s = p.get('stage')
        if s and s.get('id') == stage:          # a shared stage ({'shared': port}) has no id of its own
            return s['name_from']
    return stage


def install(bodies, bases):
    """Rewrite the two modules' bytes for the registry's ring. bodies: {module name: bytes}; bases: {module name: address}."""
    ring = port_registry.STAGE_RING
    if not STUDIO_SLOTS <= len(ring) <= MAX_SLOTS:
        raise ValueError(f'stage ring of {len(ring)} slots: {STUDIO_SLOTS}..{MAX_SLOTS} supported')
    if len(set(ring[:-1])) != len(ring) - 1 or max(ring) > 31:
        raise ValueError('stage ring: a stage appears twice, or a stage id is past the 32-bit availability mask')
    cs, row43 = bytearray(bodies[CS]), bytearray(bodies[ROW43])
    cb, rb = bases[CS], bases[ROW43]
    held = list(cs[RING - cb:RING - cb + STUDIO_SLOTS])
    if len(ring) == STUDIO_SLOTS:
        if held != ring:
            raise ValueError(f'stage ring: Studio holds {held}, the registry says {ring}')
        return
    slots = len(ring)
    # sites guarded: each must still hold the Studio values before it is rewritten
    random_old = STUDIO_SLOTS - 1
    import ce_c_functions
    for a in RANDOM_SITES:
        if C_OWNED_SITES.get(a) in ce_c_functions.IN_PLACE:
            continue
        if _word(cs, cb, a) & 0xFFFF != random_old:
            raise ValueError(f'{a:08X}: not the RANDOM slot immediate')
        _imm(cs, cb, a, slots - 1)
    moved = 0
    for off in range(BOUNDS[0] - cb, BOUNDS[1] - cb, 4):
        w = struct.unpack_from('<I', cs, off)[0]
        if w >> 26 == 10 and w & 0xFFFF == STUDIO_SLOTS:
            _imm(cs, cb, cb + off, slots); moved += 1
        elif w >> 26 == 9 and (w >> 21) & 31 == 0 and w & 0xFFFF == STUDIO_SLOTS - 1:
            _imm(cs, cb, cb + off, slots - 1); moved += 1
    if moved != 17:
        raise ValueError(f'stage ring bounds: {moved} sites, expected 17')
    if _word(row43, rb, RANDOM_MODULO) & 0xFFFF != STUDIO_SLOTS - 1:
        raise ValueError('RANDOM modulo is not at 800A8308')
    _imm(row43, rb, RANDOM_MODULO, slots - 1)
    cs[RING - cb:RING - cb + slots] = bytes(ring)
    inverse = inverse_of(ring)
    cs[INVERSE - cb:INVERSE - cb + len(inverse)] = bytes(inverse)
    # row 43: move the name pointers and the host bytes
    if any(row43[NEW_NAMES - rb:NEW_END - rb]):
        raise ValueError('800A8900..800A89A0 is not free in row 43')
    names = list(struct.unpack_from(f'<{STUDIO_SLOTS}I', row43, NAMES - rb))
    hosts = list(row43[HOSTS - rb:HOSTS - rb + STUDIO_SLOTS])
    stages = max(STUDIO_SLOTS, max(ring) + 1)
    # a stage id below the highest ring stage may belong to no character (stage 19: Burger Dog shares Hamm's
    # stage, so roster id 32 has none); it is not in the ring and never shown, so it takes stage 0's name
    names += [names[n] if (n := name_stage(s)) < STUDIO_SLOTS else names[0] for s in range(STUDIO_SLOTS, stages)]
    hosts += [0] * (stages - STUDIO_SLOTS)
    struct.pack_into(f'<{stages}I', row43, NEW_NAMES - rb, *names)
    row43[NEW_HOSTS - rb:NEW_HOSTS - rb + stages] = bytes(hosts)
    for (lui, addiu), target, old in ((NAMES_READER, NEW_NAMES, NAMES), (HOSTS_READER, NEW_HOSTS, HOSTS)):
        hi, lo = _hi_lo(old)
        if _word(cs, cb, lui) & 0xFFFF != hi or _word(cs, cb, addiu) & 0xFFFF != lo:
            raise ValueError(f'{lui:08X}: not the expected table reader')
        hi, lo = _hi_lo(target)
        _imm(cs, cb, lui, hi)
        _imm(cs, cb, addiu, lo)
    bodies[CS], bodies[ROW43] = bytes(cs), bytes(row43)
