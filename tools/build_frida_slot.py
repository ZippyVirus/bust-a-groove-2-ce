"""Experiment: Frida as her own selectable character (step 4 of notes/FRIDA_PORT_RESEARCH.md).

Design (notes/FRIDA_PORT_RESEARCH.md section 11): a new character = a DONOR character id plus a NEW COSTUME
number (2..7). The packed byte 0x8008A318/9 = costume << 5 | id has 3 costume bits. Frida = Heat's id 0 with
costume 2. Her code overlay is a clone of Heat's with Heat's function layout (build_frida_model.py), so every
exe table indexed by character id (handlers, command lists, CPU data, ...) stays valid; only the lookups that
pick BUST2.BIN entries by costume need a third row, and the code that packs the costume byte must stop
squashing it to 0/1.

This module generates guarded patches (patch_lines) used by the 'community' profile:
  packers   every site that builds the packed byte did `id + (costume == 1 ? 0x20 : 0)`; it becomes
            `id + (costume << 5)` (same length; costume 0/1 give the old result):
              exe 0x8001E25C/0x8001E278, ovl#3 0x800924BC, ovl#4 0x80096504, 0x80099C2C, 0x8009D8FC,
              ovl#6 0x80091C74 (P1 and P2 of each).
  tables    overlay+texture entry table 0x80056778 and model entry table 0x80056850 ([costume][side][18]
            u16, read as table + (byte >> 5) * 72 + id * 2) are copied to the never-called library function
            at 0x8004A790 (812 bytes; no reference from the exe or any overlay) with a third costume row, and
            their four readers (0x80033F7C/A4, 0x800340xx, 0x80034284/A4, 0x800343xx) are pointed there.
"""
from pathlib import Path
import struct

ROOT = Path(__file__).resolve().parents[1]
EXE = ROOT / 'extracted/USA/SLUS_011.59'
BIN = ROOT / 'extracted/USA/BUST2.BIN'
EXE_BASE = 0x80010000 - 0x800
OVL_BASE = 0x8008F6C0
OVL_BODY = {3: 0x6400C, 4: 0x6F00C, 6: 0x8600C}       # BUST2.BIN file offset of each top-level overlay body

FREE = 0x8004A790             # dead library function, 812 bytes
OVL_TABLE, MDL_TABLE = 0x80056778, 0x80056850
NEW_OVL, NEW_MDL = FREE, FREE + 216


def ins(word):
    return struct.pack('<I', word)


def SLL(rd, rt, sa): return ins(rt << 16 | rd << 11 | sa << 6)
def ADDU(rd, rs, rt): return ins(rs << 21 | rt << 16 | rd << 11 | 0x21)


R = {n: i for i, n in enumerate('zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 '
                                't8 t9 k0 k1 gp sp fp ra'.split())}

# (where, test address (bne), add address (addiu 0x20), costume reg, value reg)
PACKERS = [
    ('exe', 0x8001E264, 0x8001E26C, 'v0', 'a2'), ('exe', 0x8001E280, 0x8001E288, 'v1', 'a2'),
    (3, 0x800924E0, 0x800924E8, 'a0', 'a1'),                       # add is `addiu a1, s0, 0x20`
    (4, 0x8009650C, 0x80096514, 'v0', 'a1'), (4, 0x80096528, 0x80096530, 'v1', 'a1'),
    (4, 0x80099C34, 0x80099C3C, 'v0', 'a1'), (4, 0x80099C50, 0x80099C58, 'v1', 'a1'),
    (4, 0x8009D904, 0x8009D90C, 'a0', 'a1'), (4, 0x8009D934, 0x8009D93C, 'a0', 'a1'),
    (6, 0x80091C7C, 0x80091C84, 'a0', 'a1'), (6, 0x80091CB8, 0x80091CC0, 'a0', 'a1'),
]
# readers: (lui address, addiu address, register, original table)
READERS = [(0x80033F7C, 0x80033FA4, 'a1', OVL_TABLE), (0x80034284, 0x800342A4, 'a1', MDL_TABLE)]


def _word(data, off):
    return struct.unpack_from('<I', data, off)[0]


