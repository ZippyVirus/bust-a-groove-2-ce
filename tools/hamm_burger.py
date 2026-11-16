"""Install Hamm's BAG1 burger attack (decomp/hamm/hamm_burger.c) as guarded Studio edits.

The C is compiled once per overlay base with the PSn00bSDK MIPS GCC used by
tools/ce_c_functions.py and placed over Heat's projectile code at +0x18C, which
Hamm no longer reaches. Three one-instruction jumps in the same overlay enter
it: the attack wrapper (+0x38D4), the post-draw hook (+0x3B88) and init
(+0x3C80, through a stub that resets the burger state and resumes the init).

    python tools/hamm_burger.py            # compile, check, write the plan
    python tools/hamm_burger.py --apply    # also patch the open BAG2CE_Studio programs

Every change carries the current bytes as its guard, so a re-run against
already-installed code changes nothing. Programs: all Hamm overlays listed in
PROGRAMS (costume 4 and 5, both sides).
"""
import argparse, json, struct, subprocess, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import ce_ghidra as g
from ce_c_functions import toolchain
from frida_extasm import ExtAssembler

ROOT = Path(__file__).resolve().parents[1]
SOURCE = ROOT/'decomp/hamm/hamm_burger.c'
WORK = ROOT/'BAG2_build/generated/hamm/burger'
REGION, REGION_SIZE = 0x18C, 2104          # Heat's attack/projectile code (frida_fx uses the same span)
SPARE, SPARE_SIZE = 0x307C, 0x38D4 - 0x307C  # rest of Heat's old hand handler (build_frida_model.CMD_POOL)
ATTACK, FRAME, INIT = 0x38D4, 0x3B88, 0x3C80
PROGRAMS = {'Hamm - P1': 0x801CC510, 'Hamm - P2': 0x801D3B64,
            'Hamm - Alt - P1': 0x801CC510, 'Hamm - Alt - P2': 0x801D3B64}
FLAGS = ['-march=r3000', '-mtune=r3000', '-mabi=32', '-msoft-float', '-mno-abicalls', '-fno-pic', '-G0',
         '-Os', '-std=c11', '-ffreestanding', '-fno-builtin', '-fno-common', '-fno-zero-initialized-in-bss',
         '-fno-stack-protector', '-fno-unwind-tables', '-fno-asynchronous-unwind-tables', '-Wall', '-Werror']


GLOBALS = dict(g_frame_step=0x8006EE8C, g_paused=0x8005E7C4, g_sin=0x8004F800, g_actor=0x80060E30,
               g_prop=0x80060E20, g_match_side=0x8005FC18, g_judge_tick=0x8005FBC8, g_screen_mat=0x8005E4D0, g_light=0x80060CB8,
               g_sfx_side=0x80080676, g_stage=0x8008A2C8, g_stage11_side=0x801EA08C)   # last two: port_rider.h
A_SECTIONS = ('hamm_frame', 'hit_update', 'burger_draw', 'burger_rise', 'burger_wobble', 'burger_fall',
              'burger_hold', 'hamm_reset')


def compile_at(base):
    """Link the C into two blocks: A at +REGION, B at +SPARE. Returns (a, b, symbols)."""
    tools = toolchain()
    WORK.mkdir(parents=True, exist_ok=True)
    tool = lambda name: str(tools['gcc']).replace('gcc.exe', name + '.exe')
    obj, elf = WORK/'hamm_burger.o', WORK/f'hamm_burger_{base:08X}.linked'
    subprocess.run([str(tools['gcc']), *FLAGS, '-ffunction-sections', '-fdata-sections',
                    '-c', str(SOURCE), '-o', str(obj)], check=True)
    a_text = ' '.join(f'*(.text.{n}) *(.rodata.{n})' for n in A_SECTIONS)
    script = WORK/'burger.ld'
    script.write_text(''.join(f'{k} = 0x{v:08X};\n' for k, v in GLOBALS.items()) + 'SECTIONS {\n'
                      f' .a 0x{base + REGION:08X} : {{ {a_text} }}\n'
                      f' .b 0x{base + SPARE:08X} : {{ *(.text*) *(.rodata*) *(.data*) }}\n'
                      ' .bss : { *(.bss*) *(.sbss*) *(COMMON) }\n'
                      ' /DISCARD/ : { *(.comment) *(.MIPS.*) *(.reginfo) *(.pdr) *(.gnu.*) *(.note*) }\n}\n')
    subprocess.run([tool('ld'), '-T', str(script), '-e', 'hamm_frame', str(obj), '-o', str(elf)], check=True)
    symbols = {}
    for line in subprocess.run([tool('nm'), str(elf)], check=True, capture_output=True, text=True).stdout.splitlines():
        value, kind, name = line.split()
        symbols[name] = int(value, 16) & 0xFFFFFFFF
    blocks = []
    for section in ('.a', '.b'):
        flat = WORK/f'hamm_burger_{base:08X}{section}.bin'
        subprocess.run([tool('objcopy'), '-O', 'binary', '-j', section, str(elf), str(flat)], check=True)
        blocks.append(flat.read_bytes())
    sizes = subprocess.run([tool('size'), '-A', str(elf)], check=True, capture_output=True, text=True).stdout
    bss = [l for l in sizes.splitlines() if l.startswith('.bss')]
    assert not bss or int(bss[0].split()[1]) == 0, 'burger state must live in .data inside the overlay'
    return blocks[0], blocks[1], symbols


