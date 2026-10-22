# Local model (Qwen) for Bust a Groove 2 CE

> **Retired 2026-10-22.** Checking a draft cost more than decompiling the function directly: the listing must
> be read in full either way, and 2 of 4 checked drafts had material errors while 2 missed the purpose
> (`notes/qwen_out/REVIEWED.txt`). The model-free parts live on in `tools/context_pack.py`
> (`notes/context_packs/`). The worker, benchmark harness and answer keys are kept so a stronger local model
> can be retested later. The rest of this page is history.

How the local model on Dylan's PC is set up, what it is good and bad at, and how other agents (Claude,
ChatGPT/Codex) should use and check its work. Tuned on 2026-10-20 and 2026-10-21. The full measurements are in
`notes/qwen_test/RESULTS.md`.

## Setup

| Item | Value |
|---|---|
| Hardware | RTX 5070 Ti 16 GB, Ryzen 7 7800X3D, 32 GB RAM |
| Runtime | Ollama 0.40.x, API `http://127.0.0.1:11434` |
| Main model | `qwen3.8-decomp` (from `qwen3.8:27b`, Q4_K_M, 27B, thinking on), Modelfile `tools/ollama/qwen3.8-decomp.Modelfile` |
| Fast model | `qwen3.8-decomp-fast` (58 GPU layers), `tools/ollama/qwen3.8-decomp-fast.Modelfile`; only with other GPU-heavy apps closed |
| Context | 32768 tokens, unlimited output |
| Sampling | temperature 0.6, top_p 0.95, top_k 20, min_p 0, penalties off (Qwen's thinking-mode settings for precise coding) |
| GPU split | 52 of 66 layers on the GPU and 16 CPU threads: about 20-26 tok/s (Ollama's default was 44 layers and 15 tok/s). Fast model: 58 layers, 31-33 tok/s |
| Ollama env (user) | `OLLAMA_FLASH_ATTENTION=1`, `OLLAMA_KV_CACHE_TYPE=q8_0`, `OLLAMA_GPU_OVERHEAD=536870912`, `OLLAMA_MAX_LOADED_MODELS=1` |
| Other local models | none (gpt-oss:20b and test variants were deleted 2026-10-21); Open WebUI's knowledge-base embedder `all-MiniLM-L6-v2` stays |

The system prompt (in the Modelfile) gives the model PS1 hardware facts (memory map, I/O registers, CD-ROM
Cdl commands, Setmode bits, CdlLOC/CdlFILTER, CdControl), rules for delay slots, signed offsets and
Confirmed/Guess labels, and a checklist it runs in its thinking before answering: stores in order, loop
counters, branch conditions, the v0 trace, bit masks, and call arguments.

## How well it does (graded against answer keys, out of 10)

| Setup | Score | Time per function |
|---|---|---|
| Untuned model in Open WebUI | 4 | 24 min |
| Current `qwen3.8-decomp` (addresses pre-resolved) | about 7.8 average (XA play 9, campaign start 8.3, XA lookup 6.3) | about 15 min |

- **Reliable:** stores and their widths and values, delay slots, loops with simple counters, return values,
  divide/modulo-by-power-of-two idioms, decoding constants it has facts for.
- **Unreliable:** lui+offset sums it computes itself (always pre-resolve them), byte order when it packs bytes
  into a word, the order of stores that sit in a delay slot, unsigned-compare tricks
  (`addiu 1` + `sltiu 2` = "0 or -1"), and above all *purpose and naming*. No run guessed the campaign route
  picker, and without the PS1 facts it called CD code "display"/"SPU" code.
- Repeat runs of the same setup vary by about ±1 point.

## Rules for other agents

1. Treat every Qwen output as an **UNVERIFIED draft**: at best Likely, never Confirmed. Check it against the
   disassembly (Ghidra, `tools/ollama/mips_tools.py`) or at runtime (DuckStation) before anything goes into
   `docs/RESEARCH.md`.
2. Always give it pre-resolved addresses: Ghidra output, the `disassemble` / `resolve_mips` tools, or the
   queue worker, which does this automatically.
3. Use it for first drafts and bulk passes to save Claude/ChatGPT usage, not for final answers.

## Further optimization and regression tests

Run `python tools/ollama/benchmark_decomp.py` for a paired diagnostic of the
existing prompt versus extra mechanical guidance. It pauses new mining jobs,
waits for the active job to finish, runs both variants at two fixed seeds, saves
all requests and responses under `notes/qwen_test/paired_<timestamp>/`, and
restores the previous pause state. It does not change the model or its weights.
Six synthetic cases have exact expected outputs; incomplete responses do not
pass. These scores are separate from the subjective full-function grades above.
Use fresh real functions to validate any candidate selected on these cases.

Run `python -m unittest discover -s tools/ollama -p "test_*.py"` for the input and
grading regressions, and `python tools/ollama/audit_decomp_inputs.py` to compare
first-return versus reachable-code bounds for existing draft addresses.

The worker's EXE fallback now follows reachable branches beyond early returns,
and rejects unknown bounds instead of silently cutting the listing there.
This is still a heuristic code extent: nearby tail calls can include another
routine. Automatic note retrieval excludes answer-key filenames as well as the
model's own drafts. Details and limitations: `notes/qwen_test/OPTIMIZATION_20261021.md`.

## Ways to use it

The worker runs entirely on this PC (Python + Ollama). It makes no Claude or ChatGPT calls and uses no cloud
usage. Claude/ChatGPT only spend usage when someone asks them to read or review its output.

- **Start / stop / watch:** `tools\ollama\qwen.cmd start mine` (research on its own), `qwen stop` (frees the GPU),
  `qwen status`, `qwen watch` (live window), `qwen dashboard` (http://127.0.0.1:8090). There are desktop
  shortcuts with the same names ("Qwen Start Mining", "Qwen Stop", "Qwen Status", "Qwen Live", "Qwen Dashboard").
  Every job's prompt, thinking and answer are kept in `notes/qwen_out/transcripts/`.
- **Queue (no human steps):** drop `{"addr": "0x8003564C"}` into `notes/qwen_queue/inbox/` or run `qwen queue 0x8003564C`. The worker writes
  `notes/qwen_out/<ADDR>.md` and a line in `notes/qwen_out/INDEX.md`. See `notes/qwen_queue/README.md`.
  Create `notes/qwen_queue/PAUSE` to stop it, and `notes/qwen_queue/FAST` to use the fast model.
- **Open WebUI** (`http://localhost:3000`, started by the "Open WebUI" desktop shortcut): pick
  `qwen3.8-decomp`, and set Function Calling to Native.
  - Tool server "BAG2 Project Files" (`tools/ollama/project_files_mcp.py`, port 8082), 11 tools: list_dir,
    read_file, search_text, write_file, edit_file, make_dir, move_path, delete_path, resolve_mips, disassemble,
    find_refs. Writes are refused under `roms/`, `extracted/`, `BAG2_build/proto_extract/`, `.git/`,
    `BAG2_ghidra/`, the Ghidra install, and for disc images, memory cards and executables. Changed or deleted
    files are backed up to `%USERPROFILE%\.open-webui\file_backups`.
  - Tool server "Ghidra" (GhidraMCP bridge, port 8081). It only works while Ghidra is open.
  - Knowledge base "BAG2 CE Notes", synced from `docs/` (so it includes this file after a re-sync).
- **API:** POST `/api/chat` with `"model": "qwen3.8-decomp", "think": true`. See `tools/ollama/qwen_worker.py`.

## Pitfalls found

- **A client system message replaces the Modelfile's SYSTEM prompt.** Open WebUI sends one (built-in tools,
  memory), so the same prompt text is also set in Open WebUI under Admin > Settings > Models > qwen3.8-decomp >
  System Prompt. When the Modelfile's SYSTEM text changes, update that field too. Without it, the model scored 3/10.
- The first request after loading a model sometimes returns HTTP 500. Retry.
- 60 or more GPU layers spill out of VRAM and run slower. `qwen3.8-decomp-fast` (58 layers) needs about 16.0 of 16.3 GB.
- Thinking level "low" was slower and worse. The cross-reference block in the prompt did not help on average.
- DuckStation and Chrome render on the CPU's integrated AMD GPU on this PC, so they don't compete for the
  RTX's VRAM. Measured 2026-10-21 with Ghidra open and DuckStation running the game:

  | Setup | Qwen tok/s | RTX VRAM peak | DuckStation |
  |---|---|---|---|
  | `qwen3.8-decomp` (52 layers), DuckStation 1x | 20.0 | 14.7 GB | 60 fps (min 58.5) |
  | `qwen3.8-decomp-fast` (58 layers), DuckStation 1x | 30.6-37.7 | 15.9 GB | 60 fps |
  | `qwen3.8-decomp-fast`, DuckStation 4x resolution | 30.6 (vs 37.7 at 1x in the same test) | 15.8 GB | 60 fps |

  So keep DuckStation at 1x while Qwen works: higher resolutions load the integrated GPU, which shares system
  RAM bandwidth with Qwen's CPU layers. The software renderer was not tested, because the MCP can't switch
  renderers. The queue worker picks the fast model automatically when the RTX has room.
