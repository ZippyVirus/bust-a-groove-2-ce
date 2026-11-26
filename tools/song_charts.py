"""A song's own dance chart (NEW CE tool, 2026-11-18). Code: decomp/main_executable/c_build/song_charts.c.

Chart_Load (Game Flow 8009999C) loads g_ChartTable[chart]: one chart per stage. The arcade songs (tools/arcade_songs.py)
each have their own chart, so the final link (tools/relayout.py apply) makes Chart_Load ask ChartFor first:

  patch_chart_load(bodies)  Game Flow 800999A0..800999C0 (9 words, guarded): v0 = g_ChartTable[chart] in the delay slot
                            of jal ChartFor; t6/t7/t3 are set after the call instead of before
  install(exe, files)       the chart row (CHART_SOURCES' charts, 64 bytes each) appended to BUST2.BIN as a row of the
                            file directory, then ChartFor (80048F50, block C), ChartRead (8004BCA8, after XaMap in
                            block A) and ChartTracks (80056BC6, after the XA name template in block D) with the row's
                            directory entry compiled in. The blocks are the XA name strings' freed RAM
                            (tools/xa_track_map.py BLOCKS), cleared by xa_track_map.install, which runs first.

    python tools/song_charts.py       # compile with a dummy row entry and print sizes and the chart list
"""
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))

SRC = ROOT / 'decomp/main_executable/c_build/song_charts.c'
WORK = ROOT / 'BAG2_build/generated/song_charts'
CHART_SOURCES = ('arcade_songs',)          # modules with charts() -> [(logical track, chart bytes)]
SLOT = 64                                   # bytes per chart in the row
CHART_TABLE = 0x8004F280                    # g_ChartTable (main executable data, not moved by the relink)
ARCHIVE_LOAD_ENTRY = 0x8001F6C0
GAME_FLOW = 'Game Flow'
PATCH_AT = 0x800999A0
OLD_WORDS = (0x00007021, 0x3C0F8006, 0x25EB0C80, 0x3C038005, 0x2463F280, 0x00042080, 0x00832021, 0xAFBF0010,
             0x8C820000)
# sw ra, 0x10(sp); sll t0, a0, 2; lui v1, 0x8005; addu v1, v1, t0; jal ChartFor; lw v0, -0xD80(v1);
# move t6, zero; lui t7, 0x8006; addiu t3, t7, 0xC80
NEW_WORDS = lambda chart_for: (0xAFBF0010, 0x00044080, 0x3C038005, 0x00681821, 0x0C000000 | (chart_for >> 2) & 0x3FFFFFF,
                               0x8C62F280, 0x00007021, 0x3C0F8006, 0x25EB0C80)
FLAGS = ['-march=r3000', '-mtune=r3000', '-mabi=32', '-msoft-float', '-mno-abicalls', '-fno-pic', '-G0',
         '-Os', '-std=c11', '-ffreestanding', '-fno-builtin', '-fno-common', '-fno-stack-protector',
         '-fno-unwind-tables', '-fno-asynchronous-unwind-tables', '-ffunction-sections', '-fdata-sections',
         '-Wall', '-Werror']


def regions():
    import xa_track_map as M
    return (('chart_for', M.BLOCKS['C'][0], M.BLOCKS['C'][1], ('.text.ChartFor',)),
            ('chart_read', M.MAP_END, M.BLOCKS['A'][1], ('.text.ChartRead',)),
            ('tracks', M.TEMPLATE_AT + M.TEMPLATE_SIZE, M.TEMPLATE_AT + M.TEMPLATE_SIZE + 18, ('.rodata.ChartTracks',)))


def charts():
    """[(logical track, chart bytes)] in row order; checked: unique tracks 1..223, each chart fits its slot."""
    import importlib
    out = []
    for module in CHART_SOURCES:
        out += importlib.import_module(module).charts()
    tracks = [t for t, _ in out]
    if len(set(tracks)) != len(tracks) or not all(0 < t < 224 for t in tracks):
        raise ValueError(f'chart tracks {tracks}')
    for t, c in out:
        if len(c) > SLOT or len(c) % 2:
            raise ValueError(f'track {t}: a {len(c)}-byte chart')
    if len(out) * SLOT > 2048:
        raise ValueError('the chart row is one sector: at most 32 charts')
    return out


def row_body():
    return b''.join(c.ljust(SLOT, b'\0') for _, c in charts())


def chart_buf():
    """ChartBuf: Song_Ram + 56 in the old g_SaveBackupA BSS slot (Song_Ram uses 4 + the 52-byte tail)."""
    import save_block as S
    import soundtrack_pick as P
    import soundtrack_songs as T
    at = 4 + T.TAIL_SIZE
    if at + SLOT > S.OLD_SIZE:
        raise ValueError('ChartBuf does not fit the old g_SaveBackupA slot after Song_Ram')
    return P.song_ram() + at


def symbols(entry, heat_chart):
    import archive_dir as D
    import roster as R
    import soundtrack_pick as P
    return dict(Song_Pick=P.SONG_PICK, Archive_LoadEntry=ARCHIVE_LOAD_ENTRY, ChartBuf=chart_buf(), HEAT_CHART=heat_chart,
                DIR_WINDOW=D.DIR_START + 4 * R.STAGE_WINDOW, STAGE_WINDOW=R.STAGE_WINDOW, CHART_ENTRY=entry)


