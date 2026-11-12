"""The archive directory: 8-byte entries on disc, 4-byte entries in RAM. NEW CE tool (2026-11-02).

notes/character_capacity/DESIGN.md section 4. The retail RAM slot 8005E7F8 (linked 8005FC98), 0xFB0 bytes, is split:

  FREED_START..FREED_END  freed RAM, initialised data loaded with the executable
  DIR_START..DIR_END      RAM_ROWS x 4 bytes, filled at boot by decomp/main_executable/c_build/archive_dir.c

Three things go with that, all applied by the final link (tools/relayout.py apply):
- the code at 8001F454/8001F5E8 is replaced by the compiled C, guarded by the bytes it replaces;
- the image grows past the freed RAM, and the startup clear (80038270) begins after it, because the bytes
  there are data now (a rebuilt executable would have this as its .data);
- the file's header makes room for RAM_ROWS entries: row 0 moves to the end of the file and the header takes its
  place, so no other row moves.

Tools and generators keep using the file's ordinary 8-byte entries. `put_row` adds a row.

    python tools/archive_dir.py        # compile and print sizes
"""
import struct
import subprocess
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
from ce_c_functions import toolchain

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT/'decomp/main_executable/c_build/archive_dir.c'
WORK = ROOT/'BAG2_build/generated/archive_dir'
SLOT_START, SLOT_SIZE = 0x8005FC98, 0xFB0              # 8005E7F8 + relayout.SHIFT
# 501 retail rows + 56 roster records + 11 window rows: tools/roster.py. A roster character's other rows exist only in the
# file's directory; its record writes their location into the window rows when it binds, so the RAM directory stops
# growing with the roster. FILE_ROWS is what the header can hold in row 0's old space.
RAM_ROWS = 568
FREED_START, FREED_END = SLOT_START, SLOT_START + SLOT_SIZE - RAM_ROWS * 4
DIR_START, DIR_END = FREED_END, SLOT_START + SLOT_SIZE
HEADER_BYTES = 8 + RAM_ROWS * 8
HEADER_ROOM = 0x1000 + ((31832 + 2047) & ~2047)        # the header may grow over row 0's old sectors
FILE_ROWS = (HEADER_ROOM - 8) // 8
DIR_SECTORS = (HEADER_BYTES + 2047) // 2048
OPEN, OPEN_END = 0x8001F454, 0x8001F5E8                # retail Archive_OpenToc
READ, READ_END = 0x8001F5E8, 0x8001F69C                # retail Archive_StartRead
STARTUP = 0x80038270
# A relinked executable's image: everything through the freed RAM.
IMAGE_END = (FREED_END + 0x7FF) & ~0x7FF
LIBRARY = dict(strcat=0x8004B55C, CdSearchFile=0x80040FCC, CdControl=0x80043F5C, CdRead=0x80044A6C,
               CdReadSync=0x80044C08, CdPosToInt=0x80040F4C, CdIntToPos=0x80043E0C,
               s_Root=0x800102B4, s_Version=0x800102B8)
FLAGS = ['-march=r3000', '-mtune=r3000', '-mabi=32', '-msoft-float', '-mno-abicalls', '-fno-pic', '-G0',
         '-Os', '-std=c11', '-ffreestanding', '-fno-builtin', '-fno-common', '-fno-stack-protector',
         '-fno-unwind-tables', '-fno-asynchronous-unwind-tables', '-ffunction-sections',
         '-fdata-sections', '-Wall', '-Werror', f'-DDIR_SECTORS={DIR_SECTORS}', f'-DRAM_ROWS={RAM_ROWS}']


