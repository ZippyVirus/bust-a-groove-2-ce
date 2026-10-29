"""Paired, mechanically graded MIPS microbenchmark. No production model changes.

Run: python tools/ollama/benchmark_decomp.py
Pauses new mining jobs, drains the active job, restores the original pause state.
Raw requests, answers, thinking, timing and grades stay in notes/qwen_test/paired_*.
Synthetic instruction semantics only; this does not measure full decomp quality.
"""
import argparse
import datetime
import json
import re
import time
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
QUEUE = ROOT / "notes/qwen_queue"
SUPPLEMENT = """Additional mechanical checks:
Use uint32_t arithmetic for wrapping addiu/addu results before unsigned comparisons.
For addiu t,x,1; sltiu y,t,2, derive the accepted x values algebraically modulo 2^32.
Capture a branch's condition BEFORE executing its delay slot; execute that slot on both paths.
R3000 load delay: the instruction immediately after lw/lb/lh reads the previous register value.
A jr ra delay slot can overwrite v0 and therefore changes the returned value.
For bgez loops, enumerate the tested counter values including zero and the final negative value.
Reconstruct little-endian words as b0 | b1<<8 | b2<<16 | b3<<24, respecting store widths.
Use neutral names unless their meaning is supported. Report uncertainty instead of inventing purpose.
"""

# Independent expected values, fixed before any model request. No answers enter prompts.
CASES = {
    "unsigned_retry": {
        "input": "a0 = [0, -1, 1, -2, 2147483647] in that order",
        "code": "addiu t0,a0,1\nsltiu v0,t0,2\njr ra\nnop",
        "expected": [1, 1, 0, 0, 0],
    },
    "branch_snapshot": {
        "input": "a0 = [0, 1, -1] in that order",
        "code": "beqz a0,L\naddiu a0,a0,1\naddiu v0,a0,10\njr ra\nnop\nL: move v0,a0\njr ra\nnop",
        "expected": [1, 12, 10],
    },
    "loop_delay": {
        "input": "one run, no arguments",
        "code": "addiu t0,zero,2\nmove v0,zero\nL: addiu v0,v0,1\nbgez t0,L\naddiu t0,t0,-1\njr ra\nnop",
        "expected": [4],
    },
    "load_delay": {
        "input": "one run; a0 points to an aligned word containing 100",
        "code": "addiu v0,zero,7\nlw v0,0(a0)\naddiu v1,v0,1\njr ra\nmove v0,v1",
        "expected": [8],
    },
    "return_slot": {
        "input": "a0 = [0, 2, -1, 1073741823] in that order",
        "code": "addiu v0,a0,1\njr ra\nsll v0,v0,2",
        "expected": [4, 12, 0, 0],
    },
    "byte_packing": {
        "input": "one run; a0 points to an aligned writable four-byte buffer",
        "code": "addiu t0,zero,0x12\nsb t0,0(a0)\naddiu t0,zero,0x80\nsb t0,1(a0)\naddiu t0,zero,0x3456\nsh t0,2(a0)\nlw v0,0(a0)\nnop\njr ra\nnop",
        "expected": [0x34568012],
    },
}


def prompt():
    text = ("Evaluate these independent synthetic MIPS R3000A functions on a little-endian PS1. "
            "Apply architectural branch and load delays and 32-bit wrapping. "
            "Return ONLY a JSON object mapping each case name to an array of unsigned decimal v0 "
            "results in input order. No explanation or naming is needed.\n")
    for name, case in CASES.items():
        text += f"\n{name}: {case['input']}\n```\n{case['code']}\n```\n"
    return text


def grade(answer, complete):
    try:
        result = json.loads(answer)
    except ValueError:
        match = re.search(r"\{.*\}", answer, re.S)
        try:
            result = json.loads(match[0]) if match else {}
        except ValueError:
            result = {}
    if not isinstance(result, dict):
        result = {}
    checks = {}
    for name, case in CASES.items():
        values = result.get(name)
        checks[name] = bool(complete and isinstance(values, list)
                            and all(type(v) is int for v in values)
                            and values == case["expected"])
    return {"passed": sum(checks.values()), "total": len(checks), "checks": checks,
            "parsed": result, "complete": complete}


