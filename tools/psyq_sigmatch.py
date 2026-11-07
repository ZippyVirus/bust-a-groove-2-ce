#!/usr/bin/env python3
"""Match PsyQ SDK library functions against a PS-X EXE.

Reads Psy-Q .LIB archives (the "LIB\\x01" format) and the "LNK\\x02" object
modules inside them, builds a byte signature for each module's .text section
with every relocated field masked out, and searches the executable for it.

Nothing from the SDK or the game is written to the repository: the SDK and exe
paths are arguments, and the report goes wherever --out points (default stdout).

Matching levels
  module   the whole .text of an object module matches at one address, all
           unmasked bytes equal. Every exported function in it is placed.
  func     a single exported function (XDEF to the next XDEF / section end)
           matches exactly at one unique address.
  near     best fuzzy score for a function that did not match exactly
           (fraction of unmasked words equal); used to spot version drift.

Usage
  python tools/psyq_sigmatch.py --lib "C:/Bust a Groove 2 CE/psyq/lib" \
      --exe "C:/Bust a Groove 2 CE/extracted/USA/SLUS_011.59" --out report.json
"""
from __future__ import annotations

import argparse
import json
import os
import struct
import sys
import zlib
from dataclasses import dataclass, field


# ---------------------------------------------------------------- LNK reader
# Record 0x3C carries one more byte in the SDK libraries than in objects from ASPSX 2.86
# (tools/psyq_match.py clears this flag).
OP_3C_HAS_BYTE = True


class LnkError(Exception):
    pass


@dataclass
class Section:
    num: int
    name: str
    data: bytearray = field(default_factory=bytearray)
    masks: list = field(default_factory=list)  # (offset, size, bitmask, kind, target)
    bss: int = 0


@dataclass
class ObjModule:
    lib: str
    name: str
    exports: list
    sections: dict = field(default_factory=dict)  # num -> Section
    xdefs: list = field(default_factory=list)     # (name, sectnum, offset)
    xrefs: dict = field(default_factory=dict)     # symnum -> name
    locals: list = field(default_factory=list)


class Reader:
    def __init__(self, buf: bytes, pos: int = 0):
        self.b = buf
        self.p = pos

    def u8(self):
        v = self.b[self.p]
        self.p += 1
        return v

    def u16(self):
        v = struct.unpack_from("<H", self.b, self.p)[0]
        self.p += 2
        return v

    def u32(self):
        v = struct.unpack_from("<I", self.b, self.p)[0]
        self.p += 4
        return v

    def name(self):
        n = self.u8()
        s = self.b[self.p:self.p + n].decode("latin-1")
        self.p += n
        return s

    def raw(self, n):
        s = self.b[self.p:self.p + n]
        self.p += n
        return s


def read_expr(r: Reader):
    """Return a small tree for a patch expression; enough to name the target."""
    op = r.u8()
    if op == 0x00:
        return ("const", r.u32())
    if op == 0x02:
        return ("sym", r.u16())
    if op == 0x04:
        return ("sectbase", r.u16())
    if op in (0x06, 0x08, 0x0A, 0x0C, 0x0E, 0x10, 0x12, 0x14, 0x16, 0x18):
        return ("misc%02x" % op, r.u16())
    if 0x20 <= op <= 0x5E and op % 2 == 0:
        a = read_expr(r)
        b = read_expr(r)
        return ("op%02x" % op, a, b)
    raise LnkError("unknown expression op 0x%02X at 0x%X" % (op, r.p - 1))


# Patch type -> (byte size, mask of relocated bits inside the little-endian word)
PATCH_MASKS = {
    0x10: (4, 0xFFFFFFFF),   # 32-bit word
    0x4A: (4, 0x03FFFFFF),   # j/jal target
    0x52: (4, 0x0000FFFF),   # %hi
    0x54: (4, 0x0000FFFF),   # %lo
    0x64: (4, 0x0000FFFF),   # gp-relative
    0x08: (2, 0xFFFF),       # 16-bit
    0x0E: (1, 0xFF),
}


def expr_target(e, mod: ObjModule):
    if e[0] == "sym":
        return mod.xrefs.get(e[1], "sym#%d" % e[1])
    if e[0] == "sectbase":
        s = mod.sections.get(e[1])
        return "<%s>" % (s.name if s else e[1])
    if e[0] == "const":
        return "0x%X" % e[1]
    if len(e) == 3:
        a, b = expr_target(e[1], mod), expr_target(e[2], mod)
        return "(%s %s %s)" % (a, e[0], b)
    return e[0]


