# Combined candidate integration (2026-11-05)

User request: "Push every new change (even the burger dog port) to candidate". Integration owner: Claude.
Worktree `C:/workspace/integrate-candidate-20261105`, branch `claude/integrate-candidate-20261105`,
from 626722e (the commit the previous candidate was built from; primary checkout `gaso-port`).

## What was new (survey of every worktree against 626722e)

| Source | State before | Action |
|---|---|---|
| `claude/burger-dog-port-20261105` (C:/workspace/burger-dog-port-20261105) | uncommitted | committed 5fbf67d, merged |
| `claude/css-glyph-persist-20261105` d5903f8 | ready, needs_studio_reconciliation | merged; Studio import below |
| `claude/select-1p-c-20261104` f28fe0f | two evidence-only commits | merged |
| older branches (Pinky Oct 27, four-beat Oct 30) | superseded by later integrations | not merged |
| primary checkout dirty files | 9 non-game edits by other clients (docs, duckstation_http + test, gaso notes), rest EOL-only | left untouched |

All merges were clean (select_variants.c and PORTING_BAG1.md auto-merged).

## Studio reconciliation (canonical BAG2CE_Studio, ghidra lock via `multi_llm.py run --resource ghidra`)

1. Pre-check: live Studio export == primary `patches/ghidra/edits.json` == candidate's ghidra_edits
   (4acd4ce3...), so the Studio had not drifted.
2. Burger Dog `studio_c_select.patch` applied to source. Compiling it failed: `Selection_ApplyMirrorCostume`
   grew from 0xEC to 0x1F0 (GCC copied the inlined package read into each branch), over its 0x100 relocated
   reservation at 800A8F00 (data starts at 800A9000). Two restructures still gave 0x11C and 0x124. The mirror
   half was dropped. Cell 22 stays in Hamm's mirror group, so Hamm v Burger Dog in one costume flips the later
   decider's costume, which suits two lookalikes. The pool-route half (`rivals_refill`: object 22 routes to his
   identity) is in.
3. `BAG2CE_CompileC sync` (2 guarded regions: C_SelectExitCode 850 bytes, CE_DebugSelect_Update one jal
   target), `timing_display.py --apply` (Game Flow, 25 change runs), export. Game Flow equals the task's
   offline import byte for byte (8,882 bytes); `imported.json` / `annotations.json` regenerated identically.
4. Annotations: timing (79 applied), character_select incl. main_executable (371 applied; adds
   Actor_LoadModelPackage 80030A4C and CE_PropClassHook 800240AC). Programs saved; re-export bytes unchanged.

## Build

`python tools/ce_build.py build --experiment community` (build.log): gate 338 tests OK; "BAG1 compatibility
checks passed: Frida, Hamm, Gas-O, Heat (BAG1), Strike (BAG1), Burger Dog". Shared 2346 emulation was shut
down first (it had the old candidate paused).

- BAG2CE_USA.bin sha256 `ebc07278abd8fab7582b5ed4dc5fdeeee0b1b659c7bdd15a88e4f14c104cd886`
- ghidra_edits `45a15b28095cc3201af56148a59481d8b105e1d6fe3efd5e789e73f8a66a665d`
- timing ELF `e90bb431120896ac2a325a0df3acb2ec26f53e78d005e8a8815265c37456849e`
- select C ELF `e167f8b73051acdf27603a12edb6a307727d2fb0b6caac79d03a18faf1a8949f`
- Unit suites after the build (bdog, timing 53, caption, stats labels, variants, hud_hints, pool shading,
  port identity/registry, rival pool): 122 OK.

## Runtime (cold boots of the candidate on the shared client 2346; `runtime/`)

- `css_glyph_check.py`: PASS. Glyph cell intact before the match, after gameplay load and after quit to
  title; ATTACK, Just burst and DODGE-over-PARRY captured (`*.png`).
- `bdog_rt.py` (copy of notes/bdog_port/runtime/bdog_rt.py pointed at 2346 + candidate), all PASS (14 checks,
  `bdog_*.log`, `*_results.json`):
  - rosterdebug: Debug Stage Select, P1 Burger Dog, slot 25 bound to id 32 (B-DOG), Hamm's stage 14, past beat 8.
  - rostervs: VS, P2 Burger Dog, ring reaches stage 14, slot 26 bound, past beat 8.
  - roster1p: ordinary ONE PLAYER campaign as Burger Dog, first match, slot 25 bound, past beat 8.
  - rostermirror: Burger Dog v Burger Dog, costumes differ (0 / 1), both slots bound.

## Not done / limitations

- Primary checkout not fast-forwarded: it has other clients' uncommitted edits, including
  docs/PORTING_BAG1.md, which this branch also changes. Until it merges this branch, its C/timing receipts
  differ from the Studio, so builds from the primary or older worktrees will refuse to run.
- No publication, no Git push.
- Burger Dog limitations from notes/bdog_port/HANDOFF.md remain (ending for ids >= 19, ranking icon,
  hot-dog sprite framing unverified, Dance View). Random-rival pool routing to him was not run live.
