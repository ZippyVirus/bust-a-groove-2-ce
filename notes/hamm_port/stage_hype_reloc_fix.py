"""Relocate Hamm's hype-level-2 stage routines, which the original port left as BAG1 code.

BAG1 FUN_801E2164 calls them through a two-entry table it builds on the stack
(801E30B0 -> table 801E30B0.. by stage state 801E47C0: 801E3120, 801E326C,
801E3524, 801E3824). hamm_stage.build() relocated data references only for code
reachable from DRAW and INIT, so these kept BAG1 addresses: the frame step
800774E8 (BAG2 8006EE8C), the primitive pointer 80056D48 (BAG2 80052E10), the
ordering table 800774E4 (BAG2 8006EE88) and others. At hype 2 (leading score
>= 15000) they wrote primitives through a BAG1 address and crashed the game
(cold-boot run notes/hamm_port/fix_20261024/final*.json, beat 152).

This runs the same relocation with those routines as extra entries, against
the original BAG1 body, and patches only instructions whose relocated value
differs from the DRAW/INIT-only relocation and whose current Studio bytes are
still the original BAG1 bytes. BAG1's interleaved sin/cos table 8005C8A0 maps
to BAG2's identical resident copy 80059820 (the private copy's space is reused
by the stage animation streams; see notes/HAMM_PORT.md).

    python notes/hamm_port/stage_hype_reloc_fix.py [--apply]
"""
import argparse, json, struct, sys
from pathlib import Path
sys.path.insert(0, 'notes/hamm_port'); sys.path.insert(0, 'tools')
from current_bytes import current
import frida_stage_ovl as ov
import hamm_assets as h
from hamm_stage import BASE, OLD, DRAW, INIT, END_CODE, TEX

EXTRA = [0x801E30B0, 0x801E3118, 0x801E3120, 0x801E326C, 0x801E3524, 0x801E3824]
PATH = '/CE Workspace/CE Additions/Hamm/Hamm - Stage'

dbi = h.source('STAGEE/ST_HAM.DFS')[0]
size, bss = struct.unpack_from('<II', dbi, 4)
original = bytearray(dbi[12:12 + size]) + bytes(bss + (-size - bss) % 4)
variables = {0x80068714: BASE + 0x700,
             **{0x800582A4 + i: TEX + i for i in range(10 * 48)},
             **{0x8005C8A0 + i: 0x80059820 + i for i in range(0x4000)}}


def relocated(entries):
    body = bytearray(original); report = {}
    ov.relocate(body, OLD, OLD + 4, END_CODE, entries, variables, report, 'stage')
    return body, report


narrow, _ = relocated([DRAW, INIT])
wide, report = relocated([DRAW, INIT] + EXTRA)
base, cur = current('Hamm - Stage')
changes, skipped = [], []
for off in range(0, END_CODE - OLD, 4):
    if wide[off:off + 4] == narrow[off:off + 4]:
        continue
    a = OLD + off
    now = bytes(cur[a - base:a - base + 4])
    if now == bytes(wide[off:off + 4]):
        continue
    if now != bytes(original[off:off + 4]):
        skipped.append((f'{a:08X}', now.hex(), wide[off:off + 4].hex()))
        continue
    changes.append(dict(address=f'{a:08X}', old=now.hex(), new=wide[off:off + 4].hex(), disassemble=True))
print(len(changes), 'instruction(s) to relocate;', len(skipped), 'skipped (already edited):', skipped)
assert not skipped, 'review these sites by hand'
Path('notes/hamm_port/stage_hype_reloc_fix.json').write_text(json.dumps(changes, indent=2) + '\n')
parser = argparse.ArgumentParser(); parser.add_argument('--apply', action='store_true')
if parser.parse_args().apply and changes:
    from hamm_studio import request
    print(request('patch_bytes', project='BAG2CE_Studio', path=PATH, changes=json.dumps(changes)))
    import time
    for attempt in range(20):
        try:
            print(request('save_program', project='BAG2CE_Studio', path=PATH)); break
        except RuntimeError as error:
            if 'PROGRAM_BUSY' not in str(error) or attempt == 19: raise
            time.sleep(1)
