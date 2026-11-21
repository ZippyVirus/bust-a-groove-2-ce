"""Sound Options > SOUNDTRACK, resident half: the per-scene song choice and the save tail. NEW CE tool (2026-11-18).

Compiles decomp/main_executable/c_build/soundtrack_pick.c against linked addresses and installs it in the relinked
executable (tools/relayout.py apply, after roster.install). Homes and evidence: notes/soundtrack_menu_20261118/SPACE.md.
Every word it replaces is guarded by its expected bytes:

  8002ECF0..8002ED47  the retired soundtrack stub (patches/soundtrack_select.patch, as the relink leaves it) ->
                      Song_XaHook (entered from the Frida XA hook's `j 8002ECF0`), Song_SceneEntry, Song_LoadMerge,
                      and the word Song_Api at 8002ED44 (the address of Song_Ram, for overlays)
  8002EF8C..8002EFCF  the old CampaignRoutePristine bytes (moved to 8004F41C) -> Song_TailPack
  8004BEB4..8004BF2B  dead PsyQ LIBAPI _patch_pad -> Song_Pick
  8004BF2C..8004BF9B  dead PsyQ LIBAPI _remove_ChgclrPAD -> the rest of Song_Pick (Song_Table held 16 entries here
                      until 2026-11-18)
  8001F720..8001F7DF  block B of tools/xa_track_map.py: the XA name strings BUST2E19..E24 and the retail dead code
                      after them (hamm_studio CAVES) -> Song_Table (42 entries with every arcade song: 3 bytes each and
                      the end key, 127 bytes)
  80023A64            MemCard_Save: move v0, a1 -> jal Song_TailPack
  80023D44..80023D74  the card load's copy loop (bypassed since the save relink) -> the tail unpack
  8002436C, 80025040  the merge autosaves' jal 80023E90 -> jal Song_LoadMerge
  80033324            Scene_LoadStep's first word: j Roster_SceneEntry -> j Song_SceneEntry
Song_Ram is the old g_SaveBackupA slot in BSS (Studio 80060900 + relayout.SHIFT): the instance moved to 80052CE0.

    python tools/soundtrack_pick.py      # compile and print sizes
"""
import hashlib
import struct
import subprocess
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / 'decomp/main_executable/c_build/soundtrack_pick.c'
WORK = ROOT / 'BAG2_build/generated/soundtrack_pick'
RAND = 0x8004B5DC                         # BIOS rand stub: li t2, 0xA0; jr t2; li t1, 0x2F
RAND_WORDS = (0x240A00A0, 0x01400008, 0x2409002F)
# (name, start, end, sections); a section list's first entry starts the region
REGIONS = (('stub', 0x8002ECF0, 0x8002ED44, ('.text.Song_XaHook', '.text.Song_SceneEntry')),
           ('api', 0x8002ED44, 0x8002ED48, ('.rodata.Song_Api',)),
           ('route', 0x8002EF8C, 0x8002EFD0, ('.text.Song_TailPack', '.text.Song_LoadMerge')),   # LoadMerge since 2026-11-19
           ('old_save', 0x8004F650, 0x8004F6D4, ('.text.Song_Walk',)),
           ('libapi', 0x8004BEB4, 0x8004BF9C, ('.text.Song_Pick', '.text.Song_StageClear')),
           ('table', 0x8001F720, 0x8001F7DE, ('.rodata.Song_Table',)))   # XA name strings' freed block B (2026-11-18/19)
# The block's last two bytes, 8001F7DE/DF, are the VERSUS CPU state (select_variants.h VERSUS_CPU, 2026-11-19): zero in
# the image, written only at run time by the select, so the table must end before them.
SONG_PICK = 0x8004BEB4                    # roster.c calls it from Roster_StageLoad (tools/roster.py symbols)
SONG_STAGE_CLEAR = 0x8004BF60             # GameFlow_FinishMatch calls it on a one-player win (debug_match.c)
GAME_TYPE = 0x8005E6A4                    # g_GameType (Studio address; linked by relayout.linked)
SONG_API = 0x8002ED44
SITES = {   # address: (expected word, description)
    0x80023A64: (0x00A01021, 'MemCard_Save: move v0, a1'),
    0x8002436C: (0x0C008FA4, 'AUTO SAVE ON merge: jal 80023E90'),
    0x80025040: (0x0C008FA4, 'state-32 merge: jal 80023E90'),
}
LOAD_COPY = 0x80023D44                    # 13 words, ending before 80023D78 (move v0, zero)
LOAD_COPY_WORDS = (0x08008F5E, 0x00000000, 0x8C88000C, 0xAC450000, 0xAC460004, 0xAC470008, 0xAC48000C,
                   0x24840010, 0x1483FFF6, 0x24420010, 0x8C830000, 0x00000000, 0xAC430000)
