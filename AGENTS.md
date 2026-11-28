# Shared instructions for Codex and Claude

## Component-by-component hybrid build

Work toward two deliverables one component at a time: a full functional
decompilation of vanilla USA BAG2 and a full source build of BAG2CE, including
reconstruction of legacy CE patches, hooks and ported executable code.
For game-code, loader or build changes, read
[`docs/DECOMPILATION_ARCHITECTURE_PLAN.md`](docs/DECOMPILATION_ARCHITECTURE_PLAN.md)
and identify the component, its active lifetime, its current source of truth,
and the retail or accepted CE behavior you will compare against.

Edit a source-owned range in its authoritative C, assembly or data definition.
Use the existing guarded Studio/import and build workflow to put it on disc.
For a binary-owned range, preserve its current owner and guards until its
source replacement reproduces the accepted no-change output or passes a
reviewed behavioral comparison with every intended difference explained.
Transfer ownership once and retire the superseded writer for that range.
Merge source and guarded component changes, then rebuild the combined image.

For each task touching game code, record the retail component and entries,
evidence gained, remaining binary dependencies, and the next verifiable step
in the handoff. Label retail reconstructions, CE adaptations and new CE code.
Track exact retail matches separately from behavioral evidence. The integration
owner reviews these fields and carries outstanding work into the roadmap's
component backlog, including systems that feature work rarely touches.
Use the available build path while the proposed migration tooling is developed.

When a feature changes inherited gameplay code, reconcile the original path
against untouched USA bytes and the CE path against a pinned candidate. Share
one implementation for common behavior and isolate intentional CE differences.
Record each track's evidence separately. Credit new CE code as authored source;
give an unaffected track a brief scope note. Asset-only work earns no code
coverage by itself. Use dedicated batches to close gaps in either track.

Before Options menu/UI changes, read `docs/OPTIONS_STYLE.md`. Use vanilla
Vibration's frame, font, palettes, padding and opening animation. Boolean
dropdowns show ON above OFF without changing saved bit semantics. Preserve
the mandatory Options style and widescreen regression gates in `ce_build.py`.

Branch and commit naming (user rule, 2026-11-14): never commit on a generated
branch name (`claude/cranky-goldwasser-ad65ef`, `claude/project-thread-y54bvn`,
`worktree-agent-<id>`). Before the first commit, rename it with
`git branch -m <client>/<topic>-<YYYYMMDD>` (e.g.
`claude/widescreen-edge-cull-20261114`). Commit subjects state the change, never
"WIP", "update" or "changes". `tools/git-hooks/pre-commit` enforces the branch
rule (`git config core.hooksPath tools/git-hooks`); do not bypass it.
Use a single commit author. Never add co-author credit or a `Co-authored-by`
trailer, including credit added automatically by an LLM client.

For simultaneous clients, read `docs/MULTI_LLM_WORKFLOW.md` first. Use separate
worktrees, explicit emulator endpoints and serialized Studio transactions. The
coordination registry is shared through Git's common directory. Never assume
another client's silence means it has finished. Finish through the sealed batch
handoff; automatic source merging does not establish runtime compatibility.
If DuckStation or Ghidra is occupied, clients may launch their own instance
without asking again. Assign and verify a free task-owned port, record its PID
and endpoint, and explicitly target it on every call. Never use another client's
default endpoint. For independent Ghidra editing use a separate project copy;
another window on the canonical project still shares its edits and requires
serialized access. Follow the copy/reconciliation rules in the multi-client guide.

Ghidra concurrency rule (all LLMs, 2026-11-15): another LLM using Ghidra is
not by itself a blocker. Open a task-owned CodeBrowser window with GhidraMCP
enabled, or a separate Ghidra process when project isolation requires it.
The current connector automatically takes a free loopback port if its configured
port is occupied. Call `list_ghidra_instances`, record your window/port/PID and
project/program, then call `get_program_info(instance="<your-port>")` to verify
the target. Pass that explicit `instance` on every subsequent Ghidra MCP call.
Never switch the shared default with `select_ghidra_instance` during concurrent
work, take over another client's window, or close/restart its server. If the
new window is absent, check plugin enablement and the instance registry before
using a dedicated bridge pointed at its verified server URL. Windows sharing
a project still share data; independent edits require a consistent task-owned
project copy and guarded reconciliation under `docs/MULTI_LLM_WORKFLOW.md`.
An unavailable consistent copy can block independent edits, not unrelated work.

