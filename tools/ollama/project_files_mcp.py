"""Project file access for local models (Open WebUI) as an MCP server.

Reads anywhere under the project root. Writes are refused for original game
material (roms/, extracted/, BAG2_build/proto_extract/, disc images, memory
cards, retail and tool executables), .git/, and the Ghidra projects/install. Overwritten, moved-over and deleted files are copied to a backup
folder first, so every change can be undone.

Run:  python project_files_mcp.py [--port 8082]
Needs the `mcp` package (the GhidraMCP venv has it).
"""
import argparse
import fnmatch
import os
import re
import shutil
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))  # mips_tools.py lives next to this file

from mcp.server.fastmcp import FastMCP

ROOT = Path(os.environ.get("BAG2_PROJECT_ROOT", r"C:\Bust a Groove 2 CE")).resolve()
BACKUP_DIR = Path(os.environ.get("BAG2_FILES_BACKUP", Path.home() / ".open-webui" / "file_backups"))

# Top-level folders, plus deeper prefixes, that writes may never touch: original
# discs/extractions, git, and the Ghidra projects and install (edit those through Ghidra).
PROTECTED_DIRS = {"roms", "extracted", ".git", "bag2_ghidra", "ghidra_12.1.4_public"}
PROTECTED_PREFIXES = {("bag2_build", "proto_extract")}
PROTECTED_EXTS = {".bin", ".cue", ".iso", ".img", ".chd", ".ecm", ".pbp", ".ccd", ".sub",
                  ".mds", ".mdf", ".mcd", ".mcr", ".gme", ".exe"}
PROTECTED_NAMES = ("SLUS_*", "SLPS_*", "SCUS_*")
SKIP_SEARCH_DIRS = {".git", "ghidra_12.1.4_PUBLIC", "__pycache__", ".venv", "node_modules"}

MAX_READ_LINES = 400
MAX_LINE_CHARS = 1000
MAX_SEARCH_HITS = 100
MAX_SEARCH_FILE_BYTES = 2_000_000

mcp = FastMCP("BAG2 CE project files", instructions=(
    f"Files of the Bust a Groove 2 CE project at {ROOT}. Paths are relative to that folder. "
    "Read with list_dir, read_file and search_text before editing. Original game files "
    "(roms/, extracted/, disc images, executables) are read-only."))


def _resolve(path: str) -> Path:
    p = Path(path)
    full = (p if p.is_absolute() else ROOT / p).resolve()
    if full != ROOT and ROOT not in full.parents:
        raise ValueError(f"'{path}' is outside the project folder")
    return full


def _rel(p: Path) -> str:
    return p.relative_to(ROOT).as_posix() or "."


def _check_writable(p: Path) -> None:
    rel = p.relative_to(ROOT)
    if rel.parts and rel.parts[0].lower() in PROTECTED_DIRS:
        raise PermissionError(f"'{_rel(p)}' is under protected folder '{rel.parts[0]}/' (read-only)")
    parts = tuple(s.lower() for s in rel.parts)
    for prefix in PROTECTED_PREFIXES:
        if parts[:len(prefix)] == prefix:
            raise PermissionError(f"'{_rel(p)}' is under protected folder '{'/'.join(prefix)}/' (original game material)")
    if any(s.endswith(".rep") for s in parts) or p.suffix.lower() == ".gpr":
        raise PermissionError(f"'{_rel(p)}' is part of a Ghidra project; edit it through Ghidra")
    if p.suffix.lower() in PROTECTED_EXTS or any(fnmatch.fnmatch(p.name.upper(), n) for n in PROTECTED_NAMES):
        raise PermissionError(f"'{_rel(p)}' is a protected disc image, save or executable")


def _backup(p: Path) -> str:
    dest = BACKUP_DIR / time.strftime("%Y%m%d-%H%M%S") / p.relative_to(ROOT)
    dest.parent.mkdir(parents=True, exist_ok=True)
    (shutil.copytree if p.is_dir() else shutil.copy2)(p, dest)
    return str(dest)


@mcp.tool()
def list_dir(path: str = ".") -> str:
    """List a folder: subfolders end with /, files show their size in bytes."""
    d = _resolve(path)
    if not d.is_dir():
        return f"Not a folder: {path}"
    rows = []
    for e in sorted(d.iterdir(), key=lambda e: (not e.is_dir(), e.name.lower())):
        rows.append(f"{e.name}/" if e.is_dir() else f"{e.name}  {e.stat().st_size}")
    return f"{_rel(d)}:\n" + "\n".join(rows[:500]) + ("\n... (truncated)" if len(rows) > 500 else "")


