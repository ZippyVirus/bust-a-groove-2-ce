"""Compile the CE Options pages C into the payload the Title and Options loader unpacks.

decomp/options/readable/ce_pages.c is the single source of the DEBUG/TWEAKS
behavior and layout. This module compiles it as freestanding MIPS-I o32, links
it as one flat image at the loader's load address, validates the result and
returns the bytes plus the symbols the Title and Options hooks need. It does not
author behavior; tools/build_debug_menu.py packs these bytes and writes the hooks.
"""
import hashlib
import os
from pathlib import Path
import struct
import subprocess

ROOT = Path(__file__).resolve().parents[1]
OPTIONS = ROOT / 'decomp/options/readable'
SOURCE = OPTIONS / 'ce_pages.c'
LOAD = 0x8009DF00        # loader's output address; CEOptions_Update must be first
LIMIT = 0x8009E800       # the Options temporary file buffer starts here
# Every external routine/data the payload may reach. Anything else fails to link.
BINDINGS = {
    'Options_UpdateRetail': 0x80092828,
    'Options_UpdateRetailPopup': 0x800951A0,
    'Options_CloseAudio': 0x800927F4,
    'Options_TransitionStart': 0x8009636C,
    'Options_TransitionAtPeak': 0x8009638C,
    'Options_DrawPopupFrame': 0x80096990,
    'Options_PrepareMode': 0x8002C9CC,
    'Options_ResetMode': 0x8001FE24,
    'Font_DrawText': 0x8001F970,
    'Sound_PlayEffect': 0x8002D230,
}
# Symbols other code depends on: the loader jumps to the entry; Title and
# Options patches call the hooks and load the main-list labels; the build reads
# the row table and the cursor layout.
REQUIRED = {'CEOptions_Update': 'func', 'CEOptions_PopupHook': 'func', 'CEOptions_TransitionHook': 'func',
            'CEOptions_MainLabels': 'object', 'CEOptions_RowY': 'object', 'CEOptions_State': 'object',
            'CEOptions_PageRows': 'object'}
LAYOUT = ('CEOptions_CursorX', 'CEOptions_CursorRise')
FLAGS = ['-march=r3000', '-mtune=r3000', '-mabi=32', '-msoft-float', '-mno-abicalls',
         '-fno-pic', '-G0', '-Os', '-std=c11', '-ffreestanding', '-fno-builtin',
         '-fno-common', '-fno-stack-protector', '-fno-unwind-tables',
         '-fno-asynchronous-unwind-tables', '-ffunction-sections', '-fdata-sections',
         '-Wall', '-Werror=implicit-function-declaration', '-Werror=incompatible-pointer-types',
         '-Werror=int-conversion']


def toolchain():
    directory = Path(os.environ.get('BAG2_MIPS_BIN', ROOT / 'tools/toolchains/psn00bsdk-0.24/bin'))
    tools = {n: directory / f'mipsel-none-elf-{n}.exe' for n in ('gcc', 'ld', 'objdump')}
    if not all(p.is_file() for p in tools.values()):
        raise ValueError('PS1 compiler missing. See docs/C_SOURCE_WORKFLOW.md; set BAG2_MIPS_BIN if needed.')
    return tools


def elf_sections(data):
    if data[:7] != b'\x7fELF\x01\x01\x01' or struct.unpack_from('<HH', data, 16) != (2, 8):
        raise ValueError('Expected a static little-endian MIPS ELF')
    flags = struct.unpack_from('<I', data, 36)[0]
    if flags & ~0x1001 or flags & 0xF000 != 0x1000:
        raise ValueError('Expected MIPS-I o32 output without PIC/CPIC')
    at = struct.unpack_from('<I', data, 32)[0]
    stride, count, names = struct.unpack_from('<HHH', data, 46)
    if stride != 40 or not count or names >= count:
        raise ValueError('Invalid ELF section table')
    raw = [struct.unpack_from('<10I', data, at + i * 40) for i in range(count)]
    strings = data[raw[names][4]:raw[names][4] + raw[names][5]]
    name = lambda o: strings[o:strings.index(b'\0', o)].decode('ascii')
    return [dict(index=i, name=name(s[0]), type=s[1], flags=s[2], addr=s[3], offset=s[4], size=s[5],
                 link=s[6], body=data[s[4]:s[4] + s[5]] if s[1] != 8 else b'') for i, s in enumerate(raw)]


def elf_symbols(sections):
    out = {}
    for s in sections:
        if s['type'] != 2:
            continue
        strings = sections[s['link']]['body']
        for o in range(0, s['size'], 16):
            at, value, size, info, _, index = struct.unpack_from('<IIIBBH', s['body'], o)
            if at:
                out.setdefault(strings[at:strings.index(b'\0', at)].decode('ascii'), []).append(
                    dict(value=value, size=size, bind=info >> 4, kind=info & 15, section=index))
    return out


