"""Offline equivalence check: generator assembly payload vs compiled ce_pages.c payload.

A small MIPS-I interpreter runs one Options frame (CEOptions_Update) and both hooks
from many starting states and pad inputs. Game routines are stubs that record their
arguments (strings dereferenced, not pointers) and return scripted values. For each
case the two builds must produce the same call sequence, the same writes to game RAM
and the same page/popup/saved-row/choice state, and every C entry must return with
sp/s0-s7/fp/gp preserved. No game, emulator or shared file is involved.
"""
import itertools
import json
from pathlib import Path
import struct
import sys

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
MAGIC = 0x80001000          # return address that ends a call
STACK = 0x801FFF00

STUBS = {
    0x80092828: 'Options_UpdateRetail', 0x800951A0: 'Options_UpdateRetailPopup',
    0x800927F4: 'Options_CloseAudio', 0x8002C9CC: 'Options_PrepareMode', 0x8001FE24: 'Options_ResetMode',
    0x8001F970: 'Font_DrawText', 0x8002D230: 'Sound_PlayEffect', 0x80096990: 'Options_DrawPopupFrame',
    0x8009636C: 'Options_TransitionStart', 0x8009638C: 'Options_TransitionAtPeak',
}
RETAIL_STRINGS = {0x8008F76C: b'SOUND OPTION', 0x8008F77C: b'MEMORY CARD', 0x8008F788: b'VIBRATION'}
SIGNED = lambda v: v - (1 << 32) if v & 0x80000000 else v


