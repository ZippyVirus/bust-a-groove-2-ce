"""Stage Select: choose the CPU in character select, then fight as Heat.

Runs after all experiment generators. The patch directory is deliberately
applied last so the state-14 dispatcher can wrap the existing ending viewer.
Original inputs and persistent saves are never modified.
"""
from pathlib import Path
import json
import struct

from build_debug_menu import Assembler, VIEWER_FLAG
from build_frida_cpu import FREE, FREE_END, prove_dead, helpers
import build_random_rivals as rivals
import build as disc_build

ROOT = Path(__file__).resolve().parents[1]
EXE_BASE = 0x80010000 - 0x800
STUB = 0x80018920
VIEWER_HANDLER = 0x8002ED4C
GAMEFLOW_INIT = 0x800972BC
DISPATCH = 0x8004F7B0


def generate():
    a = Assembler(STUB)
    a.add(f"""
entry:
 lui t0, 0x8003
 lbu t1, {VIEWER_FLAG - 0x80030000}(t0)
 addiu t2, zero, 2
 beq t1, t2, debug_fight
 nop
 # Normal campaigns and ending viewer keep their existing dispatcher.
 j {VIEWER_HANDLER}
 nop
debug_fight:
 sb zero, {VIEWER_FLAG - 0x80030000}(t0)
 lui t0, 0x8006
 lw t1, -0x470(t0)             # selected character in P1's word
 lbu t2, -0x4a8(t0)           # selected costume (Frida = Heat, costume 2)
 addiu t3, zero, 2
 bne t2, t3, chosen
 nop
 addiu t1, zero, 19           # Frida CPU route marker, remapped by her helpers
chosen:
 # Stage/node 0 in all routes receives the chosen opponent. Campaign reset
 # restores the route before any later normal campaign uses it.
 la t2, {rivals.TABLE}
 sb t1, 0(t2)
 sb t1, 17(t2)
 sb t1, 34(t2)
 sb t1, 51(t2)
 sw zero, -0x470(t0)          # human = Heat (id 0)
 sb zero, -0x4a8(t0)          # human = main costume
 sb zero, -0x448(t0)          # human side = P1
 sb zero, -0x384(t0)          # progression/node = 0
 j {GAMEFLOW_INIT}
 nop
""")
    return a, a.finish()


def main():
    exe = (ROOT / 'extracted/USA/SLUS_011.59').read_bytes()
    binary = (ROOT / 'extracted/USA/BUST2.BIN').read_bytes()
    # The entire containing retail function is unreferenced. Exclude its own
    # internal branches from the proof, just as the Frida CPU generator does.
    assert not prove_dead(exe, binary, FREE, FREE_END), 'Containing function is referenced'
    pristine = exe[rivals.TABLE - EXE_BASE:rivals.TABLE - EXE_BASE + 68]
    ce, _ = rivals.generate(pristine)
    cpu_code, _ = helpers(ce.labels)
    assert FREE + len(cpu_code) <= STUB, 'Overlaps Frida CPU helpers'
    a, code = generate()
    assert STUB + len(code) <= FREE_END, 'Stage-select stub exceeds proven dead space'
    # Frida's stage helper follows her CPU helper. Check every generated
    # experimental EXE patch too, rather than assuming its current end address.
    for patch in (ROOT / 'patches/experimental').rglob('*.patch'):
        meta, changes = disc_build.parse_patch(str(patch))
        if meta['file'] != 'SLUS_011.59':
            continue
        for _, raw_offset, address, _, new in changes:
            pc = address + EXE_BASE if raw_offset else address
            assert pc + len(new) <= STUB or pc >= STUB + len(code), f'Overlaps {patch}:{address:X}'
    old = exe[STUB - EXE_BASE:STUB - EXE_BASE + len(code)]
    lines = [f'{DISPATCH:08X}: {struct.pack("<I", VIEWER_HANDLER).hex(" ")} -> {struct.pack("<I", STUB).hex(" ")} ; wrap ending-viewer state-14 handler']
    for off in range(0, len(code), 32):
        lines.append(f'{STUB + off:08X}: {old[off:off+32].hex(" ")} -> {code[off:off+32].hex(" ")} ; debug opponent-select dispatcher')
    out = ROOT / 'patches/debug_stage_select'; out.mkdir(exist_ok=True)
    head = ['# name: DEBUG Stage Select opponent through character select', '# region: USA', '# file: SLUS_011.59',
            '# description: Mode 2 chooses the opponent through character select; P1 is always Heat.',
            '#  Frida is Heat/costume 2 at selection, converted to CPU route marker 19.',
            '#  Applied after ending_viewer_select.patch and all experiment patches.',
            '# tested: See notes/debug_any_fight/HANDOFF.md for actual tests and limitations.']
    (out / 'debug_stage_select.patch').write_text('\n'.join(head + lines) + '\n')
    research = ROOT / 'notes/debug_any_fight'; research.mkdir(exist_ok=True)
    (research / 'opponent_select_symbols.json').write_text(json.dumps(a.labels, indent=2) + '\n')
    print(f'Debug Stage Select: {len(code)} bytes; Frida helpers end {FREE + len(cpu_code):08X}, stub {STUB:08X}')


if __name__ == '__main__':
    main()