def load_delay_hazards(blob, base):
    """R3000 load-delay check: a load's target must not be read by the next instruction."""
    import capstone
    from capstone import mips
    md = capstone.Cs(capstone.CS_ARCH_MIPS, capstone.CS_MODE_MIPS32 + capstone.CS_MODE_LITTLE_ENDIAN)
    md.detail = True
    loads = ('lw', 'lh', 'lhu', 'lb', 'lbu', 'lwl', 'lwr')
    reads_first = ('sw', 'sh', 'sb', 'swl', 'swr', 'jr', 'jalr', 'mult', 'multu', 'div', 'divu', 'mthi', 'mtlo')
    previous, bad = None, []
    for ins in md.disasm(blob, base):
        # Jump-table words in .rodata decode as loads from $zero; real code never uses that base.
        if (previous is not None and previous.mnemonic in loads
                and previous.operands[1].mem.base != mips.MIPS_REG_ZERO):
            target = previous.operands[0].reg
            reads = []
            for k, op in enumerate(ins.operands):
                if op.type == mips.MIPS_OP_REG and (k > 0 or ins.mnemonic in reads_first or ins.mnemonic.startswith('b')):
                    reads.append(op.reg)
                elif op.type == mips.MIPS_OP_MEM:
                    reads.append(op.mem.base)
            if target in reads and target != mips.MIPS_REG_ZERO:
                bad.append(hex(ins.address))
        previous = ins
    return bad


def build(base, original_init):
    """original_init: the two baseline instructions at +INIT, re-run by the stub."""
    a_code, b_code, sym = compile_at(base)
    stub_at = base + SPARE + len(b_code)
    stub_at += -stub_at % 4
    a = ExtAssembler(stub_at)
    a.add(f'''
 addiu sp, sp, -24
 sw ra, 16(sp)
 jal {sym['hamm_reset']}
 sw a0, 20(sp)
 lw a0, 20(sp)
 lw ra, 16(sp)
 addiu sp, sp, 24
 nop
 nop
 j {base + INIT + 8}
 nop
''')
    stub = bytearray(a.finish())
    stub[28:36] = original_init            # replace the two nops: resumed init instructions
    b_code = b_code + bytes(stub_at - (base + SPARE) - len(b_code)) + bytes(stub)
    assert len(a_code) <= REGION_SIZE, f'block A {len(a_code)} > {REGION_SIZE}'
    assert len(b_code) <= SPARE_SIZE, f'block B {len(b_code)} > {SPARE_SIZE}'
    for blob, at in ((a_code, base + REGION), (b_code, base + SPARE)):
        hazards = load_delay_hazards(blob, at)
        assert not hazards, f'load-delay hazards at {hazards}'
    jump = lambda target: struct.pack('<II', 0x08000000 | (target >> 2) & 0x3FFFFFF, 0)
    return {base + REGION: a_code, base + SPARE: b_code, base + ATTACK: jump(sym['hamm_attack']),
            base + FRAME: jump(sym['hamm_frame']), base + FRAME + 8: bytes(INIT-FRAME-8),
            base + INIT: jump(stub_at)}, sym


def current(name):
    m = json.loads(g.MANIFEST.read_text()); edits = g.read_edits() or {'components': []}
    c = next((c for c in m['components'] if c['name'] == name), None)
    if c is None:
        return None
    b = bytearray(Path(c['baseline']).read_bytes())
    for q in next((x for x in edits['components'] if x['name'] == name), {}).get('changes', []):
        b[q['offset']:q['offset'] + len(bytes.fromhex(q['new']))] = bytes.fromhex(q['new'])
    return c, int(c['base'], 16), b


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--apply', action='store_true')
    parser.add_argument('--only', action='append', help='program name(s) to patch; default all')
    args = parser.parse_args()
    plan = {}
    for name, base in PROGRAMS.items():
        state = current(name)
        if state is None:
            print(f'{name}: not in the Studio manifest yet, skipped')
            continue
        component, cbase, data = state
        assert cbase == base, name
        original_init = Path(component['baseline']).read_bytes()[INIT:INIT + 8]
        writes, sym = build(base, original_init)
        changes = []
        # The original Heat bytes at the hooks must still be the generated baseline's (or ours).
        for address, new in writes.items():
            old = bytes(data[address - base:address - base + len(new)])
            if old != new:
                changes.append(dict(address=f'{address:08X}', old=old.hex(), new=new.hex(), disassemble=True))
        plan[name] = dict(project_path=component['project_path'], changes=changes,
                          symbols={k: f'{v:08X}' for k, v in sym.items() if k.startswith('hamm_')},
                          code_bytes=[len(writes[base + REGION]), len(writes[base + SPARE])])
        print(f"{name}: {len(changes)} change(s), blocks {len(writes[base + REGION])}/{REGION_SIZE} "
              f"and {len(writes[base + SPARE])}/{SPARE_SIZE} bytes")
    (WORK/'plan.json').write_text(json.dumps(plan, indent=2) + '\n')
    if args.apply:
        from hamm_studio import request
        import time
        for name, p in plan.items():
            if not p['changes'] or (args.only and name not in args.only):
                continue
            print(name, request('patch_bytes', project='BAG2CE_Studio', path=p['project_path'],
                                changes=json.dumps(p['changes'])))
            for attempt in range(20):           # disassembly can briefly hold a transaction
                try:
                    print(request('save_program', project='BAG2CE_Studio', path=p['project_path'])); break
                except RuntimeError as error:
                    if 'PROGRAM_BUSY' not in str(error) or attempt == 19: raise
                    time.sleep(1)


if __name__ == '__main__':
    main()