def parse_lnk(buf: bytes, pos: int, end: int, mod: ObjModule):
    r = Reader(buf, pos)
    if r.raw(4) != b"LNK\x02":
        raise LnkError("not a LNK\\x02 object")
    cur = None
    while r.p < end:
        op = r.u8()
        if op == 0x00:
            break
        elif op == 0x02:  # code bytes
            n = r.u16()
            cur.data += r.raw(n)
        elif op == 0x06:  # switch section
            cur = mod.sections[r.u16()]
        elif op == 0x08:  # uninitialised space
            cur.bss += r.u32()
        elif op == 0x0A:  # patch
            ptype = r.u8()
            off = r.u16()
            e = read_expr(r)
            size, bits = PATCH_MASKS.get(ptype, (4, 0xFFFFFFFF))
            cur.masks.append((off, size, bits, ptype, e))
        elif op == 0x0C:  # XDEF
            sym = r.u16()
            sect = r.u16()
            off = r.u32()
            nm = r.name()
            mod.xdefs.append((nm, sect, off))
        elif op == 0x0E:  # XREF
            sym = r.u16()
            mod.xrefs[sym] = r.name()
        elif op == 0x10:  # section symbol
            sym = r.u16()
            r.u16()  # group
            r.u8()   # alignment
            mod.sections[sym] = Section(sym, r.name())
        elif op == 0x12:  # local symbol
            sect = r.u16()
            off = r.u32()
            mod.locals.append((r.name(), sect, off))
        elif op == 0x14:  # group symbol
            r.u16(); r.u8(); r.name()
        elif op == 0x1C:  # source file name
            r.u16(); r.name()
        elif op == 0x2E:  # cpu type
            r.u8()
        elif op == 0x30:  # XBSS (common)
            sym = r.u16()
            sect = r.u16()
            size = r.u32()
            mod.xrefs[sym] = r.name()
        elif op == 0x3C:  # function/section info, ignored
            r.u16()
            if OP_3C_HAS_BYTE:
                r.u8()
        elif op == 0x4A:  # function start (debug)
            r.u16(); r.u32(); r.u16(); r.u32(); r.u16(); r.u32(); r.u16(); r.u32(); r.u32(); r.name()
        elif op == 0x4C:  # function end
            r.u16(); r.u32(); r.u32()
        elif op in (0x52, 0x54):  # block start/end
            r.u16(); r.u32(); r.u32()
        elif op == 0x56:  # def
            r.u16(); r.u32(); r.u16(); r.u16(); r.u32(); r.name()
        elif op == 0x58:  # def2
            r.u16(); r.u32(); r.u16(); r.u16(); r.u32()
            nd = r.u16()
            for _ in range(nd):
                r.u32()
            r.name(); r.name()
        else:
            raise LnkError("unknown LNK record 0x%02X at 0x%X in %s" % (op, r.p - 1, mod.name))


def read_lib(path: str):
    buf = open(path, "rb").read()
    lib = os.path.basename(path)
    if buf[:4] != b"LIB\x01":
        raise LnkError("%s is not a LIB\\x01 archive" % path)
    p = 4
    mods = []
    while p + 20 <= len(buf):
        name = buf[p:p + 8].decode("latin-1").rstrip()
        hdr, size = struct.unpack_from("<II", buf, p + 12)
        r = Reader(buf, p + 20)
        exports = []
        while True:
            n = r.u8()
            if n == 0:
                break
            exports.append(buf[r.p:r.p + n].decode("latin-1"))
            r.p += n
        mod = ObjModule(lib, name, exports)
        try:
            parse_lnk(buf, p + hdr, p + size, mod)
        except LnkError as ex:
            mod.error = str(ex)
        mods.append(mod)
        if size == 0:
            break
        p += size
    return mods


# ----------------------------------------------------------- exe + matching
def load_psx_exe(path: str):
    b = open(path, "rb").read()
    if b[:8] != b"PS-X EXE":
        raise SystemExit("not a PS-X EXE: " + path)
    t_addr, t_size = struct.unpack_from("<II", b, 0x18)
    return t_addr, b[0x800:0x800 + t_size]


