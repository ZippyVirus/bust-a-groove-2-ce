"""Headless Qwen decompile queue.

Any agent (Claude, ChatGPT/Codex) or Dylan drops a job into notes/qwen_queue/inbox/; this worker picks
jobs up one at a time, builds the listing itself, asks the local model, and writes an UNVERIFIED draft to
notes/qwen_out/<addr>.md plus one line in notes/qwen_out/INDEX.md. See notes/qwen_queue/README.md.

Job formats (inbox/*.json or inbox/*.txt):
  {"addr": "0x8003564C", "question": "optional extra ask", "context": ["notes/FOO.md"],
   "model": "optional model name", "selfcheck": false, "listing": "optional pasted disassembly"}
  .txt: one address per line, optionally followed by a question ("0x8003564C what is 0x8008A332?").

Listing source, in order: the job's own "listing"; Ghidra (GhidraMCP plugin at 127.0.0.1:8080) when the
program open there contains the address (needed for overlay code); the US executable SLUS_011.59.

Switches (files in notes/qwen_queue/): PAUSE stops picking new jobs; FAST / SAFE force qwen3.8-decomp-fast
(58 GPU layers) / qwen3.8-decomp (52); without either the worker picks by free VRAM.
Stdlib only: run with `pythonw -I qwen_worker.py`.
"""
import ctypes, datetime, json, os, re, shutil, sys, time, traceback, urllib.error, urllib.parse, urllib.request
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
from mips_tools import Exe, resolve_listing  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
Q = ROOT / "notes" / "qwen_queue"
INBOX, WORKING, DONE, FAILED = (Q / d for d in ("inbox", "working", "done", "failed"))
OUT = ROOT / "notes" / "qwen_out"
EXE = ROOT / "extracted" / "USA" / "SLUS_011.59"
OLLAMA = "http://127.0.0.1:11434/api/chat"
GHIDRA = "http://127.0.0.1:8080"
NOTE_DIRS = [ROOT / "docs", ROOT / "notes"]
NOTE_SKIP = {"qwen_out", "qwen_queue", "qwen_test", "local_llm"}  # never feed qwen its own drafts or answer keys
POLL_SECONDS = 10

PROMPT = """You are a reverse engineer working on a PlayStation 1 game (Bust a Groove 2, USA, SLUS_011.59).
The CPU is a MIPS R3000A, little-endian. Remember MIPS branch delay slots: the instruction
right after a branch or jump always runs before the branch takes effect.
Below is a function listing starting at {addr} ({source}). Boundaries are inferred;
flag missing paths or apparent tail calls rather than assuming the listing is complete.
Every lui+offset address has already been resolved by a script and is shown after "; =". Use those addresses as given
(inside a loop the note shows the first pass's value).
Tasks:
1. Write C pseudocode for this function. Use neutral address/offset names unless a meaning is supported;
   label any proposed semantic names as Guess.
2. List every global variable it touches (use the resolved addresses), whether it reads or writes it, its width, and what it probably holds.
3. List every function it calls, with the arguments passed, and what each call probably does.
4. Explain in plain English what the function does, what its arguments mean, and what it returns.
5. List open questions: things you could not determine from this code alone.
Mark every claim as Confirmed (follows directly from the code) or Guess.
{extra}```
{listing}
```{notes}"""


def log(msg):
    Q.mkdir(parents=True, exist_ok=True)
    with open(Q / "worker.log", "a", encoding="utf-8") as f:
        f.write(f"{datetime.datetime.now():%Y-%m-%d %H:%M:%S} {msg}\n")


def single_instance():
    lock = Q / "worker.lock"
    if lock.exists():
        try:
            pid = int(lock.read_text().strip())
            handle = ctypes.windll.kernel32.OpenProcess(0x1000, False, pid)  # PROCESS_QUERY_LIMITED_INFORMATION
            if handle:
                ctypes.windll.kernel32.CloseHandle(handle)
                if pid != os.getpid():
                    return False
        except (ValueError, OSError):
            pass
    lock.write_text(str(os.getpid()))
    return True


def below_normal_priority():
    try:
        ctypes.windll.kernel32.SetPriorityClass(ctypes.windll.kernel32.GetCurrentProcess(), 0x4000)
    except OSError:
        pass


