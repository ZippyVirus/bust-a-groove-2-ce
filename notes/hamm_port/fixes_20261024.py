"""Guarded Studio edits for the 2026-10-24 Hamm fixes (see notes/HAMM_PORT.md).

Main Executable
  route 20 = Hamm as a CPU opponent (Debug Stage Select stage 14, see
  select_flow.c): remap helpers, CPU mirror costume helper
  Frida CPU mirror fix: only a human Frida (costume 2/3) flips her costume
  select fixup keeps the native Cross/Circle choice: costume 4 + choice
  prop model (burger) loaded for Heat id 0 with costume >= 4
  costume 5 loads its own texture/code (134/136) and model (138) rows
  retail model rows 134/136/138 aliased to the identical 133/135/137
  XA track 27 duration for the Japanese song
Hamm - Stage
  stage animation writes per-node matrices (+0x24), not per-object (+0x28)
  Japanese chart for the Japanese song

Run from the repository root with BAG2CE_Studio open:
    python notes/hamm_port/fixes_20261024.py [--apply]
Each change is guarded by the current bytes; a second run finds nothing to do.
"""
import argparse, json, struct, sys
from pathlib import Path
sys.path.insert(0, 'notes/hamm_port'); sys.path.insert(0, 'tools')
from current_bytes import current
from frida_extasm import ExtAssembler
import hamm_assets as h

MAIN, STAGE = 'Main Executable', 'Hamm - Stage'
PATHS = {MAIN: '/CE Workspace/Main Executable', STAGE: '/CE Workspace/CE Additions/Hamm/Hamm - Stage'}
data = {name: current(name) for name in PATHS}
changes = {name: [] for name in PATHS}


def get(name, a, n):
    base, b = data[name]
    return bytes(b[a - base:a - base + n])


def put(name, a, new, code=True, expect=None):
    old = get(name, a, len(new))
    if expect is not None and old != new:
        assert old == expect, f'{name} {a:08X}: unexpected bytes {old.hex()}'
    if old != new:
        changes[name].append(dict(address=f'{a:08X}', old=old.hex(), new=new.hex(), disassemble=code))


def asm(a, source):
    x = ExtAssembler(a); x.add(source); return x.finish()


def word(v): return struct.pack('<I', v)
def jal(t): return word(0x0C000000 | (t >> 2) & 0x3FFFFFF)
def j(t): return word(0x08000000 | (t >> 2) & 0x3FFFFFF)


RETAIL = Path('extracted/USA/SLUS_011.59').read_bytes()[0x800:]
def retail(a, n): return RETAIL[a - 0x80010000:a - 0x80010000 + n]


# Unreferenced retail functions (no jal/j/pointer in the executable or any
# archive overlay; Ghidra xrefs empty), whole function bodies only.
CAVE_CPU, CAVE_PROP, CAVE_LOAD = 0x8004819C, 0x800240AC, 0x80047DDC

# 1. Route remap helpers: 19 (Frida) and 20 (Hamm) both mean Heat's id.
for a, reg, ce in ((0x800187B0, 'v1', 0x8002EF1C), (0x800187CC, 'a0', 0x8002EF38)):
    put(MAIN, a, asm(a, f'''
 addiu at, {reg}, -19
 sltiu at, at, 2
 beq at, zero, {ce}
 nop
 jr ra
 addu {reg}, zero, zero
 nop
'''))

# 2. CPU mirror rule: route 20 -> Hamm costume 4, or 5 when the human is Hamm costume 4.
cpu = asm(CAVE_CPU, '''
 sll t4, a2, 2
 addu t4, t4, t2
 lw t5, 0(t4)
 li t6, 20
 bne t5, t6, native
 xori t7, a2, 1
 addu v0, a2, v0
 sw zero, 0(t4)
 sll t8, t7, 2
 addu t8, t8, t2
 lw t8, 0(t8)
 lui t9, 0x8006
 addu t9, t9, t7
 lbu t7, -0x4a8(t9)
 li t6, 4
 bne t8, zero, store
 xori t7, t7, 4
 sltiu t7, t7, 1
 addu t6, t6, t7
store:
 jr ra
 sb t6, 0(v0)
native:
 j 0x800449ec
 nop
''')
put(MAIN, CAVE_CPU, cpu, expect=retail(CAVE_CPU, len(cpu)))
put(MAIN, 0x800187E8, j(CAVE_CPU), expect=j(0x800449EC))