class Patch:
    def __init__(self):
        self.exe, self.bin = [], []
        self.e = EXE.read_bytes()
        self.b = BIN.read_bytes()

    def put(self, where, addr, new, note):
        if where == 'exe':
            off = addr - EXE_BASE; old = self.e[off:off + len(new)]
            self.exe.append(f'{addr:08X}: {old.hex(" ")} -> {new.hex(" ")}    ; {note}')
        else:
            off = OVL_BODY[where] + addr - OVL_BASE; old = self.b[off:off + len(new)]
            self.bin.append(f'@0x{off:X}: {old.hex(" ")} -> {new.hex(" ")}    ; ovl#{where} {addr:08X} {note}')
        return old


def table_rows(base, costume2):
    """[3 costumes][2 sides][18] u16: the original 2 rows + a costume-2 row (id -> entry dict, else costume 0)."""
    e = EXE.read_bytes()
    orig = [struct.unpack_from('<H', e, base - EXE_BASE + 2 * i)[0] for i in range(72)]
    row2 = orig[:36]
    for (side, cid), entry in costume2.items():
        row2[side * 18 + cid] = entry
    return b''.join(struct.pack('<H', v) for v in orig + row2)


def lui_addiu(reg, addr):
    hi = ((addr + 0x8000) >> 16) & 0xFFFF; lo = addr & 0xFFFF
    return ins(15 << 26 | R[reg] << 16 | hi), ins(9 << 26 | R[reg] << 21 | R[reg] << 16 | lo)


def patch_lines(ovl_entries, mdl_entries):
    """ovl_entries / mdl_entries: {(side, id): BUST2.BIN entry} for costume 2. Returns (exe lines, BIN lines)."""
    p = Patch()
    for where, test, add, creg, vreg in PACKERS:
        old_t = p.put(where, test, SLL(R[creg], R[creg], 5), f'costume << 5 (was bne {creg}, 1)')
        assert _word(old_t, 0) >> 26 == 5, f'{test:08X} is not a bne'
        src = vreg if where != 3 else 's0'
        old_a = p.put(where, add, ADDU(R[vreg], R[src], R[creg]), f'{vreg} = {src} + costume << 5 (was +0x20)')
        assert _word(old_a, 0) & 0xFFFF == 0x20 and _word(old_a, 0) >> 26 == 9, f'{add:08X} is not addiu 0x20'
    # relocated tables with a costume-2 row
    for addr, blob, name in ((NEW_OVL, table_rows(OVL_TABLE, ovl_entries), 'overlay+texture entries'),
                             (NEW_MDL, table_rows(MDL_TABLE, mdl_entries), 'model entries')):
        p.put('exe', addr, blob, f'{name} [3 costumes][2 sides][18] (costume 2 = new characters)')
    # point the readers at the copies (the P2 readers are found by pattern next to the P1 ones)
    e = p.e
    sites = []
    for table, new in ((OVL_TABLE, NEW_OVL), (MDL_TABLE, NEW_MDL)):
        lo = table & 0xFFFF
        for off in range(0x8003_3000 - EXE_BASE, 0x8003_4600 - EXE_BASE, 4):
            w = _word(e, off)
            if w >> 26 == 9 and w & 0xFFFF == lo and (w >> 21) & 31 == (w >> 16) & 31:
                reg = (w >> 16) & 31
                for back in range(off - 4, off - 64, -4):       # matching lui of the same register
                    v = _word(e, back)
                    if v >> 26 == 15 and (v >> 16) & 31 == reg and v & 0xFFFF == 0x8005:
                        sites.append((back + EXE_BASE, off + EXE_BASE, reg, table, new)); break
    assert len(sites) == 4, sites
    for lui_a, addiu_a, reg, table, new in sites:
        name = [k for k, v in R.items() if v == reg][0]
        hi, lo = lui_addiu(name, new)
        if p.e[lui_a - EXE_BASE:lui_a - EXE_BASE + 4] != hi:
            p.put('exe', lui_a, hi, f'lui {name}, hi({new:08X}) (was table {table:08X})')
        p.put('exe', addiu_a, lo, f'addiu {name}, lo({new:08X}) (was table {table:08X})')
    return p, sites


# ---------------------------------------------------------------- Frida-specific hooks (costume 2)
FRIDA = {'tex1': 34, 'tex2': 36, 'model': 37, 'vs1': 38, 'vs2': 39, 'select': 40, 'stage': 41, 'fever': 42}  # = build_frida_model.FRIDA_ENTRIES
ANIM_TABLE = 0x80056704       # [18][2] u16 extra-animation entries; 34, 36-41 are copies of 33 -> repoint to 33
HELPERS = NEW_MDL + 216       # rest of the dead function (0x8004A940..0x8004AABC)
HELPERS_END = 0x8004AABC
HUD_TABLE = 0x8009EB20        # overlay #4: HUD name label records [costume 2][18] x 6


