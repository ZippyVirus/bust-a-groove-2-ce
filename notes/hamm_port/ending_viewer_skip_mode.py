"""DEBUG > ENDING VIEWER: skip the EASY/NORMAL/MIX command-mode prompt.

Character Select CharacterCursor_Input (80091C4C) sets the confirmed cursor's
state at 80091D68: Dance View (game type 4) -> 3 (decided), otherwise 2
(command-mode prompt). The Ending Viewer sets CE marker 8002ED48 = 1 before
opening character select (decomp/options/readable/ce_pages.c), so marker 1 now
also goes straight to 3. The command mode is irrelevant to the ending.

    python notes/hamm_port/ending_viewer_skip_mode.py [--apply]
"""
import argparse, json, struct, sys, time
from pathlib import Path
sys.path.insert(0, 'notes/hamm_port'); sys.path.insert(0, 'tools')
from current_bytes import current
from frida_extasm import ExtAssembler

HELPER = 0x800240AC + 80          # after the prop and ending-id helpers, same unreferenced function
SITE = 0x80091D68
RETAIL = Path('extracted/USA/SLUS_011.59').read_bytes()[0x800:]
PATHS = {'Main Executable': '/CE Workspace/Main Executable', 'Character Select': '/CE Workspace/Character Select'}

x = ExtAssembler(HELPER)
x.add('''
 addiu v0, zero, 3
 beq a1, a2, done
 lui t0, 0x8003
 lbu t0, -0x12b8(t0)
 addiu t1, zero, 1
 beq t0, t1, done
 nop
 addiu v0, zero, 2
done:
 jr ra
 nop
''')
helper = x.finish()
assert len(helper) <= 160 - 80
changes = {n: [] for n in PATHS}


def put(n, a, new, expect):
    base, b = current(n)
    old = bytes(b[a - base:a - base + len(new)])
    if old == new:
        return
    assert old == expect, f'{n} {a:08X}: {old.hex()}'
    changes[n].append(dict(address=f'{a:08X}', old=old.hex(), new=new.hex(), disassemble=True))


put('Main Executable', HELPER, helper, RETAIL[HELPER - 0x80010000:HELPER - 0x80010000 + len(helper)])
# bne a1,a2,+8 ; addiu v0,zero,2 ; addiu v0,zero,3  ->  jal helper ; nop ; nop  (then j / sb v0 as before)
site = struct.pack('<III', 0x0C000000 | (HELPER >> 2) & 0x3FFFFFF, 0, 0)
put('Character Select', SITE, site, bytes.fromhex('0200a614' '02000224' '03000224'))

parser = argparse.ArgumentParser(); parser.add_argument('--apply', action='store_true')
args = parser.parse_args()
print({n: [(c['address'], len(c['new']) // 2) for c in v] for n, v in changes.items()})
Path('notes/hamm_port/ending_viewer_skip_mode.json').write_text(json.dumps(changes, indent=2) + '\n')
if args.apply:
    from hamm_studio import request
    for n, c in changes.items():
        if not c:
            continue
        print(request('patch_bytes', project='BAG2CE_Studio', path=PATHS[n], changes=json.dumps(c)))
        for attempt in range(20):
            try:
                print(request('save_program', project='BAG2CE_Studio', path=PATHS[n])); break
            except RuntimeError as error:
                if 'PROGRAM_BUSY' not in str(error) or attempt == 19: raise
                time.sleep(1)
