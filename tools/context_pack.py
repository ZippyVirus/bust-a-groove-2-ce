"""Build model-free context packs for Main Executable functions.

A pack collects the facts any reader (Claude, Codex, ChatGPT, Dylan) needs before decompiling a function:
the listing with lui+offset addresses resolved and named, callers, callees, globals with their other users,
and every line in docs/, notes/ and decomp/ that mentions the function or its globals. Everything is
computed from the US executable and the annotation files, so nothing in a pack needs review.

Writes notes/context_packs/<ADDR>.md, INDEX.md (unnamed, most-called functions first) and index.json.

  python tools/context_pack.py                 all functions (a few seconds)
  python tools/context_pack.py 0x800227EC ...  just these
  python tools/context_pack.py --top 50        the first 50 of the work order

Names come from decomp/*/annotations.json (Main Executable externals and globals). Names given only in
Ghidra are not seen until they are added there. Stdlib only.
"""
import argparse
import bisect
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools" / "ollama"))
from mips_tools import Exe, WIDTH, resolve_listing  # noqa: E402

EXE = ROOT / "extracted" / "USA" / "SLUS_011.59"
OUT = ROOT / "notes" / "context_packs"
ANNOTATIONS = sorted((ROOT / "decomp").glob("*/annotations.json"))
DOC_DIRS = [ROOT / "docs", ROOT / "notes", ROOT / "decomp"]
DOC_SKIP = {"qwen_out", "qwen_queue", "qwen_test", "local_llm", "context_packs", "raw", "build", "c_build"}
LIB_START = 0x80040000  # Guess (as in qwen_worker MINE_LIMIT): PsyQ library code starts around here
MAX_BYTES = 0x2000
HEX = re.compile(r"(?<![0-9A-Fa-f])(?:0x)?(80[0-9A-Fa-f]{6})(?![0-9A-Fa-f])")


def load_names():
    """address -> (name, confidence, evidence) for Main Executable functions and globals."""
    funcs, globs = {}, {}
    setup = ROOT / "ghidra" / "scripts" / "BAG2CE_Setup.java"
    if setup.exists():  # the few entry points the Studio setup names (Game_Main, PS1_Startup)
        for addr, name in re.findall(r'function\(p,0x([0-9A-Fa-f]+)L,"(\w+)"\)', setup.read_text(encoding="utf-8")):
            funcs[int(addr, 16)] = (name, "Confirmed", "Named by ghidra/scripts/BAG2CE_Setup.java.")
    for path in ANNOTATIONS:
        d = json.loads(path.read_text(encoding="utf-8"))
        for e in d.get("externals", []):
            if e.get("component", "Main Executable") == "Main Executable":
                funcs[int(e["address"], 16)] = (e["name"], e.get("confidence", ""), e.get("evidence", ""))
        for g in d.get("globals", []):
            a = int(g["address"], 16)
            if a < 0x8008F6C0:  # overlay globals belong to their component, not the executable
                globs[a] = (g["name"], g.get("confidence", ""), g.get("evidence", ""), g.get("type", ""))
    return funcs, globs


def load_doc_hits():
    """address -> ['path:line: text'] for every 0x80xxxxxx mention in the project notes."""
    hits = {}
    for base in DOC_DIRS:
        for f in sorted(base.rglob("*")):
            if f.suffix.lower() not in (".md", ".txt") or set(f.relative_to(ROOT).parts) & DOC_SKIP:
                continue
            if "answer_key" in f.name.lower():
                continue
            try:
                lines = f.read_text(encoding="utf-8", errors="replace").splitlines()
            except OSError:
                continue
            rel = f.relative_to(ROOT).as_posix()
            for n, line in enumerate(lines, 1):
                for a in {int(m, 16) for m in HEX.findall(line)}:
                    hits.setdefault(a, []).append(f"{rel}:{n}: {line.strip()[:240]}")
    return hits


