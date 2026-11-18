"""DEBUG > P1/P2 CPU LEVEL: compile the Options C and prepare guarded Studio edits.

Reproduces the 2026-10-28 import. Writes BAG2_build/generated/cpu_level/import_plan.json
(old/new bytes per program, from the last exported Studio edits). Nothing is changed
unless --apply is given; the live Studio guard rejects any plan whose old bytes differ.

Components and edits:
  CE Options Menus  800A7800..800A7ABF  cpu_level.c (wraps the update/dispatch chain)
                    800A0000 / 800A0010 entry jumps -> CE_CpuLevelUpdate / Dispatch
  CE Options Pages  8009E5F0 / 8009E5F4 DEBUG rows 2/3 labels; 8009E62B DEBUG last row 1 -> 4;
                    8009E5F8 row 4 label COMBAT RULES (2026-11-18, combat rebalance; byte 800527FE)
  Game Flow         Match_ResetState per-side cpu_level, Match_UpdateFrame D5 human
                    flags (mapped instruction edits). D6 (flag save, CPU-judgement test,
                    cpu_level reads) is match_judge.c since 2026-11-17 (tools/timing_display.py)
  Main Executable   none; tools/native_tables.py STRINGS installs 0xFF 0xFF at 800527FC.

The override bytes are addressed from 0x80052840 (see cpu_level.c for why).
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
# 2026-11-18: the strings live in 800A7410..800A74FF, free between the last heading TIM (ends 800A7410) and
# the widescreen menu code (tools/widescreen.py MENU_BASE 800A7500).
LOW, LOW_LIMIT = 0x800A7410, 0x800A7500
# Fixed entries: the widescreen menu wrapper (tools/widescreen.py, 800A7500..) chains to them by address.
DISPATCH = 0x800A7970
SLOT, SLOT_END = 0x800527FC, 0x80052840          # override bytes, addressing base
FLAGS = ['-march=r3000', '-mtune=r3000', '-mabi=32', '-msoft-float', '-mno-abicalls',
         '-fno-pic', '-G0', '-Oz', '-std=c11', '-ffreestanding', '-fno-builtin', '-fno-common',
         '-fno-stack-protector', '-fno-unwind-tables', '-fno-asynchronous-unwind-tables',
         '-ffunction-sections', '-fdata-sections', '-Wall', '-Werror']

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
    # The two D6 blocks (8009AD94..8009ADC3 flag save, 8009AFB4..8009AFDF CPU-judgement test) and the
    # cpu_level reads at 8009B0BC/B178/B1CC/B26C were retired on 2026-11-17: Match_UpdateFrame D6 is
    # compiled C (decomp/game_flow/match_judge/match_judge.c, imported by tools/timing_display.py), which
    # takes the human flags as arguments and reads MatchSide.cpu_level itself.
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
        Path(f'{stem}.ld').write_text(f'SECTIONS {{ .text 0x{start:X} : {{ *(.text) }} '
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
                  f'SECTIONS {{ .low 0x{LOW:X} : {{ *(.rodata*) }} .code 0x{BASE:X} : {{ *(.text.CE_CpuLevelUpdate) '
                  f'. = 0x{DISPATCH - BASE:X}; *(.text.CE_CpuLevelDispatch) *(.text*) *(.data*) *(.bss*) }} '
                  '/DISCARD/ : { *(.reginfo .MIPS.abiflags .pdr .comment .note* .gnu.attributes) } }')
    run(tc['gcc'], *FLAGS, '-c', ROOT / 'tools/options_menus/cpu_level.c', '-o', obj)
    run(tc['ld'], '--no-undefined', '-T', ld, '-o', elf, obj)
    run(tc['gcc'].with_name('mipsel-none-elf-objcopy.exe'), '-O', 'binary', '-j', '.code', elf, out)
    low = WORK / 'cpu_level_low.bin'
    run(tc['gcc'].with_name('mipsel-none-elf-objcopy.exe'), '-O', 'binary', '-j', '.low', elf, low)
    if LOW + len(low.read_bytes()) > LOW_LIMIT:
        raise ValueError(f'cpu_level.c strings need {len(low.read_bytes())} bytes; 800A7410 area is {LOW_LIMIT - LOW}')
    listing = subprocess.check_output([str(tc['objdump']), '-t', str(elf)], text=True)
    symbols = {f[-1]: int(f[0], 16) for line in listing.splitlines()
               if len(f := line.split()) >= 6 and len(f[0]) == 8}
    (WORK / 'cpu_level.dis.txt').write_text(subprocess.check_output([str(tc['objdump']), '-dr', str(elf)], text=True))
    code = out.read_bytes()
    if symbols.get('CE_CpuLevelUpdate') != BASE or symbols.get('CE_CpuLevelDispatch') != DISPATCH:
        raise ValueError('CE_CpuLevelUpdate/Dispatch must stay at 800A7800/800A7970 (widescreen chains to them)')
    if BASE + len(code) > LIMIT:
        raise ValueError(f'cpu_level.c needs {len(code)} bytes; reservation is {LIMIT - BASE}')
    return code, symbols


def check_storage():
    import native_tables as N
    if N.STRINGS.get(SLOT + 2) != bytes(1):
        raise ValueError('native_tables.STRINGS must install 0 (REBALANCE) at 800527FE (COMBAT RULES)')
    if N.STRINGS.get(SLOT) != b'\xff\xff':
        raise ValueError('native_tables.STRINGS must install 0xFF 0xFF (OFF) at 800527FC')
    vs = N.table_at(SLOT)
    if vs is None or vs.name != 'VsNames' or N.table_at(SLOT_END) is not None:
        raise ValueError('CPU level addressing assumes 800527FC in the vacated VsNames slot and '
                         '80052840 in no character table; reconcile with native_tables')


def make():
    check_storage()
    tc = toolchain(); p = Plan()

    def target(a):
        w = struct.unpack('<I', p.get(MENUS, a, 4))[0]
        return (w & 0x3FFFFFF) * 4 | 0x80000000
    previous = dict(PreviousUpdate=target(0x800A0000), PreviousDispatch=target(0x800A0010))
    receipt = WORK / 'symbols.json'
    keep_head = not BASE <= previous['PreviousUpdate'] < LIMIT and any(
        (w := struct.unpack('<I', p.get(MENUS, a, 4))[0]) >> 26 in (2, 3) for a in range(BASE, LIMIT, 4))
    if keep_head:
        # 2026-11-18: later wrappers (soundtrack pages -> widescreen -> this page) own the chain head; keep
        # it and take the chain below from this code's own j/jal that leave the reservation.
        previous = {}
        for a in range(BASE, LIMIT, 4):
            w = struct.unpack('<I', p.get(MENUS, a, 4))[0]
            t = (w & 0x3FFFFFF) * 4 | 0x80000000
            if w >> 26 in (2, 3) and not BASE <= t < LIMIT and t not in (0x8001F970, 0x8002D230):
                previous['PreviousUpdate' if a < DISPATCH else 'PreviousDispatch'] = t
        if sorted(previous) != ['PreviousDispatch', 'PreviousUpdate']:
            raise ValueError(f'cannot read the chain below CPU LEVEL from its code: {previous}')
    elif BASE <= previous['PreviousUpdate'] < LIMIT:        # repeat import: keep the chain
        previous = json.loads(receipt.read_text())['bindings_previous']
    bindings = dict(previous, Text=0x8001F970, Effect=0x8002D230)
    code, symbols = compile_menu(tc, bindings)
    region = p.get(MENUS, BASE, LIMIT - BASE)
    old = Path(WORK / 'allocation.bin').read_bytes() if (WORK / 'allocation.bin').exists() else bytes(LIMIT - BASE)
    def unchained(b):          # the chain words (j/jal leaving the reservation) masked
        out = bytearray(b)
        for i in range(0, len(b), 4):
            w = struct.unpack_from('<I', b, i)[0]; t = (w & 0x3FFFFFF) * 4 | 0x80000000
            if w >> 26 in (2, 3) and not BASE <= t < LIMIT and t not in (0x8001F970, 0x8002D230):
                out[i:i + 4] = bytes(4)
        return bytes(out)
    if unchained(region) != unchained(old):
        raise ValueError(f'CE Options Menus {BASE:08X}..{LIMIT-1:08X} has an independent edit; reconcile it')
    desired = code + bytes(LIMIT - BASE - len(code))
    low = (WORK / 'cpu_level_low.bin').read_bytes()
    low_old = p.get(MENUS, LOW, LOW_LIMIT - LOW)
    low_desired = low + bytes(LOW_LIMIT - LOW - len(low))
    import hashlib
    record = json.loads((ROOT / 'decomp/options/cpu_level_import.json').read_text()).get('strings', {})
    if low_old not in (bytes(LOW_LIMIT - LOW), low_desired) and hashlib.sha256(low_old).hexdigest() != record.get('sha256'):
        raise ValueError('CE Options Menus 800A7410..800A74FF is not free; reconcile it')
    p.put(MENUS, LOW, low_desired, 'DEBUG CPU LEVEL / COMBAT RULES strings (cpu_level.c)', False)
    p.put(MENUS, BASE, desired, 'DEBUG CPU LEVEL C (cpu_level.c)', True)
    if not keep_head:
        p.jump(MENUS, 0x800A0000, symbols['CE_CpuLevelUpdate'], why='CPU LEVEL update wrapper')
        p.jump(MENUS, 0x800A0010, symbols['CE_CpuLevelDispatch'], why='CPU LEVEL drawing wrapper')
    p.word(PAGES, 0x8009E5AC + 3 * 20 + 8, symbols['CE_CpuLevelLabelP1'], 'DEBUG row 2 label')
    p.word(PAGES, 0x8009E5AC + 3 * 20 + 12, symbols['CE_CpuLevelLabelP2'], 'DEBUG row 3 label')
    p.word(PAGES, 0x8009E5AC + 3 * 20 + 16, symbols['CE_CombatRulesLabel'], 'DEBUG row 4 label (combat rebalance)')
    p.put(PAGES, 0x8009E62B, b'\x04', 'DEBUG navigation last row 1 -> 4 (row 4: COMBAT RULES)', False)
    for start, data in assemble_game_flow(tc).items():
        p.put(FLOW, start, data, 'CPU LEVEL override (see match_update_frame.c)', True)
    (WORK / 'allocation.next.bin').write_bytes(desired)
    (WORK / 'import_plan.json').write_text(json.dumps(p.changes, indent=2) + '\n')
    receipt.write_text(json.dumps(dict(menu=symbols, bindings_previous=previous, chain_head_kept=keep_head), indent=2) + '\n')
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
