# Candidate 2026-11-14: Capoeira (1G) on top of the Tsutomu framing fix

User request (2026-11-13): port Capoeira from BAG1 (both songs, the supplied stage picture); on 2026-11-14, asked
whether to integrate him into the candidate: "Yes, integrate".

## What went in (branch `claude/candidate-capoeira-20261114`, worktree `C:/workspace/capoeira1-port-20261113`)

| Commit | What |
|---|---|
| 3e43a36 (`claude/capoeira1-port-20261113`) | Capoeira (1G) port as tested in its worktree (`notes/capoeira1_port/HANDOFF.md`) |
| 58250f3 (`candidate-20261110`) | Tsutomu attack framing on ports (another session, committed 12:40 during this integration) |
| e248411 | `--no-ff` merge, first parent 58250f3 (so `candidate-20261110` can fast-forward). One conflict: the gate's test list in `check_port_compatibility.py`, resolved to keep `test_capoeira1_*` and `test_victim_framing` |
| integration commit | Studio export, timing/SOUNDTRACK receipts, this record |

`candidate-20261110` itself was not moved: the shared worktree `C:/workspace/candidate-build-20261112` has it checked
out (the Tsutomu session). Fast-forward it to this branch when that worktree is free (`git merge --ff-only
claude/candidate-capoeira-20261114` there).

## Studio (canonical, shared), `integrate.py` (this folder) under `multi_llm.py run --resource ghidra`

- `check`: live Studio equalled HEAD's `edits.json` (no component differed). `check.log`.
- `apply` (`BAG2_MIPS_BIN` set; the first try failed at compile before writing anything): `timing_display.py --apply`
  (titles 179 CAPOEIRA / 182 UWASA NO CAPOEIRA), `capoeira1_studio.py --apply` (Main Executable 4 bytes: durations
  80048E16/80048E1C = 173/168, levels 80048F23/80048F26 = 177/255; CE Options Menus: SOUNDTRACK pages C with CAPOEIRA
  (1G), bit 8), saved, exported. `apply.log`.
- `ce_c.py build` (BAG2CE_SCRIPT_ROOT = primary): needed `tools/toolchains` in the worktree (junction to the primary's;
  Ghidra's compile subprocess does not see `BAG2_MIPS_BIN`). `SelectCursors_Setup` re-imported, RANDOM stage slot `li`
  22 -> 23 (Character Select +0x750/+0x960); the trailing plain build failed by profile (expected), then `integrate.py
  restore` (restored nothing). `ce_c_build.log`.

Final `edits.json` v HEAD of the merge: CE Options Menus 93, Character Select 2, Game Flow 871, Main Executable 4 bytes.

## Build

- **Canonical `BAG2_build/candidate`: not written.** mkpsxiso could not overwrite `BAG2CE_USA.bin`: the user's own
  DuckStation (port 2346, running since 2026-11-12) has the old candidate image open. Not touched. `build.log`.
- Test build of the same tree: `ce_build.py build --experiment community --out BAG2_build/tests/candidate-capoeira-20261114`.
  BIN sha256 `a331d1e1f86f87f2930051ffcfe4358d76799454ee1f72c9ae20daf63d8abe16`, **320,395 sectors** (Kitty-N
  candidate 295,473; 74 min = 333,000). Port gate **716 tests OK** (incl. `test_victim_framing`, which needs a built
  image). `test_build.log`.
- The worktree's own `BAG2_build` copy moved to `C:/workspace/_capoeira1_BAG2_build_local`; `BAG2_build` is now a
  junction to the primary's, and the port test image moved to the primary's `BAG2_build/tests/capoeira1`.

## Runtime (cold boots of the test build, task DuckStation `ds_capoeira1`, MCP 2394, private card copy)

Logs and results: `notes/capoeira1_port/runtime/candidate/`.

| Check | Result |
|---|---|
| Capoeira (1G) Debug Stage Select: slot 25 = id 37, stage 24 (marker 0x98), track 179, first beat 650 | PASS |
| SOUNDTRACK CAPOEIRA (1G) = JP: track 182, first beat 650 | PASS |
| ONE PLAYER; VS as P2; as the campaign CPU | PASS |
| Whole match, P1 CPU 80, stage 24: to the end and out (103 s), 39 clips incl. attack 74 | PASS |
| Kitty-N (1G) control: Debug Stage Select stage 23, track 193, chart 870 | PASS |

## Not done / not verified

- The canonical candidate image (needs the user's DuckStation to release it), its OneDrive copy and a cold boot of it.
- `candidate-20261110` not fast-forwarded; nothing pushed, published or merged to main.
- Tsutomu's attack against Capoeira (1G) not run (his gate test covers roster slots generally).
- Open items of the port: `notes/capoeira1_port/HANDOFF.md`.
