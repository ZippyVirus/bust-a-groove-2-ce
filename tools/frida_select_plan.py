"""Generate + verify the Frida select-row patch plan for overlay #5 (BUST2.BIN entry 5).
Reads extracted/USA/BUST2.BIN (read-only); writes frida_select_row.patch to patches/experimental/frida_select/ and
plan.json, links.txt (verification listings) to BAG2_build/generated/frida_select/."""
import sys, struct, json, os
_HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(_HERE, 'frida_assets'))
import bag, capstone
_ROOT = os.path.dirname(_HERE)
OUT = os.path.join(_ROOT, 'BAG2_build', 'generated', 'frida_select'); os.makedirs(OUT, exist_ok=True)
PATCH_OUT = os.path.join(_ROOT, 'patches', 'experimental', 'frida_select')
BIN = bag.BIN; BASE = 0x8008F6C0; BODY_OFF = 0x7E80C
def foff(ram): return BODY_OFF + (ram - BASE)
md = capstone.Cs(capstone.CS_ARCH_MIPS, capstone.CS_MODE_MIPS32 + capstone.CS_MODE_LITTLE_ENDIAN)
def dis1(w, a):
    r = list(md.disasm(struct.pack('<I', w), a))
    return ('%s %s' % (r[0].mnemonic, r[0].op_str)).strip() if r else '.word 0x%08X' % w
