"""Additional Practice stage preview asset (archive row 43).

Resident and existing overlay changes are edited/exported in Ghidra. This
backend owns only the new allocation, its code, and the supplied bitmap.
"""
from pathlib import Path
import struct
from PIL import Image
from frida_extasm import ExtAssembler

ROOT = Path(__file__).resolve().parents[1]
BASE = 0x800A8000
TIM = BASE + 0x1000
NAMES = BASE + 0x800
IDENTITY = BASE + 0x840


def program():
    import select_icons
    a = ExtAssembler(BASE)
    a.add(f"""
preview:
 lbu t0, 0x1d(a0)
 addiu t1, zero, 13
 beq t0, t1, preview_frida
 nop
 addiu sp, sp, -32
 j 0x800921c0
 sw s1, 20(sp)
preview_frida:
 addiu sp, sp, -24
 sw ra, 16(sp)
 la a0, 0x80096518
 la a1, {TIM + 544}
 jal 0x80048234
 nop
 la a0, 0x80096510
 la a1, {TIM + 20}
 jal 0x8004a6a4
 nop
 lw ra, 16(sp)
 addiu v0, zero, 1
 jr ra
 addiu sp, sp, 24
random_stage:
 jal 0x8004b5dc
 nop
 addiu t0, zero, 13
 divu v0, t0
 mfhi v0
 addiu t0, zero, 12
 bne v0, t0, random_index
 nop
 addiu v0, zero, 13
random_index:
 j 0x80091658
 addu v0, v0, s5
finalize:
 lui t0, 0x8009
 lbu t0, 0x6f59(t0)
 lui t1, 0x8003
 ori t0, t0, 0x80
 sb t0, -0x12b7(t1)
 j {select_icons.program().labels['fix']}
 nop
""")
    return a


def stage_tim():
    im = Image.open(ROOT / 'tools/select_assets/frida_stage.png').convert('RGB')
    im = im.resize((186, 60), Image.Resampling.LANCZOS).quantize(colors=256)
    palette = im.getpalette()
    colors = []
    for i in range(256):
        r, g, b = palette[i*3:i*3+3]
        colors.append((r >> 3) | (g >> 3) << 5 | (b >> 3) << 10 or 1)
    return (struct.pack('<III4H', 16, 9, 524, 512, 511, 256, 1)
            + struct.pack('<256H', *colors)
            + struct.pack('<I4H', 12+186*60, 640, 256, 93, 60) + im.tobytes())


def package():
    a = program()
    out = bytearray(0x1000)
    code = a.finish()
    assert len(code) < 0x800
    out[:len(code)] = code
    import select_icons
    old_names = select_icons.source(0x80096B90, 52)
    assert len(old_names) == 52
    out[0x800:0x838] = old_names + struct.pack('<I', BASE+0x850)
    out[0x840:0x84E] = bytes(range(13)) + bytes([0])
    out[0x850:0x856] = b'FRIDA\0'
    out.extend(stage_tim())
    assert BASE+len(out) < 0x800F8CF8
    from hamm_select import extend
    return extend(bytes(out))


def map_icon(tim):
    """Fill the unused fourteenth cell of the shared route-map icon sheet."""
    from tim2png import c16
    im = Image.open(ROOT / 'tools/select_assets/character_icons.png').convert('RGBA')
    im = im.crop((0, 0, 178, 196)).resize((176, 196), Image.Resampling.NEAREST)
    # Sprite 23 is column 3, row 1 in the column-major seven-row source sheet.
    im = im.crop((132, 28, 176, 56)).resize((35, 21), Image.Resampling.LANCZOS)
    out = bytearray(tim)
    pal = [c16(v) for v in struct.unpack_from('<16H', out, 20)]
    px = 8 + struct.unpack_from('<I', out, 8)[0] + 12
    for y in range(21):
        for x in range(35):
            r, g, b, alpha = im.getpixel((x, y))
            i = 0 if alpha < 128 else min(range(1, 16), key=lambda j:
                sum((a-z)**2 for a, z in zip((r,g,b), pal[j][:3])))
            at = px + ((y+21)*256+x+216)//2
            shift = ((x+216)&1)*4
            out[at] = (out[at] & ~(15 << shift)) | i << shift
    return bytes(out)
