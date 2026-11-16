"""Busy-wait loops after GTE commands: one-word edits that make each loop fall through at once (2026-11-15).

Eight places in the executable and three each in Comet's and Shorty's stage overlays follow a GTE command with

    addiu at, zero, N        N = 1..9
    bnez  at, <itself>
    addiu at, at, -1         (delay slot)

before they read the command's result. The loop only burns 2 N instructions: the GTE stalls the CPU by itself when a
result is read before the command has finished, which the game's own triple loops rely on (RTPT in 80035F60 is
followed by four loads and its first result store; NCLIP in 30 of the 32 renderers is read with no wait at all).
With N = 0 the branch is not taken, the delay slot still runs, and `at` ends at -1 exactly as before.

Measured on one heavy frame each (DuckStation trace, notes/widescreen_perf_20261115): Comet's stage 7,038 of 454,305
instructions in these loops (1.5 %), Shorty's stage 4,788 of about 440,000 working instructions (1.1 %).

    python tools/gte_waits.py            # list the sites and check them against the retail files
"""
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
EXTRACTED = next(p / 'extracted' / 'USA' for p in (ROOT, *ROOT.parents) if (p / 'extracted' / 'USA' / 'SLUS_011.59').exists())
BNEZ_SELF, DECREMENT = 0x1420FFFF, 0x2421FFFF

# (address of the `addiu at, zero, N`, N, what waits there)
EXECUTABLE = [
    (0x80012228, 1, 'joint blend 80012140: OP (cross product)'),
    (0x8001F3DC, 5, 'point list transform 8001F278: last single RTPS'),
    (0x8001F410, 9, 'point list transform 8001F278: last pair, RTPT'),
    (0x80035C84, 2, 'MVMVA helper 80035C48'),
    (0x80036004, 3, 'mesh vertex transform 80035F60: last single RTPS'),
    (0x80036120, 5, 'mesh lighting 8003602C: single NCDS at the end of a normal group'),
    (0x80036EB0, 1, 'primitive renderer type 11 (80036E44): NCLIP'),
    (0x80037D88, 1, 'primitive renderer type 27 (80037D1C): NCLIP'),
]
# Comet's stage, BUST2.BIN entry 233 item 0 (overlay base 801DB1B8 after its 12-byte header): the floor grid
COMET_STAGE = [
    (0x801E33E4, 5, 'floor grid colours 801E33A8: NCDS per three cells'),
    (0x801E3464, 4, 'floor grid row 801E3410: first RTPT'),
    (0x801E34C0, 3, 'floor grid row 801E3410: RTPT loop'),
]
# Shorty's stage, entry 242 item 0: the same grid routines (801E2778..801E2938); not run in the traced frame
SHORTY_STAGE = [
    (0x801E280C, 5, 'grid colours: NCDS per three cells'),
    (0x801E288C, 4, 'grid row: first RTPT'),
    (0x801E28E8, 3, 'grid row: RTPT loop'),
]
STAGE_BASE = COMET_BASE = 0x801DB1B8             # every stage overlay loads here
OVERLAYS = {'Comet': (233, COMET_STAGE), 'Shorty': (242, SHORTY_STAGE)}      # Studio component Stages/<name>, entry


def li_at(n):
    return 0x24010000 | n


def edits(sites):
    """[(address, retail bytes, new bytes, why)]"""
    return [(a, struct.pack('<I', li_at(n)), struct.pack('<I', li_at(0)), why) for a, n, why in sites]


def check(image, base, sites):
    """The three-instruction shape at every site of `image` (bytes whose first byte is address `base`)."""
    for a, n, why in sites:
        words = struct.unpack_from('<3I', image, a - base)
        if words != (li_at(n), BNEZ_SELF, DECREMENT):
            raise ValueError(f'{a:08X} ({why}): not a wait loop of {n}: {words[0]:08X} {words[1]:08X} {words[2]:08X}')


def all_loops(image, base):
    """Addresses of every `bnez at, itself / addiu at, at, -1` in an image: nothing is left out silently."""
    words = struct.unpack_from(f'<{len(image) // 4}I', image)
    return [base + 4 * (i - 1) for i in range(1, len(words) - 1) if words[i] == BNEZ_SELF and words[i + 1] == DECREMENT]


if __name__ == '__main__':
    exe = (EXTRACTED / 'SLUS_011.59').read_bytes()[0x800:]
    check(exe, 0x80010000, EXECUTABLE)
    for a, n, why in EXECUTABLE:
        print(f'{a:08X}  N = {n}  {why}')
    print('executable loops not listed:', [hex(a) for a in all_loops(exe, 0x80010000) if a not in {s[0] for s in EXECUTABLE}])