def u32(ram): return struct.unpack_from('<I', BIN, foff(ram))[0]
R = {n: i for i, n in enumerate('zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp ra'.split())}
def I(op, rs, rt, imm): return (op << 26) | (R[rs] << 21) | (R[rt] << 16) | (imm & 0xFFFF)
def J(op, t): return (op << 26) | ((t >> 2) & 0x3FFFFFF)
def br(op, rs, rt, pc, t): return I(op, rs, rt, (t - (pc + 4)) // 4)
NOP = 0
patches = []
def pw(ram, new, purpose, conf='Confirmed', expect=None):
    o = u32(ram)
    if expect is not None:
        assert o == expect, (hex(ram), hex(o), hex(expect))
    patches.append(dict(ram='0x%08X' % ram, file='0x%X' % foff(ram), orig=struct.pack('<I', o).hex(' '),
                        new=struct.pack('<I', new).hex(' '), orig_asm=dis1(o, ram), new_asm=dis1(new, ram),
                        purpose=purpose, confidence=conf))

G = 0x80097000      # new icon group: header 0xC + 22 objects x 0x1C = 0x274 bytes, RAM free after the entry-13 load
EXT = 0x80096CBC    # old body end = start of the file extension (slot padding)
GRID = 0x80096CF0; UV = 0x80096D28; STP = 0x80096D80; WAVE = 0x80096DB4
HOOK = 0x80096DD4; FIX = 0x80096E00; END = 0x80096E3C

# 1) icon-group relocation: every immediate that encodes 0x80096CEC / CF0 / CF8
refs = {0x8008F804: 0x6CF8, 0x8008FD90: 0x6CEC, 0x8008FE9C: 0x6CEC, 0x8008FF88: 0x6CEC, 0x800900E0: 0x6CEC,
        0x80090278: 0x6CEC, 0x80090360: 0x6CEC, 0x80090394: 0x6CEC, 0x80090430: 0x6CEC, 0x80090508: 0x6CEC,
        0x800905C0: 0x6CEC, 0x800906A8: 0x6CF8, 0x800907B0: 0x6CEC, 0x80090878: 0x6CF8, 0x800908EC: 0x6CEC,
        0x800909AC: 0x6CEC, 0x80090C30: 0x6CEC, 0x80090CB4: 0x6CEC, 0x80090D54: 0x6CEC, 0x80090E78: 0x6CF0,
        0x80090F98: 0x6CEC, 0x80094904: 0x6CEC}
for a, lo in sorted(refs.items()):
    o = u32(a); assert o & 0xFFFF == lo, hex(a)
    pw(a, (o & 0xFFFF0000) | ((G + (lo - 0x6CEC)) & 0xFFFF),
       'icon group 0x%08X -> 0x%08X' % (0x80090000 + lo, G + (lo - 0x6CEC)))
# 2) grid relocation, 6 rows + zero sentinel row
for a in (0x800922B8, 0x8009235C, 0x8009260C):
    o = u32(a); assert o & 0xFFFF == 0x60D0
    pw(a, (o & 0xFFFF0000) | (GRID & 0xFFFF), 'grid table 0x800960D0 -> 0x%08X' % GRID)
pw(0x80092350, 0x29420006, 'grid search rows 5 -> 6', expect=0x29420005)
pw(0x8009267C, 0x29420006, 'grid position rows 5 -> 6', expect=0x29420005)
pw(0x8009248C, NOP, 'drop "row 4 has no down link" (t8=4 is shared with the column test); zero row 6 ends the grid',
   expect=0xA0A00015)
# 3) object count 18 -> 22
for a, o, n, p in [(0x800924DC, 0x29C20012, 0x29C20016, 'init loop'),
                   (0x800925F8, 0x29C20012, 0x29C20016, 'link-resolve loop'),
                   (0x800929A8, 0x24120011, 0x24120015, 'draw loop 0x80092988'),
                   (0x800920E0, 0x24020011, 0x24020015, 'clear +0x19 cursor flags loop'),
                   (0x800920E4, 0x24840201, 0x24840271, 'clear loop start = obj[21]+0x19 = group+0x271'),
                   (0x800903A8, 0x24120011, 0x24120015, 'scatter loop (to stage select)'),
                   (0x80090530, 0x24070011, 0x24070015, 'state 2 fly-out loop'),
                   (0x800906BC, 0x24070011, 0x24070015, 'state 3 fall loop'),
                   (0x80090880, 0x24050011, 0x24050015, 'restore positions loop'),
                   (0x80090E14, 0x2A820012, 0x2A820016, 'new-challenger slide set-up loop'),
                   (0x80090EC8, 0x24130011, 0x24130015, 'state 6 slide loop'),
                   (0x80090FD8, 0x24130011, 0x24130015, 'state 6 restore loop')]:
    pw(a, n, 'objects 18 -> 22: ' + p, expect=o)
# 4) UV table relocation + init hook
pw(0x8008F814, 0x24C60000 | (UV & 0xFFFF), 'icon UV table 0x80096A30 -> 0x%08X (22 entries)' % UV, expect=0x24C66A30)
pw(0x8008F834, J(3, HOOK), 'jal init_hook (zero new group, desc[18] portrait ptrs = Heat) then j 0x80092274',
   expect=0x0C02489D)
# 5) unlock: bit 18 (Frida) always set; bits 0-10 as before
for a, o, n in [(0x800926C0, 0x24050001, I(0xF, 'zero', 'v0', 0x0004)), (0x800926C4, 0x01051004, I(0xD, 'v0', 'v0', 0x07FF)),
                (0x800926CC, 0x25080001, NOP), (0x800926D4, 0x2902000B, NOP), (0x800926D8, 0x1440FFFA, NOP)]:
    pw(a, n, 'unlock mask +0x10 |= 0x000407FF (chars 0-10 + Frida bit 18); bit loop removed', expect=o)
# 6) locked-icon override skipped for objects >= 19 (placeholders keep the blank icon from the UV table)
for a, o, n in [(0x800924B8, 0x240200A8, I(0xA, 't6', 'v0', 0x13)),
                (0x800924BC, 0xA0A2000D, br(4, 'v0', 'zero', 0x800924BC, 0x800924D0)),
                (0x800924C0, 0x2402001C, I(9, 'zero', 'v0', 0xA8)),
                (0x800924C4, 0xA0A7000C, I(0x28, 'a1', 'v0', 0xD)),
                (0x800924C8, 0xA0A7000E, I(0x28, 'a1', 'a3', 0xC)),
                (0x800924CC, 0xA0A2000F, I(0x28, 'a1', 'a3', 0xE))]:
    pw(a, n, 'locked override only for objects < 19 (h=28 comes from the table)', expect=o)
# 7) final-store fix-up hooks
pw(0x800917D0, J(3, FIX), 'VS final store (after stage select): jal store_fixup (tail-jumps to 0x80090B34)', expect=0x0C0242CD)
pw(0x80091974, J(3, FIX), '1P / campaign / Dance View final store: jal store_fixup', expect=0x0C0242CD)
# 8) move two small tables so names[18] / profile[18] fit in place
pw(0x80093B14, 0x24420000 | (STP & 0xFFFF), 'stage-name ptr table 0x80096B90 -> 0x%08X (frees names[18])' % STP, expect=0x24426B90)
pw(0x8009553C, 0x24630000 | (WAVE & 0xFFFF), 'wave table 0x80096C9C -> 0x%08X (frees profile[18])' % WAVE, expect=0x24636C9C)

def rd(ram, n): return BIN[foff(ram):foff(ram) + n]
grid_rows = [[0, 1, 3, 0], [6, 2, 4, 11], [10, 9, 8, 5], [13, 12, 7, 14], [17, 15, 16, 18], [19, 20, 21, 22], [0, 0, 0, 0]]
assert [list(struct.unpack_from('<4h', rd(0x800960D0 + 8 * r, 8))) for r in range(5)] == grid_rows[:5]
grid = b''.join(struct.pack('<4h', *r) for r in grid_rows)
# Frida keeps her own icon; the last three cells use the atlas's empty tile.
uv = rd(0x80096A30, 72) + bytes([44, 140, 44, 28]) + bytes([44, 168, 44, 28]) * 3
code_hook = [I(9, 'a0', 't1', -0xC), I(9, 'a0', 't2', 0x268), I(9, 't1', 't1', 4), br(5, 't1', 't2', HOOK + 12, HOOK + 8),
             I(0x2B, 't1', 'zero', -4), I(0xF, 'zero', 't1', 0x8009), I(0x23, 't1', 't2', 0x6178), I(0x23, 't1', 't3', 0x617C),
             I(0x2B, 't1', 't2', 0x64D8), J(2, 0x80092274), I(0x2B, 't1', 't3', 0x64DC)]
code_fix = [I(0xF, 'zero', 't0', 0x8006), I(0x23, 't0', 't1', -0x470), I(9, 'zero', 't2', 0x12),
            br(5, 't1', 't2', FIX + 12, FIX + 0x1C), I(9, 'zero', 't3', 2), I(0x2B, 't0', 'zero', -0x470),
            I(0x28, 't0', 't3', -0x4A8), I(0x23, 't0', 't1', -0x46C), NOP, br(5, 't1', 't2', FIX + 0x24, FIX + 0x34), NOP,
            I(0x2B, 't0', 'zero', -0x46C), I(0x28, 't0', 't3', -0x4A7), J(2, 0x80090B34), NOP]
assert HOOK + 4 * len(code_hook) == FIX and FIX + 4 * len(code_fix) == END
ext = bytearray(END - EXT)
def put(ram, b): ext[ram - EXT:ram - EXT + len(b)] = b
put(GRID, grid); put(UV, uv); put(STP, rd(0x80096B90, 52)); put(WAVE, rd(0x80096C9C, 32))
put(HOOK, b''.join(struct.pack('<I', w) for w in code_hook)); put(FIX, b''.join(struct.pack('<I', w) for w in code_fix))
assert len(ext) % 4 == 0 and all(b == 0 for b in ext[:GRID - EXT])
grow = len(ext); assert 0x7608 + grow <= 0x7800
names18 = bytes([0, 0, 0, 0, 1, 0, 0, 0]); prof18 = bytes([1] + [0xFF] * 11)
raw = []
raw.append((0x34, BIN[0x34:0x38], struct.pack('<I', 0x7608 + grow), 'TOC entry 5 size 0x7608 -> 0x%X (slot ends 0x86000)' % (0x7608 + grow)))
raw.append((0x7E804, BIN[0x7E804:0x7E80C], struct.pack('<II', 0x75FC + grow, 0x125290 - grow),
            'DBI body +0x%X, BSS -0x%X (BSS end 0x801BBF4C unchanged)' % (grow, grow)))
raw.append((foff(0x80096B90), rd(0x80096B90, 8), names18, 'names[18] (Frida) at 0x80096B90: blank 0x0 label, texture 1'))
raw.append((foff(0x80096C9C), rd(0x80096C9C, 12), prof18, 'profile[18] (Frida) at 0x80096C9C: female, other fields ???'))
for k in range(GRID - EXT, len(ext), 32):
    chunk = bytes(ext[k:k + 32]); o = BIN[foff(EXT) + k:foff(EXT) + k + len(chunk)]; assert all(b == 0 for b in o)
    raw.append((foff(EXT) + k, o, chunk, 'extension 0x%08X' % (EXT + k)))
L = ['# name: EXPERIMENT Character select: Frida row', '# region: USA', '# file: BUST2.BIN',
     '# description: Overlay #5 gains a sixth icon row: Frida (object 18 -> stores id 0, costume 2) and three blank',
     '#  placeholders. Icon group moves to 0x%08X (free after the entry-13 load); grid/UV/tables/code use 0x%X bytes' % (G, grow),
     '#  of entry 5 slot padding. Generated by build_plan.py.', '# tested: untested (static design only).']
for p in sorted(patches, key=lambda p: int(p['file'], 16)):
    L.append('@%s: %s -> %s ; %s %s (was %s) - %s' % (p['file'], p['orig'], p['new'], p['ram'][2:], p['new_asm'], p['orig_asm'], p['purpose']))
for off, o, n, c in raw:
    L.append('@0x%X: %s -> %s ; %s' % (off, o.hex(' '), n.hex(' '), c))
open(os.path.join(PATCH_OUT, 'frida_select_row.patch'), 'w').write('\n'.join(L) + '\n')
# patched overlay body in memory: disassemble new code, simulate the link builder
body = bytearray(bag.ovl(5)) + bytearray(grow)
for p in patches:
    o = int(p['ram'], 16) - BASE; body[o:o + 4] = bytes.fromhex(p['new'])
body[0x80096B90 - BASE:0x80096B98 - BASE] = names18; body[0x80096C9C - BASE:0x80096CA8 - BASE] = prof18
body[EXT - BASE:END - BASE] = ext
open(os.path.join(OUT, 'ovl5_patched_body.bin'), 'wb').write(body)
lst = []
for a in range(HOOK, END, 4):
    w = struct.unpack_from('<I', body, a - BASE)[0]; lst.append('%08X: %08X  %s' % (a, w, dis1(w, a)))
def sim(mask):
    g = [list(struct.unpack_from('<4h', body, GRID - BASE + 8 * r)) for r in range(7)]
    def cell(rr, cc):
        v = g[rr][cc] & 0xFF
        return v if (v == 0 or (mask >> ((v - 1) & 31)) & 1) else -v
    objs = []
    for t6 in range(22):
        r, c = [(r, c) for r in range(6) for c in range(4) if g[r][c] == t6 + 1][0]
        L4 = [cell(r - 1, c) if r > 0 else 0, cell(r + 1, c), cell(r, c - 1) if c > 0 else 0, cell(r, c + 1) if c < 3 else 0]
        locked = not (mask >> t6) & 1
        u = list(body[UV - BASE + 4 * t6:UV - BASE + 4 * t6 + 4])
        if locked and t6 < 19: u = [44, 168, u[2], u[3]]
        objs.append(dict(o=t6, rc=(r, c), L=L4, uv=u, xy=(-0x5E + c * 0x2F, r * 28)))
    for k in range(4):
        for ob in objs:
            v = ob['L'][k]
            while v < 0: v = objs[-v - 1]['L'][k]
            ob['L'][k] = v
    return objs
txt = []
for name, mask in [('all secrets unlocked', (1 << 19) - 1), ('fresh save (0-10 + Frida)', 0x7FF | (1 << 18))]:
    txt.append('== ' + name + ': links are object+1 (0 = none), order up/down/left/right')
    for ob in sim(mask):
        txt.append(' obj %2d row %d col %d xy %-10s links %-18s uv %s' % (ob['o'], ob['rc'][0], ob['rc'][1], ob['xy'], ob['L'], ob['uv']))
open(os.path.join(OUT, 'links.txt'), 'w').write('\n'.join(txt + ['', '== new code'] + lst) + '\n')
plan = dict(overlay=dict(entry=5, ram_base='0x8008F6C0', body_file_offset='0x7E80C', old_body_end='0x80096CBC',
                         new_body_end='0x%08X' % END, growth='0x%X' % grow, slot_end_file='0x86000',
                         new_group='0x%08X' % G, new_group_size='0x274'),
            layout=dict(grid='0x%08X' % GRID, uv='0x%08X' % UV, stage_name_ptrs='0x%08X' % STP, wave='0x%08X' % WAVE,
                        init_hook='0x%08X' % HOOK, store_fixup='0x%08X' % FIX),
            grid_rows=grid_rows, instruction_patches=sorted(patches, key=lambda p: int(p['ram'], 16)),
            raw_patches=[dict(file='0x%X' % o, orig=a.hex(' '), new=b.hex(' '), comment=c) for o, a, b, c in raw], new_code=lst)
json.dump(plan, open(os.path.join(OUT, 'plan.json'), 'w'), indent=1)
print(len(patches), 'instruction patches;', len(raw), 'raw lines; growth 0x%X' % grow)
print('\n'.join(lst)); print('\n'.join(txt))
