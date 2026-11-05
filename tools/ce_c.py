"""Compile editable character-select C tables and PS1 helpers through Ghidra.

compile: produce a guarded import plan; no project/disc edits.
sync/build: invoke BAG2CE_CompileC.java in the open Studio project.
Integer tables and allowlisted MIPS-I functions are supported. No host code is imported.
"""
import argparse
import hashlib
import json
import os
from pathlib import Path
import shutil
import struct
import subprocess
import sys
import time
import urllib.parse
import urllib.request

ROOT = Path(__file__).resolve().parents[1]
SOURCE = ROOT / 'decomp/character_select/readable/select_extension/select_extension_tables.c'
HEADER = SOURCE.parent.parent / 'bag2_select_types.h'
REFERENCE = ROOT / 'decomp/character_select/c_build/table_reference.json'
WORK = ROOT / 'BAG2_build/generated/c_source'
APPLIED = WORK / 'applied.json'
PLAN = WORK / 'plan.json'
TABLES = [
    ('Select_Grid_ObjectIDs', 'Select Extension', 0x800A2800, 56),
    ('Select_Icon_UV', 'Select Extension', 0x800A2840, 96),
    ('Select_PanelColors', 'Select Extension', 0x800A2E80, 96),
    ('Select_NameLabels', 'Select Extension', 0x800A2F00, 192),
    ('Select_Profiles', 'Select Extension', 0x800A3000, 288),
    ('StageRing_StageIds', 'Character Select', 0x800960F8, 16),
    ('Stage_RingSlotById', 'Character Select', 0x80096108, 16),
    ('MirrorGroupByObject', 'Character Select', 0x80096AA8, 72),
    ('CursorDirectionMasks', 'Character Select', 0x80096AF0, 16),
    ('PortraitWaveOffsets', 'Character Select', 0x80096DB4, 32),
]


def sha(data):
    return hashlib.sha256(data).hexdigest()


def input_hashes():
    from ce_c_functions import inputs
    return {str(p.relative_to(ROOT)).replace('\\', '/'): sha(p.read_bytes())
            for p in (SOURCE, HEADER, REFERENCE, Path(__file__), *inputs())}


def compiler():
    override = os.environ.get('BAG2_C_CLANG')
    if override:
        if not Path(override).is_file():
            raise ValueError('BAG2_C_CLANG does not name a compiler executable')
        return Path(override)
    found = shutil.which('clang')
    if found:
        return Path(found)
    # Reuse the installed toolchain without installing files outside the project.
    unity = Path(os.environ.get('ProgramFiles', 'C:/Program Files')) / 'Unity/Hub/Editor'
    candidates = sorted(unity.glob('*/Editor/Data/PlaybackEngines/WebGLSupport/BuildTools/Emscripten/llvm/clang.exe'))
    if candidates:
        return candidates[-1]
    raise ValueError('Clang was not found. Set BAG2_C_CLANG to clang.exe.')