# 3. Frida CPU mirror: 2 + (human costume == 2). Previously any costume >= 2
#    flipped, so a human Hamm (4) gave CPU Frida costume 5.
put(MAIN, 0x80044A2C, asm(0x80044A2C, '''
 lbu t7, -0x4a8(t9)
 nop
 xori t8, t7, 2
 sltiu t8, t8, 1
 addu t6, t6, t8
 nop
 sb t6, 0(v0)
'''))

# 4. Select fixup: object 19 -> Heat id 0, costume 4 + native choice (Cross 0 / Circle 1).
put(MAIN, 0x8003FA1C, asm(0x8003FA1C, '''
 lui t0, 0x8006
 lw t1, -0x470(t0)
 addiu t2, zero, 19
 lbu t3, -0x4a8(t0)
 bne t1, t2, p2
 andi t3, t3, 1
 sw zero, -0x470(t0)
 ori t3, t3, 4
 sb t3, -0x4a8(t0)
p2:
 lw t1, -0x46c(t0)
 lbu t3, -0x4a7(t0)
 bne t1, t2, done
 andi t3, t3, 1
 sw zero, -0x46c(t0)
 ori t3, t3, 4
 sb t3, -0x4a7(t0)
done:
 j 0x800a2124
 lw t1, -0x470(t0)
'''))

# 5. FUN_80030A4C prop-model selection: Heat id 0 with costume >= 4 is Hamm,
#    whose model package's third child is the burger (one prop object).
prop = asm(CAVE_PROP, '''
 lbu v1, 4(fp)
 lbu t0, 6(fp)
 bne v1, zero, back
 sltiu t0, t0, 4
 bne t0, zero, back
 nop
 j 0x80031178
 addiu s1, zero, 1
back:
 j 0x8003110c
 nop
''')
put(MAIN, CAVE_PROP, prop, expect=retail(CAVE_PROP, len(prop)))
put(MAIN, 0x80031104, j(CAVE_PROP), expect=bytes.fromhex('0400c393'))   # lbu v1, 4(fp)

# 6. Loader hooks by costume: 4 -> existing rows, 5 -> costume-5 rows.
#    Four 4-instruction entries share one tail.
E = h.ENTRIES
hooks = ((0x80033FB8, 0, E['tex1'], E['alt_tex1']), (0x800340E0, 1, E['tex2'], E['alt_tex2']),
         (0x800342B0, 0, E['model'], E['alt_model']), (0x800343F4, 1, E['model'], E['alt_model']))
tail = CAVE_LOAD + 16 * len(hooks)
source = ''.join(f'''
 li t5, {five}
 li t4, {side}
 j {tail}
 li t9, {four}
''' for site, side, four, five in hooks) + '''
 lui t6, 0x8009
 addu t6, t6, t4
 lbu t6, -0x5ce8(t6)
 li t7, 0x80
 andi t8, t6, 0xdf
 bne t8, t7, native
 nop
 beq t6, t7, native
 addu a0, t9, zero
 addu a0, t5, zero
native:
 j 0x8001f5e8
 nop
'''
loader = asm(CAVE_LOAD, source)
assert len(loader) <= 164, len(loader)
put(MAIN, CAVE_LOAD, loader, expect=retail(CAVE_LOAD, len(loader)))
for k, (site, side, four, five) in enumerate(hooks):
    put(MAIN, site, jal(CAVE_LOAD + 16 * k))

