"""Generate guarded USA DEBUG Options patches. Never edits extracted originals.

The title overlay gains 0x700 bytes inside its existing archive padding. Its
compressed loader unpacks into reserved BSS; the temporary asset buffer moves
past the unpacked code, while the total BSS extent stays unchanged.
The original resident text renderer draws DEBUG in the Options font.
"""
import json
from pathlib import Path
import re
import struct
from bag2icons import child
from bust2inv import table

ROOT = Path(__file__).resolve().parents[1]
BASE = 0x8008F6C0
CAVE = 0x8009D7AC
GROW = 0x700
CODE = 0x8009DF00
BUFFER = 0x8009E800
REG = {n: i for i, n in enumerate(('zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 '
                                 's0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp ra').split())}


class Assembler:
    def __init__(self, base):
        self.base, self.lines, self.labels = base, [], {}

    def add(self, source):
        for raw in source.splitlines():
            line = raw.split('#')[0].strip()
            if not line:
                continue
            if line.endswith(':'):
                self.labels[line[:-1]] = self.base + 4 * len(self.lines)
            elif line.startswith('la '):
                _, reg, value = line.replace(',', ' ').split()
                self.lines.extend([f'lui {reg}, HI({value})', f'addiu {reg}, {reg}, LO({value})'])
            else:
                self.lines.append(line)

    def number(self, token):
        if token.startswith('HI('):
            return ((self.number(token[3:-1]) + 0x8000) >> 16) & 0xffff
        if token.startswith('LO('):
            return self.number(token[3:-1]) & 0xffff
        return self.labels[token] if token in self.labels else int(token, 0)

    def finish(self):
        out = bytearray()
        for index, line in enumerate(self.lines):
            op, *args = re.split(r'[\s,()]+', line.rstrip(')')) if 'HI(' not in line and 'LO(' not in line else line.replace(',', ' ').split()
            r = lambda x: REG[x]
            n = self.number
            if op == 'nop': w = 0
            elif op == 'lui': w = 15 << 26 | r(args[0]) << 16 | n(args[1]) & 0xffff
            elif op in ('j', 'jal'):
                w = (2 if op == 'j' else 3) << 26 | (n(args[0]) >> 2) & 0x3ffffff
            elif op == 'jr': w = r(args[0]) << 21 | 8
            elif op in ('beq', 'bne'):
                delta = (n(args[2]) - (self.base + index * 4 + 4)) // 4
                assert -32768 <= delta < 32768
                w = (4 if op == 'beq' else 5) << 26 | r(args[0]) << 21 | r(args[1]) << 16 | delta & 0xffff
            elif op in ('sll', 'srl'):
                w = r(args[1]) << 16 | r(args[0]) << 11 | n(args[2]) << 6 | (0 if op == 'sll' else 2)
            elif op in ('addu', 'subu', 'and', 'or', 'xor'):
                w = r(args[1]) << 21 | r(args[2]) << 16 | r(args[0]) << 11 | {'addu':33,'subu':35,'and':36,'or':37,'xor':38}[op]
            elif op in ('lw', 'lbu', 'lhu', 'sw', 'sb', 'sh'):
                w = {'lw':35,'lbu':36,'lhu':37,'sw':43,'sb':40,'sh':41}[op] << 26 | r(args[2]) << 21 | r(args[0]) << 16 | n(args[1]) & 0xffff
            elif op in ('addiu', 'andi', 'ori', 'xori', 'sltiu'):
                w = {'addiu':9,'andi':12,'ori':13,'xori':14,'sltiu':11}[op] << 26 | r(args[1]) << 21 | r(args[0]) << 16 | n(args[2]) & 0xffff
            else: raise ValueError(line)
            out.extend(struct.pack('<I', w))
        return bytes(out)


