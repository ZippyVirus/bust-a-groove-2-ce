"""Derive the CHARACTER POOL Options payload from tools/build_debug_menu.py.

Scratch helper: the generator stays the baseline; the result is applied to the
Studio program "CE Options Pages" (and the hook sites in "Title and Options")
as Ghidra edits. Prints the payload size, the packed size and the edits.
"""
import inspect, json, struct, sys
from pathlib import Path
ROOT = Path(r'C:\Bust a Groove 2 CE')
sys.path.insert(0, str(ROOT / 'tools'))
import build_debug_menu as D

src = inspect.getsource(D.generate)
EXE_FREE = 0x8002EE50          # CE stub's random-fill entry: becomes `j out; nop` (fill moved to select_pool.c)
EXE_OUT = 0x8002EF00           # stub epilogue
POOL_GATE = EXE_FREE + 8


def rep(old, new, count=1):
    global src
    assert src.count(old) == count, (old, src.count(old))
    src = src.replace(old, new)


# --- returning from the pool screen: reopen TWEAKS > RIVALS on CHARACTER POOL ---
rep(""" bne t0, zero, paged
 nop
 # Main list: X on TWEAKS (row 3) or DEBUG (row 4) opens a page.
""", """ bne t0, zero, paged
 nop
 # Back from the CHARACTER POOL screen (CE marker 4): reopen RIVALS on that row.
 lui t1, 0x8003
 lbu t2, {VIEWER_FLAG - 0x80030000}(t1)
 addiu t3, zero, 4
 bne t2, t3, mainlist
 addiu t2, zero, 3
 sb zero, {VIEWER_FLAG - 0x80030000}(t1)
 sb t2, 2(s0)
 addiu t0, zero, 5
 sb t0, 0(s0)
 addiu t0, zero, 2
 j block
 sb t0, 0x1ad5(s1)
mainlist:
 # Main list: X on TWEAKS (row 3) or DEBUG (row 4) opens a page.
""")
# --- pending launch: state+3 >= 2 is a CE marker to set after the native fade ---
rep(""" lbu t2, 3(s0)
 addiu t3, zero, 2
 beq t2, t3, launch_stage_wait
 nop
""", """ lbu t2, 3(s0)
 nop
 sltiu t3, t2, 2
 beq t3, zero, launch_stage_wait
 nop
""")
# --- RIVALS: CHARACTER POOL is not selectable while RANDOM CHARACTER SELECT is OFF ---
rep(""" lbu t4, 1(t2)
 lbu t1, 0x1ad5(s1)
""", """ lbu t4, 1(t2)
 jal {POOL_GATE}
 lbu t1, 0x1ad5(s1)
 subu t4, t4, v0
""")
rep(""" beq t0, t2, act_sound
 addiu t2, zero, 5
 beq t0, t2, act_sound
 nop
""", """ beq t0, t2, act_sound
 addiu t2, zero, 5
 beq t0, t2, act_rivals
 nop
""")
rep("""act_other:
 addiu t2, zero, 3
 bne t0, t2, launch
 nop
""", """act_other:
 addiu t2, zero, 3
 bne t0, t2, block
 nop
""")
rep("""act_sound:
""", """act_rivals:
 # RIVALS row 2 (CHARACTER POOL) opens the pool screen after the native fade.
 addiu t2, zero, 2
 bne t1, t2, act_sound
 andi t2, s3, 0x840
 beq t2, zero, block
 nop
 j launch_pending
 addiu t2, zero, 4
act_sound:
""")
# --- value column: rows without a setting bit show no value ---
rep(""" jal row_bit
 addu t1, s4, zero
 lw a0, 0(t5)
""", """ jal row_bit
 addu t1, s4, zero
 beq t2, zero, values_next
 lw a0, 0(t5)
""")
# --- labels: row 2 of RIVALS is drawn dim by us while the pool is unavailable ---
rep(""" la t2, labels
 lw t0, 0(s4)
 lw t1, 4(s4)
 sw t0, 0(t2)
 lw t0, 8(s4)
 sw t1, 4(t2)
 sw t0, 8(t2)
 jal 0x80092828
 nop
""", """ jal {POOL_GATE}
 la t2, labels
 addu s3, v0, zero
 lw t0, 0(s4)
 lw t1, 4(s4)
 sw t0, 0(t2)
 lw t0, 8(s4)
 beq s3, zero, labels_store
 sw t1, 4(t2)
 la t0, empty
labels_store:
 sw t0, 8(t2)
 jal 0x80092828
 nop
""")
rep(""" lw a0, 16(s4)
 addiu a2, zero, {LABEL_X}
 jal item
 addiu a1, zero, 4
""", """ lw a0, 16(s4)
 addiu a2, zero, {LABEL_X}
 jal item
 addiu a1, zero, 4
 beq s3, zero, pool_lit
 lw a0, 8(s4)
 addiu a1, zero, {LABEL_X}
 addiu a2, zero, {ROW_Y[2]}
 addiu a3, zero, 5
 jal text_gray
 addiu t7, zero, 0x60
pool_lit:
""")
# --- launches: Stage Select (marker 2) and CHARACTER POOL (marker 4) share the fade ---
rep("""launch:
 # STAGE SELECT: row 0 -> progression 7 (Robo-Z), row 1 -> 16 (Pander).
 lbu t0, 0x1ad5(s1)
 addiu s4, zero, 7
 beq t0, zero, launch_common
 nop
 j launch_common
 addiu s4, zero, 16
launch_stage:
 addiu t0, zero, 2
 sb t0, 3(s0)
""", """launch_stage:
 addiu t2, zero, 2
launch_pending:
 sb t2, 3(s0)
""")
rep(""" sb zero, 3(s0)
 # Stage Select chooses the CPU on the normal character-select screen.
 # State-14's debug hook consumes mode 2 and makes the human Heat.
 lui t0, 0x8003
 addiu t1, zero, 2
 sb t1, {VIEWER_FLAG - 0x80030000}(t0)
""", """ lbu t1, 3(s0)
 sb zero, 3(s0)
 # Marker 2: Stage Select chooses the CPU on character select (state-14 hook makes
 # the human Heat). Marker 4: the select screen edits the CHARACTER POOL.
 lui t0, 0x8003
 sb t1, {VIEWER_FLAG - 0x80030000}(t0)
""")
rep(""" la t0, state
 lbu t1, 3(t0)
 addiu t2, zero, 2
 bne t1, t2, option_transition_native
 nop
""", """ la t0, state
 lbu t1, 3(t0)
 nop
 sltiu t2, t1, 2
 bne t2, zero, option_transition_native
 nop
""")
rep("""text:
 addiu sp, sp, -48
""", """text:
 addiu t7, zero, 128
text_gray:
 addiu sp, sp, -48
""")
rep(""" addu a3, a1, zero
 addiu a0, zero, 128
 addiu a1, zero, 128
 jal 0x8001f970
 addiu a2, zero, 128
""", """ addu a3, a1, zero
 addu a0, t7, zero
 addu a1, t7, zero
 jal 0x8001f970
 addu a2, t7, zero
""")
# --- popup_hook moves to the exe; value labels shrink to [page & 1]; launches always use progression 0 ---
popup_src = src[src.index('popup_hook:\n'):src.index('sfx:\n')]
rep(popup_src, '')
rep(""" la t5, vlabels
 sll t3, t0, 3
 addu t5, t5, t3
""", """ la t5, vlabels
 andi t3, t0, 1
 sll t3, t3, 3
 addu t5, t5, t3
""")
rep("""    at('vlabels'); vlabels_offset = len(data); data.extend(bytes(8 * PAGES))""",
    """    at('vlabels'); vlabels_offset = len(data); data.extend(bytes(16))   # [page & 1]: SOUNDTRACK, RIVALS""")
