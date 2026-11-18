"""DEBUG > P1/P2 CPU LEVEL: compile the Options C and prepare guarded Studio edits.

RETIRED for the menu (2026-11-18): the DEBUG page, CPU LEVEL rows included, is tools/options_menus/debug_page.c
imported by debug_page.py; cpu_level.c was removed. GAME_FLOW and check_storage() below remain the source of
the CPU LEVEL Game Flow edits; make() now refuses to run.

Reproduces the 2026-10-28 import. Writes BAG2_build/generated/cpu_level/import_plan.json
(old/new bytes per program, from the last exported Studio edits). Nothing is changed
unless --apply is given; the live Studio guard rejects any plan whose old bytes differ.

Components and edits:
  CE Options Menus  800A7800..800A7ABF  cpu_level.c (wraps the update/dispatch chain)
                    800A0000 / 800A0010 entry jumps -> CE_CpuLevelUpdate / Dispatch
  CE Options Pages  8009E5F0 / 8009E5F4 DEBUG rows 2/3 labels; 8009E62B DEBUG last row 1 -> 3
  Game Flow         Match_ResetState per-side cpu_level, Match_UpdateFrame D5 human
                    flags, D6 flag save, D6b CPU-judgement test (mapped instruction edits)
  Main Executable   none; tools/native_tables.py STRINGS installs 0xFF 0xFF at 800527FC.

The override bytes are addressed from 0x80052840 (see debug_page.c overrides() for why; cpu_level.c, retired).
"""
import json, struct, subprocess, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from ce_c_functions import toolchain
from hamm_studio import Plan, request

ROOT = Path(__file__).resolve().parents[2]
WORK = ROOT / 'BAG2_build/generated/cpu_level'
MENUS, PAGES, FLOW = 'CE Options Menus', 'CE Options Pages', 'Game Flow'
BASE, LIMIT = 0x800A7800, 0x800A7AC0          # 800A7AC0.. is the remapping icon TIM
SLOT, SLOT_END = 0x800527FC, 0x80052840          # override bytes, addressing base
FLAGS = ['-march=r3000', '-mtune=r3000', '-mabi=32', '-msoft-float', '-mno-abicalls',
         '-fno-pic', '-G0', '-Os', '-std=c11', '-ffreestanding', '-fno-builtin', '-fno-common',
         '-fno-stack-protector', '-fno-unwind-tables', '-fno-asynchronous-unwind-tables',
         '-Wall', '-Werror']

# Game Flow mapped instruction edits. Each block replaces exactly the listed range;
# the readable C equivalent is documented in decomp/game_flow/readable/game_flow/.
GAME_FLOW = {
    # Match_ResetState per-side loop tail (a3 = side, a1 = &g_MatchSide[side],
    # at = g_CpuLevel). The three byte-clear loops for +09..+15 are unrolled to make
    # room; cpu_level (+30) = override[side] unless OFF.
    (0x800998E0, 0x80099948): '''
        sh    $zero, 0x26($a1)
        sb    $zero, 0x31($a1)
        sb    $zero, 0x09($a1)
        sb    $zero, 0x0A($a1)
        sb    $zero, 0x0B($a1)
        sb    $zero, 0x0C($a1)
        sb    $zero, 0x0D($a1)
        sb    $zero, 0x0E($a1)
        sb    $zero, 0x0F($a1)
        sb    $zero, 0x10($a1)
        sb    $zero, 0x11($a1)
        sb    $zero, 0x12($a1)
        sb    $zero, 0x13($a1)
        sb    $zero, 0x14($a1)
        sb    $zero, 0x15($a1)
        lui   $v0, 0x8005
        addiu $v0, $v0, 0x2840
        addu  $v0, $v0, $a3
        lbu   $v0, -0x44($v0)
        li    $v1, 0xFF
        bne   $v0, $v1, 1f
        sb    $v0, 0x30($a1)
        sb    $at, 0x30($a1)
    1:  nop
        nop
        nop
    ''',
    # Match_UpdateFrame D5: s2/s3 = side 0/1 human, t0 = s3 (judge-latch side).
    # Retail values, then for game types 0..2 a side with an override is not human.
    (0x8009AB40, 0x8009ABA4): '''
        lui   $a1, 0x8006
        lh    $v1, -0x195C($a1)
        lb    $a2, -0x448($a1)
        addiu $v0, $v1, -2
        sltiu $s2, $a2, 1
        bnez  $v0, 1f
        sltu  $s3, $zero, $a2
        li    $s2, 1
        li    $s3, 1
    1:  sltu  $v0, $zero, $v1
        and   $s2, $s2, $v0
        and   $s3, $s3, $v0
        sltiu $v0, $v1, 3
        beqz  $v0, 2f
        lui   $a0, 0x8005
        addiu $a0, $a0, 0x2840
        lbu   $v0, -0x44($a0)
        lbu   $v1, -0x43($a0)
        addiu $v0, $v0, 1
        srl   $v0, $v0, 8
        and   $s2, $s2, $v0
        addiu $v1, $v1, 1
        srl   $v1, $v1, 8
        and   $s3, $s3, $v1
    2:  move  $t0, $s3
    ''',
    # D6 bar judgement: keep both human flags in the unused frame bytes sp+94/95
    # for D6b (s2/s3 are reused afterwards); the two FinishBar calls are unchanged.
    (0x8009AD94, 0x8009ADC4): '''
        sb    $s2, 0x94($sp)
        beqz  $s2, 1f
        sb    $s3, 0x95($sp)
        lui   $v1, 0x8006
        lhu   $a1, -0x3E6($v1)
        jal   0x80011F00
        move  $a0, $zero
    1:  beqz  $s3, 2f
        lui   $a0, 0x8006
        lhu   $a1, -0x3B4($a0)
        jal   0x80011F00
        li    $a0, 1
    2:
    ''',
    # D6b: CPU judgement for side s5 when game type < 3 and that side is not
    # human this frame. Retail-equivalent when both overrides are OFF. t0 keeps
    # 0x80060000 on both paths as before.
    (0x8009AFB4, 0x8009AFE0): '''
        lui   $t0, 0x8006
        lh    $v0, -0x195C($t0)
        addu  $v1, $sp, $s5
        lbu   $v1, 0x94($v1)
        sltiu $v0, $v0, 3
        beqz  $v0, d6b_not_cpu
        nop
        bnez  $v1, d6b_not_cpu
        nop
        nop
        nop
    ''',
}


