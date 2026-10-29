"""Small MIPS I (R3000A) helpers for the local-model tools: a disassembler for PS-X EXE
files and a lui+offset cross-reference scanner. Output uses plain register names
(v0, s1, ...) and the 'ADDRESS  mnemonic  operands' layout used in our test prompts."""
import re
import struct
from pathlib import Path

REGS = ["zero", "at", "v0", "v1", "a0", "a1", "a2", "a3", "t0", "t1", "t2", "t3", "t4", "t5", "t6", "t7",
        "s0", "s1", "s2", "s3", "s4", "s5", "s6", "s7", "t8", "t9", "k0", "k1", "gp", "sp", "fp", "ra"]
SPECIAL = {0x00: "sll", 0x02: "srl", 0x03: "sra", 0x04: "sllv", 0x06: "srlv", 0x07: "srav", 0x08: "jr",
           0x09: "jalr", 0x0C: "syscall", 0x0D: "break", 0x10: "mfhi", 0x11: "mthi", 0x12: "mflo",
           0x13: "mtlo", 0x18: "mult", 0x19: "multu", 0x1A: "div", 0x1B: "divu", 0x20: "add", 0x21: "addu",
           0x22: "sub", 0x23: "subu", 0x24: "and", 0x25: "or", 0x26: "xor", 0x27: "nor", 0x2A: "slt", 0x2B: "sltu"}
IMM = {0x08: "addi", 0x09: "addiu", 0x0A: "slti", 0x0B: "sltiu", 0x0C: "andi", 0x0D: "ori", 0x0E: "xori"}
MEM = {0x20: ("lb", 1, "read"), 0x21: ("lh", 2, "read"), 0x22: ("lwl", 4, "read"), 0x23: ("lw", 4, "read"),
       0x24: ("lbu", 1, "read"), 0x25: ("lhu", 2, "read"), 0x26: ("lwr", 4, "read"), 0x28: ("sb", 1, "write"),
       0x29: ("sh", 2, "write"), 0x2A: ("swl", 4, "write"), 0x2B: ("sw", 4, "write"), 0x2E: ("swr", 4, "write"),
       0x32: ("lwc2", 4, "read"), 0x3A: ("swc2", 4, "write")}
WIDTH = {1: "byte", 2: "halfword", 4: "word"}


def sext(v):
    return v - 0x10000 if v & 0x8000 else v


def hexs(v):
    return f"-{-v:#x}" if v < 0 else f"{v:#x}"


