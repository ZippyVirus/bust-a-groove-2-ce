"""Ported characters take the secret (hidden-character) ending: Studio plan (NEW CE, 2026-11-06).

User request (2026-11-06): "all ported characters need the secret character ending (which just skips straight to
the dance)". The ending (Stage Play 80092450, docs/ENDINGS.md) indexes five per-character tables by the winner's
id, each 18 entries (ids 0..17; 18 is the host): music/script pointers, per-frame effects, subtitle bank, the TV
studio host row 80056808[costume & 1][id] and the ending model row 80056910[costume][id]. Native-id ports
(Pinky 21, Gas-O 22, Heat (BAG1) 23, Strike (BAG1) 24) and roster slots (25/26) read past every table and hung
on black (Gas-O, character_capacity/DESIGN.md s7; Heat (BAG1) and Burger Dog, 2026-11-06 viewer runs).

Frida and Hamm (id 0, costume >= 2) already got the hidden ending (notes/hamm_port/ending_secret_fix.py):
scripts/effects/bank use id 12 (identical credits-only scripts for 12..17, no-op effect), host row = id 0's
(320, the same as 12..17), model through their own hooks. This extends those rules to ids >= 18:

  ENDING_T0  800481FC  scripts index: costume >= 2 (packed >= 0x40) or winner id >= 18 -> 12   (rewritten)
  ENDING_ID  800240D4  effects / subtitle bank: costume >= 2 or actor id >= 18 -> 12          (rewritten)
  HOST_IDX   800240FC  Scene_LoadStep 80034078 (game type 5, P2 = host): id >= 18 -> row index 12 (320)
  MODEL_GT   80024114  Scene_LoadStep 80034248: for id >= 18 the P1 model step sees "not game type 5" and loads
                       the character's own model row (the match path, native tables / roster window), as Frida
                       and Hamm already get through their hooks.

Only costume >= 2 (Frida 2/3, Hamm 4/5) needs the id-0 test the old helpers made: no other id uses costume >= 2.
HOST_IDX and MODEL_GT live in the rest of the unreferenced retail function 800240AC..8002414B (CE_PropClassHook
uses 800240AC..800240D3, ENDING_ID ..800240FB; 800240FC..80024123 held CE_SelectConfirmState, no longer called
since the 1P select runs compiled C, and 80024124..8002414B is the dead retail tail).

    python notes/ending_themes_20261106/ported_secret_ending.py   # writes ported_secret_ending_plan.json
"""
import json
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
from frida_extasm import ExtAssembler  # noqa: E402

OUT = Path(__file__).with_name('ported_secret_ending_plan.json')
FIRST_PORTED = 18
ENDING_T0, ENDING_ID, HOST_IDX, MODEL_GT = 0x800481FC, 0x800240D4, 0x800240FC, 0x80024114
HOST_SITE, MODEL_SITE = 0x80034078, 0x80034248
# Stage Play ending update: per-character handler table 80099900 (18 entries: ids 0..11 their handlers,
# 12..17 the no-op 801D52AC in the host overlay), indexed by the P1 actor's raw id at two sites. Runtime
# 2026-11-06: ids >= 18 jumped to garbage (AdEL at 000E08FF). Both sites now index by CE_EndingActorIndex.


def asm(base, src):
    x = ExtAssembler(base)
    x.add(src)
    return x.finish()


def word(v):
    return struct.pack('<I', v)


def jal(t):
    return word(0x0C000000 | (t >> 2) & 0x3FFFFFF)


CODE = {
    # s0 = winner id (ending init), packed P1 byte 8008A318 = id | costume << 5; returns t0 = index * 4.
    # The caller's delay slot sets t1 and it keeps v1: use t0/t9 only.
    ENDING_T0: f'''
 lui t0, 0x8009
 lbu t9, -0x5ce8(t0)
 addu t0, s0, zero
 sltiu t9, t9, 0x40
 beq t9, zero, secret
 sltiu t9, s0, {FIRST_PORTED}
 bne t9, zero, done
 nop
secret:
 addiu t0, zero, 0xc
done:
 jr ra
 sll t0, t0, 2
''',
    # v0 = actor (+4 id, +6 costume); returns v0 = ending index.
    ENDING_ID: f'''
 lbu t9, 6(v0)
 lbu v0, 4(v0)
 sltiu t9, t9, 2
 beq t9, zero, secret
 sltiu t9, v0, {FIRST_PORTED}
 bne t9, zero, done
 nop
secret:
 addiu v0, zero, 0xc
done:
 jr ra
 nop
''',
    # Entered from 80034078 with v1 = packed & 0x1F (the caller's delay slot); returns v1 = row index * 2.
    HOST_IDX: f'''
 sltiu t9, v1, {FIRST_PORTED}
 bne t9, zero, done
 sll v1, v1, 1
 addiu v1, zero, 24
done:
 jr ra
 nop
''',
    # Entered from 80034248 (replaces lui v0 / lh a0 = g_GameType 8005E6A4); a2 = packed P1 byte.
    # Returns a0 = game type, or 0 for ids >= 18 so the caller takes the ordinary model-row path.
    MODEL_GT: f'''
 lui a0, 0x8006
 lh a0, -0x195c(a0)
 andi t9, a2, 0x1f
 sltiu t9, t9, {FIRST_PORTED}
 subu t9, zero, t9
 jr ra
 and a0, a0, t9
''',
}
SIZES = {ENDING_T0: 11, ENDING_ID: 10, HOST_IDX: 6, MODEL_GT: 7}