class Machine:
    def __init__(self, image, base, peak):
        self.mem = {}
        for i, b in enumerate(image):
            self.mem[base + i] = b
        for a, s in RETAIL_STRINGS.items():
            for i, b in enumerate(s + b'\0'):
                self.mem[a + i] = b
        self.code = (base, base + len(image))
        self.r = [0] * 32
        self.hi = self.lo = 0
        self.calls, self.writes, self.peak = [], {}, peak

    def rd(self, a, n):
        return int.from_bytes(bytes(self.mem.get(a + i, 0) for i in range(n)), 'little')

    def wr(self, a, v, n):
        for i in range(n):
            self.mem[a + i] = (v >> 8 * i) & 0xff
            if not self.code[0] <= a + i < self.code[1] and not STACK - 0x1000 <= a + i < STACK + 0x100:
                self.writes[a + i] = (v >> 8 * i) & 0xff

    def cstr(self, a):
        out = bytearray()
        while self.mem.get(a + len(out), 0) and len(out) < 64:
            out.append(self.mem[a + len(out)])
        return out.decode('ascii', 'replace')

    def stub(self, pc):
        name, a, sp = STUBS[pc], self.r[4:8], self.r[29]
        arg = lambda k: self.rd(sp + 4 * k, 4)
        if name == 'Font_DrawText':
            rec = (name, a[0] & 0xff, a[1] & 0xff, a[2] & 0xff, SIGNED(a[3]) & 0xffff, arg(4) & 0xffff,
                   arg(5) & 0xffff, arg(6), arg(7) & 0xffff, self.cstr(arg(8)))
        elif name == 'Sound_PlayEffect':
            rec = (name, a[0], a[1], a[2], a[3])
        elif name == 'Options_DrawPopupFrame':
            rec = (name, a[0], a[1], a[2] & 0xffff, a[3], arg(4) & 0xff, arg(5) & 0xff, arg(6) & 0xff, arg(7) & 0xff)
        elif name == 'Options_UpdateRetail':
            rec = (name, tuple(self.cstr(self.rd(self.labels + 4 * i, 4)) for i in range(3)))
        else:
            rec = (name,)
        self.calls.append(rec)
        self.r[2] = self.peak if name == 'Options_TransitionAtPeak' else 0
        return self.r[31]

    def call(self, entry, limit=20000):
        r = self.r
        r[29], r[31] = STACK, MAGIC
        saved = {i: 0x11110000 + i for i in (16, 17, 18, 19, 20, 21, 22, 23, 28, 30)}
        for i, v in saved.items():
            r[i] = v
        pc, npc = entry, entry + 4
        for _ in range(limit):
            if pc == MAGIC:
                bad = [i for i, v in saved.items() if r[i] != v] + ([29] if r[29] != STACK else [])
                if bad:
                    raise AssertionError(f'callee-saved registers changed: {bad}')
                return r[2]
            if pc in STUBS:
                pc = self.stub(pc); npc = pc + 4
                continue
            if not self.code[0] <= pc < self.code[1]:
                raise AssertionError(f'execution left the payload at {pc:08X}')
            w = self.rd(pc, 4)
            pc, npc = npc, self.step(w, pc, npc)
            r[0] = 0
        raise AssertionError('no return')

    def step(self, w, pc, npc):
        r = self.r
        op, rs, rt, rd, sh, fn = w >> 26, w >> 21 & 31, w >> 16 & 31, w >> 11 & 31, w >> 6 & 31, w & 63
        imm = w & 0xffff; simm = imm - 0x10000 if imm & 0x8000 else imm
        u = lambda v: v & 0xffffffff
        target = npc + (simm << 2)
        nxt = npc + 4
        if op == 0:
            if fn == 0: r[rd] = u(r[rt] << sh)
            elif fn == 2: r[rd] = r[rt] >> sh
            elif fn == 3: r[rd] = u(SIGNED(r[rt]) >> sh)
            elif fn == 4: r[rd] = u(r[rt] << (r[rs] & 31))
            elif fn == 6: r[rd] = r[rt] >> (r[rs] & 31)
            elif fn == 7: r[rd] = u(SIGNED(r[rt]) >> (r[rs] & 31))
            elif fn == 8: nxt = r[rs]
            elif fn == 9: r[rd] = npc + 4; nxt = r[rs]
            elif fn == 16: r[rd] = self.hi
            elif fn == 18: r[rd] = self.lo
            elif fn == 25: p = r[rs] * r[rt]; self.lo, self.hi = u(p), u(p >> 32)
            elif fn == 27: self.lo, self.hi = (r[rs] // r[rt], r[rs] % r[rt]) if r[rt] else (0, 0)
            elif fn in (32, 33): r[rd] = u(r[rs] + r[rt])
            elif fn in (34, 35): r[rd] = u(r[rs] - r[rt])
            elif fn == 36: r[rd] = r[rs] & r[rt]
            elif fn == 37: r[rd] = r[rs] | r[rt]
            elif fn == 38: r[rd] = r[rs] ^ r[rt]
            elif fn == 39: r[rd] = u(~(r[rs] | r[rt]))
            elif fn == 42: r[rd] = int(SIGNED(r[rs]) < SIGNED(r[rt]))
            elif fn == 43: r[rd] = int(r[rs] < r[rt])
            else: raise ValueError(f'special {fn} at {pc:08X}')
        elif op == 1:
            v = SIGNED(r[rs])
            if rt == 0 and v < 0 or rt == 1 and v >= 0: nxt = target
        elif op == 2: nxt = (npc & 0xF0000000) | (w & 0x3ffffff) << 2
        elif op == 3: r[31] = npc + 4; nxt = (npc & 0xF0000000) | (w & 0x3ffffff) << 2
        elif op == 4: nxt = target if r[rs] == r[rt] else nxt
        elif op == 5: nxt = target if r[rs] != r[rt] else nxt
        elif op == 6: nxt = target if SIGNED(r[rs]) <= 0 else nxt
        elif op == 7: nxt = target if SIGNED(r[rs]) > 0 else nxt
        elif op in (8, 9): r[rt] = u(r[rs] + simm)
        elif op == 10: r[rt] = int(SIGNED(r[rs]) < simm)
        elif op == 11: r[rt] = int(r[rs] < u(simm))
        elif op == 12: r[rt] = r[rs] & imm
        elif op == 13: r[rt] = r[rs] | imm
        elif op == 14: r[rt] = r[rs] ^ imm
        elif op == 15: r[rt] = imm << 16
        elif op in (32, 33, 35, 36, 37):
            a = u(r[rs] + simm); n = {32: 1, 36: 1, 33: 2, 37: 2, 35: 4}[op]
            v = self.rd(a, n)
            if op == 32 and v & 0x80: v -= 0x100
            if op == 33 and v & 0x8000: v -= 0x10000
            r[rt] = u(v)
        elif op in (40, 41, 43):
            self.wr(u(r[rs] + simm), r[rt], {40: 1, 41: 2, 43: 4}[op])
        else: raise ValueError(f'opcode {op} at {pc:08X}')
        return nxt


def builds():
    sys.path.insert(0, str(ROOT / 'tools')); sys.path.insert(0, str(HERE))
    import build_debug_menu
    a, asm = build_debug_menu.generate()
    asm_sym = dict(update=a.labels['entry'], popup=a.labels['popup_hook'], transition=a.labels['option_transition_hook'],
                   state=a.labels['state'], labels=a.labels['labels'])
    c = (HERE / 'out/payload.bin').read_bytes()
    receipt = json.loads((HERE / 'out/symbols.json').read_text())
    c_sym = dict(update=int(receipt['CEOptions_Update'], 16), popup=int(receipt['CEOptions_PopupHook'], 16),
                 transition=int(receipt['CEOptions_TransitionHook'], 16), state=int(receipt['CEOptions_State'], 16),
                 labels=int(receipt['CEOptions_MainLabels'], 16))
    return ('asm', asm, asm_sym), ('C', c, c_sym)


PAD = dict(none=0, up=0x1000, down=0x4000, updown=0x5000, cross=0x40, start=0x800, back=0x10,
           crossback=0x50, crossup=0x1040)
LAST = [4, 1, 4, 1, 1, 2]


def cases():
    for page in range(6):
        for row, popup, choice, pad, tweaks, peak in itertools.product(
                range(5), (0, 1), (0, 1, 2), PAD, (0x00, 0x2A, 0x3F), (0, 1)):
            if page == 0 and (popup or choice):
                continue
            if popup and page not in (2, 5):
                continue
            # The two pads share one pressed mask; put the input on the second pad half the time.
            for which, saved, native in ((0, 3, 0), (1, 4, 0), (0, 0, 1)):
                if native and page:
                    continue
                yield dict(page=page, row=row, popup=popup, choice=choice, pad=pad, which=which,
                           saved=saved, tweaks=tweaks, peak=peak, native_busy=native)


def run(build, case, entry_kind):
    name, image, sym = build
    m = Machine(image, 0x8009DF00, case['peak'])
    m.labels = sym['labels']
    for i, v in enumerate((case['page'], case['popup'], case['saved'], case['choice'])):
        m.mem[sym['state'] + i] = v
    m.mem[0x80191AD5] = case['row']
    m.mem[0x8004F687] = case['tweaks']
    pad = PAD[case['pad']]
    m.mem[0x8005FD62 + 8 * case['which']] = pad & 0xff; m.mem[0x8005FD63 + 8 * case['which']] = pad >> 8
    m.mem[0x8005FD60] = 0x34  # held mask: must be cleared together with the new-press masks
    if case['native_busy']:
        m.mem[0x80191AB9] = 1
    m.writes = {}
    v = m.call(sym[entry_kind])
    state = tuple(m.mem.get(sym['state'] + i, 0) for i in range(4))
    return dict(calls=m.calls, writes=dict(sorted(m.writes.items())), state=state,
                v0=v if entry_kind == 'transition' else None)


def main():
    asm, c = builds()
    checked = 0
    for case in cases():
        for kind in ('update', 'popup', 'transition'):
            if kind != 'update' and (case['pad'] != 'none' or case['which'] or case['saved'] != 3):
                continue
            x, y = run(asm, case, kind), run(c, case, kind)
            # Writes into each build's own state are compared through `state`; drop them.
            for result, build in ((x, asm), (y, c)):
                s = build[2]['state']
                result['writes'] = {k: v for k, v in result['writes'].items()
                                    if not s <= k < s + 4 and not build[2]['labels'] <= k < build[2]['labels'] + 12}
            if x != y:
                print('MISMATCH', kind, case)
                for k in x:
                    if x[k] != y[k]:
                        print(' ', k, '\n   asm:', x[k], '\n   C:  ', y[k])
                return 1
            checked += 1
    print(f'equivalent: {checked} frame/hook runs (update, popup hook, transition hook)')
    return 0


if __name__ == '__main__':
    sys.exit(main())
