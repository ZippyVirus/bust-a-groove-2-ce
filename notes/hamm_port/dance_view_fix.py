"""Dance View: Frida and Hamm dance on their own stages to their own songs.

Dance View (game type 4) has no P2 (packed 8008A319 = FF) and takes the stage
from the dancer's id, so Frida/Hamm (Heat's id 0) got Heat's stage: the added-
stage hooks (Hamm 800403E0, then Frida 80018818 -> 8002D978) recognise their
stage by P2's identity. A wrapper around the scene loader's stage-hook call
(800341C0) copies P1's identity to P2 for the stage load in game type 4 only
and restores FF afterwards.

Dance View requests XA track stage+16 (16 for host stage 0). The Hamm song
route (80038E80, then Frida's 8004AA44) only rerouted track 0. It now treats 0
and 16 alike: Hamm stage -> 27, Frida stage -> Frida's stub with 0 -> 29.

Space: the rest of the unreferenced function at 80038E80 (Hamm_XA_Route's cave,
hamm_studio.CAVES), to 80038F14.

    python notes/hamm_port/dance_view_fix.py [--apply]
"""
import argparse, json, struct, sys, time
from pathlib import Path
sys.path.insert(0, 'notes/hamm_port'); sys.path.insert(0, 'tools')
from current_bytes import current
from frida_extasm import ExtAssembler

ROUTE, END = 0x80038E80, 0x80038F14
HAMM_WRAP, FRIDA_WRAP = 0x801DB6B8, 0x801DB214     # draw wrappers installed in slot 80052F44
PATH = '/CE Workspace/Main Executable'
RETAIL = Path('extracted/USA/SLUS_011.59').read_bytes()[0x800:]

x = ExtAssembler(ROUTE)
x.add(f'''
 andi t5, a0, 0xffef
 bne t5, zero, native
 lui t6, 0x8005
 lw t6, 0x2f44(t6)
 la t7, {HAMM_WRAP}
 beq t6, t7, hamm
 addiu t7, t7, {FRIDA_WRAP - HAMM_WRAP}
 bne t6, t7, native
 nop
 j 0x8004aa44
 addu a0, zero, zero
hamm:
 addiu a0, zero, 27
native:
 j 0x8004aa44
 nop
wrap:
 addiu sp, sp, -24
 sw ra, 16(sp)
 lui t0, 0x8006
 lh t1, -0x195c(t0)
 addiu t2, zero, 4
 bne t1, t2, call
 lui t0, 0x8009
 lbu t3, -0x5ce8(t0)
 nop
 sb t3, -0x5ce7(t0)
call:
 jal 0x800403e0
 sw t1, 20(sp)
 lw t1, 20(sp)
 addiu t2, zero, 4
 bne t1, t2, out
 lui t0, 0x8009
 addiu t3, zero, 0xff
 sb t3, -0x5ce7(t0)
out:
 lw ra, 16(sp)
 nop
 jr ra
 addiu sp, sp, 24
''')
code = x.finish()
assert ROUTE + len(code) <= END, hex(ROUTE + len(code))
wrap = x.labels['wrap']

base, b = current('Main Executable')
changes = []
old = bytes(b[ROUTE - base:ROUTE - base + len(code)])
if old != code:
    # Current Hamm_XA_Route (40 bytes) followed by retail bytes of the dead function.
    assert old[40:] == RETAIL[ROUTE + 40 - 0x80010000:ROUTE + len(code) - 0x80010000], 'unexpected cave bytes'
    changes.append(dict(address=f'{ROUTE:08X}', old=old.hex(), new=code.hex(), disassemble=True))
site_old = bytes(b[0x800341C0 - base:0x800341C4 - base])
site_new = struct.pack('<I', 0x0C000000 | (wrap >> 2) & 0x3FFFFFF)
if site_old != site_new:
    assert site_old == struct.pack('<I', 0x0C000000 | (0x800403E0 >> 2) & 0x3FFFFFF), site_old.hex()
    changes.append(dict(address='800341C0', old=site_old.hex(), new=site_new.hex(), disassemble=True))
print([(c['address'], len(c['new']) // 2) for c in changes], 'wrap at', hex(wrap))
Path('notes/hamm_port/dance_view_fix.json').write_text(json.dumps(changes, indent=2) + '\n')
parser = argparse.ArgumentParser(); parser.add_argument('--apply', action='store_true')
if parser.parse_args().apply and changes:
    from hamm_studio import request
    print(request('patch_bytes', project='BAG2CE_Studio', path=PATH, changes=json.dumps(changes)))
    for attempt in range(20):
        try:
            print(request('save_program', project='BAG2CE_Studio', path=PATH)); break
        except RuntimeError as error:
            if 'PROGRAM_BUSY' not in str(error) or attempt == 19: raise
            time.sleep(1)