HELPER_SRC = """
    vs_portrait1:                 # v0 = packed P1 byte, a0 = table 0x80056990 -> a0 = entry
        andi t0, v0, 0x1f
        sll t0, t0, 1
        addu t0, t0, a0
        lhu a0, 0(t0)
        srl t1, v0, 5
        addiu t2, zero, 2
        bne t1, t2, r1
        nop
        addiu a0, zero, {vs1}
    r1:
        jr ra
        nop
    vs_portrait2:                 # v0 = packed P2 byte, v1 = table -> a0 = entry (P2 half at +0x24)
        andi t0, v0, 0x1f
        sll t0, t0, 1
        addu t0, t0, v1
        lhu a0, 0x24(t0)
        srl t1, v0, 5
        addiu t2, zero, 2
        bne t1, t2, r2
        nop
        addiu a0, zero, {vs2}
    r2:
        jr ra
        nop
    vs_name1:                     # v0 = packed P1 byte, s0 = name table 0x800527F4 -> v1 = string
        andi t0, v0, 0x1f
        sll t0, t0, 2
        addu t0, t0, s0
        lw v1, 0(t0)
        srl t1, v0, 5
        addiu t2, zero, 2
        bne t1, t2, r3
        nop
        la v1, {name}
    r3:
        jr ra
        nop
    vs_name2:                     # v0 = packed P2 byte, s0 = name table -> t0 = string
        andi t1, v0, 0x1f
        sll t1, t1, 2
        addu t1, t1, s0
        lw t0, 0(t1)
        srl t2, v0, 5
        addiu t3, zero, 2
        bne t2, t3, r4
        nop
        la t0, {name}
    r4:
        jr ra
        nop
    hud_label:                    # t0 = costume, v1 = id * 6 -> v0 = costume * 108; costume 2: v1 + v0 = FRIDA record
        addiu v0, zero, 2         # only v0/v1 may change: the caller still needs t1 (label texture table) after this
        beq t0, v0, hud_frida
        sll v0, t0, 3
        subu v0, v0, t0
        sll v0, v0, 2
        subu v0, v0, t0
        jr ra
        sll v0, v0, 2
    hud_frida:
        la v1, {rec}
        la v0, {table}
        subu v1, v1, v0
        jr ra
        addiu v0, zero, 0
"""


def assemble_helpers(rec, name):
    from build_debug_menu import Assembler
    a = Assembler(HELPERS)
    a.add(HELPER_SRC.format(vs1=FRIDA['vs1'], vs2=FRIDA['vs2'], name=name, rec=rec, table=HUD_TABLE))
    return a.finish(), a.labels


# Fever Time. Exe 0x800313EC loads the dancer's extra clips (appended after its 101) with entry
# u16 0x80056704[id][mode - 1] (mode byte 0x8005FBB0: 1 = Fever Time, set by overlay #4 0x80098C58; 2 = an entry
# shared by every dancer). It ignores the costume, so Frida played Heat's Fever routine (entry 20) with his voice
# events firing her samples. For costume 2, entry 20 becomes her own (TOC row FRIDA['fever'], build_frida_model.py).
FEVER_HOOK = 0x8004AA70       # after the XA stub (build_frida_xa.py, 0x8004AA44..0x8004AA6C), same dead function
FEVER_SITE = 0x8003147C       # lhu a0, 0(v0); jal 0x8001F5E8 (load entry a0); nop.  a2 = dancer (*0x8008A31C)
FEVER_SRC = """
    fever_entry:
        lhu a0, 0(v0)
        lbu t0, 6(a2)             # costume
        addiu t1, zero, 2
        bne t0, t1, fever_load
        addiu t1, zero, 20        # Heat's Fever entry
        bne a0, t1, fever_load
        nop
        addiu a0, zero, {row}
    fever_load:
        j 0x8001F5E8
        nop
"""