def run_request(body, prefix):
    prefix.with_suffix(".request.json").write_text(json.dumps(body, indent=2), encoding="utf-8")
    req = urllib.request.Request("http://127.0.0.1:11434/api/chat",
                                 json.dumps(body).encode(), {"Content-Type": "application/json"})
    answer, final = [], {}
    started = time.monotonic()
    with urllib.request.urlopen(req, timeout=900) as response, \
            prefix.with_suffix(".events.jsonl").open("w", encoding="utf-8") as events, \
            prefix.with_suffix(".thinking.txt").open("w", encoding="utf-8") as thinking:
        for line in response:
            event = json.loads(line)
            events.write(json.dumps(event) + "\n")
            events.flush()
            if event.get("error"):
                raise RuntimeError(event["error"])
            message = event.get("message", {})
            thinking.write(message.get("thinking", ""))
            thinking.flush()
            answer.append(message.get("content", ""))
            if event.get("done"):
                final = event
    content = "".join(answer)
    prefix.with_suffix(".answer.md").write_text(content, encoding="utf-8")
    result = grade(content, final.get("done_reason") == "stop")
    result.update(seconds=round(time.monotonic() - started, 2),
                  eval_count=final.get("eval_count"), done_reason=final.get("done_reason"))
    prefix.with_suffix(".grade.json").write_text(json.dumps(result, indent=2), encoding="utf-8")
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--model", default="qwen3.8-decomp-fast")
    parser.add_argument("--seeds", nargs="+", type=int, default=[17, 29])
    parser.add_argument("--dry-run", action="store_true")
    args = parser.parse_args()
    if args.dry_run:
        print(prompt())
        print(json.dumps({k: v["expected"] for k, v in CASES.items()}, indent=2))
        return
    out = ROOT / "notes/qwen_test" / ("paired_" + datetime.datetime.now().strftime("%Y%m%d_%H%M%S"))
    out.mkdir(parents=True)
    (out / "cases.json").write_text(json.dumps(CASES, indent=2), encoding="utf-8")
    pause = QUEUE / "PAUSE"
    owned_pause = not pause.exists()
    results = []
    if owned_pause:
        pause.write_text("Paired decomp benchmark; restored on exit.\n", encoding="utf-8")
    try:
        print(f"Results: {out}", flush=True)
        deadline = time.monotonic() + 3600
        while list((QUEUE / "working").glob("*.json")):
            if time.monotonic() >= deadline:
                raise TimeoutError("Worker did not drain within one hour; no model requests made")
            print("Waiting for current mining job to finish...", flush=True)
            time.sleep(10)
        # Counterbalance request order to reduce time/order effects. Seed is a control,
        # not a guarantee of identical generation across runtime versions/hardware.
        for i, seed in enumerate(args.seeds):
            for variant in (["baseline", "candidate"] if i % 2 == 0 else ["candidate", "baseline"]):
                messages = [{"role": "user", "content": prompt() +
                             ("\n" + SUPPLEMENT if variant == "candidate" else "")}]
                body = {"model": args.model, "messages": messages, "think": True,
                        "stream": True, "keep_alive": "10m",
                        "options": {"seed": seed, "num_predict": 6144}}
                print(f"Starting {variant}, seed {seed}", flush=True)
                result = run_request(body, out / f"{variant}_{seed}")
                result.update(variant=variant, seed=seed, model=args.model)
                results.append(result)
                (out / "summary.json").write_text(json.dumps(results, indent=2), encoding="utf-8")
                print(json.dumps(result), flush=True)
    finally:
        if owned_pause:
            pause.unlink(missing_ok=True)
            print("Original mining pause state restored.", flush=True)


if __name__ == "__main__":
    main()