@mcp.tool()
def read_file(path: str, start_line: int = 1, max_lines: int = 200) -> str:
    """Read a text file with line numbers. Use start_line/max_lines (max 400) to page through big files."""
    f = _resolve(path)
    if not f.is_file():
        return f"Not a file: {path}"
    with open(f, "rb") as fh:
        if b"\0" in fh.read(8192):
            return f"{path} is binary ({f.stat().st_size} bytes); not shown."
    lines = f.read_text(encoding="utf-8", errors="replace").splitlines()
    start = max(1, start_line)
    count = max(1, min(max_lines, MAX_READ_LINES))
    chunk = lines[start - 1:start - 1 + count]
    out = [f"{i}: {l[:MAX_LINE_CHARS]}" for i, l in enumerate(chunk, start)]
    end = start + len(chunk) - 1
    more = f"\n... lines {end + 1}-{len(lines)} not shown" if end < len(lines) else ""
    return f"{_rel(f)} (lines {start}-{end} of {len(lines)})\n" + "\n".join(out) + more


@mcp.tool()
def search_text(pattern: str, path: str = ".", file_glob: str = "*") -> str:
    """Search text files for a regex (case-insensitive). Returns file:line: text, up to 100 hits."""
    base = _resolve(path)
    rx = re.compile(pattern, re.IGNORECASE)
    hits = []
    files = [base] if base.is_file() else None
    if files is None:
        files = []
        for dirpath, dirnames, filenames in os.walk(base):
            dirnames[:] = [n for n in dirnames if n not in SKIP_SEARCH_DIRS]
            files += [Path(dirpath, n) for n in filenames if fnmatch.fnmatch(n, file_glob)]
    for f in files:
        try:
            if f.stat().st_size > MAX_SEARCH_FILE_BYTES:
                continue
            data = f.read_bytes()
        except OSError:
            continue
        if b"\0" in data[:8192]:
            continue
        for n, line in enumerate(data.decode("utf-8", "replace").splitlines(), 1):
            if rx.search(line):
                hits.append(f"{_rel(f)}:{n}: {line.strip()[:300]}")
                if len(hits) >= MAX_SEARCH_HITS:
                    return "\n".join(hits) + "\n... (stopped at 100 hits; narrow the search)"
    return "\n".join(hits) or "No matches."


@mcp.tool()
def write_file(path: str, content: str) -> str:
    """Create or overwrite a text file (parent folders are created). An overwritten file is backed up first."""
    f = _resolve(path)
    _check_writable(f)
    note = ""
    if f.exists():
        if f.is_dir():
            return f"{path} is a folder"
        note = f" (previous version backed up to {_backup(f)})"
    f.parent.mkdir(parents=True, exist_ok=True)
    f.write_text(content, encoding="utf-8", newline="")
    return f"Wrote {len(content)} chars to {_rel(f)}{note}"


@mcp.tool()
def edit_file(path: str, old_text: str, new_text: str) -> str:
    """Replace one exact occurrence of old_text with new_text in a file. Fails if old_text is missing or not unique."""
    f = _resolve(path)
    _check_writable(f)
    text = f.read_text(encoding="utf-8")
    n = text.count(old_text)
    if n != 1:
        return f"old_text found {n} times in {path}; it must match exactly once"
    backup = _backup(f)
    f.write_text(text.replace(old_text, new_text), encoding="utf-8", newline="")
    return f"Edited {_rel(f)} (backup: {backup})"


@mcp.tool()
def make_dir(path: str) -> str:
    """Create a folder (and any missing parents)."""
    d = _resolve(path)
    _check_writable(d)
    d.mkdir(parents=True, exist_ok=True)
    return f"Folder ready: {_rel(d)}"


@mcp.tool()
def move_path(source: str, destination: str) -> str:
    """Move or rename a file or folder. Refuses to replace an existing destination."""
    src, dst = _resolve(source), _resolve(destination)
    _check_writable(src)
    _check_writable(dst)
    if not src.exists():
        return f"Not found: {source}"
    if dst.exists():
        return f"Destination exists: {destination}"
    dst.parent.mkdir(parents=True, exist_ok=True)
    shutil.move(str(src), str(dst))
    return f"Moved {_rel(src)} -> {_rel(dst)}"


@mcp.tool()
def delete_path(path: str) -> str:
    """Delete a file or folder. A copy is kept in the backup folder so it can be restored."""
    p = _resolve(path)
    _check_writable(p)
    if p == ROOT:
        return "Refusing to delete the project folder"
    if not p.exists():
        return f"Not found: {path}"
    backup = _backup(p)
    shutil.rmtree(p) if p.is_dir() else p.unlink()
    return f"Deleted {_rel(p)} (backup: {backup})"


MIPS_REGS = ["zero", "at", "v0", "v1", "a0", "a1", "a2", "a3", "t0", "t1", "t2", "t3", "t4", "t5", "t6",
             "t7", "s0", "s1", "s2", "s3", "s4", "s5", "s6", "s7", "t8", "t9", "k0", "k1", "gp", "sp", "fp", "ra"]
