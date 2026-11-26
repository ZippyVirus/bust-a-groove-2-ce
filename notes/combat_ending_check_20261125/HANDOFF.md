# Combat tip ending check before the candidate merge (2026-11-26)

Branch `claude/combat-ending-check-20261125` (worktree `C:/workspace/combat-ending-check-20261125`) at the combat tip
**b3612404** (`experiment/combat-rebalance-phase1-20261118`). No source change: this branch only adds this note and the
probe tools. Instruction commit read: 760826b.

## Why

The effect-module stub (tools/combat/fx_modules.py) stored `CE_FxMod` from every character overlay's Setup, also in the
ending, where that Game Flow pool address is Stage Play code. That crashed DEBUG > ENDING VIEWER and the 1P campaign
ending (diagnosis: `claude/module-slot-20261123`, `notes/ending_viewer_crash_20261125/HANDOFF.md`). The combat line
fixed it independently in 4af4d1c (13-word stub guarded by the pool word `CE_FxModTag` == `FXMOD_MAGIC`), whose message
says the ending itself had not yet run at runtime. This check runs it.

## Build

`powershell -File notes/combat_ending_check_20261125/tools/build.ps1` from the worktree root (isolated
`ce_build.py build --experiment community --out BAG2_build/tests/combat-tip`, CRLF mirror applied and restored; the
Game Flow Extension is on by default on this line). Port gate 966 tests OK (1 skipped).
Disc sha256 `02b381492c43752e8fe5963538295e0788a78b9448c87d0670da1ecc8f13fa4c`, CRC32 2B61ED04.

Worktree setup (fresh worktrees lack ignored inputs): junctions `extracted` -> primary, `roms` -> code-space,
`BAG2_build/{candidate,memorycards}` -> primary; ignored inputs under `tools/`, `decomp/`, `patches/` and the root
`mkpsxiso.exe`/`dumpsxiso.exe` copied from the module-slot worktree; `BAG2_build/generated` copied from the combat
worktree (`readme-execution-905386`, 4.18 GB) because the Ghidra workspace manifest must match this line.

## Runtime (own DuckStation `C:/workspace/ds_module_slot_b_20261125`, PID 42896, MCP 2472, cold boots, 3x speed)

| Run | Result |
| --- | --- |
| `runs/ending_heat` (tools/ending_probe.py) | DEBUG > ENDING VIEWER, Heat: Stage Play installed, whole ending, back to the title at frame 11854 |
| `runs/vs_fx` (tools/mm_check.py) | VS Heat v Kitty-N, both CPU 80: CE_FxMod = 801D2984 (tag CEF10000) / 801D7F38 (CEF10007), CE_FxModTag = 47584D46: modules registered in Game Flow |
| `runs/campaign` | 1P (P1 CPU 80, L2+Start skips): stages 1, 7, 2, 0, 8, 9, 4, 11 (Robo-Z), 6, then the ending (state 27) to the Score Ranking (state 31) at 418 s; no exception |

Unfixed reference (module-slot branch, pre-4af4d1c logic): the same campaign froze in the ending (IBE) and ENDING
VIEWER raised AdES at 80093428 with 800931D8 = 801D2970.

## Notes for the merge

- 4af4d1c is runtime-verified for the endings exercised here (Heat; campaign ending as Heat). Other characters'
  endings use the same Setup path; not run individually.
- The module-slot branch carries its own fix of the same bug (09aa536, mode id word at 8008F6C0 plus a load-delay
  nop). When that branch meets combat, take combat's `tools/combat/fx_modules.py` (4af4d1c) and drop 09aa536's stub;
  its build-time `load_use_hazards()` check could be kept as an extra guard.
- Emulator: PID 42896 (MCP 2472) shut down over MCP, then two normal window closes did not exit it (likely a
  confirmation prompt); with emulation stopped and identity rechecked, only that PID was terminated. Exited,
  listener closed. Other sessions' instances untouched.