def generate():
    a = Assembler(CODE)
    a.add('''
entry:
 addiu sp, sp, -80
 sw ra, 76(sp)
 sw s0, 72(sp)
 sw s1, 68(sp)
 sw s2, 64(sp)
 sw s3, 60(sp)
 sw s4, 56(sp)
 la s0, state
 lui s1, 0x8019
 lui s2, 0x8006
 lbu t0, 0(s0)
 nop
 bne t0, zero, menu
 nop
 lbu t0, 0x1ab8(s1)
 lbu t1, 0x1ab9(s1)
 bne t0, zero, normal
 nop
 bne t1, zero, normal
 nop
 lbu t0, 0x1ad5(s1)
 addiu t1, zero, 3
 bne t0, t1, normal
 nop
 lhu t0, -670(s2)
 lhu t1, -662(s2)
 nop
 or t0, t0, t1
 andi t0, t0, 0x40
 beq t0, zero, normal
 nop
 lw t0, 0x1be4(s1)
 nop
 bne t0, zero, normal
 nop
 addiu t0, zero, 1
 sb t0, 0(s0)
 sb zero, 1(s0)
 j draw
 nop
normal:
 jal 0x80092828
 nop
 lbu t0, 0x1ab8(s1)
 nop
 bne t0, zero, done
 nop
 la a0, debug_label
 addiu a1, zero, 94
 addiu a2, zero, 172
 addiu a3, zero, 5
 lbu t0, 0x1ad5(s1)
 addiu t1, zero, 3
 bne t0, t1, label_draw
 nop
 addiu a3, zero, 6
label_draw:
 jal text
 nop
 j done
 nop
menu:
 lhu t0, -670(s2)
 lhu t1, -662(s2)
 nop
 or s3, t0, t1
 andi t0, s3, 0x10
 bne t0, zero, cancel
 nop
 # Up/down wraps the selected row; ending viewer has 18 character entries.
 andi t0, s3, 0x5000
 beq t0, zero, confirm
 nop
 lbu t0, 1(s0)
 andi t1, s3, 0x1000
 beq t1, zero, down
 addiu t0, t0, 1
 addiu t0, t0, -2
 down:
 addiu t1, zero, 2
 lbu t2, 0(s0)
 addiu t3, zero, 3
 bne t2, t3, wrap
 nop
 addiu t1, zero, 18
wrap:
 sltiu t2, t0, 256
 bne t2, zero, upper
 nop
 addiu t0, t1, -1
upper:
 bne t0, t1, navigated
 nop
 addu t0, zero, zero
navigated:
 sb t0, 1(s0)
confirm:
 andi t0, s3, 0x840
 beq t0, zero, draw
 nop
 lbu t0, 0(s0)
 addiu t1, zero, 1
 bne t0, t1, launch
 nop
 lbu t0, 1(s0)
 nop
 addiu t0, t0, 2
 sb t0, 0(s0)
 sb zero, 1(s0)
draw:
 jal 0x8002c7f0
 nop
 jal 0x8002cfcc
 nop
 jal 0x80035aa8
 addu a0, zero, zero
 la a0, heading
 addiu a1, zero, 54
 addiu a2, zero, 32
 jal white
 nop
 lbu t0, 0(s0)
 addiu t1, zero, 3
 beq t0, t1, ending_draw
 nop
 la s4, root_rows
 addiu t1, zero, 2
 bne t0, t1, rows
 nop
 la s4, stage_rows
rows:
 lw a0, 0(s4)
 addiu a1, zero, 90
 jal white
 addiu a2, zero, 102
 lw a0, 4(s4)
 addiu a1, zero, 90
 jal white
 addiu a2, zero, 134
 lbu t0, 1(s0)
 addiu a2, zero, 102
 beq t0, zero, marker
 nop
 addiu a2, zero, 134
 j marker
 nop
ending_draw:
 la a0, ending_label
 addiu a1, zero, 54
 jal white
 addiu a2, zero, 64
 lbu t0, 1(s0)
 la a0, names
 sll t1, t0, 3
 sll t0, t0, 2
 addu t0, t0, t1
 addu a0, a0, t0
 addiu a1, zero, 90
 jal white
 addiu a2, zero, 102
 la a0, change_label
 addiu a1, zero, 54
 jal white
 addiu a2, zero, 134
 addiu a2, zero, 102
marker:
 la a0, arrow
 addiu a1, zero, 54
 jal white
 nop
 la a0, instructions
 addiu a1, zero, 54
 jal white
 addiu a2, zero, 186
 la a0, back
 addiu a1, zero, 54
 jal white
 addiu a2, zero, 208
 # Put black in the 3D ordering table; text uses the separate UI table.
 lui t0, 0x8005
 lw t1, 0x2e10(t0)
 lui t2, 0x8007
 lw t2, -4472(t2)
 lui t4, 0x00ff
 ori t4, t4, 0xffff
 lw t3, 0(t2)
 lui t5, 0x0300
 and t3, t3, t4
 or t3, t3, t5
 sw t3, 0(t1)
 lui t3, 0x6000
 sw t3, 4(t1)
 sw zero, 8(t1)
 lui t3, 240
 ori t3, t3, 512
 sw t3, 12(t1)
 and t3, t1, t4
 sw t3, 0(t2)
 addiu t1, t1, 16
 sw t1, 0x2e10(t0)
 j done
 nop
cancel:
 lbu t0, 0(s0)
 addiu t1, zero, 1
 beq t0, t1, close
 nop
 addiu t0, t0, -2
 sb t0, 1(s0)
 sb t1, 0(s0)
 j draw
 nop
close:
 sb zero, 0(s0)
 j draw
 nop
launch:
 jal 0x800927f4
 nop
 jal 0x8002c9cc
 nop
 jal 0x8001fe24
 nop
 lbu t0, 0(s0)
 addiu t1, zero, 3
 beq t0, t1, launch_ending
 nop
 lbu t0, 1(s0)
 addiu t1, zero, 7
 beq t0, zero, selected
 nop
 addiu t1, zero, 16
selected:
 sb t1, -900(s2)
 addiu t0, s2, -1160
 addu t0, t0, t1
 addiu t1, zero, 1
 sb t1, 0(t0)
 sb zero, -1096(s2)
 sh t1, -6492(s2)
 sb zero, 0(s0)
 addiu t0, zero, 33
 sw t0, -6220(s2)
 addiu t0, zero, 2
 sb t0, 3268(s2)
 addiu t0, zero, 12
 sw t0, 3264(s2)
 j done
 nop
launch_ending:
 lbu t0, 1(s0)
 sb zero, -1096(s2)
 sb zero, -1192(s2)
 sw t0, -1136(s2)
 sb zero, 0(s0)
 addiu t0, zero, 33
 sw t0, -6220(s2)
 addiu t0, zero, 3
 sb t0, 3268(s2)
 addiu t0, zero, 26
 sw t0, 3264(s2)
done:
 lw s4, 56(sp)
 lw s3, 60(sp)
 lw s2, 64(sp)
 lw s1, 68(sp)
 lw s0, 72(sp)
 lw ra, 76(sp)
 addiu sp, sp, 80
 jr ra
 nop
text:
 addiu sp, sp, -48
 sw ra, 44(sp)
 sw a0, 32(sp)
 sw a2, 16(sp)
 sw a3, 20(sp)
 sw zero, 24(sp)
 addiu t0, zero, 1
 sw t0, 28(sp)
 addu a3, a1, zero
 addiu a0, zero, 128
 addiu a1, zero, 128
 jal 0x8001f970
 addiu a2, zero, 128
 lw ra, 44(sp)
 addiu sp, sp, 48
 jr ra
 nop
white:
 addiu sp, sp, -40
 sw ra, 36(sp)
 sw s3, 32(sp)
 sw s4, 28(sp)
 sw s5, 24(sp)
 sw s6, 20(sp)
 sw s7, 16(sp)
 addu s3, a0, zero
 addu s4, a1, zero
 addu s5, a2, zero
 lui t8, 0x8005
 lw s6, 0x2e10(t8)
 lui t8, 0x8007
 lw s7, -4492(t8)
nextchar:
 lbu v0, 0(s3)
 nop
 beq v0, zero, white_done
 nop
 addiu v0, v0, -32
 la t8, font_map
 addu t8, t8, v0
 lbu v0, 0(t8)
 nop
 sll t0, v0, 3
 subu t0, t0, v0
 la t8, font
 addu t0, t0, t8
 addiu t1, zero, 7
 addu t5, s5, zero
row:
 lbu t2, 0(t0)
 addiu t0, t0, 1
 addiu t3, zero, 16
 addu t4, s4, zero
 addiu t6, zero, 5
pixel:
 and v0, t2, t3
 beq v0, zero, skip_pixel
 nop
 addu a0, t4, zero
 addu a1, t5, zero
 lui a2, 2
 ori a2, a2, 2
 lui a3, 0x60ff
 ori a3, a3, 0xffff
 jal tile
 nop
skip_pixel:
 addiu t4, t4, 2
 srl t3, t3, 1
 addiu t6, t6, -1
 bne t6, zero, pixel
 nop
 addiu t5, t5, 2
 addiu t1, t1, -1
 bne t1, zero, row
 nop
 addiu s4, s4, 12
 addiu s3, s3, 1
 j nextchar
 nop
white_done:
 lui t8, 0x8005
 sw s6, 0x2e10(t8)
 lw s7, 16(sp)
 lw s6, 20(sp)
 lw s5, 24(sp)
 lw s4, 28(sp)
 lw s3, 32(sp)
 lw ra, 36(sp)
 addiu sp, sp, 40
 jr ra
 nop
tile:
 lw t8, 0(s7)
 lui t9, 0x00ff
 ori t9, t9, 0xffff
 and t8, t8, t9
 lui v0, 0x0300
 or t8, t8, v0
 sw t8, 0(s6)
 sw a3, 4(s6)
 sll v0, a1, 16
 or v0, v0, a0
 sw v0, 8(s6)
 sw a2, 12(s6)
 and t8, s6, t9
 sw t8, 0(s7)
 addiu s6, s6, 16
 jr ra
 nop
''')
    data = bytearray()
    for label, value in [('state', b'\0'*4), ('debug_label', b'DEBUG\0'),
                         ('heading', b'DEBUG MENU\0'), ('stage_label', b'STAGE SELECT\0'),
                         ('robo', b'ROBO-Z\0'), ('pander', b'PANDER\0'),
                         ('ending_label', b'ENDING VIEWER\0'),
                         ('change_label', b'UP/DOWN : CHARACTER\0'),
                         ('instructions', b'X / START : SELECT\0'),
                         ('back', b'TRIANGLE : BACK\0'), ('arrow', b'>\0')]:
        a.labels[label] = CODE + 4*len(a.lines) + len(data)
        data.extend(value)
    a.labels['names'] = CODE + 4*len(a.lines) + len(data)
    for name in ['HEAT','STRIKE','COMET','TSUTOMU','KELLY','SHORTY','PANDER',
                 'KITTY-N','HIRO','BI-O','CAPOEIRA','ROBO-Z','HIDDEN A',
                 'HIDDEN B','HIDDEN C','HIDDEN D','HIDDEN E','HIDDEN F']:
        data.extend(name.encode().ljust(12,b'\0'))
    while len(data) % 4:
        data.append(0)
    for label, targets in [('root_rows',['stage_label','ending_label']),
                           ('stage_rows',['robo','pander'])]:
        a.labels[label] = CODE + 4*len(a.lines) + len(data)
        data.extend(struct.pack('<2I',*(a.labels[t] for t in targets)))
    glyphs = {
        'A':[14,17,17,31,17,17,17], 'B':[30,17,17,30,17,17,30],
        'C':[14,17,16,16,16,17,14], 'D':[30,17,17,17,17,17,30],
        'E':[31,16,16,30,16,16,31], 'F':[31,16,16,30,16,16,16],
        'G':[14,17,16,23,17,17,15], 'H':[17,17,17,31,17,17,17],
        'I':[14,4,4,4,4,4,14], 'J':[7,2,2,2,18,18,12],
        'K':[17,18,20,24,20,18,17], 'L':[16,16,16,16,16,16,31],
        'M':[17,27,21,21,17,17,17], 'N':[17,25,21,19,17,17,17],
        'O':[14,17,17,17,17,17,14], 'P':[30,17,17,30,16,16,16],
        'Q':[14,17,17,17,21,18,13], 'R':[30,17,17,30,20,18,17],
        'S':[15,16,16,14,1,1,30], 'T':[31,4,4,4,4,4,4],
        'U':[17,17,17,17,17,17,14], 'V':[17,17,17,17,17,10,4],
        'W':[17,17,17,21,21,21,10], 'X':[17,17,10,4,10,17,17],
        'Y':[17,17,10,4,4,4,4], 'Z':[31,1,2,4,8,16,31],
        '>':[16,8,4,2,4,8,16], ':':[0,4,4,0,4,4,0],
        '/':[1,2,2,4,8,8,16], '-':[0,0,0,31,0,0,0]}
    alphabet = [' '] + list(glyphs)
    a.labels['font_map'] = CODE + 4*len(a.lines) + len(data)
    data.extend(alphabet.index(chr(code)) if chr(code) in alphabet else 0 for code in range(32,91))
    a.labels['font'] = CODE + 4*len(a.lines) + len(data)
    for char in alphabet:
        data.extend(glyphs.get(char,[0]*7))
    result = a.finish() + data
    assert CODE + len(result) <= BUFFER, f'unpacked payload {len(result)} exceeds reserved buffer'
    return a, result


