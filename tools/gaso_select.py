"""Gas-O's select-screen pieces: compile decomp/gaso/select/gaso_select.c and plan its Studio edits.

The C is the source; this compiles it with the PSn00bSDK GCC at 800A8DA0, splits the supplied
label TIM (tools/assets/gaso/select_name.tim) into the two parts the routine uploads, and lists
guarded byte changes (old bytes must still be zero / the current instructions):

  CE Select Assets and Hooks
    800A8260  Gaso_SelectSetup (zero padding 800A8260..800A82F8 between Hamm's helpers and the
              RANDOM helper, no references into it; 800A8D9C.. is CE_DebugSelect_Update's C room)
    800A8A60  Burger Dog setup tail: j Pinky_SelectSetup -> j Gaso_SelectSetup (Gas-O continues
              into Pinky's setup, then Hamm's)
    800A8B30  select identity fix-up: object 21 -> Gas-O's native id 22 is tested BEFORE object
              20 -> Pinky's 21 (the other order would turn Pinky's stored 21 into 22)
  Select Extension
    800A2128/800A2144  `sltiu t2, t1, 0x16` -> 0x17: ids up to 22 pass the store clamp
    800A2E40  his name sheet record (zero, between Pinky's sheet and the panel colours) is written
              at run time only; nothing to change on disc

Run once (python tools/gaso_select.py --apply); a second run changes nothing.
"""
import argparse
import json
import struct
import subprocess
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
from ce_c_functions import toolchain

ROOT = Path(__file__).resolve().parents[1]
SOURCE = ROOT/'decomp/gaso/select/gaso_select.c'
LABEL = ROOT/'tools/assets/gaso/select_name.tim'
WORK = ROOT/'BAG2_build/generated/gaso/select'
ASSETS, EXTENSION = 'CE Select Assets and Hooks', 'Select Extension'
SETUP, SETUP_END = 0x800A8260, 0x800A82F8
BURGER_TAIL, PINKY_SETUP = 0x800A8A60, 0x800A8A68
# The label is appended to his stage-preview row (tools/build_gaso.py), which Gaso_SelectSetup loads
# to 800C7800; it starts LABEL_OFFSET bytes in (after the 11704-byte preview TIM).
LABEL_OFFSET = 0x2DC0
VRAM_X, VRAM_Y = 960, 338
# 2026-10-29 first import put the label in two "zero gaps" of row 43; 800ADAC0 is inside Hamm's
# portrait pixels (black), so those bytes are restored by restore_label_gaps().
OLD_PARTS = ((0x800ADAC0, 0, 21), (0x800A8330, 21, 13))
IDENTITY = 0x800A8B30
CLAMPS = (0x800A2128, 0x800A2144)
FLAGS = ['-march=r3000', '-mtune=r3000', '-mabi=32', '-msoft-float', '-mno-abicalls', '-fno-pic', '-G0',
         '-Os', '-std=c11', '-ffreestanding', '-fno-builtin', '-fno-common', '-fno-stack-protector',
         '-fno-unwind-tables', '-fno-asynchronous-unwind-tables', '-Wall', '-Werror']


def compile_setup():
    tools = toolchain()
    tool = lambda name: str(tools['gcc']).replace('gcc.exe', name + '.exe')
    WORK.mkdir(parents=True, exist_ok=True)
    obj, elf, out = WORK/'gaso_select.o', WORK/'gaso_select.elf', WORK/'gaso_select.bin'
    subprocess.run([str(tools['gcc']), *FLAGS, '-c', str(SOURCE), '-o', str(obj)], check=True)
    script = WORK/'gaso_select.ld'
    script.write_text('LoadImage = 0x80048234;\nArchive_LoadEntry = 0x8001F6C0;\n'
                      f'Pinky_SelectSetup = 0x{PINKY_SETUP:08X};\nSECTIONS {{\n'
                      f' .text 0x{SETUP:08X} : {{ *(.text*) *(.rodata*) }}\n'
                      ' .data : { *(.data*) *(.bss*) *(.sbss*) *(COMMON) }\n'
                      ' /DISCARD/ : { *(.comment) *(.MIPS.*) *(.reginfo) *(.pdr) *(.gnu.*) *(.note*) }\n}\n')
    subprocess.run([tool('ld'), '-T', str(script), '-e', 'Gaso_SelectSetup', str(obj), '-o', str(elf)], check=True)
    subprocess.run([tool('objcopy'), '-O', 'binary', '-j', '.text', str(elf), str(out)], check=True)
    code = out.read_bytes()
    sections = subprocess.run([tool('objdump'), '-h', str(elf)], check=True, capture_output=True, text=True).stdout
    if ' .data ' in sections and '00000000  ' not in sections.split(' .data ')[1].split('\n')[0]:
        raise ValueError('gaso_select.c must not use data or bss')
    if len(code) > SETUP_END - SETUP:
        raise ValueError(f'setup is {len(code)} bytes for {SETUP_END - SETUP}')
    return code


