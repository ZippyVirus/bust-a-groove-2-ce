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

2026-11-27 (NEW CE, notes/disc_71min_20261127/HANDOFF.md):
- package_disc() makes the DISC copies (tools/build.py writes them to BAG2_build/candidate/disc/ and the image uses
  them; files/ stays uncompressed for every tool, test and Studio): compress() stores rows LZB-compressed (tools/lzb.py;
  decoded in place by archive_dir.c's Archive_PollRead) when that saves a sector, the file directory marking them with
  size bit 31; the roster records' directory entries are remapped to the compressed rows; the disc executable gets the
  disc file's RAM directory. row_bytes() reads a row decompressed; expanded() decodes a whole compressed file.
- bake() writes the RAM directory into the executable at the end of the final link, so the game no longer reads the
  file directory at boot (Archive_OpenToc only finds BUST2.BIN); the image covers the directory and the startup clear
  begins after it.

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
POLL, POLL_END = 0x8001F69C, 0x8001F6C0                # retail Archive_PollRead (now a jump into .open)
STARTUP = 0x80038270
# A relinked executable's image: everything through the RAM directory, which is baked into it (2026-11-27).
IMAGE_END = (DIR_END + 0x7FF) & ~0x7FF
COMPRESSED = 0x80000000                                # file directory size flag: the row is LZB-compressed
MAX_ROW = 0x7FFF0                                      # RAM size16 keeps bit 15 for the flag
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
                      f' .open 0x{OPEN:08X} : {{ *(.text.Archive_OpenToc) *(.ce.Archive_Path) *(.text.Lzb_DecodeAsm)'
                      f' *(.text.Archive_PollRead) *(.ce.Archive_Pending) }}\n'
                      f' .read 0x{READ:08X} : {{ *(.text.Archive_StartRead) }}\n'
                      f' .poll 0x{POLL:08X} : {{ *(.text.Archive_PollJump) }}\n'
                      ' /DISCARD/ : { *(.comment) *(.MIPS.*) *(.reginfo) *(.pdr) *(.gnu.*) *(.note*) }\n}\n')
    subprocess.run([tool('ld'), '-T', str(script), '-e', 'Archive_OpenToc', str(obj), '-o', str(elf)], check=True)
    out = {}
    for sect in ('.open', '.read', '.poll'):
        blob = WORK/f'{sect[1:]}.bin'
        subprocess.run([tool('objcopy'), '-O', 'binary', '-j', sect, str(elf), str(blob)], check=True)
        out[sect] = blob.read_bytes()
    listing = subprocess.run([tool('objdump'), '-h', str(obj)], check=True, capture_output=True, text=True).stdout
    for line in listing.splitlines():
        parts = line.split()
        if len(parts) > 2 and parts[0].isdigit() and parts[1].startswith(('.rodata', '.data', '.bss', '.sdata')) \
                and int(parts[2], 16):
            raise ValueError(f'unplaced section {parts[1]} in archive_dir.c')
    # The R3000 does not forward a load to the next instruction; unicorn tests cannot see that (2026-11-27: a missing
    # nop between `lw ra` and `jr ra` in Archive_PollRead returned into itself and leaked the stack on hardware/DuckStation).
    from stage_speed import load_delay_hazards
    for sect, at in (('.open', OPEN), ('.read', READ), ('.poll', POLL)):
        bad = load_delay_hazards(out[sect], at)
        if bad:
            raise ValueError(f'archive_dir {sect}: load-delay hazards at {[f"{a:08X}" for a in bad]}')
    if len(out['.open']) > OPEN_END - OPEN or len(out['.read']) > READ_END - READ or len(out['.poll']) > POLL_END - POLL:
        raise ValueError(f"archive_dir: open {len(out['.open'])} B, read {len(out['.read'])} B, "
                         f"poll {len(out['.poll'])} B: too large")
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


def ram_entry(offset, size):
    """A row's 4-byte RAM directory entry from its 8-byte file entry (size bit 31 = compressed -> size16 bit 15)."""
    flag, size = size >> 31, size & ~COMPRESSED
    if offset % 2048 or offset >> 11 > 0xFFFF or size > MAX_ROW:
        raise ValueError(f'offset {offset:#x} size {size} does not fit the RAM directory')
    return struct.pack('<HH', offset >> 11, ((size + 15) >> 4) | flag << 15)


def row_bytes(data, row):
    """A row's bytes as the game sees them after its read: decompressed when the file stores it compressed."""
    import lzb
    offset, size = struct.unpack_from('<II', data, 8 + 8 * row)
    if not size & COMPRESSED:
        return bytes(data[offset:offset + size])
    size &= ~COMPRESSED
    return lzb.decode(bytes(data[offset:offset + ((size + 2047) & ~2047)]), (size + 15) & ~15)[:size]


