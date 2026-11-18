"""1st Groove label under a 1st Groove character's name on the US VS screen. NEW CE code (2026-11-18).

User request 2026-11-18: "Can you add the "1st Groove" under the characters name on the US vs screen, like it is on
the CSS?" The C is decomp/main_executable/c_build/vs_first_groove.c (what it draws and why); this module compiles it and
installs it in the final executable after the global-data relink (tools/roster.install, after vs_presentation and
frida_hamm_ids). Every word it replaces is guarded by its exact current value.

Room. The executable has no free space, so the code goes where Frida's and Hamm's costume hooks were; since
2026-11-18 (tools/frida_hamm_ids.py) they never match and only pass through to the native table reads:

  80047DDC..80047E8F (45 words, hamm_studio cave, a dead retail function): Hamm's texture/model row hooks
      (80047DDC/DEC/DFC/E0C, 28 words) plus the cave's untouched rest. Their four callers (Scene_LoadStep 80033FB8,
      800340E0, 800343F4 and Frida's ending-model hook 80048554) call Archive_StartRead (8001F5E8) directly, which is
      what the hooks did for every non-Hamm byte. -> Vs_LabelSprite (38 words).
  8004A940..8004A9F7 (46 words): the VS portrait / name helpers with Frida's and Hamm's branches (8004A940 P1 portrait,
      8004A96C P2 portrait, 8004A998 / 8004A9C8 names). Compact native copies (6 words each, the same registers in
      and out) move to the hamm_studio cave 8003ACCC (24 words, Hamm's P2 portrait and name hooks), their four
      callers follow. -> Vs_FirstGroove (42 words).
  800483BC..8004840F (21 words): the rest of the old CE_VsPresentationMode body, NOPs since tools/vs_presentation.py.
      -> Vs_PresentationDraw (21 words), called at 800334B8 instead of CE_VsPresentationMode.

Scene_LoadStep's two name centre lines (80033540 P1 `addiu v0, zero, 0xcc`, 80033928 P2 `addiu t0, zero, 0xcc`)
become halfword loads from the terminator records' spare bytes (800563C0 = 0x63C0(s2) with s2 = 0x80050000;
800564B0 = 0x34(fp) with fp = the P2 name record 8005647C), initialised to 0xCC.

    python tools/vs_first_groove.py      # compile and print the sizes
"""
import struct
import subprocess
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
from ce_c_functions import toolchain

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / 'decomp/main_executable/c_build/vs_first_groove.c'
WORK = ROOT / 'BAG2_build/generated/vs_first_groove'
LABEL_GAP = 1                      # rows between the name's box and the label (select_variants.c LABEL_GAP)
REGIONS = {                        # section -> (start, end)
    'Vs_PresentationDraw': (0x800483BC, 0x80048410),
    'Vs_FirstGroove': (0x8004A940, 0x8004A9F8),
    'Vs_LabelSprite': (0x80047DDC, 0x80047E90),
}
HELPERS = 0x8003ACCC               # compact VS portrait / name helpers, 4 x 6 words (cave end 8003AD2C)
ARCHIVE_START_READ = 0x8001F5E8
NAME_Y = 0xCC
NAME_Y_SLOTS = (0x800563C0, 0x800564B0)
CALLS = {                          # call site -> (current word, new target, link)
    0x80033FB8: (0x0C011F77, ARCHIVE_START_READ, True),    # P1 texture row (was Hamm hook 80047DDC)
    0x800340E0: (0x0C011F7B, ARCHIVE_START_READ, True),    # P2 texture row (80047DEC)
    0x800343F4: (0x0C011F83, ARCHIVE_START_READ, True),    # P2 model row (80047E0C)
    0x80048554: (0x08011F7F, ARCHIVE_START_READ, False),   # P1 model row after Frida's ending check (80047DFC)
    0x8003339C: (0x0C012A50, HELPERS + 0, True),           # P1 VS portrait row (was 8004A940)
    0x8003340C: (0x0C012A5B, HELPERS + 24, True),          # P2 VS portrait row (8004A96C)
    0x80034604: (0x0C012A66, HELPERS + 48, True),          # P1 VS name (8004A998)
    0x80034690: (0x0C012A72, HELPERS + 72, True),          # P2 VS name (8004A9C8)
    0x800334B8: (0x0C0120EB, REGIONS['Vs_PresentationDraw'][0], True),   # was jal CE_VsPresentationMode
}
NAME_Y_LOADS = {                   # Scene_LoadStep: the names' centre line
    0x80033540: (0x240200CC, 0x96420000 | NAME_Y_SLOTS[0] & 0xFFFF),     # lhu v0, 0x63C0(s2)
    0x80033928: (0x240800CC, 0x97C80034),                                 # lhu t0, 0x34(fp)
}
# The compact helpers: the native reads of the old helpers (LoadPortraits [side][id] u16 rows, VsNames [id] pointers),
# same input and output registers; a load is never the last word before the caller's next instruction (each call
# site has a nop after its delay slot as well).
HELPER_WORDS = (
    0x3048001F, 0x00084040, 0x01044021, 0x95040000, 0x03E00008, 0x00000000,  # P1: andi t0,v0,31; sll 1; addu a0; lhu a0
    0x3048001F, 0x00084040, 0x01034021, 0x95040040, 0x03E00008, 0x00000000,  # P2: ... addu v1; lhu a0, 0x40(t0)
    0x3048001F, 0x00084080, 0x01104021, 0x8D030000, 0x03E00008, 0x00000000,  # name P1: sll 2; addu s0; lw v1
    0x3049001F, 0x00094880, 0x01304821, 0x8D280000, 0x03E00008, 0x00000000,  # name P2: t1; lw t0, 0(t1)
)
# Current words of the replaced code (guards): the Hamm row hooks + cave rest, the VS helpers with their Frida and
# Hamm branches, the Hamm P2 portrait / name hooks, the NOPs vs_presentation left.
GUARD_HASHES = {}