The user authorizes end-to-end local integration after participating clients
finish. The integration owner must merge completed work, resolve technical
conflicts, reconcile Studio deltas, commit scoped results, rebuild candidate
and run combined regressions without approval for each merge or routine fix.
Completion includes the combined playable candidate and handoff, not merely
awaiting_validation. Ask only when a real ambiguity requires changing intended
behavior or discarding work. Preserve active clients until their explicit
completion/handoff is established. Publication and pushing remain separate.

Before any character, stage, song or port-related loader/UI change, read
`docs/PORTING_BAG1.md` and follow its shared compatibility and regression rules.
Reuse the established framing/countdown, camera-slot and sound-bank helpers;
do not duplicate a previous port and omit its later fixes. Update that guide
and a per-port handoff when fixing a shared issue. Test ordinary one-player
campaign loading as well as Debug Stage Select and conditional VS loading.
Compilation and Debug-only matches do not establish campaign compatibility.
Never use BAG1 2D artwork in a port (select/VS name text, portraits): letter
names with BAG2 glyphs and take select art from the user (PORTING_BAG1.md s0).
Exception (user rule, 2026-11-27): the FIRST GROOVE 1P mode's BAG1 select, VS screen
and credits may reuse BAG1 2D art (PORTING_BAG1.md s0).
Port builds must pass the mandatory tools/check_port_compatibility.py gate in
ce_build.py. Register finished ports in tools/bag1_ports.json. Do not skip the
gate, weaken an invariant, or discard Studio edits to make a port build pass.
For character animation changes, record both dancers' permanent/spawn anchors
across ordinary moves, long finishers, transitions and attacks. Checking only
the clip-transition hook does not cover the separate distance clamp.

Read `docs/BUILD_WORKFLOW.md` before building or booting CE.
Use the project's `BAG2_build` folder as the only disc output root. Do not
create more sibling build folders. Use its single `candidate` subdirectory for
work in progress. Concurrent tests may use explicitly registered, isolated
outputs under BAG2_build as described in MULTI_LLM_WORKFLOW.md; candidate remains
the final combined entry point. The top-level `BAG2CE_USA.cue` is the current published CE
disc; publishing moves the previous one into `BAG2_build/archive/`.
Per the user's 2026-10-24 preference, candidate is always the latest playable
build. Leave DuckStation on candidate after testing; publishing is optional
and must not change which path the user opens for the latest version.

When a session finishes testing, close its unused task-owned DuckStation
instances before the final handoff. Keep the shared candidate instance for the
user, and keep an instance only when another client explicitly accepts its
handoff or the user requests it. Verify ownership, PID, executable and MCP port
before closing; never infer abandonment from an idle window or silent client.
Exit gracefully so memory-card writes finish, then verify the process exited
and its listener closed. Never kill all DuckStation processes by name. Record
closed instances and any retained instance's owner/reason in the handoff. See
`docs/MULTI_LLM_WORKFLOW.md` for the cleanup procedure.

Generate and build with `python tools/ce_build.py build`. Cold-boot and test
the candidate through native DuckStation MCP at `http://127.0.0.1:2346/mcp`.
Concurrent isolated tests use their recorded task-owned endpoint instead; never
fall back to 2346 when another client owns it.
Shut down emulation before `python tools/ce_build.py publish`, then cold-boot
the published image. Record actual tests and limitations in the handoff notes.
Do not claim a test passed based only on successful compilation.

Keep the persistent CE memory card at
`BAG2_build/memorycards/BAG2CE.mcd`. Never reset or replace it during builds.
Do not use old emulator save states to validate changed disc code.
Never modify original discs or files under `extracted/`.

Use `BAG2_ghidra/BAG2CE_Studio.gpr` as the primary CE code/data editing workspace.
Read `docs/GHIDRA_WORKFLOW.md`. Its build action invokes the required wrapper
and exports byte edits to `patches/ghidra/edits.json`. Preserve existing Ghidra
edits and analysis; do not overwrite/reimport workspace programs or discard
exported edits to bypass baseline checks. Existing generators remain the backend
for assets, allocations and the CE base. Prefer the named Ghidra data/instruction
workflow for adjustments in mapped ranges still owned by Studio. For a
source-owned range, change its source and use its established importer.

## Verify the vanilla component before changing it

