"""Circle is back in every menu (user, 2026-11-19): NEW CE edit of the resident pad routine Pad_Read (80022940).

    python tools/menu_circle_back.py              # show the plan (no changes)
    python tools/menu_circle_back.py --offline    # write it into this checkout's patches/ghidra/edits.json
    python tools/menu_circle_back.py --apply      # patch and save the live Studio (Main Executable)

The user wants Circle to be an alternative to Triangle (back) in the menus, never a second confirm. Every menu reads
g_Pad (8005FD60: per side held, pressed, released, previous; decomp/main_executable/readable/pad_read.c), which
Pad_Read fills each frame from the controller buffers (Game_Main 8001E96C / 8001EB58; the VSync sampler 8001ED0C fills
the match's own copy at 80060700). Pad_Read now folds Circle (0x20) into Triangle (0x10) in the held buttons before it
derives the press and release edges, while the game state (g_GlobalState 8005E7B4) is a menu state:

  7   the title menu (GAME START, VS, PRACTICE, OPTIONS ...)
  13  every character / stage select (1P, VERSUS, practice, Debug Stage Select, ENDING VIEWER, Dance View, the
      CHARACTER POOL editor and SOUNDTRACK)
  21  Options with all its CE pages

Matches (15 the one-player flow, 19 VERSUS, 23 practice), endings, movies and loading keep Circle as it is: it is a
dance button there. The routine is rewritten in place in its own 47 words (no new space): the second load of the
status byte, the t0 pointer, the type compares and the loop counter were folded, which pays for the state test (a
bit mask shifted by the state) and four instructions per side. Same results as retail outside the menu states
(tools/test_menu_circle_back.py runs both on the same inputs).
"""
import hashlib
import json
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(Path(__file__).resolve().parent))
RECEIPT = ROOT / 'decomp/main_executable/menu_circle_back.json'
EXE = 'Main Executable'
PAD_READ, WORDS = 0x80022940, 47
MENU_STATES = (7, 13, 21)
CIRCLE, TRIANGLE = 0x20, 0x10


def menu_mask():
    """A word whose bit (state + 5) is set for each menu state: (mask >> state) & 0x20 is the Circle bit or 0."""
    m = 0
    for s in MENU_STATES:
        assert s + 5 < 32
        m |= 1 << (s + 5)
    return m


def source():
    m = menu_mask()
    return f'''
    move a2, a0
    lui a3, 0x8006
    lw t7, -0x184C(a3)          # g_GlobalState 8005E7B4
    lui t8, 0x{m >> 16:04X}
    ori t8, t8, 0x{m & 0xFFFF:04X}   # bit state+5 of each menu state
    addiu t2, a3, 0x6FC         # g_PadStatus 800606FC
    srlv t8, t8, t7
    andi t8, t8, 0x20           # the Circle bit in a menu state, else 0
    addiu a3, a3, -0x290        # the controller buffers 8005FD70, 0x22 bytes a side
    addiu t3, zero, 0xFF
    addiu t5, zero, 0x90        # controller types 4 (digital) and 7 (analog)
    addiu t1, a0, 16            # the end of the two 8-byte records
    loop:
    lbu v0, 1(a3)
    lbu a0, 0(a3)
    sll v1, v0, 8
    addu v1, v1, a0
    beq a0, t3, none            # status 0xFF: nothing connected
    sh v1, 0(t2)
    srl v0, v0, 4
    srlv v0, t5, v0
    andi v0, v0, 1
    bne v0, zero, known
    nop
    none:
    sb t3, 2(a3)                # no buttons
    sb t3, 3(a3)
    known:
    lbu v0, 3(a3)
    lbu v1, 2(a3)
    lhu a0, 6(a2)               # last frame's held buttons
    sll v1, v1, 8
    nor v1, v1, v0              # held (active high; bits above 15 are dropped by the stores)
    and t6, v1, t8              # a menu: Circle becomes Triangle
    xor v1, v1, t6
    srl t6, t6, 1
    or v1, v1, t6
    xor a1, v1, a0
    and v0, v1, a1              # pressed this frame
    and a0, a0, a1              # released this frame
    sh v1, 0(a2)
    sh v0, 2(a2)
    sh a0, 4(a2)
    sh v1, 6(a2)
    addiu a3, a3, 0x22
    addiu a2, a2, 8
    bne a2, t1, loop
    addiu t2, t2, 2
    jr ra
    nop
'''


def code():
    """The routine's words. ExtAssembler has no nor / srlv: those lines go in as nop and are encoded here."""
    from frida_extasm import ExtAssembler
    from build_debug_menu import REG
    a = ExtAssembler(PAD_READ)
    a.add(source())
    extra = {}
    for i, line in enumerate(a.lines):
        op, *args = line.replace(',', ' ').split()
        if op in ('nor', 'srlv'):
            rd, x, y = (REG[r] for r in args)
            # nor rd, rs, rt: funct 0x27; srlv rd, rt, rs: funct 6 (rt shifted by rs)
            extra[i] = (x << 21 | y << 16 | rd << 11 | 0x27) if op == 'nor' else (y << 21 | x << 16 | rd << 11 | 6)
            a.lines[i] = 'nop'
    out = bytearray(a.finish())
    for i, w in extra.items():
        struct.pack_into('<I', out, 4 * i, w)
    out = bytes(out)
    if len(out) != 4 * WORDS:
        raise ValueError(f'Pad_Read rewrite: {len(out) // 4} words for {WORDS}')
    return out


def retail():
    data = (ROOT / 'extracted/USA/SLUS_011.59').read_bytes()[0x800:]
    return data[PAD_READ - 0x80010000:PAD_READ - 0x80010000 + 4 * WORDS]


def plan(p):
    new, old = code(), retail()
    cur = p.get(EXE, PAD_READ, len(new))
    if cur not in (old, new):
        raise ValueError(f'{EXE} {PAD_READ:08X}: an independent edit of Pad_Read; reconcile it')
    p.put(EXE, PAD_READ, new, 'Circle is back in the menus: Pad_Read folds Circle into Triangle in states 7/13/21', True)
    src = Path(__file__).read_bytes().replace(b'\r\n', b'\n')
    return dict(schema=1, source='tools/menu_circle_back.py', source_sha256=hashlib.sha256(src).hexdigest(),
                address=f'{PAD_READ:08X}', old=old.hex(), new=new.hex(), menu_states=list(MENU_STATES))


if __name__ == '__main__':
    import hamm_studio as hs
    p = hs.Plan()
    receipt = plan(p)
    print('pending:', {k: len(v) for k, v in p.changes.items()} or 'none (already applied)')
    if '--offline' in sys.argv:
        import widescreen
        widescreen.write_offline(p)
    elif '--apply' in sys.argv and p.changes:
        from hamm_studio import request
        for name, changes in p.changes.items():
            path = next(c['project_path'] for c in p.m['components'] if c['name'] == name)
            print(request('patch_bytes', project='BAG2CE_Studio', path=path,
                          changes=json.dumps([{k: v for k, v in c.items() if k != 'reason'} for c in changes])))
            print(request('save_program', project='BAG2CE_Studio', path=path))
    if '--offline' in sys.argv or '--apply' in sys.argv:
        RECEIPT.write_text(json.dumps(receipt, indent=1) + '\n', encoding='utf-8', newline='\n')
        print('receipt:', RECEIPT.relative_to(ROOT))
