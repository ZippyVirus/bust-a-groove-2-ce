"""Whole-program decomp builds: C where converted, extracted assembly everywhere else.

  python tools/bag2_decomp.py split character_select   extract the retail bytes, write symbols, run splat
  python tools/bag2_decomp.py build character_select   compile + link from source, compare with the retail bytes
  python tools/bag2_decomp.py status [program]         per-function status table (docs/DECOMP_STATUS.md)

Generated files (retail bytes, assembly, objects) live under BAG2_build/decomp/<program>/ and are never
committed. Committed inputs: decomp/splat/<program>.yaml, src/<program>/*.c, include/*.h.
Splat runs from the .venv_decomp virtual environment in the project folder (see docs/DECOMP_PROJECT.md).
"""
import argparse
import csv
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(Path(__file__).resolve().parent))


def project_file(relative):
    """Find a file that lives only in the primary project folder (worktrees sit inside it)."""
    base = os.environ.get('BAG2_PROJECT')
    for folder in ([Path(base)] if base else [ROOT, *ROOT.parents]):
        if (folder / relative).exists():
            return folder / relative
    raise FileNotFoundError(f'{relative} not found; set BAG2_PROJECT to the main project folder')


# One entry per program. archive_entry/header: where the retail bytes come from.
PROGRAMS = {
    'character_select': dict(
        text=(0xAC, 0x69FC), bss_size=0x28,
        archive='extracted/USA/BUST2.BIN', archive_entry=5, header=12, size=0x75FC, vram=0x8008F6C0,
        symbols=['decomp/character_select/symbols.csv'], component='Character Select',
        sha1='be2da351b8ec1098ff25f66da022da91063eb9a3'),
}

GCC_FLAGS = ['-march=r3000', '-mtune=r3000', '-mabi=32', '-msoft-float', '-mno-abicalls', '-fno-pic', '-G0',
             '-O2', '-std=gnu11', '-ffreestanding', '-fno-builtin', '-fno-common', '-fno-stack-protector',
             '-fno-unwind-tables', '-fno-asynchronous-unwind-tables', '-mno-shared', '-mno-gpopt', '-fno-toplevel-reorder']


def work(program):
    return ROOT / 'BAG2_build/decomp' / program


def venv_python():
    return project_file('.venv_decomp/Scripts/python.exe')


def toolchain():
    folder = Path(os.environ['BAG2_MIPS_BIN']) if os.environ.get('BAG2_MIPS_BIN') else \
        project_file('tools/toolchains/psn00bsdk-0.24/bin')
    return {n: folder / f'mipsel-none-elf-{n}.exe' for n in ('gcc', 'as', 'ld', 'objcopy', 'objdump')}


def retail_bytes(program):
    from bust2inv import table
    spec = PROGRAMS[program]
    archive = project_file(spec['archive']).read_bytes()
    offset, size = table(archive)[spec['archive_entry']]
    data = archive[offset + spec['header']:offset + size]
    assert len(data) == spec['size'], hex(len(data))
    assert hashlib.sha1(data).hexdigest() == spec['sha1'], 'retail overlay bytes differ from the expected USA release'
    return data


C_NAME = re.compile(r'^[A-Za-z_][A-Za-z0-9_]*$')
# Element sizes for the data types named in symbols.csv (from the readable headers' layout asserts).
TYPE_SIZES = {'char': 1, 'uchar': 1, 'short': 2, 'ushort': 2, 'int': 4, 'uint': 4, 'pointer': 4,
              'SelectColor': 4, 'SelectIconUV': 4, 'SelectNameLabel': 8, 'SelectProfile': 12, 'TimSprite': 48}
DATA_KIND = re.compile(r'^data (\w+)(?:\[(\d+)\])?$')


def data_size(kind):
    match = DATA_KIND.match(kind.strip())
    if not match or match.group(1) not in TYPE_SIZES:
        return None
    return TYPE_SIZES[match.group(1)] * int(match.group(2) or 1)


def symbol_rows(program):
    """(address, name, kind) from the decomp folders' symbols.csv files, functions and data, any component."""
    seen = {}
    for path in PROGRAMS[program]['symbols']:
        for row in csv.DictReader(open(ROOT / path, encoding='utf-8')):
            name, address = row['name'].strip(), int(row['address'], 16)
            if not C_NAME.match(name) or address < 0x80000000:
                continue
            if 'fragment' in row['kind']:
                continue                       # mid-function labels; splat finds branch targets itself
            kind = 'func' if row['kind'].startswith('function') else data_size(row['kind'])
            seen.setdefault(address, (name, kind, row['component']))
    names = {}
    for address, (name, kind, component) in sorted(seen.items()):
        if name in names:                    # same name at two addresses (CE copies): keep the first
            continue
        names[name] = (address, kind, component)
    return names


