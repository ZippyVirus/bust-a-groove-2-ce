"""Heat's stage (BAG2 stage 0): WIDESCREEN near-plane clipping appended to the stage overlay (NEW CE CODE, 2026-11-18).

    python tools/heat_near_clip.py compile    # compile tools/stage_speed/near_clip.c, write decomp/stage_overlays/heat_near_clip.json
    python tools/heat_near_clip.py            # check the receipt against its source

The clipper (tools/stage_speed/near_clip.c) redraws the stage polygons the PS1 drops or bends near the camera, with
WIDESCREEN on. Heat's overlay has no unreachable code (notes/ws_heat_strike_20261118/runtime/overlay_reach.py), so the
code is appended to the overlay item (BUST2.BIN entry 234, child 0):

  801DB1B8 .. 801E5E3E   retail code and data (0xAC86 bytes)
  801E5E3E .. 801E71A2   retail BSS (0x1364 bytes): now zeros in the file, the DBI header's BSS size 0 (the loader
                         cleared it before; the ports' packages do the same, tools/heat1_stage.py)
  801E71A8 ..            CE_HeatClip_Post and the clipper
The package then ends below PACKAGE_LIMIT (801E9DA4, Gas-O's end, the highest stage package proven safe in VS loading:
docs/PORTING_BAG1.md). Hook (guarded): 801E51F4 in the stage's post-draw callback 801E51EC, retail `jal 801DC2D4`
(the stage's effect pass) -> `jal CE_HeatClip_Post`, which runs that pass and then the clipper.

install() runs in tools/build.py after the Ghidra edits and before the global-data relink (whose overlay scan takes
the DBI size, so it retargets the clipper's executable globals too). The entry is found by its DBI header, not by
number. Evidence: notes/ws_heat_strike_20261118/HANDOFF.md.
"""
import hashlib
import json
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(Path(__file__).resolve().parent))
SOURCE = ROOT / 'tools/stage_speed/near_clip.c'
WORK = ROOT / 'BAG2_build/generated/heat_near_clip'
RECEIPT = ROOT / 'decomp/stage_overlays/heat_near_clip.json'

BASE = 0x801DB1B8                   # stage overlays load here (after the 12-byte DBI_ header)
RETAIL_SIZE, RETAIL_BSS = 0xAC86, 0x1364
CODE = 0x801E71A8                   # first 8-aligned address after the retail BSS (801E71A2)
PACKAGE_LIMIT = 0x801E9DA4          # tools/heat1_stage.PACKAGE_LIMIT
HOOK = 0x801E51F4
EFFECTS = 0x801DC2D4                # the stage's own post-draw effect pass
ENTRY_SYMBOL = 'CE_HeatClip_Post'
ORDER = ('CE_HeatClip_Post', 'CE_NearClip_Stage', 'object', 'box_quiet', 'redraw', 'emit', 'clip', 'plane', 'outcode',
         'rtps', 'gte_rt', 'gte_identity', 'drops', 'clamped')
C_FLAGS = ('-Os', '-march=r3000', '-mtune=r3000', '-mabi=32', '-msoft-float', '-mno-abicalls', '-fno-pic', '-G0',
           '-ffreestanding', '-fno-builtin', '-fno-common', '-fno-jump-tables', '-fno-unwind-tables',
           '-fno-asynchronous-unwind-tables', '-ffunction-sections', '-mno-check-zero-division', '-Wall', '-Werror')


def jal(address):
    return 0x0C000000 | (address >> 2) & 0x3FFFFFF


def source_digest():
    h = hashlib.sha256(SOURCE.read_bytes().replace(b'\r\n', b'\n'))
    h.update(repr((C_FLAGS, CODE, ORDER)).encode())
    return h.hexdigest()