# Registers a called function may change (o32 ABI): cleared after a jal/jalr and its delay slot.
CALL_CLOBBERED = {"at", "v0", "v1", "a0", "a1", "a2", "a3", "t0", "t1", "t2", "t3", "t4", "t5", "t6", "t7",
                  "t8", "t9", "ra"}
# Mnemonics whose first operand is not a destination register.
NO_DEST = {"sw", "sh", "sb", "swl", "swr", "swc2", "j", "jal", "jr", "jalr", "b", "beq", "bne", "beqz", "bnez",
           "bgez", "bgtz", "blez", "bltz", "bgezal", "bltzal", "beql", "bnel", "mult", "multu", "div", "divu",
           "mthi", "mtlo", "mtc0", "mtc2", "ctc2", "syscall", "break", "nop", "cop2", "rfe"}
MEM_OPERAND = re.compile(r"(-?(?:0x)?[0-9a-fA-F]+)\(\$?(\w+)\)")


def _reg(tok: str):
    tok = tok.strip().lstrip("$").lower()
    if tok == "s8":
        tok = "fp"
    if tok.isdigit() and int(tok) < 32:
        tok = MIPS_REGS[int(tok)]
    return tok if tok in MIPS_REGS else None


def _imm(tok: str):
    try:
        return int(tok.strip(), 0)
    except ValueError:
        return None


def _sext16(v: int) -> int:
    v &= 0xFFFF
    return v - 0x10000 if v & 0x8000 else v


@mcp.tool()
def resolve_mips(disassembly: str) -> str:
    """Annotate MIPS disassembly with exact addresses for lui+offset pairs (e.g. lh a0,-0x5cb0(v0) ; = 0x8008A350).
    Paste the function's lines in order. Use these values instead of doing the arithmetic yourself."""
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
        op, args = tokens[0], [a for a in code[code.find(tokens[0]) + len(tokens[0]):].split(",")]
        args = [a.strip() for a in args if a.strip()]
        note = ""
        mem = MEM_OPERAND.search(code)
        if mem and _reg(mem.group(2)) in known:
            note = f"; = 0x{(known[_reg(mem.group(2))] + _sext16(_imm(mem.group(1)))) & 0xFFFFFFFF:08X}"
        dest = _reg(args[0]) if args and op not in NO_DEST else None
        value = None
        if dest:
            srcs = [_reg(a) for a in args[1:]]
            imms = [_imm(a) for a in args[1:]]
            if op == "lui" and imms and imms[0] is not None:
                value = (imms[0] & 0xFFFF) << 16
            elif op == "li" and imms and imms[0] is not None:
                value = imms[0] & 0xFFFFFFFF
            elif op in ("addiu", "addi") and len(args) == 3 and srcs[0] in known and imms[1] is not None:
                value = (known[srcs[0]] + _sext16(imms[1])) & 0xFFFFFFFF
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
                for r in CALL_CLOBBERED:
                    known.pop(r, None)
        if op in ("jal", "jalr", "bgezal", "bltzal"):
            clobber_after = 1  # forget them after the delay slot, which runs before the call
    return "\n".join(out)


US_EXE = ROOT / "extracted" / "USA" / "SLUS_011.59"
_exe_cache = {}


def _exe():
    from mips_tools import Exe  # same folder as this script
    if "us" not in _exe_cache:
        _exe_cache["us"] = Exe(US_EXE)
    return _exe_cache["us"]


@mcp.tool()
def disassemble(start: str, end: str = "") -> str:
    """Disassemble the US executable (SLUS_011.59) from start (hex) to end, or to the function's first 'jr ra'."""
    exe = _exe()
    s = int(start, 16)
    e = int(end, 16) if end else (exe.function_end(s) or s + 0x100)
    if not (exe.base <= s < e <= exe.end) or e - s > 0x1000:
        return f"Range must be inside 0x{exe.base:08X}-0x{exe.end:08X} and at most 0x1000 bytes"
    return resolve_mips("\n".join(exe.listing(s, e)))


@mcp.tool()
def find_refs(addresses: str) -> str:
    """List which functions in the US executable read, write or take the address of each global
    (comma-separated hex addresses), found by scanning lui+offset pairs. Overlay code is not included."""
    exe = _exe()
    addrs = [int(a.strip(), 16) for a in addresses.split(",") if a.strip()]
    return "\n".join(__import__("mips_tools").find_refs(exe, addrs[:40]))


if __name__ == "__main__":
    ap = argparse.ArgumentParser()
    ap.add_argument("--host", default="127.0.0.1")
    ap.add_argument("--port", type=int, default=8082)
    args = ap.parse_args()
    mcp.settings.host, mcp.settings.port = args.host, args.port
    mcp.run(transport="streamable-http")