# 7. Retail model rows reused for costume 5 are P2 copies; point their users at the original.
for table, count in ((0x80056850, 72), (0x8003B8BC, 144)):
    rows = bytearray(get(MAIN, table, count * 2))
    for i in range(count):
        v = struct.unpack_from('<H', rows, i * 2)[0]
        if v in (134, 136, 138):
            struct.pack_into('<H', rows, i * 2, h.ALIASES[v])
    put(MAIN, table, bytes(rows), code=False)
base, b = data[MAIN]
for v in (134, 136, 138):
    users = [base + o for o in range(0, len(b) - 1, 2) if struct.unpack_from('<H', b, o)[0] == v
             and (0x8003B8BC <= base + o < 0x8003B8BC + 288 or 0x80056850 <= base + o < 0x800568E0)]
    print(f'row {v}: model-table references aliased: {[hex(u) for u in users]}')

# 8. XA track 27 length (seconds - 4) for the Japanese song.
src = (h.BAG1_JPN / 'XA/DANCEXA1.XA').read_bytes()
count = sum(src[i + 1] == 3 and bool(src[i + 2] & 4) for i in range(0, len(src), 2336))
assert count == 2185
put(MAIN, 0x80048CB0 + 27 * 2, struct.pack('<H', round(count / 18.75) - 4), code=False)

# 9. Stage animation: BAG1 stage+0x10 (per-node matrices) is BAG2 stage+0x24,
#    as native stage 233's call to its applier shows; +0x28 is per-object.
put(STAGE, 0x801E21EC, bytes.fromhex('2400458c'), expect=bytes.fromhex('2800458c'))   # lw a1, 0x24(v0)

# 10. Japanese chart (SLPS_012.32 chart table 8004D980 entry 3): first beat 520,
#     6266 frames, 192 beats; same sections as the USA chart.
jp = Path('extracted/BAG1_JPN/SLPS_012.32').read_bytes()
ptr = struct.unpack_from('<I', jp, 0x8004D980 - 0x80010000 + 0x800 + 3 * 4)[0]
a = ptr - 0x80010000 + 0x800
start, frames, beats = struct.unpack_from('<3H', jp, a); a += 6; sections = []
while (v := struct.unpack_from('<H', jp, a)[0]) != 0xFFFF:
    sections.append((v & 255, v >> 8)); a += 2
assert (start, frames, beats) == (520, 6266, 192), (start, frames, beats)
tail = beats - sum(n for n, t in sections)
if tail: sections.append((tail, 0))
from build_frida_song import _pack
chart = _pack(start, frames, beats, [(n, 3 if t == 0 else t) for n, t in sections], intro_beats=0)
chart += bytes(28 - len(chart))
put(STAGE, 0x801DB1B8, chart, code=False)

# The patch endpoint rejects touching ranges; merge adjacent changes.
for name, c in changes.items():
    c.sort(key=lambda x: int(x['address'], 16)); merged = []
    for x in c:
        if merged and int(merged[-1]['address'], 16) + len(merged[-1]['old']) // 2 == int(x['address'], 16)                 and merged[-1]['disassemble'] == x['disassemble']:
            merged[-1]['old'] += x['old']; merged[-1]['new'] += x['new']
        else:
            merged.append(dict(x))
    changes[name] = merged

parser = argparse.ArgumentParser(); parser.add_argument('--apply', action='store_true')
args = parser.parse_args()
Path('notes/hamm_port/fixes_20261024.json').write_text(json.dumps(changes, indent=2) + '\n')
for name, c in changes.items():
    print(name, len(c), 'change(s):', ', '.join(x['address'] for x in c))
if args.apply:
    from hamm_studio import request
    for name, c in changes.items():
        if c:
            print(request('patch_bytes', project='BAG2CE_Studio', path=PATHS[name], changes=json.dumps(c)))
            import time
            for attempt in range(20):
                try:
                    print(request('save_program', project='BAG2CE_Studio', path=PATHS[name])); break
                except RuntimeError as error:
                    if 'PROGRAM_BUSY' not in str(error) or attempt == 19: raise
                    time.sleep(1)
