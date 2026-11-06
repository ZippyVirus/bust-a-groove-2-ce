"""Install BAG1's soft root-travel limit (decomp/main_executable/readable/bag1_soft_clamp.c).

Like tools/added_stages.py, the C is installed by the final link (tools/relayout.py apply)
into the relinked executable: the retired Hamm_Stage_Load slot 800403E0..8004046F, whose only
caller (the Dance View wrapper 80038EE4) the added-stage install retargets to 8004F18C. The
code uses no globals, only actor fields. The clamp guard 8002DA20 (tools/bag1_movement.py)
jumps here for ported dancers.

    python tools/bag1_soft_clamp.py      # compile and print the size
"""
import struct
import subprocess
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
from ce_c_functions import toolchain

ROOT = Path(__file__).resolve().parents[1]
SOURCE = ROOT/'decomp/main_executable/readable/bag1_soft_clamp.c'
WORK = ROOT/'BAG2_build/generated/bag1_soft_clamp'
SOFT_CLAMP, SOFT_CLAMP_END = 0x800403E0, 0x80040470


def compile_clamp():
    tc = toolchain()
    tool = lambda n: str(tc['gcc']).replace('gcc.exe', n + '.exe')
    WORK.mkdir(parents=True, exist_ok=True)
    obj, elf, out = WORK/'clamp.o', WORK/'clamp.elf', WORK/'clamp.bin'
    subprocess.run([str(tc['gcc']), '-march=r3000', '-mtune=r3000', '-mabi=32', '-msoft-float', '-mno-abicalls',
                    '-fno-pic', '-G0', '-O2', '-std=c11', '-ffreestanding', '-fno-builtin', '-Wall', '-Werror',  # -O2: 144 B, -Os 152
                    '-c', str(SOURCE), '-o', str(obj)], check=True)
    script = WORK/'clamp.ld'
    script.write_text(f'SECTIONS {{\n .text 0x{SOFT_CLAMP:08X} : {{ *(.text*) }}\n'
                      ' .data : { *(.data*) *(.rodata*) *(.bss*) *(COMMON) }\n'
                      ' /DISCARD/ : { *(.comment) *(.MIPS.*) *(.reginfo) *(.pdr) *(.gnu.*) *(.note*) }\n'
                      ' ASSERT(SIZEOF(.data) == 0, "soft clamp must not use data")\n}\n')
    subprocess.run([tool('ld'), '--no-undefined', '-T', str(script), '-e', 'Bag1Actor_SoftClamp',
                    str(obj), '-o', str(elf)], check=True)
    subprocess.run([tool('objcopy'), '-O', 'binary', '-j', '.text', str(elf), str(out)], check=True)
    code = out.read_bytes()
    if len(code) > SOFT_CLAMP_END - SOFT_CLAMP:
        raise ValueError(f'soft clamp is {len(code)} bytes for {SOFT_CLAMP_END - SOFT_CLAMP}')
    return code


def install(exe):
    """Write the soft clamp into the relinked image; the slot must have no remaining caller."""
    off = lambda a: 0x800 + a - 0x80010000
    words = struct.unpack_from(f'<{(len(exe) - 0x800) // 4}I', exe, 0x800)
    callers = [0x80010000 + 4 * i for i, w in enumerate(words)
               if w >> 26 in (2, 3) and (0x80000000 | (w & 0x3FFFFFF) << 2) == SOFT_CLAMP]
    import bag1_movement
    guard = bag1_movement.patches()[bag1_movement.CLAMP_GUARD]
    jump = struct.pack('<I', 0x08000000 | (SOFT_CLAMP >> 2) & 0x3FFFFFF)
    if guard.count(jump) != 1:
        raise ValueError('movement guard must have exactly one soft-clamp jump')
    entry = bag1_movement.CLAMP_GUARD + guard.index(jump)
    stray = [a for a in callers if a != entry]
    if stray or entry not in callers:
        raise ValueError('soft clamp slot callers ' + ', '.join(f'{a:08X}' for a in callers)
                         + f' (only the clamp guard at {entry:08X} may enter it)')
    code = compile_clamp()
    exe[off(SOFT_CLAMP):off(SOFT_CLAMP_END)] = code + bytes(SOFT_CLAMP_END - SOFT_CLAMP - len(code))


if __name__ == '__main__':
    print('soft clamp', len(compile_clamp()), 'bytes of', SOFT_CLAMP_END - SOFT_CLAMP)