_EXPANDED = {}


def expanded(data):
    """The archive with every compressed row decoded (flag cleared), rows laid out in their order: the same rows and
    contents tools and tests saw before 2026-11-27, at other offsets. Uncompressed data comes back as is. Cached."""
    import hashlib, lzb
    count, rows = read_header(data)
    if not any(size & COMPRESSED for _, size in rows):
        return bytes(data)
    key = hashlib.sha256(data).hexdigest()
    if key in _EXPANDED:
        return _EXPANDED[key]
    order = sorted({(offset, size) for offset, size in rows if size})
    packed = [(o, s) for o, s in order if s & COMPRESSED]
    plain = lzb.decode_many([(bytes(data[o:o + (((s & ~COMPRESSED) + 2047) & ~2047)]), ((s & ~COMPRESSED) + 15) & ~15)
                             for o, s in packed])
    decoded = {k: v[:k[1] & ~COMPRESSED] for k, v in zip(packed, plain)}
    out = bytearray(data[:HEADER_ROOM])
    where = {}
    for offset, size in order:
        body = decoded.get((offset, size)) or bytes(data[offset:offset + size])
        where[offset, size] = (len(out), size & ~COMPRESSED)
        out += body + bytes((-len(body)) % 2048)
    for row, (offset, size) in enumerate(rows):
        if size:
            struct.pack_into('<II', out, 8 + 8 * row, *where[offset, size])
    _EXPANDED[key] = bytes(out)
    return _EXPANDED[key]


def compress(data):
    """LZB-compress every row of a bytearray file that saves a sector. NEW CE code (2026-11-27). Returns the sectors
    saved. Rows keep their order and row numbers; rows that share an offset stay shared (compressed once). A stored row
    occupies only its own sectors, but the game still reads the row's whole uncompressed sector span (archive_dir.c),
    so the file ends with enough zero sectors that no span runs past it. Run after compact(), before anything stores a
    row's sector (tools/roster.py)."""
    import lzb
    reserve(data)
    count, rows = read_header(data)
    order = sorted({(offset, size) for offset, size in rows if size})
    for offset, size in order:
        if size & COMPRESSED:
            raise ValueError(f'row at {offset:#x} is already compressed')
        if size > MAX_ROW:
            raise ValueError(f'row at {offset:#x}: {size} bytes, more than {MAX_ROW:#x}')
    bodies = [bytes(data[o:o + s]) for o, s in order]
    # The PS1 decodes to the RAM directory's size, (size + 15) & ~15, so a row is encoded zero-padded to that length.
    # (The bytes past a row's end were never defined: the read always fills whole sectors.)
    stored = lzb.encode_many([b + bytes((-len(b)) % 16) for b in bodies])
    out = bytearray(data[:HEADER_ROOM])
    where, end_needed = {}, 0
    for (offset, size), body, packed in zip(order, bodies, stored):
        at = len(out)
        if packed is not None:
            out += packed + bytes((-len(packed)) % 2048)
            where[offset, size] = (at, size | COMPRESSED)
        else:
            out += body + bytes((-len(body)) % 2048)
            where[offset, size] = (at, size)
        end_needed = max(end_needed, at + ((size + 2047) & ~2047))
    out += bytes(max(0, end_needed - len(out)))       # every row's read span stays inside the file
    for row, (offset, size) in enumerate(rows):
        if size:
            struct.pack_into('<II', out, 8 + 8 * row, *where[offset, size])
    saved = (len(data) - len(out)) // 2048
    data[:] = out
    return saved


def bake(exe, data):
    """Write the RAM directory of the final file into the relinked executable image (with its 0x800 header): its first
    RAM_ROWS rows, as Archive_OpenToc copied them before 2026-11-27. Rows past them exist only in the file; a roster
    record writes their entries into the window rows when it binds (tools/roster.py)."""
    count, rows = read_header(data)
    table = bytearray((DIR_END - DIR_START))
    for i, (offset, size) in enumerate(rows[:RAM_ROWS]):
        if size:
            table[4 * i:4 * i + 4] = ram_entry(offset, size)
    at = 0x800 + DIR_START - 0x80010000
    if len(exe) < at + len(table):
        raise ValueError('the executable image does not cover the RAM directory')
    exe[at:at + len(table)] = table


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
        if offset % 2048 or size & ~COMPRESSED > MAX_ROW:
            raise ValueError(f'row {i}: offset {offset:#x} size {size} does not fit the RAM directory')