def extract_tables(data):
    """Read ELF32 LE data symbols, rejecting code, pointers, relocations, surprises.

    i386 is used ONLY as a 32-bit little-endian data-layout backend. All accepted
    symbols contain solely 8/16/32-bit integers. Explicit C layout assertions,
    exact symbol sizes and an initial byte comparison cover the game layouts.
    This does not compile PS1 instructions and cannot accept function bodies.
    """
    if data[:7] != b'\x7fELF\x01\x01\x01' or len(data) < 52:
        raise ValueError('Expected ELF32 little-endian compiler output')
    kind, machine = struct.unpack_from('<HH', data, 16)
    if kind != 1 or machine != 3:
        raise ValueError('Expected an i386 relocatable data-only object')
    section_at = struct.unpack_from('<I', data, 32)[0]
    section_size, count, names_index = struct.unpack_from('<HHH', data, 46)
    if section_size != 40 or not count or section_at + count * 40 > len(data) or names_index >= count:
        raise ValueError('Invalid ELF section table')
    sections = [struct.unpack_from('<10I', data, section_at + i * 40) for i in range(count)]

    def body(section):
        offset, size = section[4:6]
        if offset + size > len(data):
            raise ValueError('ELF section outside object')
        return data[offset:offset + size]

    def string(strings, offset):
        if offset >= len(strings):
            raise ValueError('Invalid ELF string offset')
        end = strings.find(b'\0', offset)
        if end < 0:
            raise ValueError('Unterminated ELF string')
        return strings[offset:end].decode('ascii')

    names = body(sections[names_index])
    for section in sections:
        label = string(names, section[0])
        if section[1] in (4, 9) and section[5]:
            raise ValueError(f'Relocations are unsupported in C tables: {label}')
        if section[2] & 4 and section[5]:
            raise ValueError(f'Function code is unsupported in table source: {label}')

    result = {}
    expected = {name: size for name, _, _, size in TABLES}
    covered = {}
    for section in sections:
        if section[1] != 2:
            continue
        if section[9] != 16 or section[5] % 16 or section[6] >= count:
            raise ValueError('Invalid ELF symbol table')
        strings = body(sections[section[6]])
        symbols = body(section)
        for i in range(0, len(symbols), 16):
            name_at, offset, size, info, _, index = struct.unpack_from('<IIIBBH', symbols, i)
            if not name_at:
                continue
            name = string(strings, name_at)
            binding, symbol_type = info >> 4, info & 15
            if not binding:  # local file/section symbols
                continue
            if symbol_type != 1 or index == 0 or index >= count or name not in expected:
                raise ValueError(f'Unmapped C symbol: {name}')
            if name in result or size != expected[name]:
                raise ValueError(f'Wrong size/duplicate C symbol: {name}, {size} bytes')
            target = sections[index]
            if target[1] != 1 or not target[2] & 2 or offset + size > target[5]:
                raise ValueError(f'Expected initialized, allocated data for {name}')
            result[name] = body(target)[offset:offset + size]
            covered.setdefault(index, []).append((offset, offset + size))
    if set(result) != set(expected):
        raise ValueError(f'Missing tables: {sorted(set(expected) - set(result))}')
    for index, section in enumerate(sections):
        if section[2] & 2 and section[1] in (1, 8) and section[5]:
            # Alignment zero padding is fine. Unmapped nonzero bytes are not.
            if section[1] == 8:
                raise ValueError('Unmapped BSS in table source')
            remaining = bytearray(body(section))
            for start, end in covered.get(index, []):
                remaining[start:end] = bytes(end - start)
            if any(remaining):
                raise ValueError('Unmapped initialized data in table source')
    return result


def validate_values(tables):
    grid = struct.unpack('<28h', tables['Select_Grid_ObjectIDs'])
    if sorted(grid[:24]) != list(range(1, 25)) or any(grid[24:]):
        raise ValueError('Grid must contain IDs 1..24 exactly once, then a zero sentinel row')
    for u, v, w, h in struct.iter_unpack('<4B', tables['Select_Icon_UV']):
        if w != 44 or h != 28 or u + w > 176 or v + h > 196:
            raise ValueError('Icon UV must be a 44x28 rectangle within the 176x196 atlas')
    for index, record in enumerate(struct.iter_unpack('<4Bb3B', tables['Select_NameLabels'])):
        # Hamm setup fills the fourth descriptor after the retail table upload.
        supplied_hamm = index == 19 and record[:5] == (0, 202, 176, 50, 3)
        if (not 0 <= record[4] <= 2 and not supplied_hamm) or any(record[5:]):
            raise ValueError('Name label sheet must be 0..2 (or the dedicated Hamm sheet) and padding zero')