def build_sig(sec: Section, start: int = 0, end: int | None = None):
    end = len(sec.data) if end is None else end
    data = bytes(sec.data[start:end])
    mask = bytearray(b"\xff" * len(data))
    for off, size, bits, _t, _e in sec.masks:
        if start <= off < end:
            for i in range(size):
                if off - start + i < len(mask):
                    mask[off - start + i] &= ~((bits >> (8 * i)) & 0xFF) & 0xFF
    words = []
    for i in range(0, len(data) - 3, 4):
        d = struct.unpack_from("<I", data, i)[0]
        m = struct.unpack_from("<I", mask, i)[0]
        words.append((d & m, m))
    return words


def find_all(words, ex_words, anchor_index):
    """All word indices in the exe where every unmasked bit matches."""
    if not words:
        return []
    ai = anchor_index
    ad, am = words[ai]
    hits = []
    n = len(words)
    for i in range(ai, len(ex_words) - (n - ai) + 1):
        if (ex_words[i] & am) != ad:
            continue
        base = i - ai
        ok = True
        for j, (d, m) in enumerate(words):
            if m and (ex_words[base + j] & m) != d:
                ok = False
                break
        if ok:
            hits.append(base)
    return hits


def choose_anchor(words):
    best = None
    for i, (d, m) in enumerate(words):
        if m == 0xFFFFFFFF and d not in (0, 0x03E00008):
            return i
        if m and best is None:
            best = i
    return best


def score_at(words, ex_words, base):
    tot = good = 0
    for j, (d, m) in enumerate(words):
        if not m:
            continue
        tot += 1
        if base + j < len(ex_words) and (ex_words[base + j] & m) == d:
            good += 1
    return good / tot if tot else 0.0


def func_spans(mod: ObjModule, sec: Section):
    offs = sorted({o for _n, s, o in mod.xdefs if s == sec.num} | {o for _n, s, o in mod.locals if s == sec.num})
    names = {}
    for nm, s, o in mod.xdefs:
        if s == sec.num:
            names.setdefault(o, []).append(nm)
    spans = []
    if offs and offs[0] > 0:
        # Code before the first export is a static (file-local) function whose
        # name the library does not keep, e.g. LIBCD's CD interrupt reader in
        # front of CD_sync. Label it by library, module and offset.
        spans.append((["%s_%s_static_0000" % (mod.lib.split(".")[0].upper(), mod.name)], 0, offs[0]))
    for i, o in enumerate(offs):
        e = offs[i + 1] if i + 1 < len(offs) else len(sec.data)
        if o in names:
            spans.append((names[o], o, e))
    return spans


LEVEL_CONFIDENCE = {
    "module": "Confirmed",  # whole object module matches, unique, call targets agree
    "func": "Confirmed",    # the function alone matches at one unique address
    "xref": "Confirmed",    # look-alike wrapper, pinned by a matched caller's jal
    "called": "Likely",     # a matched caller jals here, but the bytes differ (other lib release)
}


def check8(ex_words, i):
    return "%08X" % zlib.crc32(struct.pack("<II", ex_words[i], ex_words[i + 1]))