SCENE_LOAD = 0x80033324
FLAGS = ['-march=r3000', '-mtune=r3000', '-mabi=32', '-msoft-float', '-mno-abicalls', '-fno-pic', '-G0',
         '-Os', '-std=c11', '-ffreestanding', '-fno-builtin', '-fno-common', '-fno-stack-protector',
         '-fno-unwind-tables', '-fno-asynchronous-unwind-tables', '-ffunction-sections', '-fdata-sections',
         '-mno-check-zero-division', '-Wall', '-Werror']


def song_ram():
    """Linked address of Song_Ram: the old g_SaveBackupA slot, which the relink leaves unused."""
    import relayout as R
    import save_block as S
    a = next(s for s in S.INSTANCES if s.name == 'g_SaveBackupA')
    if not R.BSS_START <= a.old < R.DIRCACHE or a.new == a.old:
        raise ValueError('g_SaveBackupA is no longer a moved BSS instance')
    import soundtrack_songs as T
    if 4 + T.TAIL_SIZE > S.OLD_SIZE:
        raise ValueError('Song_Ram does not fit the old instance slot')
    return a.old + R.SHIFT


def symbols(roster_scene_entry):
    import relayout
    return dict(Song_Ram=song_ram(), rand=RAND, Roster_SceneEntry=roster_scene_entry, GAME_TYPE=relayout.linked(GAME_TYPE))


def j(op, target):
    return op << 26 | (target >> 2) & 0x3FFFFFF


def compile_code(roster_scene_entry=0x80000000, registry=None, work=WORK):
    """({region name: bytes}, {symbol: address}). roster_scene_entry: where Song_SceneEntry continues."""
    from ce_c_functions import toolchain
    import soundtrack_songs as T
    tc = toolchain()
    tool = lambda name: str(tc['gcc']).replace('gcc.exe', name + '.exe')
    work.mkdir(parents=True, exist_ok=True)
    (work / 'soundtrack_table.h').write_text(T.table_header(T.load(registry)), newline='\n')
    obj, elf, script = work / 'soundtrack_pick.o', work / 'soundtrack_pick.elf', work / 'soundtrack_pick.ld'
    subprocess.run([str(tc['gcc']), *FLAGS, '-I', str(work), '-c', str(SRC), '-o', str(obj)], check=True)
    body = ''.join(f' .{n} 0x{lo:08X} : {{ ' + ' '.join(f'*({s})' for s in secs) + ' }\n'
                   for n, lo, _, secs in REGIONS)
    script.write_text(''.join(f'{k} = 0x{v:08X};\n' for k, v in symbols(roster_scene_entry).items())
                      + 'SECTIONS {\n' + body
                      + ' /DISCARD/ : { *(.comment) *(.MIPS.*) *(.reginfo) *(.pdr) *(.gnu.*) *(.note*) }\n}\n',
                      newline='\n')
    subprocess.run([tool('ld'), '-T', str(script), '-e', 'Song_Pick', str(obj), '-o', str(elf)], check=True)
    out = {}
    for n, lo, hi, _ in REGIONS:
        blob = work / f'{n}.bin'
        subprocess.run([tool('objcopy'), '-O', 'binary', '-j', f'.{n}', str(elf), str(blob)], check=True)
        out[n] = blob.read_bytes() if blob.exists() else b''
        if len(out[n]) > hi - lo:
            raise ValueError(f'soundtrack_pick: {n} needs {len(out[n])} bytes, room {hi - lo} at {lo:08X}')
    (work / 'soundtrack_pick.dis.txt').write_text(subprocess.check_output([tool('objdump'), '-dr', str(elf)],
                                                                          text=True), newline='\n')
    listing = subprocess.run([tool('nm'), str(elf)], check=True, capture_output=True, text=True).stdout
    syms = {p[2]: int(p[0], 16) & 0xFFFFFFFF for p in (l.split() for l in listing.splitlines()) if len(p) == 3}
    if (syms['Song_Pick'] != SONG_PICK or syms['Song_Api'] != SONG_API or syms['Song_XaHook'] != 0x8002ECF0
            or syms['Song_StageClear'] != SONG_STAGE_CLEAR):
        raise ValueError('soundtrack_pick: Song_Pick / Song_Api / Song_XaHook / Song_StageClear moved')
    return out, syms


