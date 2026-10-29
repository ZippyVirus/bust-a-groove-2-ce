"""EXPERIMENT (frida): Frida's big character-select art and name label (overlay #5).

Data (retail-derived, so it lives only in the generated BUST2.BIN): `select_blob()` = DFS_ with two children,
the FRIDA label TIM (4bpp 144x27 for VRAM (832,482) = label texture 1 rows 226+, free in every BAG2 TIM) at
+0x20 and her 152x240 8bpp big-art TIM at +0x800. build_frida_model.py appends it as TOC row 40 (a byte-identical
copy of row 33; build_frida_slot.py points the extra-animation reference at 33).

Code (this script -> patches/experimental/frida_select/frida_select_row_art.patch, guards = frida_select_row's
output, so it sorts and applies after it):
  * 0x8008F7F0 `jal 0x80092928` (start select music, right after the entry-13 load) -> jal FLOAD: CD-load row 40
    to 0x80098000 (inside the dead compressed entry-13 buffer 0x80096FCC-0x800F8CF8), LoadImage the label,
    tail-jump to 0x80092928.
  * frida_select_row's init_hook: desc[18] +0x18 / +0x1C (CLUT / pixel pointers read by the cursor-change
    upload 0x80092100) become constants into the blob instead of Heat's.
  * names[18] (0x80096B90) = {u 0, v 226, w 144, h 27, texture 1}, drawn by 0x800932B0.
Entry 13 big art: records 0x80096160 + 0x30k (+0x18 CLUT ptr, +0x1C pixels), uploaded per player to VRAM
(512,0) / (640,0) on cursor change; all 18 TIMs stay in RAM. Statically verified with a MIPS interpreter
(scratch prototype); runtime notes in notes/FRIDA_PORT_RESEARCH.md section 11.
"""
from pathlib import Path
import re
import struct

ROOT = Path(__file__).resolve().parent.parent
BIN = ROOT / 'extracted/USA/BUST2.BIN'
ASSETS = ROOT / 'BAG2_build/generated/frida_assets/frida_out'
ROW_PATCH = ROOT / 'patches/experimental/frida_select/frida_select_row.patch'
OUT = ROOT / 'patches/experimental/frida_select/frida_select_row_art.patch'

ROW = 40                 # TOC row for the blob (= build_frida_model.FRIDA_ENTRIES['select'])
BASE, BODY_OFF = 0x8008F6C0, 0x7E80C
BUF = 0x80098000
LABEL_VRAM, LABEL_UV = (832, 482), (0, 226)
FLOAD = 0x80096E3C       # end of frida_select_row's extension
HOOK = 0x80096DD4        # frida_select_row init_hook
OLD_SIZE = 0x7788        # entry-5 size after frida_select_row
LAB_RECT = BUF + 0x20 + 12          # label TIM pixel block: x, y, w, h, pixels
ART = BUF + 0x800
CLUT_PTR = ART + 0x14
PIX_PTR = ART + 8 + 0x20C + 0xC

R = {n: i for i, n in enumerate('zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 '
                                'k0 k1 gp sp fp ra'.split())}
def I(op, rs, rt, imm): return (op << 26) | (R[rs] << 21) | (R[rt] << 16) | (imm & 0xFFFF)
def J(op, t): return (op << 26) | ((t >> 2) & 0x3FFFFFF)
def foff(ram): return BODY_OFF + (ram - BASE)


def label_pixels():
    """Assemble Frida in the reusable BAG2 display typeface, using the resident CLUT."""
    from bag2font import build_glyphs, load_font, indexed_text
    font_dir = ROOT / 'BAG2_build/generated/typeface'
    font = load_font(font_dir) if (font_dir / 'font.json').exists() else build_glyphs(font_dir)
    return indexed_text('Frida', font, font_dir, size=(144, 27), canvas=(144, 27))


