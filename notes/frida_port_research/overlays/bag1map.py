"""bag1map.py: run each BAG1 character's node-map function (exe table 0x80057EC4, P1, index = char id)
in a tiny MIPS emulator and print the slot -> track lists it writes.
BAG1 lists: char+0x36B4 (30 slots, roots 1+2), char+0x36D2 (30 slots, root 3), plus extra bytes (+0x36F2..).
BAG2 equivalents: char+0x7CC / +0x7EA. Variant flag: BAG1 char+4 (costume), BAG2 char+6."""
import struct, glob, os, sys, json
HERE = os.path.dirname(os.path.abspath(__file__))
EXE = r'C:\Bust a Groove 2 CE\extracted\BAG1_USA\SCUS_942.63'
BASE = 0x801DA778
NAMES = ['HEAT', 'STRI', 'FRIE', 'HAM_', 'KERY', 'SYOW', 'PINK', 'KITY', 'HIRO', 'GAS_', 'KAPO', 'ROBO', 'PET_', 'SHOP']
CHAR = 0x30000000

def s16(x): return x - 0x10000 if x & 0x8000 else x

def emulate(img, base, start, variant, var_off):
    r = [None] * 32; r[0] = 0; r[4] = CHAR; r[31] = 0xDEAD0000; r[29] = 0x7FFF0000
    mem = {}; pc = start; npc = pc + 4; delay = None
    for _ in range(20000):
        if pc == 0xDEAD0000: return mem, 'ok'
        if not (base <= pc < base + len(img)): return mem, 'left@%x' % pc
        w = struct.unpack_from('<I', img, pc - base)[0]
        op = w >> 26; rs = (w >> 21) & 31; rt = (w >> 16) & 31; rd = (w >> 11) & 31; imm = w & 0xFFFF; fn = w & 63
        a, b = r[rs], r[rt]; jump = None
        if op == 0:
            if fn == 8: jump = a
            elif fn in (0x21, 0x20): r[rd] = (a + b) & 0xFFFFFFFF if a is not None and b is not None else None
            elif fn == 0x25: r[rd] = (a | b) if a is not None and b is not None else None
            elif fn == 0x23: r[rd] = (a - b) & 0xFFFFFFFF if a is not None and b is not None else None
            elif fn == 0: r[rd] = (b << ((w >> 6) & 31)) & 0xFFFFFFFF if b is not None else None
            elif fn == 9: return mem, 'jalr@%x' % pc
            else: r[rd] = None
        elif op == 9: r[rt] = (a + s16(imm)) & 0xFFFFFFFF if a is not None else None
        elif op == 0xD: r[rt] = a | imm if a is not None else None
        elif op == 0xC: r[rt] = a & imm if a is not None else None
        elif op == 0xF: r[rt] = imm << 16
        elif op == 0xA: r[rt] = int((a if a < 0x80000000 else a - 2**32) < s16(imm)) if a is not None else None
        elif op == 0xB: r[rt] = int(a < (s16(imm) & 0xFFFFFFFF)) if a is not None else None
        elif op in (0x20, 0x24, 0x21, 0x25, 0x23):
            ad = (a + s16(imm)) & 0xFFFFFFFF if a is not None else None
            if ad == CHAR + var_off and op in (0x20, 0x24): r[rt] = variant
            elif ad is not None and ad in mem and op in (0x20, 0x24): r[rt] = mem[ad]
            else: r[rt] = None
        elif op in (0x28, 0x29, 0x2B):
            ad = (a + s16(imm)) & 0xFFFFFFFF if a is not None else None
            if ad is not None and CHAR <= ad < CHAR + 0x10000 and op == 0x28:
                mem[ad] = b & 0xFF if b is not None else None
        elif op in (4, 5, 6, 7, 1):
            if a is None or (op in (4, 5) and b is None): return mem, 'branch?@%x' % pc
            sa = a - 2**32 if a & 0x80000000 else a
            c = {4: lambda: a == b, 5: lambda: a != b, 6: lambda: sa <= 0, 7: lambda: sa > 0,
                 1: lambda: (sa < 0) if rt == 0 else (sa >= 0)}[op]()
            if c: jump = npc + (s16(imm) << 2)
        elif op == 2: jump = (pc & 0xF0000000) | ((w & 0x3FFFFFF) << 2)
        elif op == 3: return mem, 'call@%x' % pc
        r[0] = 0
        if delay is not None:
            pc, npc, delay = delay, delay + 4, None
            continue
        if jump is not None: delay = jump
        pc, npc = npc, npc + 4
    return mem, 'steps'

def lists(mem, off0, extra_to):
    L1 = [mem.get(CHAR + off0 + k, 0xFF) for k in range(30)]
    L2 = [mem.get(CHAR + off0 + 30 + k, 0xFF) for k in range(30)]
    ex = {hex(a - CHAR): v for a, v in sorted(mem.items()) if a - CHAR >= off0 + 60 or a - CHAR < off0}
    return L1, L2, ex

def fmt(L): return ' '.join('..' if v == 0xFF else '%2d' % v for v in L)

if __name__ == '__main__':
    m = open(EXE, 'rb').read()[0x800:]
    T2 = struct.unpack_from('<14I', m, 0x80057EC4 - 0x80010000)
    out = {}
    for cid, n in enumerate(NAMES):
        img = open(os.path.join(HERE, 'bin', 'P_%sA1.bin' % n), 'rb').read()
        res = {}
        for v in (0, 1):
            mem, st = emulate(img, BASE, T2[cid], v, 4)
            L1, L2, ex = lists(mem, 0x36B4, 0)
            res[v] = (L1, L2, ex, st)
        print('%2d %s %s%s' % (cid, n, res[0][3], '' if res[0][:3] == res[1][:3] else '  (costume-dependent)'))
        for v in (0, 1) if res[0][:3] != res[1][:3] else (0,):
            print('   v%d +36B4: %s' % (v, fmt(res[v][0])))
            print('   v%d +36D2: %s' % (v, fmt(res[v][1])))
            if res[v][2]: print('   v%d extra: %s' % (v, res[v][2]))
        out[n] = {v: {'roots12': res[v][0], 'root3': res[v][1], 'extra': res[v][2]} for v in (0, 1)}
    json.dump(out, open(os.path.join(HERE, 'bag1_maps.json'), 'w'), indent=1)