rep("""    struct.pack_into('<2I', data, vlabels_offset + 8 * 2, string_at['US'], string_at['JP'])
    struct.pack_into('<2I', data, vlabels_offset + 8 * 5, string_at['OFF'], string_at['ON'])""",
    """    struct.pack_into('<2I', data, vlabels_offset, string_at['US'], string_at['JP'])
    struct.pack_into('<2I', data, vlabels_offset + 8, string_at['OFF'], string_at['ON'])""")
rep(""" sb s4, -900(s2)
 addiu t0, s2, -1160
 addu t0, t0, s4
 addiu t1, zero, 1
 sb t1, 0(t0)
""", """ sb zero, -900(s2)
 addiu t1, zero, 1
 sb t1, -1160(s2)
""")
rep(""" sb t1, {VIEWER_FLAG - 0x80030000}(t0)
 j launch_common
 addu s4, zero, zero
""", """ sb t1, {VIEWER_FLAG - 0x80030000}(t0)
 j launch_common
 nop
""")
rep(""" sb t1, {VIEWER_FLAG - 0x80030000}(t0)
 addu s4, zero, zero
launch_common:""", """ sb t1, {VIEWER_FLAG - 0x80030000}(t0)
launch_common:""")
# --- tables and strings ---
rep("""        ['ROBO-Z', 'PANDER', '', '', ''],
        ['RIVALS', 'RANDOM RIVALS', 'ADD SECRETS', '', ''],""",
    """        ['', '', '', '', ''],
        ['RIVALS', 'RANDOM SELECT', 'CHARACTER POOL', '', ''],""")