def explode_txt_jobs():
    """Turn address-list .txt files into one .json job per address."""
    for f in sorted(INBOX.glob("*.txt")):
        for i, line in enumerate(f.read_text(encoding="utf-8").splitlines()):
            m = re.match(r"\s*(0x)?([0-9a-fA-F]{8})\b\s*(.*)", line)
            if m:
                job = {"addr": "0x" + m.group(2).upper(), "question": m.group(3).strip()}
                (INBOX / f"{f.stem}_{i:03d}.json").write_text(json.dumps(job), encoding="utf-8")
        f.replace(DONE / f.name)


def ghidra_get(endpoint, **params):
    url = f"{GHIDRA}/{endpoint}?" + urllib.parse.urlencode(params)
    with urllib.request.urlopen(url, timeout=60) as r:
        return json.load(r)


def listing_from_ghidra(addr):
    """Decompiler output + disassembly when the program open in Ghidra contains addr, else None."""
    try:
        info = ghidra_get("program_info")["data"]
    except (OSError, ValueError, KeyError):
        return None
    if not int(info["min_address"], 16) <= addr <= int(info["max_address"], 16):
        return None
    try:
        dis = ghidra_get("disassemble_function", address=f"{addr:08x}", offset=0, limit=2000)
        items = dis.get("data", dis).get("items", [])
        lines = [f"{it['address'].upper()}  {it.get('instruction', it.get('text', ''))}" for it in items]
        dec = ghidra_get("decompile_function", address=f"{addr:08x}")
        code = dec.get("data", dec).get("code", "")
    except (OSError, ValueError, KeyError, AttributeError):
        return None
    if not lines:
        return None
    return (resolve_listing("\n".join(lines)),
            f"Ghidra program '{info['name']}'; Ghidra's decompiler output is included after the listing",
            code)


def listing_from_exe(exe, addr):
    if not exe.base <= addr < exe.end:
        return None
    end = exe.function_extent(addr)
    if not end or end - addr > 0x2000:
        return None
    return resolve_listing("\n".join(exe.listing(addr, end))), "US executable SLUS_011.59", ""


def strip_resolver_comments(text):
    """Keep '; = 0x...' address notes on loads/stores and address-forming instructions, drop lui notes."""
    out = []
    for line in text.splitlines():
        if line.startswith("; resolve_mips"):
            continue
        m = re.search(r"  ; (?:(\w+) )?= (0x[0-9A-F]{8})$", line)
        if m and line.split()[1:2] == ["lui"]:
            line = line[:m.start()]
        elif m:
            line = line[:m.start()] + f"  ; = {m.group(2)}"
        out.append(line)
    return "\n".join(out)


def note_hits(terms, limit=30):
    """Lines in docs/ and notes/ (.md/.txt) that mention any of the addresses."""
    pats = [re.compile(re.escape(t), re.IGNORECASE) for t in terms]
    hits = []
    for base in NOTE_DIRS:
        for f in base.rglob("*"):
            if f.suffix.lower() not in (".md", ".txt") or set(f.relative_to(ROOT).parts) & NOTE_SKIP:
                continue
            if "answer_key" in f.name.lower():
                continue  # keep grading answers out of automatically retrieved context
            try:
                for n, line in enumerate(f.read_text(encoding="utf-8", errors="replace").splitlines(), 1):
                    if any(p.search(line) for p in pats):
                        hits.append(f"{f.relative_to(ROOT).as_posix()}:{n}: {line.strip()[:220]}")
                        if len(hits) >= limit:
                            return hits
            except OSError:
                continue
    return hits


LIVE = OUT / "live" / "current.log"  # what the model is writing right now; `qwen watch` and the dashboard show it
TRANSCRIPTS = OUT / "transcripts"