def link_script():
    return ('OUTPUT_ARCH(mips)\nENTRY(CEOptions_Update)\n' +
            ''.join(f'{n} = 0x{a:08X};\n' for n, a in BINDINGS.items()) +
            f'SECTIONS {{\n .payload 0x{LOAD:08X} : {{\n'
            '  KEEP(*(.text.ce_entry))\n' +
            ''.join(f'  KEEP(*(.text.{n} .rodata.{n} .data.{n} .bss.{n}))\n' for n in REQUIRED) +
            '  *(.text .text.*)\n  *(.rodata .rodata.*)\n  *(.data .data.*)\n'
            '  . = ALIGN(4);\n  *(.bss .bss.*)\n  . = ALIGN(4);\n }\n'
            ' .ce_layout 0 (INFO) : { KEEP(*(.ce_layout)) }\n'
            ' /DISCARD/ : { *(.reginfo .MIPS.abiflags .pdr .comment .note* .gnu.attributes .mdebug*) }\n'
            f' ASSERT(SIZEOF(.payload) <= 0x{LIMIT - LOAD:X}, "CE Options payload overlaps the 8009E800 file buffer")\n}}\n')


def compile_payload(source=SOURCE, work=ROOT / 'BAG2_build/generated/c_source/payload'):
    """Return (payload bytes, symbol addresses, layout values, receipt)."""
    work.mkdir(parents=True, exist_ok=True)
    tools = toolchain()
    obj, elf, script = work / 'ce_pages.o', work / 'ce_pages.elf', work / 'payload.ld'
    subprocess.run([str(tools['gcc']), *FLAGS, '-I', str(OPTIONS), '-c', str(source), '-o', str(obj)], check=True)
    script.write_text(link_script(), encoding='ascii')
    subprocess.run([str(tools['ld']), '--gc-sections', '--no-undefined', '--fatal-warnings', '-T', str(script),
                    '-Map', str(work / 'payload.map'), '-o', str(elf), str(obj)], check=True)
    data = elf.read_bytes()
    sections = elf_sections(data)
    allocated = [s for s in sections if s['flags'] & 2 and s['size']]
    if [s['name'] for s in allocated] != ['.payload'] or allocated[0]['addr'] != LOAD:
        raise ValueError('Payload must link to one allocated image at 8009DF00: ' + ', '.join(s['name'] for s in allocated))
    if any(s['type'] in (4, 9) and s['size'] for s in sections):
        raise ValueError('Unresolved relocations in the linked payload')
    payload_section = allocated[0]
    payload = payload_section['body'] if payload_section['type'] == 1 else bytes(payload_section['size'])
    if len(payload) != payload_section['size'] or len(payload) % 4 or LOAD + len(payload) > LIMIT:
        raise ValueError('Payload size invalid or over its reservation')
    symbols = elf_symbols(sections)
    found = {}
    for name, kind in REQUIRED.items():
        entries = [e for e in symbols.get(name, []) if e['bind'] == 1]
        if len(entries) != 1 or entries[0]['section'] != payload_section['index'] or \
                entries[0]['kind'] != {'func': 2, 'object': 1}[kind]:
            raise ValueError(f'Required payload symbol missing or misplaced: {name}')
        found[name] = entries[0]['value']
    if found['CEOptions_Update'] != LOAD:
        raise ValueError('CEOptions_Update must be the first byte of the payload')
    for name, entries in symbols.items():
        for e in entries:
            if e['section'] == 0 and name:
                raise ValueError('Undefined symbol: ' + name)
            if e['section'] == 0xFFF1 and e['bind'] and name in BINDINGS and e['value'] != BINDINGS[name]:
                raise ValueError('Incorrect absolute binding: ' + name)
            if e['bind'] == 1 and e['section'] != 0xFFF1 and name not in REQUIRED and name not in LAYOUT:
                raise ValueError('Unreviewed global symbol in payload: ' + name)
    layout_section = next(s for s in sections if s['name'] == '.ce_layout')
    layout = {}
    for name in LAYOUT:
        (e,) = symbols[name]
        layout[name] = struct.unpack_from('<h', layout_section['body'], e['value'])[0]
    row_y = payload[found['CEOptions_RowY'] - LOAD:][:5]
    disassembly = subprocess.check_output([str(tools['objdump']), '-d', '-j', '.payload', str(elf)], text=True)
    (work / 'payload.dis.txt').write_text(disassembly, encoding='utf-8')
    (work / 'payload.bin').write_bytes(payload)
    used = sorted(n for n in BINDINGS if f'<{n}>' in disassembly)
    receipt = dict(source=str(source), source_sha256=hashlib.sha256(Path(source).read_bytes()).hexdigest(),
                   compiler=subprocess.check_output([str(tools['gcc']), '--version'], text=True).splitlines()[0],
                   compiler_sha256=hashlib.sha256(tools['gcc'].read_bytes()).hexdigest(), flags=FLAGS,
                   elf_sha256=hashlib.sha256(data).hexdigest(), payload_sha256=hashlib.sha256(payload).hexdigest(),
                   size=len(payload), symbols={k: f'{v:08X}' for k, v in found.items()},
                   used_bindings={n: f'{BINDINGS[n]:08X}' for n in used})
    return payload, found, dict(layout, row_y=list(row_y)), receipt


if __name__ == '__main__':
    import json, sys
    source = Path(sys.argv[1]) if len(sys.argv) > 1 else SOURCE
    work = Path(sys.argv[2]) if len(sys.argv) > 2 else ROOT / 'BAG2_build/generated/c_source/payload'
    payload, symbols, layout, receipt = compile_payload(source, work)
    sys.path.insert(0, str(ROOT / 'tools'))
    import ce_ghidra
    receipt['packed_size'] = len(ce_ghidra.lz_encode(payload))
    print(json.dumps(dict(receipt, layout=layout), indent=1))