def run(*args, **kw):
    return subprocess.run([str(a) for a in args], check=True, **kw)


def assemble_game_flow(tc):
    WORK.mkdir(parents=True, exist_ok=True)
    out = {}
    objcopy = tc['gcc'].with_name('mipsel-none-elf-objcopy.exe')
    asm = tc['gcc'].with_name('mipsel-none-elf-as.exe')
    for (start, end), body in GAME_FLOW.items():
        stem = WORK / f'gameflow_{start:08X}'
        Path(f'{stem}.s').write_text('.set noreorder\n.set noat\n.text\n' + body + '\n')
        run(asm, '-march=r3000', '-mabi=32', '-mno-shared', '-call_nonpic', '-O0',
            f'{stem}.s', '-o', f'{stem}.o')
        Path(f'{stem}.ld').write_text('PROVIDE(d6b_not_cpu = 0x8009B2B0);\n'
                                      f'SECTIONS {{ .text 0x{start:X} : {{ *(.text) }} '
                                      '/DISCARD/ : { *(.reginfo .MIPS.abiflags .pdr .gnu.attributes) } }')
        run(tc['ld'], '-T', f'{stem}.ld', '-o', f'{stem}.linked', f'{stem}.o')
        run(objcopy, '-O', 'binary', '-j', '.text', f'{stem}.linked', f'{stem}.bin')
        code = Path(f'{stem}.bin').read_bytes()
        if len(code) != end - start:
            raise ValueError(f'Game Flow {start:08X}: {len(code)} bytes, slot {end - start}')
        out[start] = code
    return out


def compile_menu(tc, bindings):
    WORK.mkdir(parents=True, exist_ok=True)
    obj, elf, out = WORK / 'cpu_level.o', WORK / 'cpu_level.linked', WORK / 'cpu_level.bin'
    ld = WORK / 'cpu_level.ld'
    ld.write_text('OUTPUT_ARCH(mips)\n' + ''.join(f'PROVIDE({k} = 0x{v:X});\n' for k, v in bindings.items()) +
                  f'SECTIONS {{ .code 0x{BASE:X} : {{ *(.text*) *(.rodata*) *(.data*) *(.bss*) }} '
                  '/DISCARD/ : { *(.reginfo .MIPS.abiflags .pdr .comment .note* .gnu.attributes) } }')
    run(tc['gcc'], *FLAGS, '-c', ROOT / 'tools/options_menus/cpu_level.c', '-o', obj)
    run(tc['ld'], '--no-undefined', '-T', ld, '-o', elf, obj)
    run(tc['gcc'].with_name('mipsel-none-elf-objcopy.exe'), '-O', 'binary', '-j', '.code', elf, out)
    listing = subprocess.check_output([str(tc['objdump']), '-t', str(elf)], text=True)
    symbols = {f[-1]: int(f[0], 16) for line in listing.splitlines()
               if len(f := line.split()) >= 6 and len(f[0]) == 8}
    (WORK / 'cpu_level.dis.txt').write_text(subprocess.check_output([str(tc['objdump']), '-dr', str(elf)], text=True))
    code = out.read_bytes()
    if BASE + len(code) > LIMIT:
        raise ValueError(f'cpu_level.c needs {len(code)} bytes; reservation is {LIMIT - BASE}')
    return code, symbols