def pack(data):
    """Eight-token flag groups, literal bytes or 11-bit distance/5-bit length."""
    out, pos = bytearray(), 0
    while pos < len(data):
        header = len(out); out.append(0)
        for bit in range(8):
            if pos == len(data): break
            best, distance = 0, 0
            for prior in range(max(0,pos-2047),pos):
                n = 0
                while n < 34 and pos+n < len(data) and data[prior+n] == data[pos+n]: n += 1
                if n > best: best, distance = n, pos-prior
            if best >= 3:
                out[header] |= 1 << bit
                out.extend(struct.pack('<H',distance | ((best-3)<<11)))
                pos += best
            else:
                out.append(data[pos]); pos += 1
    return bytes(out)


def unpack(data, size):
    out, pos = bytearray(), 0
    while len(out) < size:
        flags = data[pos]; pos += 1
        for bit in range(8):
            if len(out) == size: break
            if flags & (1 << bit):
                token = struct.unpack_from('<H', data, pos)[0]; pos += 2
                distance = token & 2047
                assert 0 < distance <= len(out)
                for _ in range((token>>11)+3): out.append(out[-distance])
            else:
                out.append(data[pos]); pos += 1
    assert len(out) == size and pos == len(data)
    return bytes(out)


def make_loader(payload):
    packed = pack(payload)
    assert unpack(packed, len(payload)) == payload
    loader = Assembler(CAVE)
    loader.add(f"""
     la a3, {CODE-4}
     lw t0, 0(a3)
     addiu t1, zero, 1
     beq t0, t1, ready
     nop
     la a0, packed
     la a1, {CODE}
     la a2, {CODE+len(payload)}
     addu t6, zero, zero
    token:
     beq a1, a2, finished
     nop
     bne t6, zero, decode
     nop
     lbu t5, 0(a0)
     addiu a0, a0, 1
     addiu t6, zero, 8
    decode:
     andi t0, t5, 1
     srl t5, t5, 1
     beq t0, zero, literal
     addiu t6, t6, -1
     lbu t1, 0(a0)
     lbu t2, 1(a0)
     addiu a0, a0, 2
     sll t2, t2, 8
     or t0, t1, t2
     andi t1, t0, 2047
     subu t1, a1, t1
     srl t0, t0, 11
     addiu t0, t0, 3
    copy:
     lbu t2, 0(t1)
     addiu t1, t1, 1
     sb t2, 0(a1)
     addiu a1, a1, 1
     addiu t0, t0, -1
     bne t0, zero, copy
     nop
     j token
     nop
    literal:
     lbu t2, 0(a0)
     addiu a0, a0, 1
     sb t2, 0(a1)
     j token
     addiu a1, a1, 1
    finished:
     addiu t0, zero, 1
     sw t0, 0(a3)
     addiu sp, sp, -16
     sw ra, 12(sp)
     jal 0x8004b60c
     nop
     lw ra, 12(sp)
     addiu sp, sp, 16
    ready:
     j {CODE}
     nop
    """)
    loader.labels['packed'] = CAVE + len(loader.lines)*4
    image = loader.finish()+packed
    assert CAVE+len(image) <= BASE+0xE0E9+GROW, f'loader+packed {len(image)} exceeds extension'
    return loader, image