def select_blob(label_override=None):
    # An explicitly supplied TIM takes priority over the generated typeface label.
    override = Path(label_override) if label_override else ASSETS / 'select_name_label.tim'
    if override.exists():
        lab_tim = override.read_bytes()
        if len(lab_tim) != 20 + 144 * 27 // 2 or struct.unpack_from('<III4H', lab_tim) != (0x10, 0, 12 + 144 * 27 // 2, *LABEL_VRAM, 36, 27):
            raise ValueError(f'{override}: expected 144x27 4bpp no-CLUT label at {LABEL_VRAM}')
    else:
        if label_override is not None:
            raise FileNotFoundError(override)
        lab = label_pixels()
        h, w = lab.shape
        assert (w, h) == (144, 27) and w % 4 == 0
        packed = (lab[:, 0::2] | (lab[:, 1::2] << 4)).astype('uint8').tobytes()
        lab_tim = struct.pack('<II', 0x10, 0) + struct.pack('<I4H', 12 + len(packed), *LABEL_VRAM, w // 4, h) + packed
    art = (ASSETS / 'select_bigart_from_select.tim').read_bytes()
    from frida_assets.select_art import SOURCE, build_select_art
    if SOURCE.exists():
        art = build_select_art(art, ASSETS)
    assert struct.unpack_from('<III', art, 0) == (0x10, 9, 0x20C) and len(art) == 0x90A0
    blob = bytearray(b'DFS_' + struct.pack('<5I', 2, 0x20, len(lab_tim), 0x800, len(art)))
    blob += bytes(0x20 - len(blob)) + lab_tim
    assert len(blob) <= 0x800
    blob += bytes(0x800 - len(blob)) + art
    from select_icons import START, extension
    assert len(blob) <= START
    blob += bytes(START - len(blob)) + extension()
    assert BUF + ((len(blob) + 0x7FF) & ~0x7FF) <= 0x800F8CF8
    return bytes(blob)


def parse_patch(path):
    for raw in path.read_text(encoding='utf-8').splitlines():
        line = raw.split(';', 1)[0].strip()
        if line and not line.startswith('#'):
            m = re.match(r'@(?:0x)?([0-9A-Fa-f]+)\s*:\s*([0-9A-Fa-f ]+?)\s*->\s*([0-9A-Fa-f ]+)$', line)
            yield int(m.group(1), 16), bytes.fromhex(m.group(2)), bytes.fromhex(m.group(3))


def main():
    b = bytearray(BIN.read_bytes())
    for off, old, new in parse_patch(ROW_PATCH):
        assert b[off:off + len(old)] == old, hex(off)
        b[off:off + len(new)] = new
    lines = []
    def put(off, new, comment):
        lines.append((off, bytes(b[off:off + len(new)]), bytes(new), comment)); b[off:off + len(new)] = new
    def putw(ram, w, comment): put(foff(ram), struct.pack('<I', w), comment)
    def word(ram): return struct.unpack_from('<I', b, foff(ram))[0]

    fload = [I(9, 'sp', 'sp', -0x18), I(0x2B, 'sp', 'ra', 0x10),
             I(9, 'zero', 'a0', ROW), I(0xF, 'zero', 'a1', BUF >> 16),
             J(3, 0x8001F6C0), I(0xD, 'a1', 'a1', BUF & 0xFFFF),          # CD load (row, dst)
             I(0xF, 'zero', 'a0', LAB_RECT >> 16), I(0xD, 'a0', 'a0', LAB_RECT & 0xFFFF),
             J(3, 0x80048234), I(9, 'a0', 'a1', 8),                       # LoadImage(rect, pixels)
             I(0x23, 'sp', 'ra', 0x10), J(2, 0x80092928), I(9, 'sp', 'sp', 0x18)]
    code = b''.join(struct.pack('<I', w) for w in fload)
    grow = len(code)
    assert OLD_SIZE + grow <= 0x7800 and FLOAD + grow <= 0x80096EF0
    assert word(0x8008F7F0) == J(3, 0x80092928)
    putw(0x8008F7F0, J(3, FLOAD), 'jal frida_select_load (was jal 0x80092928 = start select music; it tail-jumps there)')
    assert word(HOOK + 0x18) == 0x8D2A6178 and word(HOOK + 0x1C) == 0x8D2B617C
    putw(HOOK + 0x18, I(0xD, 't1', 't2', CLUT_PTR & 0xFFFF), f'init_hook: desc[18]+0x18 = Frida CLUT {CLUT_PTR:08X} (was Heat)')
    putw(HOOK + 0x1C, I(0xD, 't1', 't3', PIX_PTR & 0xFFFF), f'init_hook: desc[18]+0x1C = Frida pixels {PIX_PTR:08X} (was Heat)')
    assert b[foff(0x80096B90):foff(0x80096B90) + 8] == bytes([0, 0, 0, 0, 1, 0, 0, 0])
    put(foff(0x80096B90), bytes([*LABEL_UV, 144, 27, 1, 0, 0, 0]), 'names[18] (Frida) = uv 0,226 144x27, label texture 1')
    assert not any(b[foff(FLOAD):foff(FLOAD) + grow])
    for k in range(0, grow, 32):
        put(foff(FLOAD) + k, code[k:k + 32], f'frida_select_load {FLOAD + k:08X}')
    assert struct.unpack_from('<I', b, 0x34)[0] == OLD_SIZE
    put(0x34, struct.pack('<I', OLD_SIZE + grow), f'TOC entry 5 size 0x{OLD_SIZE:X} -> 0x{OLD_SIZE + grow:X}')
    body, bss = struct.unpack_from('<II', b, 0x7E804)
    put(0x7E804, struct.pack('<II', body + grow, bss - grow), f'DBI body +0x{grow:X}, BSS -0x{grow:X} (BSS end unchanged)')

    head = ['# name: EXPERIMENT Character select: Frida big art + name label', '# region: USA', '# file: BUST2.BIN',
            '# description: Applies after frida_select_row.patch. Overlay #5 loads TOC row 40 (Frida big art + FRIDA',
            '#  label, appended by build_frida_model.py) to 0x80098000, uploads the label, and points desc[18] /',
            '#  names[18] at them. Generated by tools/build_frida_select_art.py.',
            '# tested: see notes/FRIDA_PORT_RESEARCH.md section 11']
    OUT.write_text('\n'.join(head + [f'@0x{o:X}: {a.hex(" ")} -> {n.hex(" ")} ; {c}' for o, a, n, c in lines]) + '\n')
    print(f'Frida select art: {len(lines)} patch lines, overlay +0x{grow:X} -> {OUT}')


if __name__ == '__main__':
    main()