def check_storage():
    import native_tables as N
    if N.STRINGS.get(SLOT, b'')[:2] != b'\xff\xff':   # + STAGE SKIP's 00 since 2026-11-18 (debug_page.c)
        raise ValueError('native_tables.STRINGS must install 0xFF 0xFF (OFF) at 800527FC')
    vs = N.table_at(SLOT)
    if vs is None or vs.name != 'VsNames' or N.table_at(SLOT_END) is not None:
        raise ValueError('CPU level addressing assumes 800527FC in the vacated VsNames slot and '
                         '80052840 in no character table; reconcile with native_tables')


def make():
    # 2026-11-18: the DEBUG page (menu half) is tools/options_menus/debug_page.py / debug_page.c, which keeps
    # CPU LEVEL's entries at 800A7800 / 800A7970. This writer would put the retired cpu_level.c back over it.
    raise SystemExit('DEBUG > CPU LEVEL menu moved to tools/options_menus/debug_page.py; the Game Flow edits '
                     'above (GAME_FLOW) are unchanged and checked there.')
    check_storage()
    tc = toolchain(); p = Plan()

    def target(a):
        w = struct.unpack('<I', p.get(MENUS, a, 4))[0]
        return (w & 0x3FFFFFF) * 4 | 0x80000000
    previous = dict(PreviousUpdate=target(0x800A0000), PreviousDispatch=target(0x800A0010))
    receipt = WORK / 'symbols.json'
    if BASE <= previous['PreviousUpdate'] < LIMIT:          # repeat import: keep the chain
        previous = json.loads(receipt.read_text())['bindings_previous']
    bindings = dict(previous, Text=0x8001F970, Effect=0x8002D230)
    code, symbols = compile_menu(tc, bindings)
    region = p.get(MENUS, BASE, LIMIT - BASE)
    old = Path(WORK / 'allocation.bin').read_bytes() if (WORK / 'allocation.bin').exists() else bytes(LIMIT - BASE)
    if region != old:
        raise ValueError(f'CE Options Menus {BASE:08X}..{LIMIT-1:08X} has an independent edit; reconcile it')
    desired = code + bytes(LIMIT - BASE - len(code))
    p.put(MENUS, BASE, desired, 'DEBUG CPU LEVEL C (cpu_level.c)', True)
    p.jump(MENUS, 0x800A0000, symbols['CE_CpuLevelUpdate'], why='CPU LEVEL update wrapper')
    p.jump(MENUS, 0x800A0010, symbols['CE_CpuLevelDispatch'], why='CPU LEVEL drawing wrapper')
    p.word(PAGES, 0x8009E5AC + 3 * 20 + 8, symbols['CE_CpuLevelLabelP1'], 'DEBUG row 2 label')
    p.word(PAGES, 0x8009E5AC + 3 * 20 + 12, symbols['CE_CpuLevelLabelP2'], 'DEBUG row 3 label')
    p.put(PAGES, 0x8009E62B, b'\x03', 'DEBUG navigation last row 1 -> 3', False)
    for start, data in assemble_game_flow(tc).items():
        p.put(FLOW, start, data, 'CPU LEVEL override (see match_update_frame.c)', True)
    (WORK / 'allocation.next.bin').write_bytes(desired)
    (WORK / 'import_plan.json').write_text(json.dumps(p.changes, indent=2) + '\n')
    receipt.write_text(json.dumps(dict(menu=symbols, bindings_previous=previous), indent=2) + '\n')
    return p


if __name__ == '__main__':
    plan = make()
    print('Prepared', sum(map(len, plan.changes.values())), 'guarded edits:', WORK / 'import_plan.json')
    if '--apply' in sys.argv:
        for name, changes in plan.changes.items():
            path = next(c['project_path'] for c in plan.m['components'] if c['name'] == name)
            print(request('patch_bytes', project='BAG2CE_Studio', path=path,
                          changes=json.dumps([{k: v for k, v in c.items() if k != 'reason'} for c in changes])))
            print(request('save_program', project='BAG2CE_Studio', path=path))
        (WORK / 'allocation.bin').write_bytes((WORK / 'allocation.next.bin').read_bytes())
