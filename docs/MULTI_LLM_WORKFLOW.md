# Multiple-client CE workflow

Applies to Codex, Claude and other local clients. Read BUILD_WORKFLOW.md,
GHIDRA_WORKFLOW.md and the feature's regression instructions as well. These
rules supersede the single-client port/output defaults only where stated here.

## Ownership and isolation

One integration owner coordinates each batch. Each task uses a separate Git
worktree and named branch, starting at the same agreed commit. Never switch
branches, reset, stash or broadly stage another client's shared checkout.
Existing uncommitted shared work must first be assigned to its authors and
committed in scoped changes. Do not declare the current dirty tree a baseline
or automatically commit it. This migration is required before using auto-merge.

Record task ID, worktree, branch, owned files/functions, dependencies, emulator
endpoint/PID/image/card, Studio programs/ranges, tests and limitations in the
task's committed handoff. Agree overlapping source ownership before editing.
For any changed BAG2 component, record the verified vanilla baseline commit in
its task handoff before CE implementation begins. Follow the shared
[vanilla decompilation rule](../AGENTS.md#verify-the-vanilla-component-before-changing-it).
Use a single author for each commit and omit all `Co-authored-by` trailers.
Dependencies are completed in separate batches or explicitly reconciled by the
integration owner. No client publishes or pushes merely because its task ends.

The user authorizes the integration owner to complete routine local merges,
technical conflict resolution, Studio reconciliation, scoped commits, combined
candidate builds and regression fixes without individual approval requests.
Clients provide completion evidence; the integration owner carries the batch
through to the final playable candidate. Ask only for a consequential ambiguity
that accepted requirements cannot resolve, such as incompatible requested
behaviors or a choice that would discard work. Publication/push is separate.

## DuckStation

When an existing emulator is in use, each client is authorized to open its own
DuckStation instance without another permission question. Reuse an idle instance
only when ownership is explicitly available. Do not take over an occupied client.

2346 is the shared candidate client. Each concurrent tester owns a different
portable runtime and free MCP port, normally 2347 upward. Probe listeners and
existing processes before launch; never assume a port or running client is free.
Record the actual executable path, PID, port and mounted CUE. Always supply the
explicit endpoint to NativeMCP; the default would control 2346. Do not reset,
pause, reboot, change settings, send controller input or remove breakpoints on
another client's emulator. Recheck PID and executable before stopping your own.
Configure the new runtime's MCP server with its own free port before launch;
then verify the listening port belongs to the launched PID and query that exact
endpoint to confirm the mounted image. If the port is taken, choose another,
never stop its current owner. A private executable directory alone does not
establish which server an API call will reach.

Native window identity source patch and installation status are documented in
`tools/duckstation_window_identity/README.md`. Once that native build is installed,
assign each owned instance an explicit LLM/task using `mcp_identity` or launch
environment labels. Verify its displayed port against the listener/PID. Titles
are advisory; they do not replace endpoint verification or ownership handoff.
Every copied runtime must use the rebuilt executable for titles to appear.
Never relabel another client's instance or assume an old binary has this feature.

Each test image has one owner and lives under BAG2_build/tests/<task>. Use the
required wrapper with --out; this does not isolate generated assets, so builds
remain serialized. Existing authorized timing_fade_test is a legacy isolated
test image. Never replace an image while any client has it mounted. Candidate
is the final combined image, not an individual client's private checkpoint.

Cold-boot changed code; never validate against old save states. Use the persistent
BAG2_build/memorycards/BAG2CE.mcd, never reset/copy over it. Serialize tests that
save to that shared card, or keep concurrent runs read-only with respect to saves.
Record actual mode, native judgments, image hash and runtime evidence. Test
single-player, Practice, CPU and demo routing where the feature requires them.

Reuse HTTP connections for high-frequency capture. Frame-step responses can
precede the paused state: wait for native wait_for_pause before the next step.
Do not poll at unlimited speed or reuse another client's MCP session.

### Session cleanup

Before the final handoff, close every task-owned DuckStation instance that is
no longer needed for this session's tests. This applies after successful tests,
failed tests and abandoned experiments. A pending test or an explicit handoff
to another client may justify retaining an instance; merely being paused or
idle does not establish that another client's instance is unused.

1. Save test evidence first. Match each owned instance against the recorded
   task, PID, executable path, process start time and MCP port/listener. Query
   its explicit endpoint when available to confirm the mounted image. Recheck
   identity immediately before closing to avoid acting on a reused PID/port.
2. Preserve the shared candidate instance for the user under BUILD_WORKFLOW.md.
   Do not leave extra private test windows running solely to show completion.
   Retain other instances only for a documented pending test, an explicit user
   request or a handoff explicitly accepted by the receiving client. Record
   the receiving owner and endpoint; silence is not acceptance. Never close
   another client's instance or the user's window without explicit ownership
   transfer or instruction.
3. Stop task-owned capture/input helpers that could keep driving the instance.
   Allow in-progress memory-card saves to finish, then request a normal app
   exit through the verified instance's supported controls or window. Stopping
   emulation alone is not cleanup: the unused application must exit. Do not
   delete, reset or replace the persistent memory card.
4. Verify that the recorded process exited and its MCP listener closed. If a
   normal exit fails, recheck ownership and identity before terminating only
   that exact task-owned PID, after protecting pending saves. Never use a
   process-name-wide kill, wildcard termination or another client's default
   endpoint. If ownership or save safety cannot be established, leave it alone
   and report the unresolved cleanup in the handoff.
5. Record closed PIDs/ports and verification results in the handoff. List any
   retained instance with its owner, endpoint, mounted image and reason. Mark
   released ownership in the coordination registry where it was registered.

## Ghidra and builds

Mandatory concurrent-access procedure for every LLM (2026-11-15): do not stop
Ghidra work solely because another client owns the existing window. Open your
own CodeBrowser with GhidraMCP enabled, or a separate process for a task-owned
project. The current plugin tries its configured port, then automatically binds
a free loopback port if it is occupied. Manual configuration is a fallback.

1. Call `list_ghidra_instances` before and after opening the window. Match the
   new window/project/program and verify its listener/PID. Record its actual
   port, URL, PID, project path, program and owning task in the handoff.
2. Call `get_program_info(instance="<actual-port>")`. Confirm the expected
   binary before analysis or edits; verify again after changing programs.
3. Pass `instance="<actual-port>"` on every subsequent tool that accepts it,
   including scripts, job polling, saves and dialogs. Never switch a shared
   bridge's default using `select_ghidra_instance` during concurrent work.
4. If discovery misses the window, confirm GhidraMCP is enabled in that tool.
   Plugin and bridge must use the same `GHIDRA_MCP_INSTANCE_DIR`, defaulting
   to `~/.ghidra_mcp/instances`. Discovery caches results for two seconds.
   A dedicated bridge can use `--ghidra-server <verified-window-URL>`.
   Never fall back to another client's endpoint or restart its server.

Windows in one process share dialogs, and windows on one project share program
data. A window/port grants no independent write ownership. Follow the copy
procedure below for independent edits and serialize canonical transactions.

When Ghidra is in use, each client is likewise authorized to launch its own
Ghidra instance without another permission question. Discover existing instances
and listeners first, allocate a free Ghidra HTTP server port, and record the
instance PID, server URL, project path and program. Configure the GhidraMCP HTTP
Server port in that instance's Tool Options only if automatic allocation is
unavailable or a fixed port is needed. If a separate MCP bridge process is
needed, point its --ghidra-server at that exact URL; its own MCP transport port
is a separate listener and must also be free. Do not assume 8080 or 8081 is free.
Verify the listener/PID and get_program_info before any analysis or edit. Pass
the explicit instance on every supported tool call; do not rely on a globally
selected window. Helpers with a hard-coded canonical endpoint must be configured
for the task endpoint before use, or reserved for the integration owner.

For independent editing, open a task-owned project copy in the task worktree's
ignored BAG2_ghidra directory, preserving the established programs, baselines and
analysis. Obtain a consistent copy using Ghidra's supported project archive/copy
workflow after the source project is saved and its owner has made it quiescent.
Do not copy live database files, break project locks, reopen a locked project,
reimport over canonical programs, or close another client's window to obtain a
copy. If a consistent copy is not yet available, continue source work and defer
the copy until the owner can provide one. Separate ports isolate API routing;
separate project databases isolate edits. Record the copy's source commit/export
hash and all resulting byte/analysis changes for guarded canonical reconciliation.

One canonical BAG2CE_Studio owns game bytes and analysis. Separate CodeBrowser
windows do not isolate the underlying programs. Only one writer may run a
Studio import/export/annotation/save sequence at a time. Keep its entire
read-current-bytes, guard-check, patch, save and export sequence serialized.
Explicitly target the intended instance/project/program; a shared selected tab
is not stable. Do not reimport programs or overwrite baselines to resolve races.
The canonical project remains the final integration authority. Task copies may
be analyzed/edited concurrently, but their exports must never replace the whole
canonical edits.json. Import their reviewed deltas under the canonical Studio
lock and reconcile overlapping bytes before producing the combined candidate.

Use a serialized script/API driver for each complete transaction:

```
python tools/multi_llm.py run --resource ghidra -- python <trusted-driver.py>
```

The OS lock covers the child process lifetime, not subsequent interactive tool
calls. For interactive MCP sequences, the integration owner must explicitly
allocate exclusive Studio access until export finishes. A lock wrapper cannot
enforce clients that ignore this protocol. Readers must avoid analyzing a
half-imported program. Preserve prior analysis and all independent edits.

ce_build.py now holds an OS build lock across generation, packing, gates, receipts
and synchronization/publication. It is shared across Git worktrees and released
on process exit. A busy build fails before doing work; retry later. Exception
(2026-11-18): an isolated worktree build takes locks scoped to its checkout
instead (tools/multi_llm.py isolated_build_scope: `build --out` outside the
shared candidate, a linked worktree, a real local BAG2_build/generated, and
BAG2CE_MAIN set to that worktree), because it reads only its own export and
writes only its own folders. Publication and Studio transactions keep the
shared locks. Never delete
lock files or wrap ce_build.py in a second build lock. Direct low-level generators
and tools/build.py can bypass this protection and must not be used concurrently.
Studio byte transactions and builds must not overlap. Keep source edits frozen
through generation/import/export/build; a lock does not freeze editor buffers.

## Completion and automatic source integration

Use explicit IDs and paths below in place of the example placeholders. The local
registry lives in Git's common directory, outside commits and shared by worktrees.

```
python tools/multi_llm.py init batch-id --base <agreed-commit>
python tools/multi_llm.py register batch-id task-a --worktree <absolute-path-a>
python tools/multi_llm.py register batch-id task-b --worktree <absolute-path-b>
python tools/multi_llm.py seal batch-id
```

Seal only after every expected client is registered. Each client runs its required
checks, commits only its own source and handoff, leaves a clean task worktree, then:

```
python tools/multi_llm.py ready batch-id task-a --evidence notes/task-a/HANDOFF.md --integrate
```

Every client uses --integrate. Earlier completions wait; the last ready task in a
sealed batch triggers one integration attempt. Completion pins an exact commit,
so moving a branch later cannot silently change the batch. The committed handoff
must state what passed, actual build/ELF hashes, tested modes, limitations, and
any remaining Studio reconciliation. A ready record is a client's attestation,
not independent proof that its claimed tests passed.

The tool merges pinned commits in registration order on codex/integrate-<batch>
in a fresh worktree under the common Git directory. It never switches the user's
checkout. Text conflicts stop integration; the current merge is aborted and
completed merges/checkouts are retained. No force, automatic ours/theirs choice,
history rewrite or deletion occurs. The integration owner resolves the cause,
records it, and resumes through agent-driven reconciliation in that checkout.
This is an agent responsibility, not a request for the user to approve each
merge or technical conflict. Repeated automatic attempts
are disabled after the first attempt. Inspect with:

```
python tools/multi_llm.py status batch-id
```

Protected changes to patches/ghidra, BAG2_ghidra, extracted or roms stop before
any source merge. Ghidra exports are byte transactions, not ordinary text JSON:
the integration owner must reconcile changes against canonical Studio using
component identity, baseline hash, address and expected old bytes. Disjoint byte
edits may combine; identical writes may deduplicate; differing overlapping writes
require investigation. Preserve current analysis, export once, and re-import C
receipts as required. Do not mark this reconciliation automatically successful.
After reconciling a protected batch, the owner handles its source commits
explicitly. The tool deliberately cannot bypass this stop with a flag.

## Final integration and candidate

An automatic source merge ends at awaiting_validation. It does not publish,
overwrite candidate, certify Studio compatibility or close other clients.
That status is a handoff to the integration agent, not a completion condition
or an approval prompt. The integration owner autonomously then:

1. Reviews the combined diff, resolves dependencies and reconciles canonical
   Studio edits. Runs relevant tests and verifies C import/export receipts.
2. Once the primary checkout is clean and available, fast-forwards it to the
   reviewed integration commit, or performs a reviewed merge if history diverged.
   Preserve all active work. Do not force a fast-forward or reset a dirty checkout.
3. Acquires exclusive Studio/build access, imports guarded final source bytes,
   exports and commits the canonical changes. Stops emulation in all clients
   mounting candidate, then builds one combined candidate with ce_build.py.
4. Cold-boots that exact candidate and runs the union of affected regressions,
   including ordinary campaign/VS/debug checks for ports. Individual task passes
   do not substitute for combined tests. A failed gate stops release.
5. Records combined commit, Studio export digest, BUILD.json, runtime evidence
   and limitations in a final integration handoff. Leaves candidate running in
   the shared client. Publication remains a separate optional action under the
   existing publication rules. Archive worktrees only after their work is secured.

Completion commands trigger mechanical source integration. A follow-up agent
handles reconciliation and validation to the end; the CLI alone cannot resolve
semantic conflicts or prove gameplay compatibility. When a thread heartbeat is
available, use it to resume the integration owner after clients finish. Stay
quiet while waiting, act when completion evidence is available, and disable the
follow-up after final success. Do not infer completion from silence, an idle
emulator, an old branch, or absence of a running process. Conflicts and runtime
failures need agent investigation, not routine user approval. Never accept a
failed gate merely to finish automatically.
