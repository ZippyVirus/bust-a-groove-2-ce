"""Relink the executable's global data (BSS) to make room for larger tables.

The executable's initialised data ends at 8005E2E0, where the zero-initialised
globals (BSS) begin. They run to 8008F6C0, where the game-mode modules are
linked. To grow the image by N bytes as a rebuilt executable would, every BSS
object below the libcd directory cache moves up by N. That cache (44-byte
entries from 8008BCF8, 128 slots; the disc has 2 directories) keeps
(5632 - N) // 44 slots. Its slot limit is a constant in three loops.

This module finds every reference into the moved range in every code module:
- lui/addiu, lui/ori and lui/load/store pairs, by data flow from each lui
  (branches, delay slots and calls followed; lui + index via addu followed);
- 32-bit pointer words.
Anything it cannot explain (a lui value used another way) is reported and
blocks the relink.

    python tools/relayout.py scan              # completeness report, no changes
    python tools/relayout.py apply IN OUT      # relink IN/files/{SLUS_011.59,BUST2.BIN} into OUT/files
"""
import collections, json, struct, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import roster_scope as rs

ROOT = Path(__file__).resolve().parents[1]
BSS_START = 0x8005E2E0
DIRCACHE = 0x8008BCF8          # libcd directory cache: 128 x 44 bytes
DIRCACHE_END = DIRCACHE + 128 * 44
SHIFT_LO = BSS_START
SHIFT = 0x14A0                 # bytes inserted after the initialised data
DIR_SLOTS = (128 * 44 - SHIFT) // 44                     # 8 directory cache slots remain
DIR_LIMITS = (0x800414F4, 0x80041508, 0x800415FC)        # slti rX, rY, 0x80 in the libcd path-table code
# Words in the moved range that are image/animation data, not pointers (reviewed 2026-10-26).
NOT_POINTERS = {('Title and Options', 0x8009D8BC), ('Title and Options', 0x8009DAC0),
                ('CE Options Menus', 0x800A42F0), ('CE Options Menus', 0x800A7134),
                ('Hamm - Stage', 0x801DF7B0), ('CE Select Assets and Hooks', 0x800B1E2C),
                ('CE Select Assets and Hooks', 0x800B43AC)}
# Main's native-Frida selection shim at 8003FA5C jumps to 800A2124,
# whose Select Extension continuation returns to Main 8003FA64. Options
# occupies that address in another lifetime and must not inherit t0=80060000.
MAIN_OVERLAY_ENTRIES = {0x800A2124: 'Select Extension'}
# Two giants on BAG2 Robo-Z Gold's stage (tools/robo1_studio.py 1d, NEW CE 2026-11-15): six executable kind-11 sites jump
# to thunks in that stage's overlay (loaded whenever those sites run); every stage overlay shares 801DB1B8.
import robo1_studio as _robo1_studio                       # noqa: E402
MAIN_OVERLAY_ENTRIES.update({_robo1_studio.thunk_address(s): 'Robo-Z Gold' for s in _robo1_studio.EXE_SITES})
HI_RANGE = range(SHIFT_LO >> 16,                          # ori form uses the plain upper half
                  ((DIRCACHE_END + 0x8000) >> 16) + 1)
# Upper halves of character tables outside the BSS range that tools/native_tables.py moves
# (CE costume tables at 8003B8BC and 800448CC, Game Flow's 8009EB20 via lui 0x800A). Their
# luis are followed too; groups that reach neither the moved range nor a table are untouched.
# 0x8019: the Options save copies that tools/save_block.py moves (Title and Options).
TABLE_HI = (0x8003, 0x8004, 0x800A, 0x8019)

LOADS = {0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x32}     # lb lh lwl lw lbu lhu lwr lwc2
STORES = {0x28, 0x29, 0x2A, 0x2B, 0x2E, 0x3A}                # sb sh swl sw swr swc2
STEP_LIMIT = 50000


def s16(x):
    return x - 0x10000 if x & 0x8000 else x


def dest_reg(w):
    """Register written by instruction w (None if none)."""
    op = w >> 26
    if op == 0:
        f = w & 0x3F
        if f in (0x08, 0x0C, 0x0D, 0x18, 0x19, 0x1A, 0x1B, 0x11, 0x13):   # jr syscall break mult div mthi mtlo
            return None
        return (w >> 11) & 31
    if op == 3:
        return 31
    if op in (0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F) or op in LOADS - {0x32}:
        return (w >> 16) & 31
    if op == 0x10 and ((w >> 21) & 31) in (0, 2):                      # mfc0 / cfc0
        return (w >> 16) & 31
    if op == 0x12 and ((w >> 21) & 31) in (0, 2):                      # mfc2 / cfc2
        return (w >> 16) & 31
    if op == 1 and ((w >> 16) & 31) in (0x10, 0x11):                   # bltzal bgezal
        return 31
    return None