def compile_code():
    tools = toolchain()
    tool = lambda name: str(tools['gcc']).replace('gcc.exe', name + '.exe')
    WORK.mkdir(parents=True, exist_ok=True)
    obj, elf, script = WORK/'archive_dir.o', WORK/'archive_dir.elf', WORK/'archive_dir.ld'
    subprocess.run([str(tools['gcc']), *FLAGS, '-c', str(SRC), '-o', str(obj)], check=True)
    symbols = dict(LIBRARY, g_Bust2Loc=0x8005E7D8 + 0x14A0, g_ArchiveDir=DIR_START)
    script.write_text(''.join(f'{k} = 0x{v:08X};\n' for k, v in symbols.items()) + 'SECTIONS {\n'
                      f' .open 0x{OPEN:08X} : {{ *(.text.Archive_OpenToc) }}\n'
                      f' .read 0x{READ:08X} : {{ *(.text.Archive_StartRead) }}\n'
                      ' /DISCARD/ : { *(.comment) *(.MIPS.*) *(.reginfo) *(.pdr) *(.gnu.*) *(.note*) }\n}\n')
    subprocess.run([tool('ld'), '-T', str(script), '-e', 'Archive_OpenToc', str(obj), '-o', str(elf)], check=True)
    out = {}
    for sect in ('.open', '.read'):
        blob = WORK/f'{sect[1:]}.bin'
        subprocess.run([tool('objcopy'), '-O', 'binary', '-j', sect, str(elf), str(blob)], check=True)
        out[sect] = blob.read_bytes()
    listing = subprocess.run([tool('objdump'), '-h', str(obj)], check=True, capture_output=True, text=True).stdout
    for line in listing.splitlines():
        parts = line.split()
        if len(parts) > 2 and parts[0].isdigit() and parts[1].startswith(('.rodata', '.data', '.bss', '.sdata')) \
                and int(parts[2], 16):
            raise ValueError(f'unplaced section {parts[1]} in archive_dir.c')
    if len(out['.open']) > OPEN_END - OPEN or len(out['.read']) > READ_END - READ:
        raise ValueError(f"archive_dir: open {len(out['.open'])} B, read {len(out['.read'])} B: too large")
    return out


def read_header(data):
    """(count, [(offset, size)...]) of a BUST2.BIN."""
    if data[:4] != b'DF2_':
        raise ValueError('not a DF2_ archive')
    count = struct.unpack_from('<I', data, 4)[0]
    return count, [struct.unpack_from('<II', data, 8 + 8 * i) for i in range(count)]


def reserve(data):
    """Make room for the header in a bytearray file: row 0 moves to the end. Idempotent; no other row moves."""
    offset, size = struct.unpack_from('<II', data, 8)
    if offset >= HEADER_ROOM:
        return
    if offset != 0x1000:
        raise ValueError(f'row 0 at {offset:#x}: expected the retail 0x1000')
    count, rows = read_header(data)
    limit = 0x1000 + ((size + 2047) & ~2047)
    if limit != HEADER_ROOM or any(o < limit and i for i, (o, _) in enumerate(rows)):
        raise ValueError('row 0 does not cover the room the directory needs')
    end = (len(data) + 2047) & ~2047
    moved = bytes(data[offset:offset + size])
    data += bytes(end - len(data)) + moved + bytes((-size) % 2048)
    struct.pack_into('<I', data, 8, end)
    data[8 + 8 * count:HEADER_ROOM] = bytes(HEADER_ROOM - 8 - 8 * count)