def _words(exe, a, n):
    return list(struct.unpack_from(f'<{n}I', exe, 0x800 + a - 0x80010000))


def _put(exe, a, words):
    struct.pack_into(f'<{len(words)}I', exe, 0x800 + a - 0x80010000, *words)


def _j(target, link):
    return (0x0C000000 if link else 0x08000000) | (target >> 2) & 0x3FFFFFF


def symbols():
    import relayout as R
    return dict(g_PrimNext=0x80052E10, g_PackedPlayer=R.linked(0x8008A318), g_SceneDrawFrame=R.linked(0x8008A2DC),
                g_PlayerCommandMode=R.linked(0x8005FBBC), g_OrderingTable=R.linked(0x8006EE88),
                g_VsNameRecord=0x8005638C, CE_VsPresentationMode=0x800483AC)


def compile_code():
    """{section: (address, bytes)} of the three functions at their regions."""
    import roster
    tools = toolchain()
    tool = lambda name: str(tools['gcc']).replace('gcc.exe', name + '.exe')
    WORK.mkdir(parents=True, exist_ok=True)
    obj, elf, script = WORK / 'vs_first_groove.o', WORK / 'vs_first_groove.elf', WORK / 'vs_first_groove.ld'
    flags = [f for f in roster.FLAGS if not f.startswith('-D')] + [f'-DLABEL_GAP_ROWS={LABEL_GAP}']
    subprocess.run([str(tools['gcc']), *flags, '-c', str(SRC), '-o', str(obj)], check=True)
    sections = ''.join(f' .{n} 0x{a:08X} : {{ *(.text.{n}) }}\n' for n, (a, _) in REGIONS.items())
    script.write_text(''.join(f'{k} = 0x{v:08X};\n' for k, v in symbols().items()) + 'SECTIONS {\n' + sections +
                      ' /DISCARD/ : { *(.comment) *(.MIPS.*) *(.reginfo) *(.pdr) *(.gnu.*) *(.note*) *(.data*) '
                      '*(.bss*) *(.rodata*) }\n}\n')
    subprocess.run([tool('ld'), '-T', str(script), '-e', 'Vs_PresentationDraw', str(obj), '-o', str(elf)], check=True)
    out = {}
    for n, (a, end) in REGIONS.items():
        blob = WORK / f'{n}.bin'
        subprocess.run([tool('objcopy'), '-O', 'binary', '-j', '.' + n, str(elf), str(blob)], check=True)
        code = blob.read_bytes()
        if not code or a + len(code) > end:
            raise ValueError(f'{n}: {len(code)} B does not fit {a:08X}..{end:08X}')
        out[n] = (a, code)
    return out


def guard(exe):
    """Every replaced word must be the current build's (Studio + earlier link steps)."""
    for a, (old, _, _) in CALLS.items():
        if _words(exe, a, 1)[0] != old:
            raise ValueError(f'{a:08X}: not the expected call ({_words(exe, a, 1)[0]:08X})')
    for a, (old, _) in NAME_Y_LOADS.items():
        if _words(exe, a, 1)[0] != old:
            raise ValueError(f'{a:08X}: not the retail name centre line')
    if any(_words(exe, *REGIONS['Vs_PresentationDraw'][:1], 21)):
        raise ValueError('800483BC: the old CE_VsPresentationMode body is not NOPs (run after vs_presentation)')
    for a in NAME_Y_SLOTS:
        if any(_words(exe, a, 1)):
            raise ValueError(f'{a:08X}: the terminator record is not zero')
    hooks = _words(exe, 0x80047DDC, 16)
    if [w & 0xFFFF for w in hooks[0::4]] != [134, 136, 138, 138] or [w & 0xFFFF for w in hooks[3::4]] != [46, 47, 48, 48]:
        raise ValueError('80047DDC: not Hamm\'s texture/model row hooks')
    if _words(exe, 0x8004A940, 1)[0] != 0x080120AE or _words(exe, 0x8003ACCC, 1)[0] != 0x304E00DF:
        raise ValueError('8004A940 / 8003ACCC: not the Frida/Hamm VS helpers')


def install(exe):
    """Write the compact helpers, the three functions, the call sites and the name centre lines."""
    guard(exe)
    code = compile_code()
    _put(exe, HELPERS, list(HELPER_WORDS))
    for n, (a, end) in REGIONS.items():
        _put(exe, a, [0] * ((end - a) // 4))            # the rest of each region: no stale hook code
        at, blob = code[n]
        exe[0x800 + at - 0x80010000:0x800 + at - 0x80010000 + len(blob)] = blob
    for a, (_, target, link) in CALLS.items():
        _put(exe, a, [_j(target, link)])
    for a, (_, new) in NAME_Y_LOADS.items():
        _put(exe, a, [new])
    for a in NAME_Y_SLOTS:
        struct.pack_into('<H', exe, 0x800 + a - 0x80010000, NAME_Y)
    return code


if __name__ == '__main__':
    for n, (a, blob) in compile_code().items():
        print(f'{n}: {len(blob) // 4} words at {a:08X} (room {(REGIONS[n][1] - a) // 4})')