def data_pointer_targets(program, data, named):
    """Words in rodata/data that point into this program but not at a named symbol (string tables etc.).

    spimdisasm only symbolizes a data word when its target is a known symbol start, so every other pointer
    would stay a raw number and break as soon as the program relinks. Each target gets a D_ label."""
    spec = PROGRAMS[program]
    lo, hi = spec['vram'], spec['vram'] + spec['size'] + spec['bss_size']
    text_lo, text_hi = spec['text']
    targets = set()
    for off in range(0, len(data) - 3, 4):
        if text_lo <= off < text_hi:
            continue
        word = int.from_bytes(data[off:off + 4], 'little')
        if lo <= word < hi and word not in named:
            targets.add(word)
    return sorted(targets)


def write_symbols(program, data):
    spec = PROGRAMS[program]
    lo, hi = spec['vram'], spec['vram'] + spec['size'] + spec['bss_size']
    lines = []
    for name, (address, kind, component) in sorted(symbol_rows(program).items(), key=lambda x: x[1][0]):
        inside = lo <= address < hi
        if component != spec['component'] and inside:
            continue                          # another program's name at an address this overlay also uses
        if not inside and component in (spec['component'],):
            continue
        attrs = (' type:func' if kind == 'func' else f' size:0x{kind:X}' if kind else '') +             ('' if inside else ' dont_allocate:True')
        lines.append(f'{name} = 0x{address:08X};' + (f' //{attrs}' if attrs else ''))
    named = {address for address, _kind, _component in symbol_rows(program).values()}
    for address in data_pointer_targets(program, data, named):
        lines.append(f'D_{address:08X} = 0x{address:08X};')  # pointed to by data
    (work(program) / 'symbol_addrs.txt').write_text('\n'.join(lines) + '\n', encoding='utf-8')
    return len(lines)


def split(program):
    out = work(program)
    out.mkdir(parents=True, exist_ok=True)
    data = retail_bytes(program)
    (out / 'baserom.bin').write_bytes(data)
    count = write_symbols(program, data)
    print(f'{count} named symbols')
    subprocess.run([str(venv_python()), '-m', 'splat', 'split', str(ROOT / 'decomp/splat' / f'{program}.yaml')],
                   cwd=ROOT, check=True)


def check_sources(program):
    """Each extracted block must be used exactly once: INCLUDE_ASM/INCLUDE_RODATA or a C definition."""
    import ce_c_functions
    blocks = {p.stem for p in (work(program) / 'asm/nonmatchings' / program).glob('*.s')}
    used, defined = [], set()
    for path in sorted((ROOT / 'src' / program).glob('*.c')):
        text = path.read_text(encoding='utf-8')
        used += re.findall(r'^INCLUDE_(?:ASM|RODATA)\([^,]+,\s*"[^"]+",\s*(\w+)\)', text, re.M)
        defined |= ce_c_functions.defined_functions(text)
    problems = [f'{n} is included twice' for n in sorted({n for n in used if used.count(n) > 1})]
    problems += [f'{n} is both INCLUDE_ASM and C' for n in sorted(defined & set(used))]
    problems += [f'{n}.s does not exist (re-run split?)' for n in sorted(set(used) - blocks)]
    problems += [f'{n} is in the assembly but neither included nor defined in C' for n in sorted(blocks - set(used) - defined)]
    if problems:
        raise SystemExit(f'{program}: source does not cover the program exactly:\n  ' + '\n  '.join(problems))


def build(program, require_match=False):
    out = work(program)
    tools = toolchain()
    if not (out / 'asm').is_dir() or not (out / f'{program}.ld').is_file():
        split(program)                        # fresh checkout: the assembly is generated, never committed
    check_sources(program)
    objects = []
    ld = (out / f'{program}.ld').read_text(encoding='utf-8')
    # Every object the generated linker script names, built from its source.
    for obj in re.findall(r'(BAG2_build/decomp/[^\s()]+\.o)', ld):
        target = ROOT / obj
        stem = obj[len(f'BAG2_build/decomp/{program}/build/'):-2]
        target.parent.mkdir(parents=True, exist_ok=True)
        if stem.endswith('.c'):
            source = ROOT / stem
            subprocess.run([str(tools['gcc']), *GCC_FLAGS, '-I', str(ROOT / 'include'), '-I', str(out),
                            '-c', str(source), '-o', str(target)], cwd=ROOT, check=True)
        elif stem.endswith('.s'):
            source = ROOT / stem
            subprocess.run([str(tools['as']), '-march=r3000', '-mabi=32', '-msoft-float', '-EL', '-G0', '-no-pad-sections',
                            '-I', str(ROOT / 'include'), '-I', str(out), str(source), '-o', str(target)],
                           cwd=ROOT, check=True)
        else:
            raise ValueError(f'no rule for {obj}')
        objects.append(target)
    script = linker_script(program, ld)
    elf = out / f'{program}.elf'
    subprocess.run([str(tools['ld']), '-EL', '-nostdlib', '--no-check-sections', '--emit-relocs',
                    '-T', str(script),
                    '-T', str(out / 'undefined_funcs_auto.txt'), '-T', str(out / 'undefined_syms_auto.txt'),
                    '-Map', str(out / f'{program}.map'), '-o', str(elf)], cwd=ROOT, check=True)
    binary = out / f'{program}.bin'
    subprocess.run([str(tools['objcopy']), '-O', 'binary', str(elf), str(binary)], check=True)
    built, retail = binary.read_bytes(), (out / 'baserom.bin').read_bytes()
    loose = relocation_audit(program, elf, built)
    for line in loose[:20]:
        print('  not relocatable:', line)
    if loose:
        print(f'{program}: {len(loose)} address(es) are raw numbers, not symbols: moving code would break them')
    if built == retail:
        print(f'{program}: OK, byte-identical to retail ({len(built)} bytes, sha1 {hashlib.sha1(built).hexdigest()})')
        return 1 if loose else 0
    if require_match:
        print(f'{program}: --match was given and the build is not byte-identical')
    spec = PROGRAMS[program]
    diffs = [i for i in range(min(len(built), len(retail))) if built[i] != retail[i]]
    print(f'{program}: built from source; differs from retail ({len(built):#x} vs {len(retail):#x} bytes, '
          f'{len(diffs)} differing bytes in the common part). Expected once C replaces assembly.')
    for i in diffs[:8]:
        print(f'  first differences: {spec["vram"] + i:08X}: built {built[i]:02X} retail {retail[i]:02X}')
    return 1 if (require_match or loose) else 0