def source_regs(w):
    """Registers read by w, as (reg, role) pairs."""
    op = w >> 26; s = (w >> 21) & 31; t = (w >> 16) & 31
    if op == 0:
        f = w & 0x3F
        if f in (0, 2, 3):
            return [(t, 'shift')]
        if f in (0x10, 0x12, 0x0C, 0x0D):
            return []
        if f in (0x08, 0x09):
            return [(s, 'jump')]
        if f in (0x11, 0x13):
            return [(s, 'other')]
        return [(s, 'alu_s'), (t, 'alu_t')]
    if op in (2, 3, 0x0F):
        return []
    if op in (4, 5):
        return [(s, 'cmp'), (t, 'cmp')]
    if op in (6, 7, 1):
        return [(s, 'cmp')]
    if op in LOADS:
        return [(s, 'base')]
    if op in STORES:
        return [(s, 'base')] + ([] if op == 0x3A else [(t, 'value')])
    if op in (0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E):
        return [(s, 'imm_s')]
    if op == 0x12 or op == 0x10:
        sub = (w >> 21) & 31
        return [(t, 'other')] if sub in (4, 6) else []
    return [(s, 'other'), (t, 'other')]


CALLER_SAVED = set(range(1, 16)) | {24, 25, 31}
# Registers a called function can read from its caller: temporaries and arguments. Compiled
# callees only save a caller's s-registers; CE hooks pass values in temporaries (e.g. v1).
IMPLICIT_ARGS = frozenset(range(1, 16)) | {24, 25}


def is_transfer(w):
    op = w >> 26
    return op in (2, 3, 4, 5, 6, 7) or (op == 1 and ((w >> 16) & 31) in (0, 1, 0x10, 0x11)) or \
        (op == 0 and (w & 0x3F) in (0x08, 0x09) and (w >> 21) & 31) or (op == 0x12 and ((w >> 21) & 31) == 8)