def chat(model, messages, think_path):
    body = {"model": model, "messages": messages, "think": True, "stream": True, "keep_alive": "10m"}
    req = urllib.request.Request(OLLAMA, json.dumps(body).encode(), {"Content-Type": "application/json"})
    last = None
    for attempt in range(3):  # the first request after a model load sometimes returns HTTP 500
        try:
            content, final, section = [], None, ""
            t0, beat, tokens = time.time(), time.time(), 0
            with urllib.request.urlopen(req, timeout=4 * 3600) as r, open(think_path, "a", encoding="utf-8") as th, \
                    open(LIVE, "a", encoding="utf-8") as live:
                for line in r:
                    ev = json.loads(line)
                    m = ev.get("message", {})
                    tokens += 1
                    if time.time() - beat > 60:  # heartbeat so the live window never looks frozen
                        el = time.time() - t0
                        live.write(f"\n[{datetime.datetime.now():%H:%M:%S} still working: {tokens} tokens, "
                                   f"{tokens / el:.1f} tok/s, {el / 60:.1f} min]\n")
                        beat = time.time()
                    for key, title in (("thinking", "Thinking"), ("content", "Answer")):
                        if m.get(key):
                            if section != title:
                                live.write(f"\n\n## {title}\n\n")
                                section = title
                            live.write(m[key])
                            live.flush()
                    if m.get("thinking"):
                        th.write(m["thinking"])
                        th.flush()
                    if m.get("content"):
                        content.append(m["content"])
                    if ev.get("done"):
                        final = ev
            return "".join(content), final
        except (urllib.error.URLError, OSError) as e:
            last = e
            time.sleep(10)
    raise RuntimeError(f"Ollama request failed: {last}")


SELFCHECK = (Path(__file__).with_name("qwen_selfcheck.txt").read_text(encoding="utf-8")
             if Path(__file__).with_name("qwen_selfcheck.txt").exists() else "")


def pick_model():
    """FAST / SAFE switch files win. Otherwise use the 58-layer fast model when other programs hold less than
    1.5 GB of the RTX's VRAM (DuckStation and Chrome render on the AMD iGPU on this PC), else the 52-layer one."""
    if (Q / "FAST").exists():
        return "qwen3.8-decomp-fast"
    if (Q / "SAFE").exists():
        return "qwen3.8-decomp"
    try:
        import subprocess
        used = int(subprocess.run(["nvidia-smi", "--query-gpu=memory.used", "--format=csv,noheader,nounits"],
                                  capture_output=True, text=True, timeout=20).stdout.strip())
        with urllib.request.urlopen("http://127.0.0.1:11434/api/ps", timeout=20) as r:
            ollama = sum(m.get("size_vram", 0) for m in json.load(r).get("models", [])) // 2**20
        return "qwen3.8-decomp-fast" if used - ollama < 1500 else "qwen3.8-decomp"
    except (OSError, ValueError):
        return "qwen3.8-decomp"