def linker_script(program, ld):
    """splat's script links only the sections each file had in retail. New C code may also add its own
    .data/.bss (and GCC's .rodata.* / .text.* names): keep those, right after the retail data/bss."""
    out = work(program)
    c_objects = sorted(set(re.findall(r'(BAG2_build/decomp/\S+?\.c\.o)\(', ld)))
    ld = re.sub(r'(\S+?\.c\.o)\(\.text\);', r'\1(.text .text.*);', ld)
    ld = re.sub(r'(\S+?\.c\.o)\(\.rodata\);', r'\1(.rodata .rodata.*);', ld)
    extra_data = ''.join(f'\n        {o}(.data .data.*);' for o in c_objects)
    extra_bss = ''.join(f'\n        {o}(.bss .bss.* COMMON);' for o in c_objects)
    ld, n_data = re.subn(r'(\S+?\.data\.s\.o\(\.data\);)', lambda m: m.group(1) + extra_data, ld, count=1)
    ld, n_bss = re.subn(r'(\S+?\.bss\.s\.o\(\.bss\);)', lambda m: m.group(1) + extra_bss, ld, count=1)
    if not (n_data and n_bss):
        raise ValueError('generated linker script has no data/bss file to attach new C data to')
    path = out / f'{program}.build.ld'
    path.write_text(ld, encoding='utf-8')
    return path


def relocation_audit(program, elf, image):
    """Check that every address inside this program is a linker relocation, not a baked-in number.

    The link keeps its relocations (--emit-relocs). Words in data that point into the program need R_MIPS_32,
    jal/j into the program need R_MIPS_26 and lui of a program address needs R_MIPS_HI16. Anything else would
    keep pointing at the old address after a function grows and the linker moves everything after it."""
    spec = PROGRAMS[program]
    lo, hi = spec['vram'], spec['vram'] + spec['size'] + spec['bss_size']
    text_lo, text_hi = spec['text']
    listing = subprocess.run([str(toolchain()['objdump']), '-r', str(elf)], capture_output=True, text=True,
                             check=True).stdout
    relocs = {}
    for line in listing.splitlines():
        parts = line.split()
        if len(parts) >= 3 and parts[1].startswith('R_MIPS_'):
            relocs[spec['vram'] + int(parts[0], 16)] = parts[1]   # offsets are section-relative
    loose = []
    for off in range(0, len(image) - 3, 4):
        address = spec['vram'] + off
        word = int.from_bytes(image[off:off + 4], 'little')
        kind = relocs.get(address)
        if not (text_lo <= off < text_hi):
            if lo <= word < hi and kind != 'R_MIPS_32':
                loose.append(f'{address:08X} data word {word:08X}')
            continue
        op = word >> 26
        if op in (2, 3):
            target = (address & 0xF0000000) | ((word & 0x3FFFFFF) << 2)
            if lo <= target < hi and kind != 'R_MIPS_26':
                loose.append(f'{address:08X} {"jal" if op == 3 else "j"} {target:08X}')
        elif op == 0x0F and (lo >> 16) <= (word & 0xFFFF) <= ((hi + 0x8000) >> 16) and kind != 'R_MIPS_HI16':
            loose.append(f'{address:08X} lui {word & 0xFFFF:04X}')
    return loose


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('command', choices=['split', 'build', 'status'])
    parser.add_argument('program', nargs='?', default='character_select', choices=sorted(PROGRAMS))
    parser.add_argument('--match', action='store_true', help='build: fail unless byte-identical to retail')
    args = parser.parse_args()
    if args.command == 'split':
        split(args.program)
    elif args.command == 'build':
        sys.exit(build(args.program, args.match))
    else:
        import bag2_decomp_status
        bag2_decomp_status.main([args.program])


if __name__ == '__main__':
    main()
