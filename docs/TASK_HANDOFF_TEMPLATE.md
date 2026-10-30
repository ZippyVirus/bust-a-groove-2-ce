# Task completion handoff

Task ID / batch:
Owner:
Worktree / branch:
Agreed base commit:
Owned files and Studio programs/address ranges:
Dependencies and overlap decisions:

## Result

Concrete problem, final behavior, changed code/assets, and remaining work.
Distinguish verified observations from assumptions. Do not claim a task ready
while required checks or implementation remain unfinished.

## Evidence

- Exact commands and outcomes, including failed attempts and their resolution.
- Build CUE path, BIN hash, BUILD.json and C/ELF receipt hashes.
- Emulator endpoint, executable, PID, mounted image and memory-card path.
- Actual runtime modes/characters/stages tested and evidence paths.
- Required regression results and limitations; state what was not tested.
- Native state/score/timing writes, if any, and why they do not invalidate evidence.
- Studio import/export provenance, expected-byte conflicts and reconciliation needed.
- Ghidra instance PID, explicit server endpoint, bridge transport endpoint if used,
  task project path, source project/export hash and canonical reconciliation delta.

## Integration

List commits and changed interfaces/allocations. Flag any Studio export changes
for the integration owner; do not resolve those by selecting a whole JSON file.
State which combined regressions are required after source integration. Register
completion only from the clean committed task worktree. The coordinator pins
HEAD automatically; the handoff need not embed its own commit hash.