def compile_code():
    """(code bytes linked at CODE, {symbol: address})."""
    from ce_c_functions import toolchain
    from stage_speed import load_delay_hazards
    gcc = toolchain()['gcc']
    tc = {n: gcc.with_name(f'mipsel-none-elf-{n}.exe') for n in ('gcc', 'ld', 'objcopy', 'objdump', 'nm')}
    WORK.mkdir(parents=True, exist_ok=True)
    obj, elf, lds, out = WORK / 'near_clip.o', WORK / 'near_clip.elf', WORK / 'near_clip.ld', WORK / 'near_clip.bin'
    subprocess.run([str(tc['gcc']), *C_FLAGS, '-c', '-o', str(obj), str(SOURCE)], check=True)
    for line in subprocess.check_output([str(tc['objdump']), '-h', str(obj)], text=True).splitlines():
        f = line.split()           # nothing may need installing outside the listed functions
        if len(f) >= 3 and f[0].isdigit() and int(f[2], 16) and not f[1].startswith('.text.') and f[1] not in (
                '.reginfo', '.MIPS.abiflags', '.pdr', '.comment', '.gnu.attributes', '.mdebug.abi32'):
            raise ValueError(f'near_clip.c: section {f[1]} has {int(f[2], 16)} bytes; only functions are installed')
    lds.write_text('SECTIONS {\n  .clip 0x%08X : { %s }\n' % (CODE, ' '.join(f'*(.text.{n})' for n in ORDER)) +
                   '  /DISCARD/ : { *(.text) *(.data) *(.bss) *(.reginfo) *(.MIPS.abiflags) *(.pdr) *(.comment) '
                   '*(.gnu.attributes) *(.mdebug.abi32) }\n}\n')
    subprocess.run([str(tc['ld']), '-T', str(lds), '-e', ENTRY_SYMBOL, '--orphan-handling=error', '-o', str(elf),
                    str(obj)], check=True)
    subprocess.run([str(tc['objcopy']), '-O', 'binary', '-j', '.clip', str(elf), str(out)], check=True)
    code = out.read_bytes()
    syms = {f[2]: int(f[0], 16) & 0xFFFFFFFF for f in (l.split() for l in subprocess.check_output(
        [str(tc['nm']), str(elf)], text=True).splitlines()) if len(f) == 3 and f[2] in ORDER}
    (WORK / 'near_clip.dis.txt').write_text(subprocess.check_output([str(tc['objdump']), '-d', str(elf)], text=True))
    if syms.get(ENTRY_SYMBOL) != CODE:
        raise ValueError(f'{ENTRY_SYMBOL} is not at {CODE:08X}')
    if CODE + len(code) > PACKAGE_LIMIT:
        raise ValueError(f'clipper ends at {CODE + len(code):08X}, past {PACKAGE_LIMIT:08X}')
    hazards = load_delay_hazards(code, CODE)
    if hazards:
        raise ValueError('a register is read right after the load that writes it at ' +
                         ', '.join(f'{a:08X}' for a in hazards))
    return code, syms


def write_receipt(code, syms):
    RECEIPT.write_text(json.dumps(dict(
        schema=1, source='tools/stage_speed/near_clip.c', source_sha256=source_digest(), address=f'{CODE:08X}',
        end=f'{CODE + len(code):08X}', size=len(code), hook=dict(address=f'{HOOK:08X}', old=f'{jal(EFFECTS):08X}',
                                                                 new=f'{jal(CODE):08X}'),
        symbols={k: f'{v:08X}' for k, v in sorted(syms.items(), key=lambda x: x[1])},
        code=code.hex().upper()), indent=2) + '\n', encoding='utf-8', newline='\n')


def receipt():
    data = json.loads(RECEIPT.read_text(encoding='utf-8'))
    if data['source_sha256'] != source_digest():
        raise ValueError('tools/stage_speed/near_clip.c changed since its receipt; run '
                         '`python tools/heat_near_clip.py compile` and commit decomp/stage_overlays/heat_near_clip.json')
    return data


def overlay(dbi):
    """Heat's grown overlay item from the retail-layout one (DBI_ header + body)."""
    size, bss = struct.unpack_from('<II', dbi, 4)
    if dbi[:4] != b'DBI_' or (size, bss) != (RETAIL_SIZE, RETAIL_BSS) or len(dbi) < 12 + size:
        raise ValueError("not Heat's retail-layout stage overlay")
    body = bytearray(dbi[12:12 + size])
    hook = HOOK - BASE
    if struct.unpack_from('<I', body, hook)[0] != jal(EFFECTS):
        raise ValueError(f'{HOOK:08X} is not the retail jal {EFFECTS:08X}')
    data = receipt()
    code = bytes.fromhex(data['code'])
    struct.pack_into('<I', body, hook, jal(CODE))
    body += bytes(CODE - BASE - len(body)) + code
    return b'DBI_' + struct.pack('<II', len(body), 0) + bytes(body)


def install(archive):
    """BUST2.BIN with Heat's stage overlay grown and hooked (in place when its entry has room, else appended)."""
    import hiro_jp as H
    toc = H.table(archive)
    hits = [i for i in range(len(toc)) if (k := H.children(H.entry(archive, toc, i))) and k[0][:4] == b'DBI_'
            and struct.unpack_from('<II', k[0], 4) == (RETAIL_SIZE, RETAIL_BSS)]
    if len(hits) != 1:
        raise ValueError(f"expected one Heat stage entry, found {hits}")
    i = hits[0]
    blob = H.entry(archive, toc, i)
    new = H.with_child(blob, 0, overlay(H.children(blob)[0]))
    out = bytearray(archive)
    room = H.room(toc, i, len(archive))
    if len(new) <= room:
        offset = toc[i][0]
        out[offset:offset + room] = new.ljust(room, b'\0')
    else:
        out.extend(b'\0' * (-len(out) & 0x7FF))
        offset = len(out)
        out.extend(new)
    struct.pack_into('<II', out, 8 + 8 * i, offset, len(new))
    return bytes(out)


if __name__ == '__main__':
    if len(sys.argv) > 1 and sys.argv[1] == 'compile':
        code, syms = compile_code()
        write_receipt(code, syms)
        print(f'near_clip: {len(code)} bytes at {CODE:08X}..{CODE + len(code):08X} (limit {PACKAGE_LIMIT:08X})')
        print({k: hex(v) for k, v in sorted(syms.items(), key=lambda x: x[1])})
    else:
        receipt()
        print('heat_near_clip receipt matches its source')