rep("""    bits[20 + 1], bits[20 + 2] = RANDOM_RIVALS_BIT, SECRET_RIVALS_BIT""",
    """    bits[20 + 1] = RANDOM_RIVALS_BIT""")
rep("""    for s in ['TWEAKS', 'DEBUG', 'SOUNDTRACK', 'STAGE SELECT', 'ENDING VIEWER', 'ROBO-Z', 'PANDER',
              'RIVALS', 'RANDOM RIVALS', 'ADD SECRETS', 'OFF', 'ON',""",
    """    for s in ['TWEAKS', 'DEBUG', 'SOUNDTRACK', 'STAGE SELECT', 'ENDING VIEWER',
              'RIVALS', 'RANDOM SELECT', 'CHARACTER POOL', 'OFF', 'ON',""")
rep("""    result = a.finish() + data""", """    a.labels['empty'] = string_at['']
    result = a.finish() + data""")
src = src.replace('def generate():', 'def generate_pool():')
ns = dict(vars(D)); ns['POOL_GATE'] = POOL_GATE
exec(src, ns)

old_a, old_payload = D.generate()
new_a, payload = ns['generate_pool']()
size = len(old_payload)
packed_old, packed = D.pack(old_payload), D.pack(payload)
print(f'unpacked {len(payload)} (fixed {size}); packed {len(packed)} (old {len(packed_old)}, capacity 1561)')
assert len(payload) <= size, 'payload grew'
assert len(packed) <= 1561, 'stream exceeds capacity'
payload = payload.ljust(size, b'\0')
assert D.pack(payload) and len(D.pack(payload)) <= 1561
out = Path(__file__).with_name('pool_options')
out.mkdir(exist_ok=True)
(out / 'payload.bin').write_bytes(payload)
labels = {k: v for k, v in new_a.labels.items()}
(out / 'labels.json').write_text(json.dumps({k: f'{v:08X}' for k, v in labels.items()}, indent=1))
# Resident helpers in the stub's freed random-fill code (Main Executable edit).
ex = D.Assembler(EXE_FREE)
ex.add(f"""
 j {EXE_OUT}
 nop
pool_gate:
 # Options payload helper (s0 = payload state). v0 = 1 on RIVALS while RANDOM CHARACTER
 # SELECT is OFF: CHARACTER POOL is then drawn dim and cannot be selected.
 lbu v0, 0(s0)
 addiu v1, zero, 5
 bne v0, v1, pool_gate_open
 lui v1, 0x8005
 lbu v0, {D.SOUNDTRACK_BYTE - 0x80050000}(v1)
 nop
 andi v0, v0, {D.RANDOM_RIVALS_BIT}
 jr ra
 sltiu v0, v0, 1
pool_gate_open:
 jr ra
 addu v0, zero, zero
""" + eval('f"""' + popup_src + '"""', vars(D)).replace('la t0, state', f'la t0, {labels["state"]}').replace('la t0, rowy', f'la t0, {labels["rowy"]}'))
exe_code = ex.finish()
exe_labels = ex.labels
assert EXE_FREE + len(exe_code) <= EXE_OUT, f'exe helpers {len(exe_code)} > {EXE_OUT - EXE_FREE}'
assert exe_labels['pool_gate'] == POOL_GATE
print(f'exe helpers {len(exe_code)} / {EXE_OUT - EXE_FREE} bytes')
(out / 'exe_helpers.bin').write_bytes(exe_code)
from capstone import Cs, CS_ARCH_MIPS, CS_MODE_MIPS32, CS_MODE_LITTLE_ENDIAN
md = Cs(CS_ARCH_MIPS, CS_MODE_MIPS32 | CS_MODE_LITTLE_ENDIAN)
(out / 'exe_helpers.asm').write_text(''.join(f'{i.address:08X}: {i.mnemonic} {i.op_str}\n' for i in md.disasm(exe_code, EXE_FREE)))
# Title and Options hook sites that name payload addresses.
sites = {}
sites['80092864'] = struct.pack('<I', 0x0C000000 | ((exe_labels['popup_hook'] >> 2) & 0x3FFFFFF))
sites['80093364'] = struct.pack('<I', 0x0C000000 | ((labels['option_transition_hook'] >> 2) & 0x3FFFFFF))
for row, pc in enumerate([0x80093420, 0x80093470, 0x800934BC]):
    t = labels['labels'] + 4 * row
    sites[f'{pc:08X}'] = struct.pack('<II', 0x3C020000 | ((t + 0x8000) >> 16) & 0xffff, 0x8C420000 | (t & 0xffff))
