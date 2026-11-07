"""Compile C with a PsyQ compiler and compare each function with the game's bytes (Milestone 2).

  python tools/psyq_match.py FILE.c [--program character_select_retail] [--cc 2.95.2] [-O2] [--show NAME]

Pipeline: mipsel GCC preprocessor (-E) -> PsyQ CC1PSX (C to MIPS assembly) -> PsyQ ASPSX (assembler,
which also fills the delay slots) -> the SN "LNK" object, read with tools/psyq_sigmatch.py. Each function
in the object is compared word by word with the function of the same name in the split program
(BAG2_build/decomp/<program>/baserom.bin, names from its symbol_addrs.txt). Fields the linker would patch
(relocations) are masked on both sides, so only the instructions themselves must agree.

The SDK stays outside git; compilers are found in <project>/psyq/bin (BAG2_PSYQ_BIN overrides).
New for BAG2 CE, 2026-11-07.
"""
import argparse
import os
from pathlib import Path
import re
import struct
import subprocess
import sys
import tempfile

sys.path.insert(0, str(Path(__file__).resolve().parent))
import bag2_decomp as D
import psyq_sigmatch as S
S.OP_3C_HAS_BYTE = False

# version string -> CC1PSX path relative to the project's psyq folder. The 2.7.2 DOS build needs DOSBox.
COMPILERS = {
    '2.95.2': 'psyq/bin/CC1PSX.EXE',           # PsyQ 4.6 (CC1PSX 1999-11-11), Win32
    '2.7.2': 'psyq/psyq/CC1PSX.EXE',           # GCC 2.7.2.SN.1 (1995-12-20), DOS go32: run in DOSBox-X
}
DOSBOX = 'tools_ext/dosbox-x/bin/x64/Release/dosbox-x.exe'   # portable DOSBox-X 2026.10.01 (not in git)


def run_dos_cc1(cc1, pre, asm, flags):
    """Run a DOS CC1PSX in DOSBox-X: 8.3 names, its CWSDPMI next to it, output copied back."""
    import shutil
    work = Path(tempfile.mkdtemp(prefix='psyq_dos_'))
    shutil.copy(cc1, work / 'CC1PSX.EXE')
    shutil.copy(cc1.parent / 'CWSDPMI.EXE', work / 'CWSDPMI.EXE')
    shutil.copy(pre, work / 'UNIT.I')
    command = 'CC1PSX.EXE -quiet ' + ' '.join(flags) + ' UNIT.I -o UNIT.S > ERR.TXT'
    subprocess.run([str(D.project_file(DOSBOX)), '-silent', '-nogui', '-nomenu', '-exit',
                    '-c', f'mount c "{work}"', '-c', 'c:', '-c', command],
                   capture_output=True, timeout=600)
    if not (work / 'UNIT.S').exists() or not (work / 'UNIT.S').stat().st_size:
        raise SystemExit('DOS CC1PSX failed: ' + (work / 'ERR.TXT').read_text(errors='replace'))
    shutil.copy(work / 'UNIT.S', asm)


def psyq_bin():
    return Path(os.environ['BAG2_PSYQ_BIN']) if os.environ.get('BAG2_PSYQ_BIN') else D.project_file('psyq/bin')


def compile_object(source, cc, flags, defines=()):
    work = Path(tempfile.mkdtemp(prefix='psyq_match_'))
    pre, asm, obj = work / 'unit.i', work / 'unit.s', work / 'unit.obj'
    gcc = D.toolchain()['gcc']
    subprocess.run([str(gcc), '-E', '-P', '-undef', '-D__GNUC__=2', '-Dmips', '-D__mips__', '-DPSX',
                    *[f'-D{d}' for d in defines], '-I', str(D.ROOT / 'include'), str(source), '-o', str(pre)],
                   check=True)
    cc1 = D.project_file(COMPILERS[cc])
    if cc == '2.7.2':
        run_dos_cc1(cc1, pre, asm, flags)
    else:
        result = subprocess.run([str(cc1), '-quiet', *flags, str(pre), '-o', str(asm)], capture_output=True,
                                text=True)
        if result.returncode:
            raise SystemExit(result.stderr)
    result = subprocess.run([str(psyq_bin() / 'ASPSX.EXE'), '-q', str(asm), '-o', str(obj)], capture_output=True,
                            text=True)
    if result.returncode or not obj.exists():
        raise SystemExit(result.stdout + result.stderr)
    data = obj.read_bytes()
    module = S.ObjModule('unit', 'unit', [])
    S.parse_lnk(data, 0, len(data), module)
    return module, asm


def split_functions(program):
    """name -> address of the functions in the split program."""
    names = {}
    for line in (D.work(program) / 'symbol_addrs.txt').read_text(encoding='utf-8').splitlines():
        m = re.match(r'(\w+) = 0x([0-9A-F]{8});', line)
        if m and 'dont_allocate' not in line:
            names.setdefault(m.group(1), int(m.group(2), 16))
    return names


def compare(program, module):
    names = split_functions(program)
    rows = []
    text = next((s for s in module.sections.values() if s.name == '.text'), None)
    if text is None:
        return rows
    for labels, start, end in S.func_spans(module, text):
        name = labels[0]
        if name not in names:
            rows.append((name, None, 0, (end - start) // 4, 'not in the split'))
            continue
        words = S.build_sig(text, start, end)
        address = names[name]
        same = 0
        for i, (value, mask) in enumerate(words):
            game = D.word_at(program, address + 4 * i)
            if game is not None and (game & mask) == value:
                same += 1
        size_note = ''
        nxt = min((a for a in names.values() if a > address), default=None)
        if nxt is not None and nxt - address != end - start:
            size_note = f'size {end - start:#x} vs split {nxt - address:#x}'
        rows.append((name, address, same, len(words), size_note))
    return rows


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('source')
    parser.add_argument('--program', default='character_select_retail')
    parser.add_argument('--cc', default='2.95.2', choices=sorted(COMPILERS))
    parser.add_argument('-O', dest='opt', default='2')
    parser.add_argument('-G', dest='gp', default='0')
    parser.add_argument('-D', dest='defines', action='append', default=[])
    parser.add_argument('--show', help='print the compiler output for this function')
    args = parser.parse_args()
    module, asm = compile_object(Path(args.source), args.cc, [f'-O{args.opt}', f'-G{args.gp}'], args.defines)
    for name, address, same, total, note in compare(args.program, module):
        status = 'MATCH' if total and same == total and not note else f'{same}/{total}'
        where = f'{address:08X}' if address else '--------'
        print(f'{where}  {name:36} {status:10} {note}')
    if args.show:
        text = asm.read_text(encoding='latin-1')
        m = re.search(rf'^{re.escape(args.show)}:\n(.*?)\.end\s+{re.escape(args.show)}', text, re.S | re.M)
        print(m.group(0) if m else f'{args.show} not in the output')


if __name__ == '__main__':
    main()