def label_pixels():
    d = LABEL.read_bytes()
    tag, flag = struct.unpack_from('<II', d)
    _, x, y, w, h = struct.unpack_from('<I4H', d, 8)
    if (tag, flag, w, h) != (16, 0, 44, 34) or len(d) != 20 + 88 * 34:
        raise ValueError('expected a 176x34 4bpp TIM without CLUT')
    return d[20:]


def label_block():
    """{x, y, w, h} + pixels, as LoadImage takes them, for the preview row at LABEL_OFFSET."""
    return struct.pack('<4h', VRAM_X, VRAM_Y, 44, 34) + label_pixels()


def preview_row(preview_tim):
    assert len(preview_tim) <= LABEL_OFFSET
    return preview_tim + bytes(LABEL_OFFSET - len(preview_tim)) + label_block()


def restore_label_gaps():
    """Guarded changes that put back the zero bytes the first import overwrote."""
    pix = label_pixels()
    out = []
    for gap, row, rows in OLD_PARTS:
        blob = struct.pack('<4h', VRAM_X, VRAM_Y + row, 44, rows) + pix[row * 88:(row + rows) * 88]
        out.append(dict(address=f'0x{gap:08X}', old=blob.hex(), new='00' * len(blob), disassemble=False))
    return out


def _w(*words):
    return b''.join(struct.pack('<I', w) for w in words)


def identity_code():
    """Object 22 -> 19 stays first (800A8B00..8B2C, unchanged); then object 21 -> 22, then
    object 20 -> 21, then `j 8003FA1C` (t0 = 0x80060000 throughout)."""
    def block(at, obj, ident):
        lw0, lw1 = 0x8D09FB90, 0x8D09FB94              # lw t1, -0x470(t0) / lw t1, -0x46c(t0)
        sw0, sw1 = 0xAD0BFB90, 0xAD0BFB94              # sw t3, ...
        bne = lambda pc, target: 0x152A0000 | ((target - pc - 4) >> 2) & 0xFFFF   # bne t1, t2
        return _w(0x240A0000 | obj, 0x240B0000 | ident, lw0, 0, bne(at + 16, at + 28), 0, sw0,
                  lw1, 0, bne(at + 36, at + 48), 0, sw1)
    code = block(IDENTITY, 21, 22) + block(IDENTITY + 48, 20, 21)
    code += _w(0x08000000 | (0x8003FA1C >> 2) & 0x3FFFFFF, 0)
    return code


def plan():
    import hamm_studio as hs
    p = hs.Plan()
    setup = compile_setup()
    changes = {ASSETS: [], EXTENSION: []}
    changes[ASSETS].append(dict(address=f'0x{SETUP:08X}', old='00' * len(setup), new=setup.hex(), disassemble=True))
    j = lambda target: struct.pack('<I', 0x08000000 | (target >> 2) & 0x3FFFFFF)
    changes[ASSETS].append(dict(address=f'0x{BURGER_TAIL:08X}', old=j(PINKY_SETUP).hex(), new=j(SETUP).hex(),
                                disassemble=True))
    new = identity_code()
    old = p.get(ASSETS, IDENTITY, len(new))
    # current: object 20 -> 21, `j 8003FA1C` (its delay slot is the first byte of the zero gap)
    assert old == new[48:] + bytes(len(new) - 56) and new[48:56] == old[:8], 'unexpected identity code'
    changes[ASSETS].append(dict(address=f'0x{IDENTITY:08X}', old=old.hex(), new=new.hex(), disassemble=True))
    for at in CLAMPS:
        w = struct.unpack('<I', p.get(EXTENSION, at, 4))[0]
        assert w == 0x2D2A0016, f'{at:08X}: {w:08X}'
        changes[EXTENSION].append(dict(address=f'0x{at:08X}', old=struct.pack('<I', w).hex(),
                                       new=struct.pack('<I', w + 1).hex(), disassemble=True))
    assert p.get(EXTENSION, 0x800A2E40, 0x30) == bytes(0x30), 'his sheet record must be free'
    return changes


def main():
    ap = argparse.ArgumentParser(description=__doc__); ap.add_argument('--apply', action='store_true')
    a = ap.parse_args()
    import hamm_studio as hs
    changes = plan()
    print(json.dumps({k: [c['address'] for c in v] for k, v in changes.items()}))
    if a.apply:
        for name, ch in changes.items():
            component = next(c for c in hs.Plan().m['components'] if c['name'] == name)
            print(name, hs.request('patch_bytes', project='BAG2CE_Studio', path=component['project_path'],
                                   changes=json.dumps(ch)))
            print(hs.request('save_program', project='BAG2CE_Studio', path=component['project_path']))


if __name__ == '__main__':
    main()
