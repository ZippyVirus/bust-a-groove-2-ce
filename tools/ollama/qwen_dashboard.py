"""Read-only status page for the Qwen worker: http://127.0.0.1:8090 (plain HTML, refreshes every 5 s).
Shows running/paused, the current job with the live model output, the queue, recent drafts and the change log.
Only files under notes/qwen_out and notes/qwen_queue can be opened. Stdlib only; started by qwen_worker.py."""
import html, http.server, json, os, threading, urllib.parse
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / "notes" / "qwen_out"
Q = ROOT / "notes" / "qwen_queue"
ALLOWED = (OUT, Q)
PORT = 8090


def _tail(path, chars):
    try:
        with open(path, "rb") as f:
            f.seek(0, os.SEEK_END)
            f.seek(max(0, f.tell() - chars * 4))
            return f.read().decode("utf-8", "replace")[-chars:]
    except OSError:
        return ""


def _link(rel):
    return f'<a href="/file?path={urllib.parse.quote(rel)}">{html.escape(rel)}</a>'


def page():
    flags = [f for f in ("PAUSE", "MINE", "FAST", "SAFE") if (Q / f).exists()]
    lock = Q / "worker.lock"
    working = sorted((Q / "working").glob("*.json"))
    inbox = sorted((Q / "inbox").glob("*.json"), key=lambda p: p.stat().st_mtime)
    parts = [f"<p><b>Worker:</b> {'running' if lock.exists() else 'stopped'} &nbsp; <b>Flags:</b> "
             f"{', '.join(flags) or 'none'} &nbsp; <b>Queue:</b> {len(inbox)} waiting</p>"]
    if working:
        job = json.loads(working[0].read_text(encoding="utf-8"))
        parts.append(f"<h2>Working on {html.escape(job.get('addr', '?'))} "
                     f"{html.escape(job.get('program', ''))}</h2>")
    parts.append("<h2>Live output</h2><pre id=live>" + html.escape(_tail(OUT / "live" / "current.log", 6000)) + "</pre>"
                 + _link("notes/qwen_out/live/current.log"))
    if inbox:
        parts.append("<h2>Queue</h2><ul>" + "".join(f"<li>{html.escape(p.name)}</li>" for p in inbox[:30]) + "</ul>")
    index = OUT / "INDEX.md"
    if index.exists():
        rows = [l for l in index.read_text(encoding="utf-8").splitlines() if l.startswith("| 0x")][-15:]
        body = []
        for r in reversed(rows):
            cells = [c.strip() for c in r.strip("|").split("|")]
            f = cells[-1]
            if "(" in f:
                f = f.split("(")[1].rstrip(")")
                cells[-1] = _link(f"notes/qwen_out/{f}")
            body.append("<tr>" + "".join(f"<td>{c if c.startswith('<a') else html.escape(c)}</td>" for c in cells) + "</tr>")
        parts.append("<h2>Recent drafts (UNVERIFIED)</h2><table>" + "".join(body) + "</table>"
                     + _link("notes/qwen_out/INDEX.md"))
    changes = OUT / "CHANGES.md"
    if changes.exists():
        tail = changes.read_text(encoding="utf-8").splitlines()[-10:]
        parts.append("<h2>Latest changes by Qwen</h2><pre>" + html.escape("\n".join(tail)) + "</pre>"
                     + _link("notes/qwen_out/CHANGES.md"))
    parts.append("<h2>Worker log</h2><pre>" + html.escape(_tail(Q / "worker.log", 1500)) + "</pre>")
    return ("<!doctype html><meta charset=utf-8><meta http-equiv=refresh content=5><title>Qwen dashboard</title>"
            "<style>body{font:14px system-ui;margin:16px;background:#111;color:#ddd}a{color:#8cf}"
            "pre{white-space:pre-wrap;background:#1b1b1b;padding:8px;max-height:45vh;overflow:auto}"
            "td{border-bottom:1px solid #333;padding:2px 6px;vertical-align:top}</style>"
            "<h1>Qwen dashboard</h1>" + "".join(parts)
            + "<script>var l=document.getElementById('live');if(l)l.scrollTop=l.scrollHeight</script>")


class Handler(http.server.BaseHTTPRequestHandler):
    def log_message(self, *a):
        pass

    def _send(self, code, body, ctype):
        data = body.encode("utf-8")
        self.send_response(code)
        self.send_header("Content-Type", ctype)
        self.send_header("Content-Length", str(len(data)))
        self.end_headers()
        self.wfile.write(data)

    def do_GET(self):
        url = urllib.parse.urlparse(self.path)
        if url.path == "/":
            return self._send(200, page(), "text/html; charset=utf-8")
        if url.path == "/file":
            rel = urllib.parse.parse_qs(url.query).get("path", [""])[0]
            p = (ROOT / rel).resolve()
            if any(a == p or a in p.parents for a in ALLOWED) and p.is_file():
                return self._send(200, p.read_text(encoding="utf-8", errors="replace"), "text/plain; charset=utf-8")
        self._send(404, "not found", "text/plain")


def start():
    """Serve in a daemon thread; returns False if the port is taken (another worker or program)."""
    try:
        srv = http.server.ThreadingHTTPServer(("127.0.0.1", PORT), Handler)
    except OSError:
        return False
    threading.Thread(target=srv.serve_forever, daemon=True).start()
    return True