def fever_patch(p):
    from build_debug_menu import Assembler
    a = Assembler(FEVER_HOOK)
    a.add(FEVER_SRC.format(row=FRIDA['fever']))
    code = a.finish()
    assert FEVER_HOOK + len(code) <= HELPERS_END, 'Fever hook does not fit'
    assert p.e[FEVER_SITE - EXE_BASE:FEVER_SITE - EXE_BASE + 12].hex() == '000044947a7d000c00000000', 'Fever site'
    p.put('exe', FEVER_HOOK, code, f"Frida Fever: costume 2 loads entry {FRIDA['fever']} instead of Heat's 20")
    J = lambda t: ins(3 << 26 | (t >> 2) & 0x3FFFFFF)
    p.put('exe', FEVER_SITE, J(FEVER_HOOK) + bytes(4), 'jal fever_entry; nop (returns to the old delay-slot nop)')


def hooks_patch(p):
    """Helpers + data in the dead function after the two tables, and the call sites that use them:
    VS-screen portrait (P1 0x8003339C, P2 0x8003340C) and name text (P1 0x80034604, P2 0x80034690) pick Frida's
    entry / "FRIDA" for costume 2; the HUD name label (overlay #4 0x80093E18) uses a FRIDA record {56, 168, 68, 7,
    slot 1} (the label is pasted into her second model TIM by build_frida_model.py)."""
    n = len(assemble_helpers(HELPERS, HELPERS)[0])
    rec, name = HELPERS + n, HELPERS + n + 8
    code, L = assemble_helpers(rec, name)
    assert len(code) == n and name + 8 <= HELPERS_END, 'helpers do not fit'
    blob = code + struct.pack('<4BH', 56, 168, 68, 7, 1) + bytes(2) + b'FRIDA' + bytes(3)
    p.put('exe', HELPERS, blob, 'Frida helpers: VS portrait/name, HUD label; FRIDA record + "FRIDA"')
    J = lambda t: ins(3 << 26 | (t >> 2) & 0x3FFFFFF)
    NOP = bytes(4)
    for where, addr, label, n_ins in (('exe', 0x8003339C, 'vs_portrait1', 4), ('exe', 0x8003340C, 'vs_portrait2', 4),
                                      ('exe', 0x80034604, 'vs_name1', 4), ('exe', 0x80034690, 'vs_name2', 4),
                                      (4, 0x80093E18, 'hud_label', 5)):
        for k in range(n_ins):
            p.put(where, addr + 4 * k, J(L[label]) if k == 0 else NOP, f'jal {label}' if k == 0 else 'nop')
    fever_patch(p)
    # extra-animation table: references to 34, 36-39 (byte-identical copies of 33) -> 33
    for i in range(36):
        at = ANIM_TABLE + 2 * i
        v = struct.unpack_from('<H', p.e, at - EXE_BASE)[0]
        if v in FRIDA.values():
            p.put('exe', at, struct.pack('<H', 33), f'anim entry {v} -> 33 (identical); TOC row {v} reused for Frida')


def write(out_dir):
    p, sites = patch_lines({(0, 0): FRIDA['tex1'], (1, 0): FRIDA['tex2']},
                           {(0, 0): FRIDA['model'], (1, 0): FRIDA['model']})
    hooks_patch(p)
    out_dir.mkdir(parents=True, exist_ok=True)
    head = lambda f, what: [f'# name: EXPERIMENT Frida slot ({what})', '# region: USA', f'# file: {f}',
                            '# description: Generated by tools/build_frida_slot.py (opt-in experiment, never published).',
                            '# tested: see notes/FRIDA_PORT_RESEARCH.md']
    (out_dir / 'frida_slot_exe.patch').write_text('\n'.join(head('SLUS_011.59', 'exe') + p.exe) + '\n')
    (out_dir / 'frida_slot_bin.patch').write_text('\n'.join(head('BUST2.BIN', 'overlays') + p.bin) + '\n')
    print(f'Frida slot: {len(p.exe)} exe / {len(p.bin)} BUST2.BIN patch lines -> {out_dir}')


if __name__ == '__main__':
    import sys
    sys.path.insert(0, str(ROOT / 'tools'))
    write(ROOT / 'patches/experimental/frida')
    raise SystemExit
    exe, b, sites = patch_lines({(0, 0): 93, (1, 0): 94}, {(0, 0): 129, (1, 0): 130})
    print('\n'.join(exe)); print('\n'.join(b)); print([hex(s[0]) for s in sites])