def run_job(job_path, exe):
    job = json.loads(job_path.read_text(encoding="utf-8"))
    addr = int(str(job["addr"]), 16)
    tag = f"{addr:08X}"
    model = job.get("model") or pick_model()

    if job.get("listing"):
        src = (resolve_listing(job["listing"]), "listing supplied with the job", "")
    else:
        src = listing_from_ghidra(addr) or listing_from_exe(exe, addr)
    if not src:
        raise RuntimeError(f"0x{tag} is not in the US executable and not in the program open in Ghidra; "
                           "open the overlay that contains it in Ghidra, or add a 'listing' to the job")
    listing, source, decomp = src
    listing = strip_resolver_comments(listing)

    globals_ = sorted({int(a, 16) for a in re.findall(r"; = 0x([0-9A-F]{8})", listing)})
    terms = [f"{addr:08X}"] + [f"{g:08X}" for g in globals_]
    hits = note_hits(terms) + [f"(context file {c})" for c in job.get("context", [])]
    notes = ""
    if decomp:
        notes += f"\n\nGhidra decompiler output (machine-generated, may be wrong):\n```c\n{decomp.strip()}\n```"
    if hits:
        notes += ("\n\nProject notes that mention this function or its globals (they may be Likely/Unknown; "
                  "say when you rely on them):\n" + "\n".join(hits))
    for c in job.get("context", []):
        p = (ROOT / c).resolve()
        if ROOT in p.parents and p.is_file():
            notes += f"\n\nContext file {c}:\n" + p.read_text(encoding="utf-8", errors="replace")[:6000]
    extra = f"Extra question: {job['question']}\n" if job.get("question") else ""
    prompt = PROMPT.format(addr=f"0x{tag}", source=source, extra=extra, listing=listing, notes=notes)

    OUT.mkdir(parents=True, exist_ok=True)
    stem = tag if not (OUT / f"{tag}.md").exists() else f"{tag}_{datetime.datetime.now():%Y%m%d-%H%M%S}"
    think = OUT / f"{stem}.think.txt"
    LIVE.parent.mkdir(parents=True, exist_ok=True)
    LIVE.write_text(f"# Qwen is working on 0x{tag}\n\n- Started: {datetime.datetime.now():%Y-%m-%d %H:%M:%S}\n"
                    f"- Model: {model}\n- Job: {job_path.name}\n- Input: {source}\n"
                    f"- Result will be saved as: notes/qwen_out/{stem}.md\n\n## Prompt sent\n\n{prompt}\n",
                    encoding="utf-8")
    t0 = time.time()
    messages = [{"role": "user", "content": prompt}]
    answer, final = chat(model, messages, think)
    if job.get("selfcheck") and SELFCHECK:
        messages += [{"role": "assistant", "content": answer}, {"role": "user", "content": SELFCHECK}]
        answer, final2 = chat(model, messages, think)
        final = {**final2, "eval_count": final["eval_count"] + final2["eval_count"],
                 "eval_duration": final["eval_duration"] + final2["eval_duration"]}
    minutes = (time.time() - t0) / 60
    tps = final["eval_count"] / max(final["eval_duration"] / 1e9, 1e-9)

    name = (re.search(r"^\s*(?:static\s+)?(?:\w+\s+\**)+?(\w+)\s*\([^;{]*\)\s*\{", answer, re.M) or [None, "?"])[1]
    summary = ""
    m = re.search(r"(?:plain[- ]english|summary)[^\n]*\n+(.+)", answer, re.I)
    if m:
        summary = re.sub(r"[*`|#]", "", m.group(1)).strip()
    summary = (summary.split(". ")[0] if summary else "(see draft)")[:160]
    header = (f"# 0x{tag} — Qwen draft (UNVERIFIED)\n\n"
              f"- Status: **UNVERIFIED — Qwen draft.** Claude/ChatGPT/Dylan must check it before anything goes into "
              f"RESEARCH.md; nothing here is Confirmed until verified.\n"
              f"- Model: {model}{' + self-check pass' if job.get('selfcheck') else ''}; "
              f"{datetime.datetime.now():%Y-%m-%d %H:%M}; {minutes:.1f} min; {tps:.1f} tok/s\n"
              f"- Input: {source}; {len(hits)} note lines; job {job_path.name}"
              f"{'; question: ' + job['question'] if job.get('question') else ''}\n"
              f"- Thinking: {think.name}\n\n---\n\n")
    (OUT / f"{stem}.md").write_text(header + answer + "\n\n---\n\n<details><summary>Prompt sent</summary>\n\n"
                                    + prompt + "\n\n</details>\n", encoding="utf-8")
    index = OUT / "INDEX.md"
    if not index.exists():
        index.write_text("# Qwen drafts (all UNVERIFIED)\n\n| Address | Guessed name | Summary | Status | Date | Minutes | File |\n"
                         "|---|---|---|---|---|---|---|\n", encoding="utf-8")
    with open(index, "a", encoding="utf-8") as f:
        f.write(f"| 0x{tag} | {name} | {summary.replace('|', '/')} | UNVERIFIED | "
                f"{datetime.datetime.now():%Y-%m-%d %H:%M} | {minutes:.1f} | [{stem}.md]({stem}.md) |\n")
    with open(LIVE, "a", encoding="utf-8") as live:
        live.write(f"\n\n---\nFinished in {minutes:.1f} min ({tps:.1f} tok/s). Saved: notes/qwen_out/{stem}.md\n")
    TRANSCRIPTS.mkdir(parents=True, exist_ok=True)
    shutil.copy2(LIVE, TRANSCRIPTS / f"{tag}_{datetime.datetime.now():%Y%m%d-%H%M%S}.md")
    log(f"done 0x{tag} -> {stem}.md ({minutes:.1f} min, {tps:.1f} tok/s, {model})")


MINE_LIMIT = 0x80040000   # Guess: PsyQ library code starts around 0x80040000 (CdSearchFile 0x80040FCC etc.)
MINE_MAX_INSNS = 250      # keep prompts well inside the 32K context