def program_bytes(name):
    ws = json.loads((ROOT / 'BAG2_build/generated/ghidra/workspace.json').read_text())
    comp = next(c for c in ws['components'] if c['name'] == name)
    data = bytearray(Path(comp['baseline']).read_bytes())
    edits = json.loads((ROOT / 'patches/ghidra/edits.json').read_text())
    for ch in next((c for c in edits['components'] if c['name'] == name), {'changes': []})['changes']:
        n = bytes.fromhex(ch['new'])
        data[ch['offset']:ch['offset'] + len(n)] = n
    return int(comp['base'], 16), bytes(data)


def current_bytes():
    """Main Executable as Studio holds it: the candidate build is linked, so read the Studio program bytes via
    the exported baseline instead: BAG2_build/generated/ghidra/workspace.json baseline + edits.json changes."""
    ws = json.loads((ROOT / 'BAG2_build/generated/ghidra/workspace.json').read_text())
    comp = next(c for c in ws['components'] if c['name'] == 'Main Executable')
    data = bytearray(Path(comp['baseline']).read_bytes())
    base = int(comp['base'], 16)
    edits = json.loads((ROOT / 'patches/ghidra/edits.json').read_text())
    for ch in next(c for c in edits['components'] if c['name'] == 'Main Executable')['changes']:
        n = bytes.fromhex(ch['new'])
        data[ch['offset']:ch['offset'] + len(n)] = n
    return base, bytes(data)


def main():
    base, data = current_bytes()
    get = lambda a, n: data[a - base:a - base + n]
    plan = []
    def add(a, new, expect=None):
        old = get(a, len(new))
        if expect is not None and old not in (expect, new):
            raise SystemExit(f'{a:08X}: unexpected {old.hex()}, expected {expect.hex()}')
        if old != new:
            plan.append(dict(component='Main Executable', project_path='/CE Workspace/Main Executable',
                             address=f'{a:08X}', old=old.hex(), new=new.hex(), disassemble=True))
    for a, src in CODE.items():
        code = asm(a, src)
        if len(code) != 4 * SIZES[a]:
            raise SystemExit(f'{a:08X}: {len(code)} bytes, slot {4 * SIZES[a]}')
        add(a, code)
    # 80034078 andi v1,a0,0x1f / 8003407C sll v1,v1,1  ->  jal HOST_IDX / andi v1,a0,0x1f
    add(HOST_SITE, jal(HOST_IDX) + bytes.fromhex('1f008330'), expect=bytes.fromhex('1f00833040180300'))
    # 80034248 lui v0,0x8006 / 8003424C lh a0,-0x195c(v0)  ->  jal MODEL_GT / nop
    add(MODEL_SITE, jal(MODEL_GT) + bytes(4), expect=bytes.fromhex('0680023c' 'a4e64484'))
    # Stage Play ending update: the per-character handler table 80099900 (ids 0..11 their handlers, 12..17
    # the no-op 801D52AC in the host overlay, 18 entries) was indexed by the P1 actor's raw id at two sites;
    # ids >= 18 jumped to garbage (runtime 2026-11-06: AdEL at 000E08FF). Both now index through ENDING_ID
    # (actor in v0; keeps a0/a1/v1, clobbers t9). a0 is loaded right before 80092888: its first use is the
    # jal's delay slot (load delay). Frida/Hamm move from Heat's handler to the no-op one,
    # like their scripts and effects already did.
    sbase, sdata = program_bytes('Stage Play')
    def splay(a, src, expect):
        new = asm(a, src)
        old = sdata[a - sbase:a - sbase + len(new)]
        if old == new:
            return
        if old != asm(a, expect):
            raise SystemExit(f'Stage Play {a:08X}: unexpected {old.hex()}')
        plan.append(dict(component='Stage Play', project_path='/CE Workspace/Stage Play', address=f'{a:08X}',
                         old=old.hex(), new=new.hex(), disassemble=True))
    splay(0x80092888, f'''
 lui v1, 0x800a
 jal {ENDING_ID:#x}
 addu v0, a0, zero
 sll v0, v0, 2
 addu v0, v0, v1
 lw a1, -0x6700(v0)
''', '''
 lui v1, 0x800a
 lbu v0, 4(a0)
 addiu v1, v1, -0x6700
 sll v0, v0, 2
 addu v0, v0, v1
 lw a1, 0(v0)
''')
    splay(0x80092A54, f'''
 lhu a0, 6(v0)
 addu v0, v1, zero
 jal {ENDING_ID:#x}
 lui a1, 0x800a
 sll v0, v0, 2
 addu v0, v0, a1
 lw v1, -0x6700(v0)
''', '''
 lui a1, 0x800a
 lhu a0, 6(v0)
 lbu v0, 4(v1)
 addiu a1, a1, -0x6700
 sll v0, v0, 2
 addu v0, v0, a1
 lw v1, 0(v0)
''')
    # Only what Studio does not hold yet (a rerun after applying writes an empty plan).
    OUT.write_text(json.dumps(plan, indent=1) + '\n')
    print(len(plan), 'edits ->', OUT)


if __name__ == '__main__':
    main()
