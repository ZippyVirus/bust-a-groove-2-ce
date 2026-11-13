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

For work touching game code, include the following so the integration owner
can reconcile the component backlog.

- Vanilla USA BAG2 contribution. Give the component, overlay lifetime, original
  entries, retail-input evidence and what was recovered or verified.
- BAG2CE contribution. Give the accepted candidate commit or receipt, affected
  entries, shared retail implementation or CE-specific difference, and what was
  reconstructed, authored or tested. If a track was unaffected, state why.
- Production owner before and after. Identify any patch or hook retired.
- Retail reconstruction, CE adaptation or new CE code. Identify the reference
  build and distinguish static review, compiled output, tested behavior and
  an exact retail byte comparison.
- Remaining binary dependencies or unclassified ranges, with the next
  verifiable step. Link the component record or coverage table updated.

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