This rule applies to every LLM and client. Before changing or extending an
existing BAG2 component, identify its retail owner, entry points, and code and
data ranges. Choose a real component boundary with documented interfaces and a
way to verify it independently. When the task calls for a whole overlay, that
overlay is the component.

Complete and verify the vanilla USA decompilation of that component before
starting the CE change. Reuse verified reconstructions and fill the remaining
gaps against untouched retail MIPS. Account for every routine, code-linked
table, and external interface in the declared component. Use readable C or
documented assembly and validate the reconstruction with differential tests or
reproducible retail traces appropriate to the component. Record functional
equivalence and exact byte matches as separate evidence.

Apply this rule to each component whose behavior or implementation changes.
For dependencies used through existing interfaces, verify the interfaces and
record unresolved assumptions. If a component's retail baseline is still
unverified, record the specific gap and continue the decompilation before
implementing the affected change.

Update the decomp annotations (`decomp/*/annotations.json`) with
Confirmed/Likely/Unknown names and evidence, apply verified Ghidra renames, and
refresh the relevant context packs. Commit the verified retail baseline
separately. Then implement the CE change, keep its provenance explicit, and
check it against the retail baseline and the pinned CE candidate.

## Disc size limit (user rules, 2026-11-27)

CE must run from a burned disc on real hardware, early PS2s (SCPH-10000..39004) included, and
80-minute CD-Rs are the primary target. Every build keeps all game data within 71:00 (image sector
319,350) and ends each image with burned padding: `BAG2CE_USA_80MIN.bin` (80-minute CD-R) to 79:30,
`BAG2CE_USA.bin` (emulators, 74-minute CD-R) with 13,500 sectors. `tools/disc_layout.py` lays the
disc out (opening movie right after BUST2.BIN, normal-play XA before ending-only XA, identical files
sharing one extent) and fails the build when the rules break. Every build also regroups the XA
music losslessly (`tools/xa_regroup.py`: channels repacked by length, composed track map, XA file
number 1/9 by file parity matched by the `XaMap_Channel` filter stub); new XA content goes through
the track map, never by fixed file/channel or file number 1. The disc copy of BUST2.BIN is
LZB-compressed (`archive_dir.package_disc`, `BAG2_build/candidate/disc/`); `files/` stays
uncompressed for tools and tests. Game code reads archive rows only through Archive_StartRead and
Archive_PollRead/Archive_LoadEntry (which decode in place); hand-written MIPS must pass
`stage_speed.load_delay_hazards`. Before adding a port, song, movie or
other disc content, check `data_headroom_sectors` in `BAG2_build/candidate/DISC_LAYOUT.json`; if it
does not fit, free space losslessly or ask the user. Never shrink or drop the padding, raise
`DATA_LIMIT_SECTORS`, or hard-code disc sector numbers. Check burn images with
`tools/disc_audit.py`. Details: `docs/BUILD_WORKFLOW.md` "Disc size limit".

## Reusable development tools

Use the existing BAG2 Lettering Studio as the starting point for additional
Bust a Groove 2 CE development tools. Its source template is
`tools/font_assets/text_studio.html`; the generated site is
`BAG2_build/generated/typeface/BAG2_Lettering_Studio.html`.
The local preview is `http://127.0.0.1:8765/BAG2_Lettering_Studio.html`
when its preview server is running.

## Decomp context packs

`python tools/context_pack.py` (about 10 s) writes one pack per Main Executable function to
`notes/context_packs/<ADDR>.md`: the listing with lui+offset addresses resolved and named, callers (including
pointer-only ones), callees, globals with their other users and string/byte previews, and every line in
`docs/`, `notes/` and `decomp/` that mentions the function or its globals. `INDEX.md` is the work order
(unnamed, most-called game code first). Packs are computed facts and need no review; the meaning and names
are still yours to work out. Record what you confirm in `decomp/main_executable/annotations.json` (and rename in
Ghidra), then rerun so every pack picks up the new names. `python tools/context_pack.py 0x800227EC` refreshes one.

## Retired: local model (Qwen) drafts

The Qwen worker was stopped on 2026-10-22: checking a draft cost more than decompiling the function directly
(2 of 4 checked drafts had material errors, 2 missed the purpose). `notes/qwen_out/` stays as an archive. Do not
use its drafts as a source; `notes/qwen_out/REVIEWED.txt` lists the ones that were checked. History: `docs/LOCAL_LLM.md`.