def write_csv(path, report, placed, ex_words, t_addr):
    """address,name,lib,module,level,confidence,size,check

    `check` is the CRC-32 of the function's first 8 bytes in the searched exe, so
    a consumer (BAG2CE_ApplyPsyqSymbols.java) can skip addresses whose bytes have
    since been replaced. Neither SDK nor game bytes are written: only names,
    addresses and that checksum."""
    rows = []
    for nm, recs in report["functions"].items():
        for rec in recs:
            lvl = rec.get("level")
            if lvl not in LEVEL_CONFIDENCE or not rec.get("addr"):
                continue
            a = int(rec["addr"], 16)
            if lvl != "called" and nm not in placed.get(rec["addr"], []):
                continue
            i = (a - t_addr) // 4
            chk = check8(ex_words, i)
            rows.append(("0x%08X" % a, nm, rec.get("lib", ""), rec.get("module", ""), lvl,
                         LEVEL_CONFIDENCE[lvl], rec.get("size", ""), chk))
    for addr, sh in report.get("shared_addresses", {}).items():
        if not sh["called_as"]:
            i = (int(addr, 16) - t_addr) // 4
            rows.append((addr, "|".join(sh["identical_code"]), "", "", "shared", "Unknown", "",
                         check8(ex_words, i)))
    rows.sort()
    with open(path, "w", newline="") as f:
        f.write("address,name,lib,module,level,confidence,size,check\n")
        for r in rows:
            f.write(",".join(str(x) for x in r) + "\n")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--lib", required=True, help="folder holding the PsyQ *.LIB files")
    ap.add_argument("--exe", required=True, help="PS-X EXE to search")
    ap.add_argument("--out", help="JSON report path (default stdout)")
    ap.add_argument("--near", type=float, default=0.80, help="report fuzzy matches at or above this score")
    ap.add_argument("--min-words", type=int, default=4, help="ignore signatures with fewer unmasked words")
    ap.add_argument("--csv", help="also write a symbol CSV (names and addresses only) for Ghidra")
    args = ap.parse_args()

    t_addr, text = load_psx_exe(args.exe)
    ex_words = list(struct.unpack_from("<%dI" % (len(text) // 4), text))

    libs = sorted(f for f in os.listdir(args.lib) if f.upper().endswith(".LIB"))
    report = {"exe": os.path.basename(args.exe), "text_addr": "0x%08X" % t_addr,
              "modules": [], "functions": {}, "parse_errors": []}
    placed = {}  # addr -> list of names
    callees = {}  # xref name -> {target addr -> [calling modules]}
    unplaced_sigs = []  # (names, caller_id, masked words) for the gap pass

    for lf in libs:
        for mod in read_lib(os.path.join(args.lib, lf)):
            if getattr(mod, "error", None):
                report["parse_errors"].append("%s:%s %s" % (lf, mod.name, mod.error))
                continue
            for sec in mod.sections.values():
                if sec.name != ".text" or not sec.data:
                    continue
                words = build_sig(sec)
                if sum(1 for _d, m in words if m) < args.min_words:
                    continue
                a = choose_anchor(words)
                hits = find_all(words, ex_words, a)
                entry = {"lib": lf.upper(), "module": mod.name, "size": len(sec.data),
                         "relocs": len(sec.masks),
                         "hits": ["0x%08X" % (t_addr + 4 * h) for h in hits]}
                report["modules"].append(entry)
                for names, o, e in func_spans(mod, sec):
                    if "_static_" in names[0] and len(hits) != 1:
                        continue  # only name statics inside a whole-module match
                    fw = build_sig(sec, o, e)
                    rec = {"lib": lf.upper(), "module": mod.name, "size": e - o}
                    if len(hits) == 1:
                        rec.update(level="module", addr="0x%08X" % (t_addr + 4 * hits[0] + o))
                    else:
                        fh = []
                        if sum(1 for _d, m in fw if m) >= args.min_words:
                            fa = choose_anchor(fw)
                            fh = find_all(fw, ex_words, fa) if fa is not None else []
                        if len(fh) == 1:
                            rec.update(level="func", addr="0x%08X" % (t_addr + 4 * fh[0]))
                        elif len(hits) > 1 or len(fh) > 1:
                            rec.update(level="ambiguous",
                                       candidates=["0x%08X" % (t_addr + 4 * h + (o if len(hits) > 1 else 0))
                                                   for h in (hits if len(hits) > 1 else fh)][:8])
                        else:
                            rec.update(level="none")
                    rec["caller_id"] = "%s:%s:%s" % (lf.upper(), mod.name, names[0])
                    if rec.get("addr"):
                        # Relocation cross-check: every j/jal in a placed function
                        # that names an external symbol shows where the linker put it.
                        fbase = int(rec["addr"], 16)
                        for off, _sz, _bits, ptype, ex in sec.masks:
                            if ptype == 0x4A and ex[0] == "sym" and o <= off < e:
                                site = fbase + off - o
                                w = ex_words[(site - t_addr) // 4]
                                tgt = ((w & 0x03FFFFFF) << 2) | (site & 0xF0000000)
                                callees.setdefault(mod.xrefs.get(ex[1], "?"), {}).setdefault(
                                    "0x%08X" % tgt, []).append(rec["caller_id"])
                    if not rec.get("addr"):
                        unplaced_sigs.append((names, rec["caller_id"], fw))
                    for nm in names:
                        report["functions"].setdefault(nm, []).append(dict(rec))
                        if rec.get("addr"):
                            placed.setdefault(rec["addr"], []).append(nm)

    # Masking relocations makes look-alike functions collide (SpuRead and
    # SpuWrite differ only in the masked callee). A placed module whose own
    # calls land somewhere other than where the callee was placed is a false
    # match: drop it. Then, at addresses several names share, keep only the
    # names some placed module actually calls there.
    first = {}
    for addr, names in placed.items():
        for nm in names:
            first.setdefault(nm, set()).add(addr)
    bad_mods = set()
    for nm, tgts in callees.items():
        if nm in first:
            for tgt, callers in tgts.items():
                if tgt not in first[nm]:
                    bad_mods.update(callers)
    report["rejected_modules"] = sorted(bad_mods)
    for nm, recs in report["functions"].items():
        for rec in recs:
            if rec["caller_id"] in bad_mods and rec.get("addr"):
                rec["rejected_addr"] = rec.pop("addr")
                rec["level"] = "rejected"
                if nm in placed.get(rec["rejected_addr"], []):
                    placed[rec["rejected_addr"]].remove(nm)
    for nm, tgts in callees.items():
        for tgt, callers in list(tgts.items()):
            tgts[tgt] = [c for c in callers if c not in bad_mods]
            if not tgts[tgt]:
                del tgts[tgt]
    called_at = {}
    for nm, tgts in callees.items():
        for tgt in tgts:
            called_at.setdefault(tgt, set()).add(nm)
    report["shared_addresses"] = {}
    for addr, names in list(placed.items()):
        uniq = sorted(set(names))
        if len(uniq) > 1:
            keep = [n for n in uniq if n in called_at.get(addr, ())]
            report["shared_addresses"][addr] = {"identical_code": uniq, "called_as": keep}
            for n in uniq:
                for rec in report["functions"][n]:
                    if rec.get("addr") == addr and n not in keep:
                        rec["level"] = "shared" if not keep else "rejected"
            if keep:
                placed[addr] = keep
        if not placed[addr]:
            del placed[addr]

    # Cross-check: placed functions vs the call targets the placed modules use.
    by_name = {}
    for addr, names in placed.items():
        for nm in names:
            by_name.setdefault(nm, set()).add(addr)
    xcheck = {"agree": 0, "disagree": [], "call_only": {}}
    for nm, tgts in sorted(callees.items()):
        if nm in by_name:
            if set(tgts) <= by_name[nm]:
                xcheck["agree"] += 1
            else:
                xcheck["disagree"].append({"name": nm, "placed": sorted(by_name[nm]), "called": tgts})
        else:
            xcheck["call_only"][nm] = tgts
    report["xref_check"] = xcheck

    # Promote by linker evidence. A name that a byte-matched library function
    # calls has a known address. If the name's own bytes match there too
    # (it was only ambiguous because tiny wrappers look alike) it is "xref";
    # if its bytes do not match (version drift) it is "called".
    for nm, tgts in xcheck["call_only"].items():
        if len(tgts) != 1:
            continue
        tgt = next(iter(tgts))
        for rec in report["functions"].get(nm, []):
            if rec["level"] == "ambiguous" and tgt in rec.get("candidates", []):
                rec.update(level="xref", addr=tgt)
                placed.setdefault(tgt, []).append(nm)
                break
        else:
            report["functions"].setdefault(nm, []).append({"level": "called", "addr": tgt})

    # Gap pass: library code the exact passes did not cover, scored against
    # every unplaced SDK function. A high but imperfect score means the same
    # function from a different library release.
    spans = []
    for nm, recs in report["functions"].items():
        for rec in recs:
            if rec.get("addr") and rec["level"] in ("module", "func", "xref") and "size" in rec:
                a0 = int(rec["addr"], 16)
                spans.append((a0, a0 + rec["size"]))
    spans.sort()
    gaps, cur = [], spans[0][0] if spans else t_addr
    for s0, s1 in spans:
        if s0 > cur + 8:
            gaps.append((cur, s0))
        cur = max(cur, s1)
    report["gaps"] = []
    for g0, g1 in gaps:
        best = []
        for names, cid, fw in unplaced_sigs:
            if len(fw) < 4:
                continue
            for p in range((g0 - t_addr) // 4, (g1 - t_addr) // 4 - len(fw) // 2):
                sc = score_at(fw, ex_words, p)
                if sc >= args.near:
                    best.append((round(sc, 3), "0x%08X" % (t_addr + 4 * p), names[0], cid, 4 * len(fw)))
        best.sort(key=lambda x: (-x[0], x[1]))
        report["gaps"].append({"start": "0x%08X" % g0, "end": "0x%08X" % g1,
                               "bytes": g1 - g0, "near": best[:6]})
    report["placed_count"] = len(placed)
    report["placed"] = {a: n for a, n in sorted(placed.items())}
    if args.csv:
        write_csv(args.csv, report, placed, ex_words, t_addr)
    js = json.dumps(report, indent=1)
    if args.out:
        open(args.out, "w").write(js)
    else:
        sys.stdout.write(js)
    print("placed %d addresses; %d parse errors" % (len(placed), len(report["parse_errors"])), file=sys.stderr)


if __name__ == "__main__":
    main()