class Module:
    def __init__(self, name, base, body):
        self.name, self.base = name, base
        self.W = list(struct.unpack_from('<%dI' % (len(body) // 4), body))
        self.tail = body[len(self.W) * 4:]
        self.end = base + 4 * len(self.W)

    def has(self, a):
        return self.base <= a < self.end


class Program:
    """Every code module, so a value can be followed from one module into another."""

    def __init__(self, modules, fixes=True):
        self.mods = [Module(n, b, d) for n, b, d in modules]
        self.exe = next(i for i, m in enumerate(self.mods) if m.name == 'Main Executable')
        self._calls = None
        if fixes:                   # native-id source fixes are part of the linked program
            import native_tables
            native_tables.apply_range_fixes(self)

    def return_sites(self, m, i, first):
        """(module, index) after each call of the function whose `jr ra` is at (m, i) that
        executes word `first` (the lui): calls of every entry point from the previous `jr ra` up
        to it (hand-written helpers have several). Only calls from the same module count: data
        words elsewhere can decode as calls, and helpers that return a lui are local."""
        if self._calls is None:
            self._calls = collections.defaultdict(list)
            for cm, mod in enumerate(self.mods):
                for ci, w in enumerate(mod.W):
                    if w >> 26 == 3:
                        self._calls[0x80000000 | (w & 0x3FFFFFF) << 2].append((cm, ci + 2))
        mod = self.mods[m]; out = []
        for k in range(min(i, first + 1) - 1, -1, -1):
            # Only `jr ra` ends the scan: a function made only of tail calls (`j`) has none, so the entries before
            # it count too (2026-11-22: the pool's load_step was packed right before FeverTime_Update and its
            # callers became FeverTime_Update's return sites; load_step now returns normally, match_load.c).
            # Stopping at `j` as well changed one relinked word in Pinky's overlay (801CC79C), so it was not done.
            if mod.W[k] == 0x03E00008:
                break
            out += [(cm, ci) for cm, ci in self._calls.get(mod.base + 4 * k, ()) if cm == m]
        return out

    def callee(self, m, target):
        """(module index, word index) of a call target, if it can be identified."""
        mod = self.mods[m]
        if mod.has(target):
            return m, (target - mod.base) // 4
        if self.mods[self.exe].has(target):
            return self.exe, (target - self.mods[self.exe].base) // 4
        return None

    def exit_targets(self, m, target):
        """Modules a jump out of module m can land in: the executable, or a module whose code
        near the target jumps into m (a CE hook returning to the code it was entered from)."""
        if self.mods[self.exe].has(target) and m != self.exe:
            return [(self.exe, (target - self.mods[self.exe].base) // 4)]
        src = self.mods[m]; out = []
        # These extensions are loaded only with their primary overlay. Resolve
        # their native return addresses by that ownership, not by whichever
        # unrelated overlay happens to have a nearby call in the same RAM slot.
        owner = {'Select Extension': 'Character Select',
                 'CE Select Assets and Hooks': 'Character Select',
                 'CE Options Menus': 'Title and Options',
                 'CE Options Pages': 'Title and Options'}.get(src.name)
        if m == self.exe:
            owner = MAIN_OVERLAY_ENTRIES.get(target)
        if owner:
            for k, mod in enumerate(self.mods):
                if mod.name == owner and mod.has(target):
                    return [(k, (target - mod.base) // 4)]
        for k, mod in enumerate(self.mods):
            if k == m or not mod.has(target):
                continue
            # Options and Character Select reuse 800Axxxx but are never
            # resident together. A numeric call back into 8009xxxx cannot
            # establish a cross-family return edge. In particular the Options
            # remapper's native popup call is not Character Select code.
            families = ({'Title and Options', 'CE Options Menus', 'CE Options Pages'},
                        {'Character Select', 'Select Extension', 'CE Select Assets and Hooks'})
            sf = next((i for i, f in enumerate(families) if src.name in f), None)
            df = next((i for i, f in enumerate(families) if mod.name in f), None)
            if sf is not None and df is not None and sf != df:
                continue
            i = (target - mod.base) // 4
            for q in range(max(0, i - 48), min(len(mod.W), i + 48)):
                w = mod.W[q]
                if w >> 26 in (2, 3) and src.has(0x80000000 | (w & 0x3FFFFFF) << 2):
                    out.append((k, i)); break
        return out

    def clobbered(self, m, i):
        """Registers a call may change: those the callee writes up to its return (all caller-saved
        ones if it calls further). Hand-written CE helpers rely on registers the ABI does not
        preserve; compiled callers never read a caller-saved register after a call without
        writing it first, so a smaller set cannot create false uses."""
        w = self.mods[m].W[i]
        if w >> 26 != 3:
            return CALLER_SAVED
        at = self.callee(m, 0x80000000 | (w & 0x3FFFFFF) << 2)
        if at is None:
            return CALLER_SAVED
        words, k0 = self.mods[at[0]].W, at[1]
        out = {31}
        for k in range(k0, min(k0 + 400, len(words))):
            x = words[k]
            d = dest_reg(x)
            if d:
                out.add(d)
            if x >> 26 == 3 or (x >> 26 == 0 and x & 0x3F == 0x09):
                out |= CALLER_SAVED
            if x >> 26 == 2 or (x >> 26 == 0 and x & 0x3F == 0x08 and x != 0x03E00008):
                return CALLER_SAVED                               # tail jump (BIOS call stubs): ABI
            if x == 0x03E00008:                                   # jr ra
                d = dest_reg(words[k + 1]) if k + 1 < len(words) else None
                if d:
                    out.add(d)
                return out & CALLER_SAVED       # saved registers are restored before returning
        return CALLER_SAVED

    def jump_table(self, m, k):
        """Case labels of the switch dispatched by `jr rX` at k, or None if not a recognised table."""
        W = self.mods[m].W; x = (W[k] >> 21) & 31
        for j in range(k - 1, max(k - 24, -1), -1):
            if dest_reg(W[j]) == x:
                if W[j] >> 26 != 0x23:
                    return None
                off, regs = s16(W[j] & 0xFFFF), {(W[j] >> 21) & 31}
                break
        else:
            return None
        hi = None
        for q in range(j - 1, max(j - 32, -1), -1):
            w = W[q]; d = dest_reg(w)
            if d in regs:
                if w >> 26 == 0x0F:
                    hi = (w & 0xFFFF) << 16; break
                if w >> 26 == 0x09 and (w >> 21) & 31:                   # addiu: table = hi + lo
                    off += s16(w & 0xFFFF); regs.discard(d); regs.add((w >> 21) & 31)
                    continue
                if w >> 26 == 0 and w & 0x3F in (0x20, 0x21):
                    regs.discard(d); regs |= {(w >> 21) & 31, (w >> 16) & 31}
                    continue
                regs.discard(d)
        if hi is None:
            return None
        table = (hi + off) & 0xFFFFFFFF
        count = None
        for q in range(k - 1, max(k - 40, -1), -1):
            if W[q] >> 26 == 0x0B:                              # sltiu: the case count
                count = W[q] & 0xFFFF; break
        holder = next((mod for mod in (self.mods[m], self.mods[self.exe]) if mod.has(table)), None)
        if holder is None:
            return None
        mod = self.mods[m]; out = []
        for e in range((table - holder.base) // 4, len(holder.W)):
            a = holder.W[e]
            if count is not None and len(out) == count:
                break
            if not mod.has(a) or a & 3:
                if count is None:
                    break
                return None
            out.append((m, (a - mod.base) // 4))
            if len(out) > 512:
                return None
        return out

    def compatible_overlay(self, m, other):
        families = ({'Title and Options', 'CE Options Menus', 'CE Options Pages'},
                    {'Character Select', 'Select Extension', 'CE Select Assets and Hooks'})
        sf = next((i for i, f in enumerate(families) if self.mods[m].name in f), None)
        df = next((i for i, f in enumerate(families) if other.name in f), None)
        return sf is None or df is None or sf == df

    def tail_call(self, target, m=None):
        """A jump to a function entry (stack-frame prologue) in every module that holds the target:
        the callee starts fresh, so only argument and saved registers carry over."""
        holders = [mod for mod in self.mods if mod.has(target) and
                   (m is None or self.compatible_overlay(m, mod))]
        return bool(holders) and all(mod.W[(target - mod.base) // 4] >> 16 == 0x27BD and
                                     mod.W[(target - mod.base) // 4] & 0x8000 for mod in holders)

    def dead_after(self, m, i, regs):
        """True if, in every module that holds the target of the jump at (m, i), each of regs is
        written before it is read (checked along the straight-line code that follows)."""
        w = self.mods[m].W[i]
        if w >> 26 != 2:
            return False
        tgt = 0x80000000 | (w & 0x3FFFFFF) << 2
        holders = [mod for mod in self.mods if mod.has(tgt) and self.compatible_overlay(m, mod)]
        if not holders:
            return False
        for mod in holders:
            live = set(regs); k = (tgt - mod.base) // 4
            for step in range(64):
                if not live or k >= len(mod.W):
                    break
                x = mod.W[k]
                if any(r in live for r, role in source_regs(x)):
                    return False
                d = dest_reg(x)
                live.discard(d)
                if is_transfer(x):
                    if k + 1 < len(mod.W):
                        if any(r in live for r, role in source_regs(mod.W[k + 1])):
                            return False
                        live.discard(dest_reg(mod.W[k + 1]))
                    if x >> 26 == 3:
                        live -= CALLER_SAVED
                        k += 2; continue
                    if live:
                        return False
                    break
                k += 1
            else:
                if live:
                    return False
        return True

    def successors(self, m, i):
        """(successors, is_call, unresolved) of the control transfer at (m, i)."""
        mod = self.mods[m]; W = mod.W; w = W[i]; op = w >> 26; n = len(W)
        if op in (4, 5, 6, 7) or (op == 1 and ((w >> 16) & 31) in (0, 1, 0x10, 0x11)) or \
                (op == 0x12 and ((w >> 21) & 31) == 8):
            tgt = i + 1 + s16(w & 0xFFFF)
            always = op == 4 and not (w >> 16) & 0x3FF
            out = [] if always else [(m, i + 2)]
            if 0 <= tgt < n:
                out.append((m, tgt))
            return out, False, False
        if op == 2:
            tgt = 0x80000000 | (w & 0x3FFFFFF) << 2
            if mod.has(tgt):
                return [(m, (tgt - mod.base) // 4)], False, False
            out = self.exit_targets(m, tgt)
            if not out and self.tail_call(tgt, m):
                return [], True, False
            return out, False, not out
        if op == 3 or (op == 0 and (w & 0x3F) == 0x09):
            return [(m, i + 2)], True, False
        if op == 0 and (w & 0x3F) == 0x08:
            if (w >> 21) & 31 == 31:
                return [], False, False
            x = (w >> 21) & 31
            if i and W[i - 1] in (0x24000000 | x << 16 | v for v in (0xA0, 0xB0, 0xC0)):
                return [], False, False                          # BIOS call stub: kernel follows the ABI
            labels = self.jump_table(m, i)
            return (labels or []), False, labels is None
        return [(m, i + 2)], False, False


class Flow:
    """Consumers of one lui, by forward data flow over the whole program."""

    def __init__(self, prog, m, i):
        self.prog, self.m, self.lui = prog, m, i
        W = prog.mods[m].W
        self.hi = (W[i] & 0xFFFF) << 16
        self.consumers = {}     # (module, index) -> (kind, lo)
        self.flags = []
        self.run()

    def use(self, m, j, taint, callee=False):
        """Apply instruction (m, j) to the set of registers/frame slots holding the value."""
        w = self.prog.mods[m].W[j]; op = w >> 26
        srcs = [(r, role) for r, role in source_regs(w) if r and r in taint]
        addu = op == 0 and ((w & 0x3F) in (0x20, 0x21) or
                            ((w & 0x3F) == 0x25 and not ((w >> 21) & 31 and (w >> 16) & 31)))   # or rd, rs, zero: move
        d = dest_reg(w)
        propagate = False; spill = None
        for r, role in srcs:
            if role == 'imm_s' and op in (0x09, 0x0D):              # addiu / ori: the full address
                self.consumers[(m, j)] = ('ori' if op == 0x0D else 'addiu', w & 0xFFFF)
            elif role == 'base':
                self.consumers[(m, j)] = ('mem', w & 0xFFFF)
            elif role == 'value' and op == 0x2B and (w >> 21) & 31 in (29, 30):   # spilled to the frame
                spill = ((w >> 21) & 31, w & 0xFFFF)
            elif addu and len(srcs) == 1:                          # hi + index; the offset comes later
                propagate = True
            elif callee and role == 'value' and r in (16, 17, 18, 19, 20, 21, 22, 23, 30):
                pass                                               # callee saving the caller's register
            else:
                self.flags.append(((m, j), 'escape:' + role))
        new = set(taint)
        slot = ((w >> 21) & 31, w & 0xFFFF)
        if op in STORES and slot[0] in (29, 30):
            new.discard(slot)
        if spill:
            new.add(spill)
        if op == 0x23 and slot in taint:                                  # reloaded from the frame
            new.discard(d); new.add(d); return new
        if d is not None:
            new.discard(d)
            if propagate and d:
                new.add(d)
        return new

    def run(self):
        prog = self.prog; m0, i0 = self.m, self.lui
        W0 = prog.mods[m0].W
        rt = (W0[i0] >> 16) & 31
        start = frozenset([rt])
        work_in = []
        if i0 and is_transfer(W0[i0 - 1]):                      # lui in a delay slot
            succ, call, unresolved = prog.successors(m0, i0 - 1)
            if call:
                w = W0[i0 - 1]
                at = prog.callee(m0, 0x80000000 | (w & 0x3FFFFFF) << 2) if w >> 26 == 3 else None
                if at and start & IMPLICIT_ARGS:
                    work_in = [(at[0], at[1], frozenset(start & IMPLICIT_ARGS), True, False)]
                start = frozenset(start - prog.clobbered(m0, i0 - 1))
            w = W0[i0 - 1]
            if unresolved and not (w >> 26 == 2 and not any(
                    mod.has(0x80000000 | (w & 0x3FFFFFF) << 2) for mod in prog.mods)):   # a data word
                self.flags.append(((m0, i0 - 1), 'unresolved jump'))
            work = [(m, k, start, False, False) for m, k in succ] + (work_in if call and at else [])
            if W0[i0 - 1] & 0xFC1FFFFF == 0x00000008 or (not succ and not call):
                # after jr (or a jump to nowhere: a data word): may also be a function entry
                work.append((m0, i0 + 1, frozenset([rt]), False, False))
        else:
            work = [(m0, i0 + 1, start, False, False)]
        seen = set(); steps = 0
        while work:
            m, j, taint, callee, ret = work.pop()
            W = prog.mods[m].W
            while taint and 0 <= j < len(W):
                if (m, j, taint, callee, ret) in seen:
                    break
                seen.add((m, j, taint, callee, ret)); steps += 1
                if steps > STEP_LIMIT:
                    self.flags.append(((m, j), 'step limit')); return
                w = W[j]
                if is_transfer(w):
                    taint = frozenset(self.use(m, j, taint, callee))
                    if j + 1 < len(W):
                        taint = frozenset(self.use(m, j + 1, taint, callee))   # delay slot
                    succ, call, unresolved = prog.successors(m, j)
                    if call and not succ:                          # tail call into a function entry
                        if taint & {4, 5, 6, 7}:
                            self.flags.append(((m, j), 'address passed to a tail call'))
                        break
                    if call:
                        # CE hooks read caller registers as implicit arguments: follow the value in.
                        regs = frozenset(x for x in taint if isinstance(x, int) and x in IMPLICIT_ARGS)
                        w = W[j]
                        at = prog.callee(m, 0x80000000 | (w & 0x3FFFFFF) << 2) if w >> 26 == 3 else None
                        if regs and at:
                            work.append((at[0], at[1], regs, True, ret))
                        taint = frozenset(taint - prog.clobbered(m, j))
                    regs = {x for x in taint if isinstance(x, int)}
                    if unresolved and regs and not callee and not prog.dead_after(m, j, regs):
                        self.flags.append(((m, j), 'unresolved jump'))
                    if not succ:
                        # A hand-written helper can hand a lui back to its caller in a temporary
                        # (CE Options 8009E1A8 leaves t3 = 0x8005 for 8009E190): follow it to the
                        # return sites, once, from the lui's own function only.
                        regs = frozenset(x for x in taint if isinstance(x, int) and x in IMPLICIT_ARGS)
                        if W[j] == 0x03E00008 and regs and not callee and not ret and m == m0:
                            for mm, k in prog.return_sites(m, j, i0):
                                work.append((mm, k, regs, False, True))
                        break
                    for mm, k in succ[1:]:
                        work.append((mm, k, taint, callee, ret))
                    m, j = succ[0]; W = prog.mods[m].W
                    continue
                taint = frozenset(self.use(m, j, taint, callee))
                j += 1


def all_flows(prog):
    flows = []
    for m, mod in enumerate(prog.mods):
        for i, w in enumerate(mod.W):
            if w >> 26 == 0x0F and ((w & 0xFFFF) in HI_RANGE or (w & 0xFFFF) in TABLE_HI) \
                    and not (w >> 21) & 31:
                flows.append(Flow(prog, m, i))
    return flows


def target(flow, kind, lo):
    return (flow.hi | lo) if kind == 'ori' else (flow.hi + s16(lo)) & 0xFFFFFFFF


def moved(t):
    return SHIFT_LO <= t < DIRCACHE_END


def linked(address, exe=None):
    """Runtime address of a global given at its Studio (pre-relink) address. With exe (bytes of a
    built SLUS_011.59), only translate when that executable is relinked (image size 0x4F800)."""
    if exe is not None and struct.unpack_from('<I', exe, 0x1C)[0] == 0x4E800:
        return address
    import save_block
    s = save_block.instance_at(address)
    if s is not None:
        return s.address(address)
    return address + SHIFT if moved(address) else address


def groups(flows):
    """Flows that share a consumer must keep one hi: union them."""
    parent = list(range(len(flows)))
    def find(x):
        while parent[x] != x:
            parent[x] = parent[parent[x]]; x = parent[x]
        return x
    owner = {}
    for n, f in enumerate(flows):
        for c in f.consumers:
            if c in owner:
                parent[find(n)] = find(owner[c])
            else:
                owner[c] = n
    out = collections.defaultdict(list)
    for n, f in enumerate(flows):
        out[find(n)].append(f)
    return list(out.values())


def scan(modules=None):
    prog = Program(modules or rs.modules())
    flows = all_flows(prog)
    totals = collections.Counter(); problems = []
    for fs in groups(flows):
        cons = {c: (k, target(f, k, lo)) for f in fs for c, (k, lo) in f.consumers.items()}
        if not any(moved(t) for k, t in cons.values()):
            continue
        totals['groups'] += 1; totals['consumers'] += sum(moved(t) for k, t in cons.values())
        for f in fs:
            for (m, j), why in f.flags:
                mod = prog.mods[m]
                problems.append(dict(module=mod.name, lui=f'{prog.mods[f.m].base + 4 * f.lui:08X}',
                                     at=f'{mod.base + 4 * j:08X}', why=why))
    words = [dict(module=mod.name, at=f'{mod.base + 4 * i:08X}', value=f'{w:08X}')
             for mod in prog.mods for i, w in enumerate(mod.W) if moved(w)]
    totals['words'] = len(words)
    report = dict(totals=dict(totals), problems=problems, words=words)
    (ROOT / 'notes/native_ids/relayout_scan.json').write_text(json.dumps(report, indent=1) + '\n')
    print(dict(totals), 'problems', len(problems))
    for p in problems[:40]:
        print(' ', p)
    return prog, flows, report


def relink(prog, flows, tables=True):
    """New bodies by module name. Raises if any reference cannot be relinked.

    With tables, the character tables of tools/native_tables.py move to the new data area at
    capacity 32: their readers are retargeted and their index arithmetic rewritten. The save struct
    instances of tools/save_block.py move and grow the same way."""
    out = [list(mod.W) for mod in prog.mods]
    changes = 0
    readers, edits = {}, []
    if tables:
        import native_tables
        readers, edits, problems = native_tables.plan(prog, flows)
        if problems:
            raise ValueError('character tables: ' + '; '.join(problems[:8]))
        import save_block
        save_block.check_homes(native_tables.TABLES)
        saves, save_edits, problems = save_block.plan(prog, flows)
        if problems:
            raise ValueError('save block: ' + '; '.join(problems[:8]))
        readers = {**readers, **saves}
        edits = edits + save_edits

    def final(c, t):
        tab = readers.get(c)
        if tab is not None and hasattr(tab, 'remap_offset'):
            return tab.new + tab.remap_offset(t - tab.old)
        if tab is not None:
            return tab.address(t)                          # a save struct instance
        return t + SHIFT if moved(t) else t

    for fs in groups(flows):
        cons = {}
        for f in fs:
            for c, (k, lo) in f.consumers.items():
                cons[c] = (k, target(f, k, lo))
        if not any(moved(t) or c in readers for c, (k, t) in cons.items()):
            continue
        name = prog.mods[fs[0].m].name
        where = f'{name} lui {prog.mods[fs[0].m].base + 4 * fs[0].lui:08X}'
        if len({f.hi for f in fs}) != 1:
            raise ValueError(f'{where}: luis sharing uses have different upper halves')
        if any(f.flags for f in fs):
            raise ValueError(f'{where}: unexplained use {[(f"{prog.mods[f.m].base + 4 * f.lui:08X}", f.flags[:2]) for f in fs if f.flags]}')
        hi = fs[0].hi
        for k, t in cons.values():
            if DIRCACHE + 44 * DIR_SLOTS <= t < DIRCACHE_END:
                raise ValueError(f'{where}: reference to a dropped directory slot {t:08X}')
        new = {c: (k, final(c, t)) for c, (k, t) in cons.items()}
        # a table moved far from its old home (8004xxxx -> 8005Fxxx) needs the target's own hi
        his = [hi, hi + 0x10000, hi - 0x10000]
        his += sorted({(t if k == 'ori' else t + 0x8000) & 0xFFFF0000 for k, t in new.values()} - set(his))
        for nhi in his:
            if all((0 <= t - nhi <= 0xFFFF) if k == 'ori' else (-0x8000 <= t - nhi <= 0x7FFF)
                   for k, t in new.values()):
                break
        else:
            raise ValueError(f'{where}: no common upper half after the move')
        for f in fs:
            w = (out[f.m][f.lui] & 0xFFFF0000) | (nhi >> 16)
            changes += w != out[f.m][f.lui]; out[f.m][f.lui] = w
        for (m, j), (k, t) in new.items():
            w = (out[m][j] & 0xFFFF0000) | ((t - nhi) & 0xFFFF)
            changes += w != out[m][j]; out[m][j] = w
    for m, i, old, new in edits:
        if out[m][i] != old:
            raise ValueError(f'{prog.mods[m].name} {prog.mods[m].base + 4 * i:08X}: index edit overlaps a relinked word')
        out[m][i] = new; changes += 1
    for m, mod in enumerate(prog.mods):
        for i, w in enumerate(mod.W):
            if moved(w) and (mod.name, mod.base + 4 * i) not in NOT_POINTERS:
                out[m][i] = w + SHIFT; changes += 1
        if mod.name == 'Main Executable':
            for a in DIR_LIMITS:
                i = (a - mod.base) // 4
                if out[m][i] & 0xFC00FFFF != 0x28000080:
                    raise ValueError(f'directory slot limit not found at {a:08X}')
                out[m][i] = (out[m][i] & 0xFFFF0000) | DIR_SLOTS; changes += 1
    bodies = {mod.name: struct.pack('<%dI' % len(o), *o) + mod.tail for mod, o in zip(prog.mods, out)}
    return bodies, changes


def load(src):
    """Code modules of a built candidate (a directory, or {file name: path}), as (name, base, body),
    plus the manifest and the file bytes."""
    import ce_ghidra as g
    m = json.loads(g.MANIFEST.read_text())
    paths = src if isinstance(src, dict) else {n: Path(src) / 'files' / n for n in ('SLUS_011.59', 'BUST2.BIN')}
    files = {n: Path(paths[n]).read_bytes() for n in ('SLUS_011.59', 'BUST2.BIN')}
    out = []
    import game_flow_extension as gfx
    m['components'] = gfx.components(m['components'], files['BUST2.BIN'])   # without the extension: no bytes
    for c in m['components']:
        loc = c['locator']
        if loc['kind'] == 'packed':
            body = g.read_packed(files[c['file']], loc)
        else:
            off, size = g.span(files[c['file']], loc)
            body = files[c['file']][off:off + size]
        out.append((c['name'], int(c['base'], 16), bytes(body)))
    import native_tables
    for name, base, key, child in native_tables.CODE_ROWS:     # native ids' rows, outside Studio
        loc = dict(kind='overlay', path=[native_tables.row_of(key), child])
        try:
            off, size = g.span(files['BUST2.BIN'], loc)
        except ValueError:
            continue                                            # profile without the port: retail row
        m['components'].append(dict(name=name, base=f'{base:08X}', file='BUST2.BIN', locator=loc))
        out.append((name, base, files['BUST2.BIN'][off:off + size]))
    return m, files, out


def apply(src, dst):
    """Relink a built candidate's two files. src/dst: directories, or {file name: path} (in place)."""
    import ce_ghidra as g
    manifest, orig, modules = load(src)
    prog = Program(modules)
    flows = all_flows(prog)
    bodies, total = relink(prog, flows)
    import native_tables
    built = {n: d for n, _, d in modules}
    import stage_ring
    bases = {n: b for n, b, _ in modules}
    stage_ring.install(bodies, bases)
    import song_charts
    song_charts.patch_chart_load(bodies, bases)   # Chart_Load asks ChartFor (a song's own chart, 2026-11-18)
    import victim_framing
    victim_framing.patch_readers(bodies)    # Tsutomu's attack camera frames ports and roster slots
    for name, base, _, _ in native_tables.CODE_ROWS:
        if name in bodies:
            body = bytearray(bodies[name])
            for lo, hi in native_tables.linked_ranges(name, base):
                body[lo:hi] = built[name][lo:hi]
            bodies[name] = bytes(body)
    files = {n: bytearray(d) for n, d in orig.items()}
    for c in manifest['components']:
        loc = c['locator']
        if loc['kind'] == 'packed':
            if bodies[c['name']] != g.read_packed(orig[c['file']], loc):
                g.write_packed(files[c['file']], loc, bodies[c['name']])
            continue
        off, size = g.span(orig[c['file']], loc)
        files[c['file']][off:off + size] = bodies[c['name']]
    victim_framing.patch_headers(files['BUST2.BIN'], manifest['components'], orig['BUST2.BIN'])
    exe = files['SLUS_011.59']
    data_end = BSS_START - 0x80010000 + 0x800
    if any(exe[data_end:]):
        raise ValueError('executable image has bytes after its initialised data')
    import archive_dir
    image = archive_dir.IMAGE_END - 0x80010000       # through the freed RAM of the archive directory slot
    exe[data_end:] = bytes(0x800 + image - data_end)
    struct.pack_into('<I', exe, 0x1C, image)
    import native_tables
    used = native_tables.layout()
    bodies_by_name = {n: (b, d) for n, b, d in modules}
    for tab in native_tables.TABLES:          # the tables' new homes, filled from their old bytes
        base, body = bodies_by_name[tab.module]
        src = body[tab.old - base:][:tab.size]
        at = 0x800 + tab.new - 0x80010000
        exe[at:at + tab.new_size] = tab.build(src)
    import save_block
    save_block.install(exe, bodies_by_name)
    native_tables.install_strings(exe)
    import controller_remapping
    controller_remapping.install(exe, bodies_by_name)
    import added_stages
    added_stages.install(exe)
    import bag1_fever
    bag1_fever.install(exe)
    import xa_track_map
    xa_track_map.install(exe)               # XA track map, its three hooks and Xa_Init's name builder (2026-11-18);
                                            # before soundtrack_pick / song_charts, which take its freed blocks B, C
    import bag1_soft_clamp
    bag1_soft_clamp.install(exe)            # after added_stages retargets the old loader's caller
    import widescreen
    widescreen.install(exe)                 # Options > TWEAKS > WIDESCREEN resident code and sites
    archive_dir.install_code(exe)           # compact RAM directory, and the startup clear past its freed RAM
    archive_dir.reserve(files['BUST2.BIN'])
    removed = archive_dir.compact(files['BUST2.BIN'])   # before the roster records store row sectors
    import roster
    old_tables = {t.name: bodies_by_name[t.module][1][t.old - bodies_by_name[t.module][0]:][:t.size]
                  for t in native_tables.TABLES if t.name != 'CampaignRoutePristine'}
    entries = roster.install(exe, files, old_tables)  # slot binding code, Scene_LoadStep's hook, roster records, pool entries
    import soundtrack_pick
    soundtrack_pick.install(exe, entries)   # per-scene song choice and the save tail (2026-11-18), after Scene_LoadStep's hook
    song_charts.install(exe, files)         # the chart row (after compact and the roster rows) and ChartFor/ChartRead
    archive_dir.check_limits(files['BUST2.BIN'])
    archive_dir.bake(exe, files['BUST2.BIN'])   # the RAM directory, loaded with the executable (2026-11-27)
    for n, d in files.items():
        if isinstance(dst, dict):
            Path(dst[n]).write_bytes(d)
        else:
            (Path(dst) / 'files').mkdir(parents=True, exist_ok=True)
            (Path(dst) / 'files' / n).write_bytes(d)
    print(f'archive compacted: {removed} unreferenced sectors removed, {len(files["BUST2.BIN"]) // 2048} left')
    print(f'relinked: {total} words changed; image {image:#x} bytes; new data {BSS_START:08X}..{BSS_START + SHIFT:08X} '
          f'({used} bytes of character tables); directory cache {DIR_SLOTS} slots')


if __name__ == '__main__':
    if sys.argv[1:2] == ['scan']:
        scan()
    elif sys.argv[1:2] == ['apply']:
        apply(sys.argv[2], sys.argv[3])
    else:
        print(__doc__)