def install_code(exe):
    """Replace the three routines in the relinked executable image (with its 0x800 header)."""
    off = lambda a: 0x800 + a - 0x80010000
    if struct.unpack_from('<I', exe, off(OPEN))[0] != 0x27BDEF68:     # addiu sp, sp, -0x1098
        raise ValueError('8001F454 is not the retail Archive_OpenToc')
    if struct.unpack_from('<I', exe, off(READ))[0] >> 16 != 0x27BD:
        raise ValueError('8001F5E8 is not the retail Archive_StartRead')
    if struct.unpack_from('<2I', exe, off(POLL)) != (0x27BDFFE0, 0x24040001):    # addiu sp,-0x20 / li a0,1
        raise ValueError('8001F69C is not the retail Archive_PollRead')
    code = compile_code()
    exe[off(OPEN):off(OPEN_END)] = code['.open'] + bytes(OPEN_END - OPEN - len(code['.open']))
    exe[off(READ):off(READ_END)] = code['.read'] + bytes(READ_END - READ - len(code['.read']))
    exe[off(POLL):off(POLL_END)] = code['.poll'] + bytes(POLL_END - POLL - len(code['.poll']))
    # the startup clear: lui v0, 0x8006 / addiu v0, v0, -0x880 (8005F780, relinked)
    words = struct.unpack_from('<2I', exe, off(STARTUP))
    if words != (0x3C028006, 0x2442F780):
        raise ValueError(f'startup clear is {words[0]:08X} {words[1]:08X}')
    hi = (DIR_END + 0x8000) >> 16          # 2026-11-27: the baked RAM directory is data too
    struct.pack_into('<2I', exe, off(STARTUP), 0x3C020000 | hi, 0x24420000 | (DIR_END - (hi << 16)) & 0xFFFF)


if __name__ == '__main__':
    print({k: len(v) for k, v in compile_code().items()}, 'room', OPEN_END - OPEN, READ_END - READ,
          f'directory {DIR_START:08X}..{DIR_END:08X}, freed {FREED_START:08X}..{FREED_END:08X}, image end {IMAGE_END:08X}')


def package_disc(exe, data):
    """(disc executable, disc BUST2.BIN, report) from the final relinked pair. NEW CE (2026-11-27).

    Rows keep their numbers; compress() moves and shrinks them. The roster records are the only stored copies of row
    entries (their header's stage entry and their blocks into the RAM directory's window rows, tools/roster.py), so each
    entry they hold is replaced by the same row's entry in the compressed file. The executable's baked RAM directory is
    rebuilt for the compressed file. Nothing else changes."""
    import roster
    exe, data = bytearray(exe), bytearray(data)
    count, old_rows = read_header(data)
    before = len(data) // 2048
    compress(data)
    _, new_rows = read_header(data)
    remap = {}
    for (oo, os_), (no, ns) in zip(old_rows, new_rows):
        if os_:
            old, new = ram_entry(oo, os_), ram_entry(no, ns)
            if remap.setdefault(old, new) != new:
                raise ValueError(f'entry {old.hex()} maps to two rows')
    patched = 0
    for r in range(roster.RECORD_FIRST_ROW, roster.RECORD_FIRST_ROW + roster.RECORD_ROWS):
        if r >= count or not new_rows[r][1]:
            continue
        offset, size = new_rows[r]
        if size & COMPRESSED:
            raise ValueError(f'record row {r} was compressed')
        rec = bytearray(data[offset:offset + size])
        head, blocks = roster.parse_record(bytes(rec))
        if head['has_stage'] and head['stage'] != bytes(4):
            rec[0:4] = remap[bytes(rec[0:4])]
            patched += 1
        p = struct.calcsize(roster.HEADER)
        for side in (0, 1):
            for dest, block in blocks[side]:
                length = len(block)
                if DIR_START <= dest < DIR_END:
                    if dest % 4 or length % 4:
                        raise ValueError(f'record row {r}: unaligned directory block')
                    for k in range(p + 6, p + 6 + length, 4):
                        rec[k:k + 4] = remap[bytes(rec[k:k + 4])]
                        patched += 1
                p += (6 + length + 3) & ~3
        data[offset:offset + size] = rec
    check_limits(data)
    bake(exe, data)
    return bytes(exe), bytes(data), dict(sectors_before=before, sectors_after=len(data) // 2048,
                                         compressed_rows=sum(1 for _, s in new_rows if s & COMPRESSED),
                                         record_entries_remapped=patched)