def seed_targets(exe):
    """Write notes/qwen_queue/targets.txt: game functions in the EXE (below MINE_LIMIT, at most MINE_MAX_INSNS
    instructions), most-called first; functions already named in docs/RESEARCH.md go last."""
    callers = {}
    for pc in range(exe.base, exe.end, 4):
        w = exe.word(pc)
        if w >> 26 == 3:  # jal
            t = (pc & 0xF0000000) | ((w & 0x3FFFFFF) << 2)
            if exe.base <= t < min(exe.end, MINE_LIMIT):
                callers[t] = callers.get(t, 0) + 1
    research = (ROOT / "docs" / "RESEARCH.md").read_text(encoding="utf-8", errors="replace").upper()
    rows = []
    for t, n in callers.items():
        end = exe.function_end(t)
        if end and (end - t) // 4 <= MINE_MAX_INSNS:
            rows.append((f"{t:08X}" in research, -n, t))
    rows.sort()
    lines = ["# Mining order (edit freely): address, call sites; '#' lines are ignored. Generated by qwen_worker.py"]
    lines += [f"0x{t:08X} {-n}{'  # in RESEARCH.md' if known else ''}" for known, n, t in rows]
    (Q / "targets.txt").write_text("\n".join(lines) + "\n", encoding="utf-8")


def mine_next(exe):
    """Mining mode: the first address in targets.txt that has no draft, job or failure yet."""
    if not (Q / "targets.txt").exists():
        seed_targets(exe)
    drafted = {p.name[:8].upper() for p in OUT.glob("*.md")}
    queued = {json.loads(p.read_text(encoding="utf-8")).get("addr", "").upper().replace("0X", "")
              for d in (INBOX, WORKING, FAILED) for p in d.glob("*.json")}
    for line in (Q / "targets.txt").read_text(encoding="utf-8").splitlines():
        m = re.match(r"\s*(?:0x)?([0-9a-fA-F]{8})\b\s*(\d*)", line)
        if m and m.group(1).upper() not in drafted | queued:
            calls = f" ({m.group(2)} call sites in the EXE)" if m.group(2) else ""
            return {"addr": "0x" + m.group(1).upper(), "mined": True, "note": "mining" + calls}
    return None


def main():
    for d in (INBOX, WORKING, DONE, FAILED, OUT):
        d.mkdir(parents=True, exist_ok=True)
    if not single_instance():
        return
    below_normal_priority()
    import qwen_dashboard
    log("worker started; dashboard " + ("http://127.0.0.1:8090" if qwen_dashboard.start() else "port 8090 busy"))
    exe = Exe(EXE)
    for stale in WORKING.glob("*.json"):  # a job interrupted by a crash or logoff goes back to the inbox
        stale.replace(INBOX / stale.name)
    once = "--once" in sys.argv
    while True:
        if (Q / "PAUSE").exists():
            time.sleep(POLL_SECONDS)
            continue
        explode_txt_jobs()
        jobs = sorted(INBOX.glob("*.json"), key=lambda p: p.stat().st_mtime)
        if not jobs and (Q / "MINE").exists() and not once:
            job = mine_next(exe)
            if job:
                (INBOX / f"mine_{job['addr'][2:]}.json").write_text(json.dumps(job), encoding="utf-8")
                log(f"mining queued {job['addr']}")
                continue
        if not jobs:
            if once:
                return
            time.sleep(POLL_SECONDS)
            continue
        job = jobs[0].replace(WORKING / jobs[0].name)
        try:
            log(f"start {job.name}")
            run_job(job, exe)
            job.replace(DONE / job.name)
        except Exception as e:  # keep the worker alive; retry once, then record why the job failed
            data = json.loads(job.read_text(encoding="utf-8"))
            if not data.get("retried"):
                log(f"retrying {job.name} after error: {e}")
                data["retried"] = True
                job.write_text(json.dumps(data), encoding="utf-8")
                job.replace(INBOX / job.name)
                time.sleep(60)
                continue
            log(f"FAILED {job.name}: {e}")
            (FAILED / f"{job.stem}.error.txt").write_text(traceback.format_exc(), encoding="utf-8")
            job.replace(FAILED / job.name)


if __name__ == "__main__":
    main()
