"""Provenance for everything the local model (Qwen) writes into the project.

- log_change(): append one record to notes/qwen_out/CHANGES.jsonl (append-only) and regenerate CHANGES.md.
  Overwrites and edits also store a unified diff under notes/qwen_out/diffs/.
- git_sync(): commit Qwen's outputs and logged file changes to the branch `qwen/drafts` as
  "Qwen (local) <qwen@localhost>" with a "[qwen]" message, using a separate worktree so the main checkout is
  never touched. Never pushes.
Reviewers mark entries reviewed by adding "<id> <reviewer> <note>" lines to notes/qwen_out/REVIEWED.txt.
Stdlib only.
"""
import datetime, difflib, json, os, shutil, subprocess, uuid
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / "notes" / "qwen_out"
LOG = OUT / "CHANGES.jsonl"
DIFFS = OUT / "diffs"
STATE = ROOT / "notes" / "qwen_queue" / "git_state.json"
WORKTREE = Path(os.environ.get("USERPROFILE", str(Path.home()))) / ".bag2ce_qwen_drafts"
BRANCH = "qwen/drafts"
AUTHOR = {"GIT_AUTHOR_NAME": "Qwen (local)", "GIT_AUTHOR_EMAIL": "qwen@localhost",
          "GIT_COMMITTER_NAME": "Qwen (local)", "GIT_COMMITTER_EMAIL": "qwen@localhost"}
QWEN_HEADER = ("<!-- Written by Qwen (local model, {source}) on {when}. UNVERIFIED: not reviewed. "
               "Provenance: notes/qwen_out/CHANGES.md -->\n")


def rel(path):
    try:
        return Path(path).resolve().relative_to(ROOT).as_posix()
    except ValueError:
        return str(path)


def header_for(path, source):
    """Header for Qwen-created text files whose format allows a comment (.md/.txt); '' otherwise."""
    if Path(path).suffix.lower() in (".md", ".txt"):
        return QWEN_HEADER.format(source=source, when=datetime.datetime.now().strftime("%Y-%m-%d %H:%M"))
    return ""


def save_diff(path, old, new):
    DIFFS.mkdir(parents=True, exist_ok=True)
    name = f"{datetime.datetime.now():%Y%m%d-%H%M%S}_{Path(path).name}.diff"
    diff = difflib.unified_diff(old.splitlines(True), new.splitlines(True), f"a/{rel(path)}", f"b/{rel(path)}")
    (DIFFS / name).write_text("".join(diff), encoding="utf-8")
    return rel(DIFFS / name)


def log_change(action, path, source, model="", summary="", backup="", diff="", dest=""):
    OUT.mkdir(parents=True, exist_ok=True)
    rec = {"id": uuid.uuid4().hex[:8], "time": datetime.datetime.now().isoformat(timespec="seconds"),
           "source": source, "model": model, "action": action, "path": rel(path),
           "dest": rel(dest) if dest else "", "summary": summary[:200], "backup": backup, "diff": diff}
    with open(LOG, "a", encoding="utf-8") as f:
        f.write(json.dumps(rec) + "\n")
    render_md()
    return rec["id"]


def render_md():
    reviewed = {}
    rv = OUT / "REVIEWED.txt"
    if rv.exists():
        for line in rv.read_text(encoding="utf-8").splitlines():
            parts = line.split(None, 1)
            if parts and not line.startswith("#"):
                reviewed[parts[0]] = parts[1] if len(parts) > 1 else "reviewed"
    rows = [json.loads(l) for l in LOG.read_text(encoding="utf-8").splitlines() if l.strip()] if LOG.exists() else []
    lines = ["# Changes made by Qwen (local model)", "",
             "Generated from `CHANGES.jsonl` (append-only). Everything here is UNVERIFIED until it is reviewed: verify it "
             "in Ghidra/DuckStation, move the verified part into `docs/RESEARCH.md` or the right doc, then add "
             "`<id> <reviewer> <note>` to `REVIEWED.txt`. Git: `git log --author=Qwen qwen/drafts`.", "",
             "| ID | Time | Source | Model | Action | Path | Summary | Backup / diff | Review |",
             "|---|---|---|---|---|---|---|---|---|"]
    for r in rows:
        path = r["path"] + (f" -> {r['dest']}" if r.get("dest") else "")
        extra = " ".join(x for x in (r.get("backup", ""), r.get("diff", "")) if x)
        lines.append(f"| {r['id']} | {r['time']} | {r['source']} | {r.get('model', '')} | {r['action']} | {path} | "
                     f"{r.get('summary', '').replace('|', '/')} | {extra} | {reviewed.get(r['id'], 'UNVERIFIED')} |")
    (OUT / "CHANGES.md").write_text("\n".join(lines) + "\n", encoding="utf-8")


def _git(*args, cwd=None, env=None):
    return subprocess.run(["git", *args], cwd=cwd or ROOT, capture_output=True, text=True,
                          env={**os.environ, **(env or {})}, creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))


def git_sync(message):
    """Copy Qwen's outputs and logged changes into the qwen/drafts worktree and commit them as Qwen."""
    if not (WORKTREE / ".git").exists():
        if _git("rev-parse", "--verify", BRANCH).returncode == 0:
            r = _git("worktree", "add", str(WORKTREE), BRANCH)
        else:
            r = _git("worktree", "add", "-b", BRANCH, str(WORKTREE), "HEAD")
        if r.returncode:
            return f"worktree failed: {r.stderr.strip()}"
    state = json.loads(STATE.read_text()) if STATE.exists() else {"lines": 0}
    rows = [json.loads(l) for l in LOG.read_text(encoding="utf-8").splitlines() if l.strip()] if LOG.exists() else []
    paths = {"notes/qwen_out"}
    for r in rows[state["lines"]:]:
        if not r["path"].startswith("notes/qwen_out"):
            paths.add(r["path"])
            if r.get("dest"):
                paths.add(r["dest"])
    for p in sorted(paths):
        src, dst = ROOT / p, WORKTREE / p
        if src.is_dir():
            shutil.copytree(src, dst, dirs_exist_ok=True)
        elif src.exists():
            dst.parent.mkdir(parents=True, exist_ok=True)
            shutil.copy2(src, dst)
        elif dst.exists():
            shutil.rmtree(dst) if dst.is_dir() else dst.unlink()
    _git("add", "-A", "--", *sorted(paths), cwd=WORKTREE)
    if _git("diff", "--cached", "--quiet", cwd=WORKTREE).returncode == 0:
        STATE.write_text(json.dumps({"lines": len(rows)}))
        return "nothing to commit"
    r = _git("commit", "-q", "-m", f"[qwen] {message}", cwd=WORKTREE, env=AUTHOR)
    if r.returncode == 0:
        STATE.write_text(json.dumps({"lines": len(rows)}))
        return "committed"
    return f"commit failed: {r.stderr.strip()}"
