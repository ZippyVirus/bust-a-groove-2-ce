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


# Options rows: label y for rows 0..4 (the cursor dot sits 2 px higher).
ROW_Y = [62, 90, 118, 146, 174]
LABEL_X, VALUE_X = 94, 260
# US/JP box text offsets below the row's y (VIBRATION's ON/OFF box geometry).
POPUP_US_DY, POPUP_JP_DY = 3, 15
# Spare padding byte inside the 0x80-byte block the game saves to the card.
SOUNDTRACK_BYTE = 0x8004F687
# Soundtrack rows 1..4 and their bit in SOUNDTRACK_BYTE (see patches/soundtrack_select.patch).
SOUNDTRACK_ROWS = [('COMET', 8), ('SHORTY', 4), ('KITTY-N', 1), ('KELLY', 2)]
# One-shot "character select leads to the ending" flag (see patches/ending_viewer_select.patch).
VIEWER_FLAG = 0x8002ED48
ORIGINAL_LABELS = [0x8008F76C, 0x8008F77C, 0x8008F788]   # SOUND OPTION, MEMORY CARD, VIBRATION


def generate():
    """Options-style TWEAKS and DEBUG pages drawn by the game's own Options main list.

    Pages: 0 main, 1 TWEAKS, 2 SOUNDTRACK, 3 DEBUG, 4 STAGE SELECT.
    The main-list handler reads its three label pointers from `labels`; this wrapper
    fills them per page, blocks pad input while a page is open, and draws rows 3-4
    and the value column itself.
    """
    a = Assembler(CODE)
    a.add(f"""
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
 lhu t0, -670(s2)
 lhu t1, -662(s2)
 nop
 or s3, t0, t1
 lbu t0, 0(s0)
 nop
 bne t0, zero, paged
 nop
 # Main list: X on TWEAKS (row 3) or DEBUG (row 4) opens a page.
 lbu t0, 0x1ab8(s1)
 lbu t1, 0x1ab9(s1)
 nop
 or t0, t0, t1
 lbu t1, 0x1aa8(s1)
 nop
 or t0, t0, t1
 lw t1, 0x1be4(s1)
 nop
 or t0, t0, t1
 bne t0, zero, frame
 nop
 andi t0, s3, 0x40
 beq t0, zero, frame
 nop
 lbu t0, 0x1ad5(s1)
 addiu t1, zero, 3
 beq t0, t1, open
 addiu a0, zero, 1
 addiu t1, zero, 4
 bne t0, t1, frame
 addiu a0, zero, 3
open:
 j enter
 sb t0, 2(s0)
paged:
 lbu t2, 1(s0)
 nop
 bne t2, zero, popup
 nop
 andi t1, s3, 0x10
 bne t1, zero, back
 nop
 la t2, rowinfo
 sll t0, t0, 1
 addu t2, t2, t0
 lbu t3, 0(t2)
 lbu t4, 1(t2)
 lbu t1, 0x1ad5(s1)
 andi t0, s3, 0x1000
 beq t0, zero, try_down
 nop
 beq t1, t3, moved
 addu t0, t4, zero
 j moved
 addiu t0, t1, -1
try_down:
 andi t0, s3, 0x4000
 beq t0, zero, act
 nop
 beq t1, t4, moved
 addu t0, t3, zero
 addiu t0, t1, 1
moved:
 sb t0, 0x1ad5(s1)
 jal sfx
 addiu a0, zero, 0x200
 j block
 nop
act:
 lbu t0, 0(s0)
 addiu t2, zero, 2
 beq t0, t2, act_sound
 nop
 andi t2, s3, 0x840
 beq t2, zero, block
 addiu t2, zero, 1
 beq t0, t2, enter
 addiu a0, zero, 2
 addiu t2, zero, 3
 bne t0, t2, launch
 nop
 beq t1, zero, enter
 addiu a0, zero, 4
 j launch_viewer
 nop
act_sound:
 # X/Start opens a US/JP box like VIBRATION's ON/OFF, highlighting the current choice.
 andi t2, s3, 0x840
 beq t2, zero, block
 nop
 jal popup_bit
 nop
 and t4, t4, t2
 sltiu t4, t4, 1
 xori t4, t4, 1
 sb t4, 3(s0)
 addiu t1, zero, 1
 sb t1, 1(s0)
 jal sfx
 addiu a0, zero, 0x201
 j block
 nop
popup:
 # Box open: Up/Down choose, X/Start confirm, Triangle cancel.
 andi t1, s3, 0x10
 bne t1, zero, popup_close
 nop
 andi t1, s3, 0x5000
 beq t1, zero, popup_confirm
 nop
 lbu t1, 3(s0)
 nop
 xori t1, t1, 1
 sb t1, 3(s0)
 jal sfx
 addiu a0, zero, 0x200
 j block
 nop
popup_confirm:
 andi t1, s3, 0x840
 beq t1, zero, block
 nop
 jal popup_bit
 nop
 or t4, t4, t2
 xor t4, t4, t2
 lbu t1, 3(s0)
 nop
 beq t1, zero, popup_store
 nop
 or t4, t4, t2
popup_store:
 sb t4, {SOUNDTRACK_BYTE - 0x80050000}(t3)
popup_close:
 sb zero, 1(s0)
 jal sfx
 addiu a0, zero, 0x201
 j block
 nop
popup_bit:
 # t2 = this row's bit, t3 = 0x80050000, t4 = soundtrack byte.
 lbu t1, 0x1ad5(s1)
 la t2, bits
 addu t2, t2, t1
 lbu t2, -1(t2)
 lui t3, 0x8005
 lbu t4, {SOUNDTRACK_BYTE - 0x80050000}(t3)
 jr ra
 nop
enter:
 # a0 = page; the cursor goes to the page's first row.
 sb a0, 0(s0)
 la t2, rowinfo
 sll t0, a0, 1
 addu t2, t2, t0
 lbu t0, 0(t2)
 nop
 sb t0, 0x1ad5(s1)
 jal sfx
 addiu a0, zero, 0x201
 j block
 nop
back:
 la t2, parent
 addu t2, t2, t0
 lbu a0, 0(t2)
 lbu t1, 5(t2)
 sb a0, 0(s0)
 bne a0, zero, back_set
 nop
 lbu t1, 2(s0)
back_set:
 sb t1, 0x1ad5(s1)
 jal sfx
 addiu a0, zero, 0x201
block:
 sh zero, -672(s2)
 sh zero, -670(s2)
 sh zero, -664(s2)
 sh zero, -662(s2)
frame:
 lbu t0, 0(s0)
 la s4, pages
 sll t1, t0, 2
 sll t0, t0, 4
 addu t0, t0, t1
 addu s4, s4, t0
 la t2, labels
 lw t0, 0(s4)
 lw t1, 4(s4)
 sw t0, 0(t2)
 lw t0, 8(s4)
 sw t1, 4(t2)
 sw t0, 8(t2)
 jal 0x80092828
 nop
 lbu t0, 0x1ab8(s1)
 nop
 bne t0, zero, done
 nop
 lw a0, 12(s4)
 addiu a2, zero, {LABEL_X}
 jal item
 addiu a1, zero, 3
 lw a0, 16(s4)
 addiu a2, zero, {LABEL_X}
 jal item
 addiu a1, zero, 4
 lbu t0, 0(s0)
 addiu t1, zero, 2
 bne t0, t1, done
 nop
 addiu s4, zero, 1
values_loop:
 lbu t0, 1(s0)
 lbu t1, 0x1ad5(s1)
 beq t0, zero, values_show
 nop
 beq t1, s4, values_next
 nop
values_show:
 la t2, bits
 addu t2, t2, s4
 lbu t2, -1(t2)
 lui t3, 0x8005
 lbu t3, {SOUNDTRACK_BYTE - 0x80050000}(t3)
 la a0, us_label
 and t3, t3, t2
 beq t3, zero, values_draw
 nop
 la a0, jp_label
values_draw:
 addu a1, s4, zero
 jal item
 addiu a2, zero, {VALUE_X}
values_next:
 addiu s4, s4, 1
 addiu t0, zero, 5
 bne s4, t0, values_loop
 nop
 lbu t0, 1(s0)
 nop
 beq t0, zero, done
 nop
 # Open box: US above JP, chosen one red (popup_hook queues the frame).
 lbu t0, 0x1ad5(s1)
 la t1, rowy
 addu t1, t1, t0
 lbu s4, 0(t1)
 lbu t0, 3(s0)
 la a0, us_label
 addiu a1, zero, {VALUE_X}
 addiu a2, s4, {POPUP_US_DY}
 addiu a3, zero, 6
 beq t0, zero, popup_us
 nop
 addiu a3, zero, 5
popup_us:
 jal text
 nop
 lbu t0, 3(s0)
 la a0, jp_label
 addiu a1, zero, {VALUE_X}
 addiu a2, s4, {POPUP_JP_DY}
 addiu a3, zero, 5
 beq t0, zero, popup_jp
 nop
 addiu a3, zero, 6
popup_jp:
 jal text
 nop
 j done
 nop
launch:
 # STAGE SELECT: row 0 -> progression 7 (Robo-Z), row 1 -> 16 (Pander).
 lbu t0, 0x1ad5(s1)
 addiu s4, zero, 7
 beq t0, zero, launch_common
 nop
 j launch_common
 addiu s4, zero, 16
launch_viewer:
 # ENDING VIEWER: normal character select; the exe hook turns its battle start into the ending.
 lui t0, 0x8003
 addiu t1, zero, 1
 sb t1, {VIEWER_FLAG - 0x80030000}(t0)
 addu s4, zero, zero
launch_common:
 jal 0x800927f4
 nop
 jal 0x8002c9cc
 nop
 jal 0x8001fe24
 nop
 sb s4, -900(s2)
 addiu t0, s2, -1160
 addu t0, t0, s4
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
item:
 # a0 = string, a1 = row, a2 = x. Red when the cursor is on the row.
 la t0, rowy
 addu t0, t0, a1
 lbu t1, 0(t0)
 lbu t2, 0x1ad5(s1)
 addiu a3, zero, 5
 bne t2, a1, item_draw
 nop
 addiu a3, zero, 6
item_draw:
 addu a1, a2, zero
 j text
 addu a2, t1, zero
popup_hook:
 # Called by the Options update in place of its popup routine 0x800951A0 (after the
 # primitive reset, before the panel), so an open US/JP box frame sits above the panel
 # exactly like VIBRATION's.
 addiu sp, sp, -40
 sw ra, 36(sp)
 jal 0x800951a0
 nop
 la t0, state
 lbu t1, 1(t0)
 nop
 beq t1, zero, popup_hook_done
 nop
 lui t2, 0x8019
 lbu t1, 0x1ad5(t2)
 la t0, rowy
 addu t0, t0, t1
 lbu a1, 0(t0)
 addiu t0, zero, 128
 sw t0, 16(sp)
 sw t0, 20(sp)
 sw t0, 24(sp)
 sw zero, 28(sp)
 addiu a0, zero, {VALUE_X - 8}
 addiu a2, zero, 42
 jal 0x80096990
 addiu a3, zero, 10
popup_hook_done:
 lw ra, 36(sp)
 addiu sp, sp, 40
 jr ra
 nop
sfx:
 addiu a1, zero, -1
 addiu a2, zero, -1
 j 0x8002d230
 addiu a3, zero, -1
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
""")
    data = bytearray()
    def at(label):
        a.labels[label] = CODE + 4*len(a.lines) + len(data)
    # Word data first (aligned): private state, the main list's label pointers, page rows.
    at('state'); data.extend(b'\0'*4)          # page, unused, saved main cursor, unused
    at('labels'); data.extend(struct.pack('<3I', *ORIGINAL_LABELS))
    page_rows = [
        [ORIGINAL_LABELS[0], ORIGINAL_LABELS[1], ORIGINAL_LABELS[2], 'TWEAKS', 'DEBUG'],
        ['SOUNDTRACK', '', '', '', ''],
        ['SOUNDTRACK'] + [name for name, _ in SOUNDTRACK_ROWS],
        ['STAGE SELECT', 'ENDING VIEWER', '', '', ''],
        ['ROBO-Z', 'PANDER', '', '', ''],
    ]
    at('pages'); pages_offset = len(data); data.extend(b'\0' * 20 * len(page_rows))
    # Byte tables: first/last selectable row per page; parent page; row to return to.
    at('rowinfo'); data.extend(bytes([0,4, 0,0, 1,4, 0,1, 0,1]))
    at('parent'); data.extend(bytes([0, 0, 1, 0, 3]))
    data.extend(bytes([0, 0, 0, 0, 0]))
    at('bits'); data.extend(bytes(mask for _, mask in SOUNDTRACK_ROWS))
    at('rowy'); data.extend(bytes(ROW_Y))
    string_at = {}
    for s in ['TWEAKS', 'DEBUG', 'SOUNDTRACK', 'STAGE SELECT', 'ENDING VIEWER', 'ROBO-Z', 'PANDER',
              'US', 'JP', ''] + [name for name, _ in SOUNDTRACK_ROWS]:
        string_at[s] = CODE + 4*len(a.lines) + len(data)
        data.extend(s.encode() + b'\0')
    a.labels['us_label'], a.labels['jp_label'] = string_at['US'], string_at['JP']
    for p, row in enumerate(page_rows):
        for r, value in enumerate(row):
            ptr = value if isinstance(value, int) else string_at[value]
            struct.pack_into('<I', data, pages_offset + 4*(5*p + r), ptr)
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
    change(offset+12+0x8009C3AC-BASE,b'','Options maximum selection 2 -> 4 (TWEAKS, DEBUG)')
    # Shift the main list up to fit five rows: label y at 0x8009C3C4 (x,y words), cursor y at 0x8009C454.
    for row, y in enumerate(ROW_Y[:3]):
        change(offset+12+0x8009C3C8+8*row-BASE,struct.pack('<I',y),f'Options label row {row} y')
    for row, y in enumerate(ROW_Y):
        change(offset+12+0x8009C454+8*row-BASE,struct.pack('<II',70,y-2),f'Options cursor row {row}')
    # The VIBRATION ON/OFF popup is placed at the old row height (0x8F); follow the moved row.
    pc=0x80093278
    assert struct.unpack_from('<I',raw,offset+12+pc-BASE)[0] == 0x2402008F
    change(offset+12+pc-BASE,struct.pack('<I',0x24020000|ROW_Y[2]),'VIBRATION popup y follows row 2')
    # The Options update's popup call goes through popup_hook (US/JP box frame).
    pc=0x80092864
    assert struct.unpack_from('<I',raw,offset+12+pc-BASE)[0] == 0x0C025468
    change(offset+12+pc-BASE,struct.pack('<I',0x0C000000|((a.labels['popup_hook']>>2)&0x3FFFFFF)),'Options popup call -> popup_hook')
    # Main-list labels come from the page table in the payload instead of fixed strings.
    for row, (pc, old_lo) in enumerate([(0x80093420,0xF76C),(0x80093470,0xF77C),(0x800934BC,0xF788)]):
        target = a.labels['labels'] + 4*row
        assert struct.unpack_from('<II',raw,offset+12+pc-BASE) == (0x3C028009, 0x24420000|old_lo)
        hi = ((target + 0x8000) >> 16) & 0xffff
        change(offset+12+pc-BASE,struct.pack('<II',0x3C020000|hi,0x8C420000|(target & 0xffff)),
               f'Options row {row} label pointer from page table')
    lines=['# name: Options TWEAKS and DEBUG pages', '# region: USA', '# file: BUST2.BIN',
           '# description: Options list shifted up with TWEAKS and DEBUG rows opening Options-style pages: Soundtrack US/JP, stage select, ending viewer via character select.',
           '# tested: see notes/OPTIONS_TWEAKS_IMPLEMENTATION.md.']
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