def compile_tables():
    WORK.mkdir(parents=True, exist_ok=True)
    path = compiler()
    # Compile the real edited file, with a wrapper only for ABI assertions.
    wrapper = WORK / 'tables_translation_unit.c'
    checks = ['#include <stddef.h>', '#include "' + SOURCE.as_posix() + '"']
    for ctype, size in [('s8', 1), ('s16', 2), ('int', 4), ('SelectIconUV', 4),
                        ('SelectColor', 4), ('SelectNameLabel', 8), ('SelectProfile', 12)]:
        checks.append(f'_Static_assert(sizeof({ctype}) == {size}, "layout: {ctype}");')
    for ctype, field, offset in [('SelectNameLabel', 'sheet', 4), ('SelectNameLabel', 'pad', 5),
                                 ('SelectProfile', 'height', 2), ('SelectProfile', 'hip', 10)]:
        checks.append(f'_Static_assert(offsetof({ctype}, {field}) == {offset}, "offset: {ctype}.{field}");')
    wrapper.write_text('\n'.join(checks) + '\n', encoding='utf-8')
    obj = WORK / 'select_tables.o'
    flags = ['--target=i386-none-elf', '-std=c11', '-ffreestanding', '-fno-builtin',
             '-fno-pic', '-fno-pie', '-fno-common', '-fdata-sections', '-fno-ident',
             '-fno-stack-protector', '-fno-addrsig', '-Wall', '-Wextra', '-Werror',
             '-Wno-missing-field-initializers', '-c', str(wrapper), '-o', str(obj)]
    subprocess.run([str(path), *flags], check=True)
    tables = extract_tables(obj.read_bytes())
    validate_values(tables)
    version = subprocess.check_output([str(path), '--version'], text=True).splitlines()[0]
    return tables, dict(path=str(path), version=version, flags=flags, object_sha256=sha(obj.read_bytes()),
                        mode='integer-data-only; i386 ELF32 LE layout; no machine code imported')


def workspace_bytes(edits_path):
    from ce_ghidra import MANIFEST, sha as digest
    manifest = json.loads(MANIFEST.read_text(encoding='utf-8'))
    edits = json.loads(edits_path.read_text(encoding='utf-8'))
    if edits.get('schema') != 1 or edits.get('profile') != manifest['profile']:
        raise ValueError('Ghidra snapshot profile/schema mismatch')
    needed = {c for _, c, _, _ in TABLES} | {'Main Executable', 'Title and Options', 'Game Flow', 'Frida - Stage', 'CE Select Assets and Hooks', 'CE Options Menus'}
    components = {c['name']: c for c in manifest['components'] if c['name'] in needed}
    if set(components) != needed:
        raise ValueError('The current Studio workspace does not map required C components')
    images = {}
    for name, component in components.items():
        baseline = Path(component['baseline']).read_bytes()
        if digest(baseline) != component['baseline_sha256'] or len(baseline) != component['size']:
            raise ValueError(f'Preserved baseline changed: {name}')
        images[name] = bytearray(baseline)
    for edited in edits['components']:
        name = edited['name']
        if name not in needed:
            continue
        component = components[name]
        for key in ('baseline_sha256', 'size', 'file', 'locator'):
            if edited[key] != component[key]:
                raise ValueError(f'Exported mapping differs: {name}')
        for change in edited['changes']:
            offset = change['offset']
            old, new = bytes.fromhex(change['old']), bytes.fromhex(change['new'])
            if (offset < 0 or not old or len(old) != len(new) or offset + len(old) > len(images[name])
                    or images[name][offset:offset + len(old)] != old):
                raise ValueError(f'Invalid exported byte range: {name}')
            images[name][offset:offset + len(new)] = new
    return manifest, components, images


