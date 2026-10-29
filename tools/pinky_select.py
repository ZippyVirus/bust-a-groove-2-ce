"""Pinky's select name label: compile decomp/pinky/select/pinky_select.c and plan its Studio edits.

The C is the source; this compiles it with the PSn00bSDK GCC at 800A8A68 and splits the supplied
label TIM (tools/assets/pinky/select_name.tim) into the two halves the routine uploads. The result
is a list of guarded byte changes (old bytes must still be zero / the original jump) for the
"CE Select Assets and Hooks" program, applied once through Ghidra and then exported with the other
Studio edits; tools/test_pinky_select.py checks the exported bytes still equal this output.

    python tools/pinky_select.py          # print the plan (JSON)
"""
import json
import struct
import subprocess
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
from ce_c_functions import toolchain

ROOT = Path(__file__).resolve().parents[1]
SOURCE = ROOT/'decomp/pinky/select/pinky_select.c'
LABEL = ROOT/'tools/assets/pinky/select_name.tim'
WORK = ROOT/'BAG2_build/generated/pinky/select'
PROGRAM = '/CE Workspace/CE Additions/Select/CE Select Assets and Hooks'
SETUP, SETUP_ROOM = 0x800A8A68, 0x98           # zero padding after Burger Dog's setup
BURGER_TAIL = 0x800A8A60                       # Burger Dog setup: j 0x800A8100 (Hamm's setup)
HALVES = ((0x800AD1B0, 0x800AD800, 0, 17), (0x800B68A0, 0x800B7000, 17, 17))   # gap, rows
VRAM_X, VRAM_Y = 960, 304
FLAGS = ['-march=r3000', '-mtune=r3000', '-mabi=32', '-msoft-float', '-mno-abicalls', '-fno-pic', '-G0',
         '-Os', '-std=c11', '-ffreestanding', '-fno-builtin', '-fno-common', '-fno-stack-protector',
         '-fno-unwind-tables', '-fno-asynchronous-unwind-tables', '-Wall', '-Werror']


def compile_setup():
    tools = toolchain()
    tool = lambda name: str(tools['gcc']).replace('gcc.exe', name + '.exe')
    WORK.mkdir(parents=True, exist_ok=True)
    obj, elf, out = WORK/'pinky_select.o', WORK/'pinky_select.elf', WORK/'pinky_select.bin'
    subprocess.run([str(tools['gcc']), *FLAGS, '-c', str(SOURCE), '-o', str(obj)], check=True)
    script = WORK/'pinky_select.ld'
    script.write_text('LoadImage = 0x80048234;\nArchive_LoadEntry = 0x8001F6C0;\n'
                      'Hamm_SelectSetup = 0x800A8100;\nSECTIONS {\n'
                      f' .text 0x{SETUP:08X} : {{ *(.text*) *(.rodata*) }}\n'
                      ' .data : { *(.data*) *(.bss*) *(.sbss*) *(COMMON) }\n'
                      ' /DISCARD/ : { *(.comment) *(.MIPS.*) *(.reginfo) *(.pdr) *(.gnu.*) *(.note*) }\n}\n')
    subprocess.run([tool('ld'), '-T', str(script), '-e', 'Pinky_SelectSetup', str(obj), '-o', str(elf)], check=True)
    subprocess.run([tool('objcopy'), '-O', 'binary', '-j', '.text', str(elf), str(out)], check=True)
    code = out.read_bytes()
    sections = subprocess.run([tool('objdump'), '-h', str(elf)], check=True, capture_output=True, text=True).stdout
    if ' .data ' in sections and '00000000  ' not in sections.split(' .data ')[1].split('\n')[0]:
        raise ValueError('pinky_select.c must not use data or bss')
    if len(code) > SETUP_ROOM:
        raise ValueError(f'setup is {len(code)} bytes for {SETUP_ROOM}')
    return code


def stage_preview_tim(path=ROOT/'tools/assets/pinky/stage_preview.png'):
    """A stage preview image as the 186x60 8bpp TIM the stage panel uploads (same layout,
    CLUT (512,511) and pixels (640,256), and same resize as Frida's: build_stage_select.stage_tim)."""
    from PIL import Image
    im = Image.open(path).convert('RGB')
    im = im.resize((186, 60), Image.Resampling.LANCZOS).quantize(colors=256)
    palette = (im.getpalette() + [0] * 768)[:768]     # an image with fewer colours has a shorter palette
    colors = [(palette[i*3] >> 3) | (palette[i*3+1] >> 3) << 5 | (palette[i*3+2] >> 3) << 10 or 1
              for i in range(256)]
    return (struct.pack('<III4H', 16, 9, 524, 512, 511, 256, 1) + struct.pack('<256H', *colors)
            + struct.pack('<I4H', 12 + 186 * 60, 640, 256, 93, 60) + im.tobytes())


def label_halves():
    d = LABEL.read_bytes()
    tag, flag = struct.unpack_from('<II', d)
    _, x, y, w, h = struct.unpack_from('<I4H', d, 8)
    if (tag, flag, w, h) != (16, 0, 44, 34) or len(d) != 20 + 88 * 34:
        raise ValueError('expected a 176x34 4bpp TIM without CLUT')
    pix = d[20:]
    out = []
    for gap, end, row, rows in HALVES:
        blob = struct.pack('<4h', VRAM_X, VRAM_Y + row, 44, rows) + pix[row * 88:(row + rows) * 88]
        assert gap + len(blob) <= end
        out.append((gap, blob))
    return out


def plan():
    changes = [dict(address=f'0x{SETUP:08X}', old='00' * len(compile_setup()), new=compile_setup().hex(),
                    disassemble=True)]
    tail_old = struct.pack('<I', 0x08000000 | (0x800A8100 >> 2) & 0x3FFFFFF)
    tail_new = struct.pack('<I', 0x08000000 | (SETUP >> 2) & 0x3FFFFFF)
    changes.append(dict(address=f'0x{BURGER_TAIL:08X}', old=tail_old.hex(), new=tail_new.hex(), disassemble=True))
    for gap, blob in label_halves():
        changes.append(dict(address=f'0x{gap:08X}', old='00' * len(blob), new=blob.hex(), disassemble=False))
    return changes


if __name__ == '__main__':
    print(json.dumps(dict(project='BAG2CE_Studio', path=PROGRAM, changes=plan())))
