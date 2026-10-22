# Qwen decompile queue

> **Retired 2026-10-22.** The worker is stopped. Use `python tools/context_pack.py` and `notes/context_packs/` instead; see `docs/LOCAL_LLM.md`.

A background worker (`tools/ollama/qwen_worker.py`) runs the local model `qwen3.8-decomp` on any
function you queue here and writes a draft for Claude, ChatGPT/Codex or Dylan to read. Nobody has to
paste anything.

## Queue a job

Drop a file into `notes/qwen_queue/inbox/`:

- JSON, one function: `{"addr": "0x8003564C", "question": "optional extra ask", "context": ["notes/FOO.md"]}`.
  Optional fields: `"selfcheck": true` (second checking pass, about twice the time), `"model": "..."`,
  `"listing": "..."` (paste your own disassembly, for code that is in neither the EXE nor Ghidra).
- Text, a batch: one address per line, optionally followed by a question, e.g. `0x8001FE24 what is 0x8005FB50?`.

Name files so they sort in the order you want them run (oldest file runs first).

The worker finds the code itself. If the program open in Ghidra contains the address (needed for overlay
code), it uses Ghidra's listing and decompiler output. Otherwise it uses the US executable `SLUS_011.59`.
It resolves every lui+offset address and adds lines from `docs/` and `notes/` that mention the function or
its globals.

## Read the results

- `notes/qwen_out/<ADDR>.md`: the draft, with C, globals, calls, purpose and open questions. The prompt
  sent is at the end.
- `notes/qwen_out/<ADDR>.think.txt`: the model's reasoning.
- `notes/qwen_out/INDEX.md`: one line per job (address, guessed name, summary, status, time).
- `notes/qwen_queue/done/` and `failed/` (with `*.error.txt`) hold processed jobs. `worker.log` is the log.

**Every draft is UNVERIFIED.** From the tuning tests (`notes/qwen_test/RESULTS.md`), Qwen is reliable on
stores, loops, delay slots and return values. It is weak on unsigned-compare tricks and on what a
function is for. Check a draft against the code before anything goes into `docs/RESEARCH.md`. Never copy
its names or purposes in as Confirmed.

## Switches

- Create `notes/qwen_queue/PAUSE` (any content) to stop new jobs, for example while gaming. Delete it to resume.
- Model choice is automatic. If other programs hold less than 1.5 GB of the RTX's VRAM, the worker uses
  `qwen3.8-decomp-fast` (58 GPU layers, about 31 tok/s); otherwise it uses `qwen3.8-decomp` (52 layers,
  about 20 tok/s). On this PC, DuckStation and Chrome render on the CPU's integrated AMD GPU, so the fast
  model runs fine alongside Ghidra and DuckStation. Create `FAST` or `SAFE` in this folder to force one or the other.

## Commands (Dylan starts and stops it)

`tools\ollama\qwen.cmd` (or the matching `qwen-*.bat` files and desktop shortcuts):

| Command | Desktop shortcut | What it does |
|---|---|---|
| `qwen start mine` | Qwen Start Mining | Starts Ollama and the worker. When the queue is empty, the worker researches the next function by itself. Opens the live window. |
| `qwen start` | Qwen Start (queue only) | Starts the worker for queued jobs only. Add `fast` to force the fast model, or `--quiet` to skip the live window. |
| `qwen stop` / `qwen stop now` | Qwen Stop | Lets the current job finish (or `now` aborts and requeues it), stops the worker, and unloads the model so the GPU is free again. |
| `qwen status` | Qwen Status | Running or not, current job, queue, last results, VRAM. |
| `qwen reload` | | Waits for the current job, then reloads worker code without unloading the model or changing mining/model-selection flags. Preserves the existing pause state. |
| `qwen queue 0x80035760 ...` | | Adds functions (or a .txt list file) to the queue. |
| `qwen watch` | Qwen Live | Window that shows what Qwen is writing right now (prompt, thinking, answer). |
| `qwen dashboard` | Qwen Dashboard | Status page at http://127.0.0.1:8090: live output, queue, recent drafts, change log. Works in any browser. |

Nothing starts at logon. To make it start automatically, run `tools\ollama\install_qwen_worker_task.ps1`
(registers a hidden logon task); remove it with `Unregister-ScheduledTask -TaskName "BAG2 Qwen worker"`.

## Seeing what Qwen does

Every request the worker sends is visible:
- `notes/qwen_out/live/current.log`: the running job, streamed (shown by `qwen watch` and the dashboard).
- `notes/qwen_out/transcripts/<ADDR>_<time>.md`: a full transcript of each finished job (prompt, thinking, answer).
- `notes/qwen_out/CHANGES.md`: every file Qwen created, edited, moved or deleted, from the worker or Open WebUI chats.

Optional: with an Open WebUI API key (Settings > Account, after an admin enables API keys), finished jobs
could also be imported as Open WebUI chats. This is not set up.

## Mining

Mining picks targets from `notes/qwen_queue/targets.txt`, which is generated on first use: game functions in
`SLUS_011.59` below `0x80040000` (a Guess at where the PsyQ library starts) with at most 250 instructions,
most-called first, and functions already named in `docs/RESEARCH.md` last. Edit or reorder the file freely.
A function is skipped once it has a draft, a queued job or a failed job. Failed jobs are retried once.