class Program:
    def __init__(self, exe):
        self.exe = exe
        self.funcs, self.globs = load_names()
        self.callers = {}  # target -> [call pc]
        for pc in range(exe.base, exe.end, 4):
            w = exe.word(pc)
            if w >> 26 == 3:
                t = (pc & 0xF0000000) | ((w & 0x3FFFFFF) << 2)
                if exe.base <= t < exe.end:
                    self.callers.setdefault(t, []).append(pc)
        self.starts = sorted(set(self.callers) | {a for a in self.funcs if exe.base <= a < exe.end})
        self.refs = {}  # address -> [(pc, kind, size, mnemonic)]
        for pc, addr, kind, size, m in exe.scan_refs():
            self.refs.setdefault(addr, []).append((pc, kind, size, m))
        self.docs = load_doc_hits()
        self._owner, self._extent = {}, {}

    def func_name(self, a):
        return self.funcs[a][0] if a in self.funcs else f"FUN_{a:08X}"

    def glob_name(self, a):
        if a in self.globs:
            return self.globs[a][0]
        if a in self.funcs:
            return self.funcs[a][0]
        return None

    def owner(self, pc):
        """The known function start whose code extent holds pc; otherwise the start after the previous
        'jr ra' (functions reached only through pointers are not in the jal-target list)."""
        if pc in self._owner:
            return self._owner[pc]
        i = bisect.bisect_right(self.starts, pc) - 1
        start = self.starts[i] if i >= 0 else None
        if start is None or pc >= self.extent(start)[0]:
            start = self.exe.function_start(pc)
        self._owner[pc] = start
        return start

    def extent(self, a):
        if a in self._extent:
            return self._extent[a]
        self._extent[a] = self._compute_extent(a)
        return self._extent[a]

    def _compute_extent(self, a):
        end = self.exe.function_extent(a)
        exact = bool(end and end - a <= MAX_BYTES)
        if not exact:
            end = self.exe.function_end(a)
            if not end or end - a > MAX_BYTES:
                end = min(a + 0x200, self.exe.end)
        return end, exact

    def data_preview(self, a):
        """A string or the first bytes when the address holds initialised data inside the executable."""
        if not self.exe.base <= a < self.exe.end:
            return "outside the EXE image (BSS/heap or hardware)"
        raw = self.exe.text[a - self.exe.base:a - self.exe.base + 32]
        s = raw.split(b"\0", 1)[0]
        if len(s) >= 4 and all(32 <= c < 127 for c in s):
            return f'string "{s.decode()}"'
        return "bytes " + raw[:16].hex(" ")


def build_pack(prog, a):
    exe = prog.exe
    end, exact = prog.extent(a)
    listing = resolve_listing("\n".join(exe.listing(a, end))).splitlines()[1:]
    callees, globals_ = [], {}
    out_lines = []
    for line in listing:
        m = re.match(r"([0-9A-F]{8})\s+(\w+)\s*(.*?)\s*(?:;\s*(?:(\w+) )?= 0x([0-9A-F]{8}))?$", line)
        pc, op, ops, _, val = m.groups() if m else (None, None, None, None, None)
        note = ""
        if op == "jal":
            t = int(ops, 16)
            callees.append((int(pc, 16), t))
            note = f"; -> {prog.func_name(t)}"
        elif val and op != "lui":
            g = int(val, 16)
            kind = "address" if op in ("addiu", "ori") else ("write" if op.startswith("s") else "read")
            mem = re.match(r"(l|s)(b|h|w|bu|hu)\b", op)
            width = WIDTH.get({"b": 1, "bu": 1, "h": 2, "hu": 2, "w": 4}.get(mem.group(2)) if mem else None, "")
            globals_.setdefault(g, set()).add(f"{kind} {width}".strip())
            name = prog.glob_name(g)
            note = f"; = 0x{val}" + (f" {name}" if name else "")
        body = line.split(";")[0].rstrip() if (op == "jal" or val) else line
        out_lines.append(f"{body}  {note}" if note else body)

    name = prog.func_name(a)
    named = a in prog.funcs
    calls = prog.callers.get(a, [])
    ptr_refs = [r for r in prog.refs.get(a, []) if r[1] == "address"]
    doc = prog.docs.get(a, [])
    md = [f"# 0x{a:08X} {name}", ""]
    md.append(f"- Status: {'named (' + prog.funcs[a][1] + ')' if named else 'unnamed'}"
              + (f". {prog.funcs[a][2]}" if named and prog.funcs[a][2] else ""))
    md.append(f"- Size: {(end - a) // 4} instructions, 0x{a:08X}-0x{end - 4:08X}"
              + ("" if exact else " (boundary uncertain: first `jr ra` or a 0x200-byte cap)"))
    md.append(f"- Region: {'PsyQ/BIOS library range (Guess)' if a >= LIB_START else 'game code'}")
    md.append(f"- Generated by tools/context_pack.py from SLUS_011.59 and decomp/*/annotations.json. Facts only.")
    md += ["", f"## Callers ({len(calls)} call sites, {len(ptr_refs)} address-taken)", ""]
    by_owner = {}
    for pc in calls:
        by_owner.setdefault(prog.owner(pc), []).append(f"{pc:08X}")
    for pc, *_ in ptr_refs:
        by_owner.setdefault(prog.owner(pc), []).append(f"{pc:08X} (address taken)")
    md += [f"- {prog.func_name(o)} (0x{o:08X}): {', '.join(p)}" for o, p in sorted(by_owner.items())] or ["- none found"]
    md += ["", "## Callees", ""]
    seen = []
    for pc, t in callees:
        if t not in seen:
            seen.append(t)
    md += [f"- 0x{t:08X} {prog.func_name(t)}"
           + (f" ({prog.funcs[t][1]})" if t in prog.funcs else "") for t in seen] or ["- none (leaf)"]
    md += ["", "## Globals", ""]
    if not globals_:
        md.append("- none (only registers and the stack)")
    for g in sorted(globals_):
        info = prog.globs.get(g)
        label = f"0x{g:08X}" + (f" {info[0]}" + (f" ({info[3]}, {info[1]})" if info[3] else f" ({info[1]})") if info else "")
        others = sorted({prog.owner(pc) for pc, *_ in prog.refs.get(g, []) if not a <= pc < end} - {None, a})
        users = ", ".join(prog.func_name(o) for o in others[:8]) + (f", +{len(others) - 8} more" if len(others) > 8 else "")
        md.append(f"- {label}: {', '.join(sorted(globals_[g]))}; {prog.data_preview(g)}"
                  + (f"; also used by {users}" if users else "; no other users"))
        if info and info[2]:
            md.append(f"  - {info[2]}")
    md += ["", "## Listing", "", "```"] + out_lines + ["```"]
    doc_lines = list(doc)
    for g in sorted(globals_):
        doc_lines += [f"(0x{g:08X}) {h}" for h in prog.docs.get(g, [])[:10]]
    md += ["", f"## Notes that mention it ({len(doc)} for the function)", ""]
    md += [f"- {h}" for h in doc_lines[:60]] or ["- none"]
    if len(doc_lines) > 60:
        md.append(f"- ... {len(doc_lines) - 60} more")
    row = {"address": f"0x{a:08X}", "name": name, "named": named,
           "confidence": prog.funcs[a][1] if named else "", "instructions": (end - a) // 4,
           "exact_boundary": exact, "call_sites": len(calls), "callees": len(seen),
           "globals": len(globals_), "doc_hits": len(doc), "library": a >= LIB_START}
    return "\n".join(md) + "\n", row


