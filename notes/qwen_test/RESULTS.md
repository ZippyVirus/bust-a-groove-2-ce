# Local model (qwen3.8:27b) tuning results, 2026-10-20 to 2026-10-21

Goal: make the local Ollama model as good as possible at decompiling PS1 MIPS code for this project.
All runs and grading notes are in this folder (`runN_prompt.txt`, `runN_thinking.txt`, `runN_answer.md`,
`runN_timing.txt`, and `runN_openwebui_import.json` to view a run in Open WebUI).
Scores are my grades out of 10 against the answer keys. They are judgment calls, and repeat runs of the
same setup vary by about ±1 point.

## Test functions (USA `SLUS_011.59`)

| ID | Function | Answer key |
|---|---|---|
| T1 | `0x80035760` XA music play | `docs/ANSWER_KEY_SESSION_2.md` (exercise 2) |
| T2 | `0x8001FE24` campaign start (route pick) | `notes/local_llm/qwen_test_answer_key.md` |
| T3 | `0x8003564C` XA file lookup at boot | `answer_key_8003564C.md` (written before any run) |

Prompts: `prompts/T1_base.txt`, `T2_base.txt`, `T3_base.txt` (lui+offset addresses pre-resolved);
`*_xref.txt` add a cross-reference block.

## What changed the score

| Setup | Runs | Average score | Average time |
|---|---|---|---|
| Original model in Open WebUI (T1 only, addresses not resolved) | 1 | 4 | 24 min |
| Addresses pre-resolved, no PS1 facts (T1 only) | 2 | 5 | 35.5 min |
| + PS1 facts in the system prompt, 52 GPU layers, 16 threads | 6-8, 19-21 | **7.4** (T1 8, T2 9, T3 5.3) | 11.2 min |
| + cross-reference block in the prompt | 9-11 | 6.7 | 9.8 min |
| + separate self-check pass (second request) | 12-14 | 8.0 | about 26 min (two passes) |
| + checklist inside the system prompt (single pass) | 15-17, 22-24 | **7.8** (T1 9, T2 8.3, T3 6.3) | 15.5 min |
| Thinking level "low" (T1 only) | 4 | worse than default and slower | 21 min |

Findings:
- **Pre-resolved addresses** fixed the biggest error source (qwen got about 5 of 7 lui+offset sums wrong).
- **PS1 facts** (Cdl commands, Setmode bits, no VDP/VIF) fixed the misidentification of CD code as "display" code.
- **The in-prompt checklist** mainly fixes loop counts with `bgez`, delay-slot store order and returns, at about
  +40% time. The gain (+0.4) is within noise, so it is kept because it never made an answer worse.
- **Cross-references** helped name the XA play function once, but did not help on average.
- **Still weak:** unsigned-compare tricks (T3 retry on -1), and guessing a function's purpose (no run found
  the campaign route). Treat qwen's purposes and names as Guesses and check every address it computes itself.

## Speed (benchmarks in `speedbench*.txt`)

| Setting | tok/s |
|---|---|
| Ollama default (44 of 66 layers on GPU, 8 threads) | 15 |
| 52 layers, 16 threads (`qwen3.8-decomp`, safe with normal apps open) | 20-26 |
| 58 layers, 16 threads (`qwen3.8-decomp-fast`, close GPU apps first) | 31-33 |
| 60 layers | 19 (spills out of VRAM) |

## Open WebUI pitfall

Ollama drops a Modelfile's `SYSTEM` prompt whenever the client sends its own system message, and Open
WebUI does (built-in tools, memory). Run 18 in Open WebUI scored 3/10 for that reason. The fix is to paste the
same text into Admin > Settings > Models > qwen3.8-decomp > System Prompt; run 25 (the same system prompt sent
as a system message) scored about 8 at 31 tok/s on the fast model. After changing the Modelfile's SYSTEM text,
update that Open WebUI field too.