def unpack_words(ram):
    """The card load's tail unpack at 80023D44 (13 words; s0 = the checked record; falls into 80023D78)."""
    import soundtrack_songs as T
    hi, lo = (ram + 0x8000) >> 16, ram & 0xFFFF
    T0, T1, T2, T3, T4, S0 = 8, 9, 10, 11, 12, 16
    i = lambda op, rs, rt, imm: op << 26 | rs << 21 | rt << 16 | (imm & 0xFFFF)
    return (i(0x0F, 0, T0, hi), i(0x09, T0, T0, lo), i(0x24, T0, T1, 0), i(0x09, S0, T3, 0x94),
            i(0x05, T1, 0, 7),                      # bnez t1, +7 -> the flag clear (80023D74)
            i(0x09, T0, T2, T.TAIL_SIZE),
            i(0x23, T3, T4, 0), i(0x09, T3, T3, 4), i(0x2B, T0, T4, 4), i(0x09, T0, T0, 4),
            i(0x05, T0, T2, -5 & 0xFFFF),           # bne t0, t2, 80023D5C
            0,
            i(0x28, T2, 0, -T.TAIL_SIZE))           # sb zero, -TAIL_SIZE(t2): the merge flag


def check_region(exe, name, lo, hi):
    off = 0x800 + lo - 0x80010000
    digest = hashlib.sha256(bytes(exe[off:off + hi - lo])).hexdigest()
    if digest != REGION_SHA[name]:
        raise ValueError(f'soundtrack_pick: {lo:08X}..{hi - 1:08X} ({name}) holds unexpected bytes ({digest})')


# sha256 of each region before install (the relinked candidate of 8eeb041; see SPACE.md for what they hold).
REGION_SHA = {
    'stub': 'b05b3688f4c57b7fb5396269379771ba5f0f2ad8c504084f83dd5da6ae759d83',      # soundtrack_select.patch stub
    'api': 'df3f619804a92fdb4057192dc43dd748ea778adc52bc498ce80524c014b81119',       # its last word (nop)
    'route': '6f776bb01e849d9561fa0fcfb85598249274e26a8031e5824ca2092fd05c0841',     # old CampaignRoutePristine
    'old_save': 'b02fa903fc6021734d51d03336894190dff557c82c5fbe002d2d943047f69b99',  # old g_Save default image
    'libapi': '66c4a74028b8da10546d2b5e2270f7237761ea0e9baa33fbecc4313b04937f53',    # _patch_pad + _remove_ChgclrPAD
    'table': __import__('hashlib').sha256(bytes(0xBE)).hexdigest(),                    # cleared by xa_track_map.install
}


def install(exe, roster_entries):
    """Write the code and the hooks into the relinked executable image."""
    off = lambda a: 0x800 + a - 0x80010000
    word = lambda a: struct.unpack_from('<I', exe, off(a))[0]
    put = lambda a, w: struct.pack_into('<I', exe, off(a), w)
    rse = roster_entries['Roster_SceneEntry']
    code, syms = compile_code(rse)
    for n, lo, hi, _ in REGIONS:
        check_region(exe, n, lo, hi)
    if struct.unpack_from('<3I', exe, off(RAND)) != RAND_WORDS:
        raise ValueError(f'{RAND:08X}: not the BIOS rand stub')
    for a, (w, why) in SITES.items():
        if word(a) != w:
            raise ValueError(f'soundtrack_pick: {a:08X} ({why}) holds {word(a):08X}')
    if struct.unpack_from('<13I', exe, off(LOAD_COPY)) != LOAD_COPY_WORDS:
        raise ValueError(f'soundtrack_pick: {LOAD_COPY:08X} is not the bypassed card-load copy loop')
    if word(SCENE_LOAD) != j(2, rse):
        raise ValueError(f'soundtrack_pick: Scene_LoadStep does not start with j Roster_SceneEntry ({word(SCENE_LOAD):08X})')
    for n, lo, hi, _ in REGIONS:
        exe[off(lo):off(hi)] = code[n].ljust(hi - lo, b'\0')
    put(0x80023A64, j(3, syms['Song_TailPack']))
    put(0x8002436C, j(3, syms['Song_LoadMerge']))
    put(0x80025040, j(3, syms['Song_LoadMerge']))
    struct.pack_into('<13I', exe, off(LOAD_COPY), *unpack_words(song_ram()))
    put(SCENE_LOAD, j(2, syms['Song_SceneEntry']))
    return syms


if __name__ == '__main__':
    code, syms = compile_code()
    for n, lo, hi, _ in REGIONS:
        print(f'{n:10} {lo:08X} {len(code[n]):4} / {hi - lo} B')
    print({k: hex(v) for k, v in syms.items() if k.startswith('Song')}, 'Song_Ram', hex(song_ram()))