def main():
    raw = (ROOT/'extracted/USA/BUST2.BIN').read_bytes()
    offset, size = table(raw)[2]
    overlay = child(raw, 2)
    a, payload = generate()
    loader, image = make_loader(payload)
    changes = []
    def change(off, new, note):
        old = raw[off:off+len(new)]
        assert len(old) == len(new)
        changes.append((off, old, new, note))
    body_size, bss_size = struct.unpack_from('<II', overlay, 4)
    assert body_size == 0xE0E9 and bss_size == 0xF4541
    assert table(raw)[3][0] - offset - size >= GROW
    change(8+2*8+4, struct.pack('<I', size+GROW), 'entry 2 expanded inside existing archive padding')
    change(offset+4, struct.pack('<II',body_size+GROW,bss_size-GROW), 'grow code, preserve BSS end')
    # Include all original padding now part of the loaded body, not just payload.
    extension = bytearray(GROW)
    extension[CAVE-(BASE+body_size):CAVE-(BASE+body_size)+len(image)] = image
    change(offset+12+body_size, bytes(extension), 'compressed DEBUG loader and payload')
    for pc in [0x8008F890,0x8008F9D8,0x8008FF44,0x800924CC,0x800925B8,0x80098868]:
        off=offset+12+pc-BASE
        w=struct.unpack_from('<I',raw,off)[0]
        assert w & 0xffff == 0xD7B0
        change(off,struct.pack('<I',(w&0xffff0000)|(BUFFER & 0xffff)),'move temporary file buffer past added code')
    change(offset+12+0x8009C3AC-BASE,b'\x03','Options maximum selection 2 -> 3')
    change(offset+12+0x8009C46C-BASE,struct.pack('<II',70,170),'DEBUG cursor position in unused main-menu slot')
    lines=['# name: DEBUG stage select and ending viewer', '# region: USA', '# file: BUST2.BIN',
           '# description: Adds DEBUG in the existing Options font; opens black stage-select and ending-viewer menus.',
           '# tested: DuckStation cold boot, all 18 ending IDs initialize with ten correct script pointers, menu wrap/back and stage launch. No hardware test.']
    for off,old,new,note in changes:
        for p in range(0,len(new),32):
            lines.append(f'@0x{off+p:X}: {old[p:p+32].hex(" ")} -> {new[p:p+32].hex(" ")} ; {note}')
    (ROOT/'patches/debug_menu_overlay.patch').write_text('\n'.join(lines)+'\n',encoding='utf-8')
    exe=(ROOT/'extracted/USA/SLUS_011.59').read_bytes()
    pc=0x8004F778+21*4
    old=exe[pc-0x80010000+0x800:pc-0x80010000+0x804]
    assert old==struct.pack('<I',0x80092828)
    (ROOT/'patches/debug_menu_dispatch.patch').write_text(
        '# name: DEBUG Options update dispatcher\n# region: USA\n# file: SLUS_011.59\n'
        '# description: State 21 calls the extended title-overlay Options wrapper.\n'
        '# tested: Matching overlay cold-booted in DuckStation; all 18 ending IDs initialize correctly. No hardware test.\n'
        f'{pc:08X}: {old.hex(" ")} -> {struct.pack("<I",CAVE).hex(" ")}\n',encoding='utf-8')
    out=ROOT/'notes/debug_menu_research'
    (out/'debug_payload.bin').write_bytes(payload)
    (out/'debug_loader.bin').write_bytes(image)
    (out/'debug_loader_symbols.json').write_text(json.dumps(loader.labels,indent=2)+'\n')
    (out/'debug_symbols.json').write_text(json.dumps(a.labels,indent=2)+'\n')
    from capstone import Cs,CS_ARCH_MIPS,CS_MODE_MIPS32,CS_MODE_LITTLE_ENDIAN
    md=Cs(CS_ARCH_MIPS,CS_MODE_MIPS32|CS_MODE_LITTLE_ENDIAN)
    (out/'debug_payload.asm').write_text('\n'.join(f'{i.address:08X}: {i.mnemonic} {i.op_str}' for i in md.disasm(payload[:4*len(a.lines)],CODE))+'\n')
    print(f'Unpacked {len(payload)} bytes; loader+packed {len(image)} / {BASE+body_size+GROW-CAVE} bytes; generated two guarded patches.')


if __name__=='__main__':
    main()