def compile_code(entry=0, heat_chart=0x801E5240, work=WORK):
    from ce_c_functions import toolchain
    tc = toolchain()
    tool = lambda name: str(tc['gcc']).replace('gcc.exe', name + '.exe')
    work.mkdir(parents=True, exist_ok=True)
    tracks = [t for t, _ in charts()]
    (work / 'song_charts_table.h').write_text(f'#define CHART_COUNT {len(tracks)}\n#define CHART_TRACK_BYTES '
                                              + ', '.join(map(str, tracks)) + '\n', newline='\n')
    obj, elf, script = work / 'song_charts.o', work / 'song_charts.elf', work / 'song_charts.ld'
    subprocess.run([str(tc['gcc']), *FLAGS, '-I', str(work), '-c', str(SRC), '-o', str(obj)], check=True)
    regs = regions()
    body = ''.join(f' .{n} 0x{lo:08X} : {{ ' + ' '.join(f'*({s})' for s in secs) + ' }\n' for n, lo, _, secs in regs)
    script.write_text(''.join(f'{k} = 0x{v:08X};\n' for k, v in symbols(entry, heat_chart).items()) + 'SECTIONS {\n'
                      + body + ' /DISCARD/ : { *(.comment) *(.MIPS.*) *(.reginfo) *(.pdr) *(.gnu.*) *(.note*) }\n}\n',
                      newline='\n')
    subprocess.run([tool('ld'), '-T', str(script), '-e', 'ChartFor', str(obj), '-o', str(elf)], check=True)
    out = {}
    for n, lo, hi, _ in regs:
        blob = work / f'{n}.bin'
        subprocess.run([tool('objcopy'), '-O', 'binary', '-j', f'.{n}', str(elf), str(blob)], check=True)
        out[n] = blob.read_bytes() if blob.exists() else b''
        if len(out[n]) > hi - lo:
            raise ValueError(f'song_charts: {n} needs {len(out[n])} bytes, room {hi - lo} at {lo:08X}')
    (work / 'song_charts.dis.txt').write_text(subprocess.check_output([tool('objdump'), '-dr', str(elf)], text=True),
                                              newline='\n')
    listing = subprocess.run([tool('nm'), str(elf)], check=True, capture_output=True, text=True).stdout
    syms = {p[2]: int(p[0], 16) & 0xFFFFFFFF for p in (l.split() for l in listing.splitlines()) if len(p) == 3}
    if syms['ChartFor'] != regs[0][1]:
        raise ValueError('ChartFor moved')
    return out, syms


def chart_for_address():
    import xa_track_map as M
    return M.BLOCKS['C'][0]


CHART_LOAD = 0x8009999C


def compiled_chart_load_calls_chart_for(body, base):
    """Chart_Load compiled as C (combat rebalance, decomp/game_flow/match_judge/match_setup.c Chart_Read): its native
    entry is a `j` veneer, and the body it jumps to calls ChartFor before its first `jr ra`. Returns the body's
    address, or None when Chart_Load is not the compiled one."""
    w = struct.unpack_from('<I', body, CHART_LOAD - base)[0]
    if w >> 26 != 2:
        return None
    at = (CHART_LOAD & 0xF0000000) | (w & 0x3FFFFFF) << 2
    call = 0x0C000000 | (chart_for_address() >> 2) & 0x3FFFFFF
    for k in range(0, 0x400, 4):
        if not 0 <= at + k - base < len(body) - 3:
            return None
        v = struct.unpack_from('<I', body, at + k - base)[0]
        if v == call:
            return at
        if v == 0x03E00008:
            return None
    return None


def patch_chart_load(bodies, bases):
    """Rewrite Chart_Load's table read in the relinked Game Flow body (guarded). When Chart_Load is the compiled C
    (combat rebalance), it already calls ChartFor: checked, nothing to patch."""
    base = bases[GAME_FLOW]
    body = bytearray(bodies[GAME_FLOW])
    o = PATCH_AT - base
    if struct.unpack_from('<9I', body, o) != OLD_WORDS:
        if compiled_chart_load_calls_chart_for(bytes(body), base) is not None:
            return
        raise ValueError(f'{PATCH_AT:08X}: not retail Chart_Load\'s table read, nor a compiled Chart_Load that '
                         'calls ChartFor')
    struct.pack_into('<9I', body, o, *NEW_WORDS(chart_for_address()))
    bodies[GAME_FLOW] = bytes(body)


def heat_chart(exe):
    """g_ChartTable[0] in the relinked executable: Heat's own chart, inside the Heat stage overlay's RAM."""
    w = struct.unpack_from('<I', exe, 0x800 + CHART_TABLE - 0x80010000)[0]
    if not 0x801DB1B8 <= w < 0x801F0000:
        raise ValueError(f'g_ChartTable[0] = {w:08X}: not a stage overlay address')
    return w


def install(exe, files):
    """Append the chart row to BUST2.BIN (files['BUST2.BIN'], bytearray) and write the code into the cleared blocks."""
    import archive_dir as D
    import roster as R
    off = lambda a: 0x800 + a - 0x80010000
    data = files['BUST2.BIN']
    count, _ = D.read_header(data)
    D.put_row(data, count, row_body())
    _, rows = D.read_header(data)
    entry = struct.unpack('<I', R.directory_entry(rows, count))[0]
    code, syms = compile_code(entry, heat_chart(exe))
    for n, lo, hi, _ in regions():
        if any(exe[off(lo):off(hi)]):
            raise ValueError(f'song_charts: {lo:08X}..{hi:08X} is not the cleared XA-name block')
        exe[off(lo):off(lo) + len(code[n])] = code[n]
    return dict(syms, chart_row=count, chart_entry=entry)


if __name__ == '__main__':
    code, syms = compile_code()
    for n, lo, hi, _ in regions():
        print(f'{n:10} {lo:08X} {len(code[n]):4} / {hi - lo} B')
    print({k: hex(v) for k, v in syms.items() if k[0].isupper()})
    print('charts:', [(t, len(c)) for t, c in charts()], 'row', len(row_body()), 'B')