class Exe:
    def __init__(self, path):
        d = Path(path).read_bytes()
        self.base = struct.unpack_from("<I", d, 0x18)[0]
        size = struct.unpack_from("<I", d, 0x1C)[0]
        self.text = d[0x800:0x800 + size]
        self.end = self.base + len(self.text)

    def word(self, addr):
        return struct.unpack_from("<I", self.text, addr - self.base)[0]

    def decode(self, addr):
        """Return (mnemonic, operand string, info dict) for the instruction at addr."""
        w = self.word(addr)
        op, rs, rt, rd, sa, fn, imm = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31, (w >> 6) & 31, w & 63, w & 0xFFFF
        R = REGS
        info = {"rs": rs, "rt": rt, "rd": rd, "imm": imm}
        if w == 0:
            return "nop", "", info
        if op == 0:
            m = SPECIAL.get(fn, f"special_{fn:#x}")
            if m in ("sll", "srl", "sra"):
                return m, f"{R[rd]}, {R[rt]}, {sa}", info
            if m in ("sllv", "srlv", "srav"):
                return m, f"{R[rd]}, {R[rt]}, {R[rs]}", info
            if m == "jr":
                return m, R[rs], info
            if m == "jalr":
                return m, f"{R[rd]}, {R[rs]}" if rd != 31 else R[rs], info
            if m in ("mfhi", "mflo"):
                return m, R[rd], info
            if m in ("mthi", "mtlo"):
                return m, R[rs], info
            if m in ("mult", "multu", "div", "divu"):
                return m, f"{R[rs]}, {R[rt]}", info
            if m in ("syscall", "break"):
                return m, "", info
            if m == "addu" and rt == 0:
                return "move", f"{R[rd]}, {R[rs]}", info
            if m == "or" and rt == 0:
                return "move", f"{R[rd]}, {R[rs]}", info
            return m, f"{R[rd]}, {R[rs]}, {R[rt]}", info
        if op in (2, 3):
            return ("j", "jal")[op - 2], f"0x{(addr & 0xF0000000) | ((w & 0x3FFFFFF) << 2):08x}", info
        target = addr + 4 + sext(imm) * 4
        if op == 1:
            m = {0: "bltz", 1: "bgez", 16: "bltzal", 17: "bgezal"}.get(rt, f"regimm_{rt}")
            return m, f"{R[rs]}, 0x{target:08x}", info
        if op in (4, 5):
            m = ("beq", "bne")[op - 4]
            if rt == 0:
                return m + "z", f"{R[rs]}, 0x{target:08x}", info
            return m, f"{R[rs]}, {R[rt]}, 0x{target:08x}", info
        if op in (6, 7):
            return ("blez", "bgtz")[op - 6], f"{R[rs]}, 0x{target:08x}", info
        if op == 0x0F:
            return "lui", f"{R[rt]}, {imm:#x}", info
        if op in IMM:
            m = IMM[op]
            if m == "addiu" and rs == 0:
                return "addiu", f"{R[rt]}, zero, {hexs(sext(imm))}", info
            v = hexs(sext(imm)) if m in ("addi", "addiu", "slti", "sltiu") else f"{imm:#x}"
            return m, f"{R[rt]}, {R[rs]}, {v}", info
        if op in MEM:
            m = MEM[op][0]
            reg = f"${rt}" if m.endswith("c2") else R[rt]
            return m, f"{reg}, {hexs(sext(imm))}({R[rs]})", info
        if op == 0x12:
            return "cop2", f"{w & 0x1FFFFFF:#x}", info
        return f"op_{op:#x}", f"{w:#010x}", info

    def listing(self, start, end):
        return [f"{a:08X}  {(m := self.decode(a))[0]:<7} {m[1]}".rstrip() for a in range(start, end, 4)]

    def function_end(self, start, limit=4000):
        """Address after the delay slot of the first 'jr ra' (good enough for leaf-style functions)."""
        for a in range(start, min(start + limit * 4, self.end), 4):
            m, ops, _ = self.decode(a)
            if m == "jr" and ops == "ra":
                return a + 8
        return None

    def function_extent(self, start, limit=4000):
        """Bound reachable code, including forward branches past an early return.

        Calls are not followed. Direct jumps are followed within the budget; an
        out-of-range jump/branch or fallthrough makes the boundary unknown (None).
        Indirect jumps terminate traversal. This is a code extent, not a symbol
        boundary: adjacent tail-called code may be included. Do not infer names.
        """
        if start % 4 or not self.base <= start < self.end:
            return None
        ceiling = min(start + limit * 4, self.end)
        pending, visited, covered = [start], set(), set()
        terminals = 0
        branches = {"beq", "bne", "beqz", "bnez", "bltz", "bgez", "blez", "bgtz"}
        calls = {"jal", "jalr", "bltzal", "bgezal"}
        while pending:
            pc = pending.pop()
            if pc in visited:
                continue
            if pc < start or pc >= ceiling or pc % 4:
                return None
            visited.add(pc)
            covered.add(pc)
            op, args, _ = self.decode(pc)
            if op in branches | calls | {"jr", "j"}:
                if pc + 4 >= ceiling:
                    return None
                covered.add(pc + 4)  # the branch/jump delay slot
                if op == "jr":
                    terminals += 1
                    continue
                if op == "j":
                    pending.append(int(args, 16))
                    continue
                pending.append(pc + 8)
                if op in branches:
                    pending.append(int(args.rsplit(",", 1)[-1].strip(), 16))
            else:
                pending.append(pc + 4)
        return max(covered) + 4 if terminals else None

    def function_start(self, addr):
        """Heuristic: walk back to just after the previous 'jr ra' delay slot, skipping nops."""
        a = addr
        while a > self.base:
            m, ops, _ = self.decode(a - 4)
            if m == "jr" and ops == "ra":
                s = a + 4
                while s < addr and self.word(s) == 0:
                    s += 4
                return s
            a -= 4
        return self.base

    def scan_refs(self):
        """Yield (pc, address, kind, width, mnemonic) for every lui-based reference in the text,
        tracking lui/addiu/ori constants per register in straight-line order."""
        known = {}
        for pc in range(self.base, self.end, 4):
            w = self.word(pc)
            op, rs, rt, rd, fn, imm = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31, w & 63, w & 0xFFFF
            if op in MEM and rs in known:
                m, size, kind = MEM[op]
                yield pc, (known[rs] + sext(imm)) & 0xFFFFFFFF, kind, size, m
            dest, val = None, None
            if op == 0x0F:
                dest, val = rt, imm << 16
            elif op == 0x09:
                dest = rt
                if rs in known:
                    val = (known[rs] + sext(imm)) & 0xFFFFFFFF
                    yield pc, val, "address", 0, "addiu"
            elif op == 0x0D:
                dest = rt
                if rs in known:
                    val = known[rs] | imm
                    yield pc, val, "address", 0, "ori"
            elif op in IMM or op in (0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26):
                dest = rt
            elif op == 0 and fn in (0x21, 0x25) and rt == 0:  # move rd, rs
                dest, val = rd, known.get(rs)
            elif op == 0 and fn not in (0x08, 0x0C, 0x0D, 0x11, 0x13, 0x18, 0x19, 0x1A, 0x1B):
                dest = rd
            elif op == 3:
                for r in (1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 24, 25, 31):
                    known.pop(r, None)
            if dest:
                if val is None:
                    known.pop(dest, None)
                else:
                    known[dest] = val
            if op == 0 and fn == 0x08 and rs == 31:
                known = {}