def compact(data):
    """Close the gaps between rows of a bytearray file. NEW CE code (2026-11-12). Returns the sectors removed.

    A generator that grows a row writes the new body at the end of the file and leaves the old sectors where
    they were (put_row, tools/hiro_jp.py, the port builders), so a built archive carries sectors that no
    directory entry covers: 13,206 of 53,619 on 2026-11-12, where retail has none. The game reads the archive
    only through the directory (Archive_StartRead, a row's whole sector span), so it cannot reach them.
    Rows keep their order and every byte of their sector span; only their offsets change. Rows that share an
    offset stay shared. Run it after reserve() and before anything stores a row's sector: tools/roster.py
    writes directory entries into its records."""
    reserve(data)
    count, rows = read_header(data)
    out = bytearray(data[:HEADER_ROOM])
    placed, old_end = {}, HEADER_ROOM
    for offset, size, row in sorted((offset, size, row) for row, (offset, size) in enumerate(rows) if size):
        span = (size + 2047) & ~2047
        if offset % 2048 or offset < HEADER_ROOM:
            raise ValueError(f'row {row}: offset {offset:#x} is not a sector past the header')
        if offset in placed:                                  # an alias of the row just placed
            if span > placed[offset][1]:
                raise ValueError(f'row {row}: shares offset {offset:#x} with a shorter row')
        elif offset < old_end:
            raise ValueError(f'row {row}: offset {offset:#x} overlaps the row before it')
        else:
            body = bytes(data[offset:offset + span])
            placed[offset] = (len(out), span)
            out += body + bytes(span - len(body))             # a last row may stop short of its sector
            old_end = offset + span
        struct.pack_into('<I', out, 8 + 8 * row, placed[offset][0])
    removed = (((len(data) + 2047) & ~2047) - len(out)) // 2048
    data[:] = out
    return removed


def put_row(data, row, body):
    """Write body as `row` at the end of a bytearray file, extending the count."""
    if row >= FILE_ROWS:
        raise ValueError(f'row {row}: the file directory holds {FILE_ROWS} rows')
    reserve(data)
    end = (len(data) + 2047) & ~2047
    data += bytes(end - len(data)) + body + bytes((-len(body)) % 2048)
    struct.pack_into('<II', data, 8 + 8 * row, end, len(body))
    if struct.unpack_from('<I', data, 4)[0] <= row:
        struct.pack_into('<I', data, 4, row + 1)


def check_limits(data):
    """The file must fit the RAM directory's formats."""
    count, rows = read_header(data)
    if count > FILE_ROWS:
        raise ValueError(f'{count} rows: the file directory holds {FILE_ROWS}')
    if len(data) // 2048 > 0xFFFF:
        raise ValueError('BUST2.BIN is past 65,535 sectors, the RAM directory sector field')
    for i, (offset, size) in enumerate(rows):
        if offset % 2048 or size > 0xFFFF0:
            raise ValueError(f'row {i}: offset {offset:#x} size {size} does not fit the RAM directory')


def install_code(exe):
    """Replace the two routines in the relinked executable image (with its 0x800 header)."""
    off = lambda a: 0x800 + a - 0x80010000
    if struct.unpack_from('<I', exe, off(OPEN))[0] != 0x27BDEF68:     # addiu sp, sp, -0x1098
        raise ValueError('8001F454 is not the retail Archive_OpenToc')
    if struct.unpack_from('<I', exe, off(READ))[0] >> 16 != 0x27BD:
        raise ValueError('8001F5E8 is not the retail Archive_StartRead')
    code = compile_code()
    exe[off(OPEN):off(OPEN_END)] = code['.open'] + bytes(OPEN_END - OPEN - len(code['.open']))
    exe[off(READ):off(READ_END)] = code['.read'] + bytes(READ_END - READ - len(code['.read']))
    # the startup clear: lui v0, 0x8006 / addiu v0, v0, -0x880 (8005F780, relinked)
    words = struct.unpack_from('<2I', exe, off(STARTUP))
    if words != (0x3C028006, 0x2442F780):
        raise ValueError(f'startup clear is {words[0]:08X} {words[1]:08X}')
    hi = (FREED_END + 0x8000) >> 16
    struct.pack_into('<2I', exe, off(STARTUP), 0x3C020000 | hi, 0x24420000 | (FREED_END - (hi << 16)) & 0xFFFF)


if __name__ == '__main__':
    print({k: len(v) for k, v in compile_code().items()}, 'room', OPEN_END - OPEN, READ_END - READ,
          f'directory {DIR_START:08X}..{DIR_END:08X}, freed {FREED_START:08X}..{FREED_END:08X}, image end {IMAGE_END:08X}')