old_sites = {}
old_sites['80092864'] = struct.pack('<I', 0x0C000000 | ((old_a.labels['popup_hook'] >> 2) & 0x3FFFFFF))
old_sites['80093364'] = struct.pack('<I', 0x0C000000 | ((old_a.labels['option_transition_hook'] >> 2) & 0x3FFFFFF))
for row, pc in enumerate([0x80093420, 0x80093470, 0x800934BC]):
    t = old_a.labels['labels'] + 4 * row
    old_sites[f'{pc:08X}'] = struct.pack('<II', 0x3C020000 | ((t + 0x8000) >> 16) & 0xffff, 0x8C420000 | (t & 0xffff))
(out / 'sites.json').write_text(json.dumps({k: dict(old=old_sites[k].hex(), new=v.hex()) for k, v in sites.items()}, indent=1))
for k in ('option_transition_hook', 'labels'):
    print(k, hex(old_a.labels[k]), '->', hex(labels[k]))
print('popup_hook', hex(old_a.labels['popup_hook']), '->', hex(exe_labels['popup_hook']))
from capstone import Cs, CS_ARCH_MIPS, CS_MODE_MIPS32, CS_MODE_LITTLE_ENDIAN
md = Cs(CS_ARCH_MIPS, CS_MODE_MIPS32 | CS_MODE_LITTLE_ENDIAN)
inv = {}
for k, v in labels.items(): inv.setdefault(v, []).append(k)
(out / 'payload.asm').write_text('\n'.join((f'{"/".join(inv[i.address])}:\n' if i.address in inv else '') +
    f'{i.address:08X}: {i.mnemonic} {i.op_str}'.rstrip() for i in md.disasm(payload[:4 * len(new_a.lines)], D.CODE)) + '\n')
