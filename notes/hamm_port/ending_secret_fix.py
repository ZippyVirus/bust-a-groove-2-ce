"""Frida and Hamm get the hidden-character ending (credits only).

Both are Heat's id 0 with costume >= 2, so the ending (Stage Play 80092450,
docs/ENDINGS.md) would pick Heat's scripts, Heat's per-frame effects (fire and
smoke, exe table 8002ECA8) and Heat's subtitle bank. Hidden characters 12-17
share one credits-only script set (table entries identical), the no-op effect
801D52BC and the same host package (row 320) as Heat. This maps "id 0 with
costume >= 2" to id 12 at the three lookups:

  scripts      Stage Play 80092554  sll t0,s0,2 -> jal ENDING_T0 (packed P1 byte)
  effects      exe 8002EC78         lbu v0,4(v0) -> jal ENDING_ID (actor)
  bank         Stage Play 800926A4  stub uses ENDING_ID (actor)

and fixes Frida's ending model: mode 5 loads P1 from 80056910[costume][id],
which has two costume rows, so Frida (costume 2/3) read past the table. P1 model
hook 800342B0 now loads her model row 37 in mode 5 (Hamm's hook already loads
his rows 48/138). Winner is always P1 in the ending.

    python notes/hamm_port/ending_secret_fix.py [--apply]
"""
import argparse, json, struct, sys, time
from pathlib import Path
sys.path.insert(0, 'notes/hamm_port'); sys.path.insert(0, 'tools')
from current_bytes import current
from frida_extasm import ExtAssembler

MAIN, PLAY = 'Main Executable', 'Stage Play'
PATHS = {MAIN: '/CE Workspace/Main Executable', PLAY: '/CE Workspace/Stage Play'}
data = {n: current(n) for n in PATHS}
changes = {n: [] for n in PATHS}
RETAIL = Path('extracted/USA/SLUS_011.59').read_bytes()[0x800:]
HIDDEN = 12
FRIDA_MODEL = 37
LOAD_MODEL_P1 = 0x80047DDC + 16 * 2      # Hamm/native P1 model hook entry (fixes_20261024.py)


def get(n, a, k):
    base, b = data[n]; return bytes(b[a - base:a - base + k])


def put(n, a, new, expect):
    old = get(n, a, len(new))
    if old == new:
        return
    assert old == expect, f'{n} {a:08X}: {old.hex()}'
    changes[n].append(dict(address=f'{a:08X}', old=old.hex(), new=new.hex(), disassemble=True))


def asm(a, src):
    x = ExtAssembler(a); x.add(src); return x.finish()


def retail(a, k): return RETAIL[a - 0x80010000:a - 0x80010000 + k]
def jal(t): return struct.pack('<I', 0x0C000000 | (t >> 2) & 0x3FFFFFF)


# Unused tails of the unreferenced functions already holding Hamm helpers.
ENDING_ID = 0x800240AC + 40          # after the prop-selection helper (40 bytes)
ENDING_T0 = 0x8004819C + 96          # after the CPU mirror helper (96 bytes)
FRIDA_END = 0x80048520               # unreferenced 92-byte function

ending_id = asm(ENDING_ID, f'''
 lbu t9, 6(v0)
 lbu v0, 4(v0)
 sltiu t9, t9, 2
 bne t9, zero, done
 nop
 bne v0, zero, done
 nop
 li v0, {HIDDEN}
done:
 jr ra
 nop
''')
put(MAIN, ENDING_ID, ending_id, retail(ENDING_ID, len(ending_id)))

ending_t0 = asm(ENDING_T0, f'''
 lui t0, 0x8009
 lbu t9, -0x5ce8(t0)
 addu t0, s0, zero
 sltiu t9, t9, 0x40
 bne t9, zero, done
 nop
 bne t0, zero, done
 nop
 li t0, {HIDDEN}
done:
 jr ra
 sll t0, t0, 2
''')
assert len(ending_t0) <= 152 - 96
put(MAIN, ENDING_T0, ending_t0, retail(ENDING_T0, len(ending_t0)))

frida_end = asm(FRIDA_END, f'''
 lui t6, 0x8006
 lh t6, -0x195c(t6)
 li t7, 5
 bne t6, t7, other
 lui t6, 0x8009
 lbu t6, -0x5ce8(t6)
 li t7, 0x40
 andi t8, t6, 0xdf
 bne t8, t7, other
 nop
 li a0, {FRIDA_MODEL}
 j 0x8001f5e8
 nop
other:
 j {LOAD_MODEL_P1}
 nop
''')
assert len(frida_end) <= 92
put(MAIN, FRIDA_END, frida_end, retail(FRIDA_END, len(frida_end)))
put(MAIN, 0x800342B0, jal(FRIDA_END), jal(LOAD_MODEL_P1))

# Effects stub: actor id through ENDING_ID (the stub saved ra).
put(MAIN, 0x8002EC78, jal(ENDING_ID) + bytes(4), bytes.fromhex('04004290') + bytes(4))

# Host package rows are [costume][id] with two costume rows: 80056808 (texture
# and code, stride 36 bytes) and 800568E0 (model, stride 24). The winner's
# costume >= 2 read past both and loaded garbage (ending hung at the load).
# Use the costume's low bit, as hidden characters (costume 0/1) do.
put(MAIN, 0x80034080, asm(0x80034080, '''
 andi a0, a0, 0x20
 srl v0, a0, 3
 addu v0, v0, a0
 nop
'''), bytes.fromhex('42210400c0100400' '21104400' '80100200'))
put(MAIN, 0x80034398, asm(0x80034398, '''
 andi a0, a0, 0x20
 srl v0, a0, 2
 subu v0, a0, v0
 nop
'''), bytes.fromhex('422104004010040021104400c0100200'))

# Script table index.
put(PLAY, 0x80092554, jal(ENDING_T0), bytes.fromhex('80401000'))

# Bank stub (the old "no ending" set-up code after it is dead; uses one more word).
bank = asm(0x800926A4, f'''
 lw v0, 0xe30(s1)
 jal {ENDING_ID}
 nop
 addu a0, v0, zero
 jal 0x80091f50
 addu a1, zero, zero
 addiu v0, zero, 2
 j 0x80092948
 sw v0, -0x1848(s3)
''')
put(PLAY, 0x800926A4, bank, get(PLAY, 0x800926A4, 32) + bytes.fromhex('ac5b4224'))

parser = argparse.ArgumentParser(); parser.add_argument('--apply', action='store_true')
args = parser.parse_args()
for n, c in changes.items():
    c.sort(key=lambda x: int(x['address'], 16)); merged = []
    for x in c:
        if merged and int(merged[-1]['address'], 16) + len(merged[-1]['old']) // 2 == int(x['address'], 16):
            merged[-1]['old'] += x['old']; merged[-1]['new'] += x['new']
        else:
            merged.append(dict(x))
    changes[n] = merged
    print(n, [(x['address'], len(x['new']) // 2) for x in merged])
Path('notes/hamm_port/ending_secret_fix.json').write_text(json.dumps(changes, indent=2) + '\n')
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