ABI_CLOBBERED = {"at", "v0", "v1", "a0", "a1", "a2", "a3", "t0", "t1", "t2", "t3", "t4", "t5", "t6", "t7",
                 "t8", "t9", "ra"}
NO_DEST = {"sw", "sh", "sb", "swl", "swr", "swc2", "j", "jal", "jr", "jalr", "b", "beq", "bne", "beqz", "bnez",
           "bgez", "bgtz", "blez", "bltz", "bgezal", "bltzal", "beql", "bnel", "mult", "multu", "div", "divu",
           "mthi", "mtlo", "mtc0", "mtc2", "ctc2", "syscall", "break", "nop", "cop2", "rfe"}
MEM_OPERAND = re.compile(r"(-?(?:0x)?[0-9a-fA-F]+)\(\$?(\w+)\)")


def _reg(tok):
    tok = tok.strip().lstrip("$").lower()
    if tok == "s8":
        tok = "fp"
    if tok.isdigit() and int(tok) < 32:
        tok = REGS[int(tok)]
    return tok if tok in REGS else None


def _imm(tok):
    try:
        return int(tok.strip(), 0)
    except ValueError:
        return None


def resolve_listing(disassembly):
    """Annotate each load/store whose base register holds a lui-built constant with '; = 0xADDRESS',
    and each address-forming addiu/ori with '; reg = 0xADDRESS'. Straight-line scan in listing order."""
    known = {"zero": 0}
    clobber_after = 0
    out = ["; resolve_mips: straight-line scan in listing order; a value reached from a branch may differ."]
    for raw in disassembly.splitlines():
        code = re.split(r"[#;]", raw, 1)[0]
        tokens = code.replace(",", " ").split()
        # Skip a leading address ("80035798", "0x80035798:", "80035798:") and raw bytes ("d8d5000c" or "d8 d5 00 0c").
        while tokens and re.fullmatch(r"(0x)?[0-9a-fA-F]{8}:?|[0-9a-fA-F]{2}", tokens[0], re.IGNORECASE):
            tokens.pop(0)
        if not tokens or not re.fullmatch(r"[a-z][a-z0-9.]*", tokens[0]):
            out.append(raw)
            continue
        op = tokens[0]
        args = [a.strip() for a in code[code.find(op) + len(op):].split(",") if a.strip()]
        note = ""
        mem = MEM_OPERAND.search(code)
        if mem and _reg(mem.group(2)) in known:
            note = f"; = 0x{(known[_reg(mem.group(2))] + sext(_imm(mem.group(1)) & 0xFFFF)) & 0xFFFFFFFF:08X}"
        dest = _reg(args[0]) if args and op not in NO_DEST else None
        if dest:
            srcs = [_reg(a) for a in args[1:]]
            imms = [_imm(a) for a in args[1:]]
            value = None
            if op == "lui" and imms and imms[0] is not None:
                value = (imms[0] & 0xFFFF) << 16
            elif op == "li" and imms and imms[0] is not None:
                value = imms[0] & 0xFFFFFFFF
            elif op in ("addiu", "addi") and len(args) == 3 and srcs[0] in known and imms[1] is not None:
                value = (known[srcs[0]] + sext(imms[1] & 0xFFFF)) & 0xFFFFFFFF
            elif op == "ori" and len(args) == 3 and srcs[0] in known and imms[1] is not None:
                value = known[srcs[0]] | (imms[1] & 0xFFFF)
            elif op == "move" and len(args) == 2 and srcs[0] in known:
                value = known[srcs[0]]
            elif op in ("addu", "add", "or") and len(args) == 3 and srcs[0] in known and srcs[1] in known:
                value = (known[srcs[0]] + known[srcs[1]]) & 0xFFFFFFFF if op != "or" else known[srcs[0]] | known[srcs[1]]
            if dest != "zero":
                if value is None:
                    known.pop(dest, None)
                else:
                    known[dest] = value
                    # Only show values that look like RAM (KSEG0) or scratchpad/IO addresses.
                    if op != "li" and not note and (0x80000000 <= value < 0x80200000 or 0x1F800000 <= value < 0x1F803000):
                        note = f"; {dest} = 0x{value:08X}"
        out.append(f"{raw.rstrip()}  {note}" if note else raw)
        if clobber_after:
            clobber_after -= 1
            if not clobber_after:
                for r in ABI_CLOBBERED:
                    known.pop(r, None)
        if op in ("jal", "jalr", "bgezal", "bltzal"):
            clobber_after = 1  # forget them after the delay slot, which runs before the call
    return "\n".join(out)


def find_refs(exe, addresses, exclude_range=None, max_lines=40):
    """Group references to each address by containing function. Returns text lines."""
    want = set(addresses)
    by_addr = {a: [] for a in addresses}
    for pc, addr, kind, size, m in exe.scan_refs():
        if addr in want and not (exclude_range and exclude_range[0] <= pc < exclude_range[1]):
            by_addr[addr].append((pc, kind, size, m))
    lines = []
    for a in addresses:
        refs = by_addr[a]
        if not refs:
            lines.append(f"0x{a:08X}: no other references found")
            continue
        funcs = {}
        for pc, kind, size, m in refs:
            f = exe.function_start(pc)
            label = "takes address" if kind == "address" else f"{kind} {WIDTH.get(size, size)}"
            funcs.setdefault(f, set()).add(label)
        parts = [f"FUN_{f:08X} ({', '.join(sorted(k))})" for f, k in sorted(funcs.items())]
        lines.append(f"0x{a:08X}: " + "; ".join(parts[:6]) + (f"; +{len(parts) - 6} more" if len(parts) > 6 else ""))
    return lines[:max_lines]
