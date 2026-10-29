# Qwen optimization follow-up, 2026-10-21

## Verified input problems and repairs

- `Exe.function_end()` stops at the first `jr ra`. A read-only audit of 69 existing
  draft addresses found two listings with reachable code beyond that return:
  `0x80012140` (68 additional bytes) and `0x800238C0` (16 additional bytes).
  See `input_extent_audit.json`. The latter draft explicitly identifies missing
  branch targets and declines to give complete return values. One further extent,
  `0x80035CFC`, became 84 bytes shorter: it saves `ra` in `t3` and returns through
  `jr t3`, so the old `jr ra` scan included part of the next routine. No audited
  reachable extent was unknown. The changed listings are saved in
  `input_extent_audit.md`.
- The worker now uses `Exe.function_extent()`, which follows reachable branches
  and direct jumps, includes delay slots, and does not follow calls. Unknown or
  out-of-budget extents are rejected. It is not a symbol-boundary detector:
  a nearby tail-called routine can be included. Listings are described as inferred.
- Automatic context retrieval now excludes filenames containing `answer_key`,
  case-insensitively. Previously the folder exclusions did not exclude keys in
  `docs/`. This fixes a possible contamination route, not proof that every
  previous grade was contaminated.
- The worker asks for neutral names unless evidence supports a semantic name,
  removing its conflict with the existing system prompt's naming rule.

Nine offline regression tests pass: extent traversal, grading and independently
calculated expected values, and isolation of answer keys and Qwen drafts from
automatic note retrieval. These verify input handling, not decompilation quality.

## Prompt experiment

`tools/ollama/benchmark_decomp.py` runs the existing model with the original
system prompt intact. It compares a baseline task with that task plus a targeted
mechanical checklist. Both use thinking, the model's existing sampling settings,
and a 6,144-token output cap. Seeds 17 and 29 are paired, with variant order
counterbalanced. Seeds are controls, not a guarantee of identical generation.

Six synthetic cases cover unsigned wraparound, branch-condition timing, bgez
loop counts, load delays, return delay slots and little-endian byte packing.
Expected answers were fixed before any model request. Grading compares complete
numeric arrays exactly, rejects booleans, and does not count truncated output as
a pass. Raw prompts, token events, thinking, answers, timing and grades are retained
in `paired_20261021_193939/`.

This is a targeted diagnostic set, not a full decompilation benchmark or an
unbiased estimate of general accuracy. Once used to select a prompt, these cases
are regression tests, not fresh holdout evidence. A winning candidate still
needs independent real-function validation before being added to production.

## Results

| Variant | Seed | Exact cases passed | Seconds | Generated tokens |
|---|---|---|---|---|
| Baseline | 17 | 6/6 | 78.23 | 2,876 |
| Extra checklist | 17 | 6/6 | 78.98 | 2,928 |
| Extra checklist | 29 | 6/6 | 82.61 | 3,136 |
| Baseline | 29 | 6/6 | 92.84 | 3,491 |

All four responses ended normally. Each variant passed 12/12 case evaluations,
but these are repeats of six cases, not twelve independent functions. This
diagnostic has a ceiling effect and provides no evidence of an accuracy gain.
The small latency difference is not enough to establish a speed improvement.
The extra checklist is NOT promoted to the production prompt. These cases are
now regression cases; more difficult fresh real-function tests are needed to
measure further gains.

Production Modelfiles and model weights have not been changed. Source fixes
are separate from the unpromoted checklist experiment. Worker reload completed
at 21:51 after the in-flight job finished. Confirmed new PID 23028, MINE enabled,
PAUSE absent, fast model still loaded, zero failed jobs, and a new job at
`0x80013430` using the revised prompt. `qwen reload` preserves model residency,
mining/model selection flags, and the original pause state; it waits for the
current job.

The source/input repairs are active. No fresh full-function accuracy grade is
claimed for them. Existing drafts were preserved and not automatically regraded.

No game build, disc publication or emulator validation was performed or required
for these local model tools.