def work_order(rows):
    """Unnamed game code first, most-called first; library and named functions after."""
    return sorted(rows, key=lambda r: (r["library"], r["named"], -r["call_sites"], r["address"]))


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("addresses", nargs="*", help="function start addresses (hex)")
    ap.add_argument("--top", type=int, help="only the first N functions of the work order")
    ap.add_argument("--out", type=Path, default=OUT)
    args = ap.parse_args(argv)

    prog = Program(Exe(EXE))
    targets = [int(x, 16) for x in args.addresses] or prog.starts
    rows, packs = [], {}
    for a in targets:
        packs[a], row = build_pack(prog, a)
        rows.append(row)
    rows = work_order(rows)
    if args.top:
        rows = rows[:args.top]
    args.out.mkdir(parents=True, exist_ok=True)
    for r in rows:
        (args.out / f"{r['address'][2:]}.md").write_text(packs[int(r["address"], 16)], encoding="utf-8")
    if not args.addresses:
        index = ["# Context packs (work order)", "",
                 "Generated by `python tools/context_pack.py`; facts only, no review needed. Unnamed game code "
                 "first, most-called first. Name a function by adding it to `decomp/main_executable/annotations.json`, "
                 "then rerun.", "",
                 "| Address | Name | Insns | Call sites | Callees | Globals | Doc hits | Pack |",
                 "|---|---|---|---|---|---|---|---|"]
        for r in rows:
            index.append(f"| {r['address']} | {r['name']}{' (' + r['confidence'] + ')' if r['named'] else ''}"
                         f"{'' if not r['library'] else ' [lib]'} | {r['instructions']}{'' if r['exact_boundary'] else '?'}"
                         f" | {r['call_sites']} | {r['callees']} | {r['globals']} | {r['doc_hits']}"
                         f" | [{r['address'][2:]}.md]({r['address'][2:]}.md) |")
        (args.out / "INDEX.md").write_text("\n".join(index) + "\n", encoding="utf-8")
        (args.out / "index.json").write_text(json.dumps(rows, indent=1) + "\n", encoding="utf-8")
    print(f"wrote {len(rows)} packs to {args.out.relative_to(ROOT) if args.out.is_relative_to(ROOT) else args.out}")


if __name__ == "__main__":
    main()