def plan_import(edits_path):
    started_inputs = input_hashes()
    tables, toolchain = compile_tables()
    reference = json.loads(REFERENCE.read_text(encoding='utf-8'))
    if reference.get('schema') != 1 or set(reference['tables']) != set(tables):
        raise ValueError('Invalid initial C table reference')
    previous = json.loads(APPLIED.read_text(encoding='utf-8')) if APPLIED.exists() else reference
    if previous.get('schema') != 1 or set(previous['tables']) != set(tables):
        raise ValueError('Invalid last C import receipt')
    manifest, components, images = workspace_bytes(edits_path)
    changes = []
    for name, component, address, size in TABLES:
        offset = address - int(components[component]['base'], 16)
        if offset < 0 or offset + size > len(images[component]):
            raise ValueError(f'Table is outside its mapped component: {name}')
        current = bytes(images[component][offset:offset + size])
        before = bytes.fromhex(previous['tables'][name])
        desired = tables[name]
        if len(before) != size:
            raise ValueError(f'Previous table size changed: {name}')
        # A C table unchanged since the last import leaves Ghidra-only edits intact.
        if desired == before:
            continue
        if current not in (before, desired):
            raise ValueError(f'Conflict: {name} changed in both C and Ghidra. Reconcile it before importing.')
        if current != desired:
            changes.append(dict(name=name, component=component, address=f'{address:08X}',
                                old=current.hex(), new=desired.hex()))
    plan = dict(schema=1, inputs=input_hashes(), toolchain=toolchain,
                profile=manifest['profile'], tables={k: v.hex() for k, v in tables.items()}, changes=changes)
    from ce_c_functions import plan_functions
    plan['functions'], function_changes = plan_functions(previous.get('functions', {}).get('regions', {}), components, images)
    changes.extend(function_changes)
    if input_hashes() != started_inputs:
        raise ValueError('C inputs changed during compilation. Retry after saving all source files.')
    PLAN.write_text(json.dumps(plan, indent=2) + '\n', encoding='utf-8')
    print(f'Compiled {len(tables)} C tables and {len(plan["functions"]["symbols"])} MIPS functions; '
          f'{len(changes)} guarded regions. Plan: {PLAN}')
    return plan


def require_synced():
    """The standard disc wrapper refuses silently stale C sources."""
    if not APPLIED.exists():
        raise ValueError('C tables have not been synced. Run python tools/ce_c.py build with Studio open.')
    receipt = json.loads(APPLIED.read_text(encoding='utf-8'))
    if receipt.get('inputs') != input_hashes():
        raise ValueError('C source changed since its Ghidra import. Run python tools/ce_c.py build '
                         'with Studio open.')
    return receipt


def run_studio_script(script, args):
    http = urllib.request.build_opener(urllib.request.ProxyHandler({}))

    def request(endpoint, params=None):
        data = urllib.parse.urlencode(params).encode() if params else None
        with http.open(urllib.request.Request('http://127.0.0.1:8080/' + endpoint, data=data), timeout=20) as response:
            result = json.load(response)
        if result.get('error'):
            raise RuntimeError(str(result['error']))
        return result.get('data', result)

    job = request('project_action', dict(project='BAG2CE_Studio', action='script',
                  script_path=str(Path(os.environ.get('BAG2CE_SCRIPT_ROOT', ROOT)) / 'ghidra/scripts' / script), arguments=json.dumps(args)))
    expected_id = job.get('id')
    while True:
        result = request('project_job')
        if expected_id and result.get('id') != expected_id:
            raise RuntimeError('The Ghidra job changed while compiling C')
        state = result.get('state')
        if state == 'complete':
            print(result.get('log', 'C sync complete'))
            return
        if state in ('failed', 'error', 'cancelled'):
            raise RuntimeError(result.get('error') or result.get('log') or str(result))
        time.sleep(0.5)


def run_studio(build):
    run_studio_script('BAG2CE_CompileC.java', [str(ROOT), 'build' if build else 'sync'])


def build_edited_c():
    """One editor action imports both supported C pipelines before disc generation."""
    from multi_llm import exclusive
    # Keep the complete import/export sequence serialized. The disc wrapper
    # acquires its own locks after this transaction releases them.
    with exclusive(ROOT, 'ghidra'):
        run_studio(False)
        subprocess.run([sys.executable, str(ROOT/'tools/timing_display.py'), '--apply'],
                       cwd=ROOT, check=True)
        run_studio_script('BAG2CE_ExportEdits.java', [str(ROOT)])
    subprocess.run([sys.executable, str(ROOT/'tools/ce_build.py'), 'build'],
                   cwd=ROOT, check=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('command', choices=('compile', 'sync', 'build'))
    parser.add_argument('--edits', type=Path, default=ROOT / 'patches/ghidra/edits.json')
    args = parser.parse_args()
    try:
        if args.command == 'compile':
            plan_import(args.edits)
        elif args.command == 'build':
            build_edited_c()
        else:
            run_studio(False)
    except (ValueError, RuntimeError, OSError, subprocess.CalledProcessError) as error:
        raise SystemExit(str(error)) from error


if __name__ == '__main__':
    main()
