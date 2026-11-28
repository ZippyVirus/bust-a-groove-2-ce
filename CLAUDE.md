# CE project workflow

Follow the component-by-component hybrid build rule in `AGENTS.md`. For game
code, loaders or build changes, read `docs/DECOMPILATION_ARCHITECTURE_PLAN.md`.
The targets are a full functional decompilation of vanilla USA BAG2 and a full
source build of BAG2CE, including reconstruction of legacy CE executable code.
Keep shared behavior in one implementation. Record the retail and CE baselines,
evidence gained and remaining binary dependencies separately in the handoff.

Follow `AGENTS.md` and `docs/BUILD_WORKFLOW.md` for build output, publication,
the persistent completed memory card, and MCP testing.
Porting BAG1 characters, stages or songs (or porting anything): follow the
checklist and pitfalls in `docs/PORTING_BAG1.md` first.
Its shared compatibility and regression rules apply to every new port and
port-related loader/UI change. Reuse the shared framing/countdown, camera-slot
and sound-bank helpers, preserve later fixes, and document new shared findings
there and in the per-port handoff. Test ordinary one-player campaign loading
as well as Debug Stage Select and conditional VS loading; Debug-only matches
do not establish campaign compatibility. These requirements also appear in
AGENTS.md so Codex and Claude follow the same porting contract.
Never use BAG1 2D artwork in a port (select/VS name text, portraits): letter
names with BAG2 glyphs and take select art from the user (PORTING_BAG1.md s0).
Exception (user rule, 2026-11-27): the FIRST GROOVE 1P mode's BAG1 select, VS screen
and credits may reuse BAG1 2D art (PORTING_BAG1.md s0).
Port builds must pass tools/check_port_compatibility.py through ce_build.py;
register finished ports in tools/bag1_ports.json. Never skip this gate or weaken
its invariants to force a build through. Animation validation must log both
dancers' permanent/spawn anchors across ordinary moves, long finishers, clip
transitions and attacks. The native distance clamp is separate from the
clip-transition anchor routine and must also inherit the shared BAG1 policy.
Current Options (TWEAKS/DEBUG/SOUND OPTION > SOUNDTRACK/ending viewer/boot skips) implementation:
`notes/OPTIONS_TWEAKS_IMPLEMENTATION.md`. Older debug-menu history:
`notes/DEBUG_MENU_IMPLEMENTATION.md` and `notes/DEBUG_MENU_CLAUDE_HANDOFF.md`.

Before changing or extending a BAG2 component, follow
[Verify the vanilla component before changing it](AGENTS.md#verify-the-vanilla-component-before-changing-it).
Finish and verify the declared component against untouched USA retail MIPS.
Checkpoint that baseline in a separate commit before starting the CE change.
If the component is unverified, continue the retail decompilation first.

Branch naming (user rule, 2026-11-14): desktop worktrees start on generated
names such as `claude/cranky-goldwasser-ad65ef` or `claude/project-thread-y54bvn`.
Rename before the first commit: `git branch -m claude/<topic>-<YYYYMMDD>`.
The pre-commit hook in `tools/git-hooks` refuses commits on generated names; see AGENTS.md.
Use a single commit author. Disable automatic co-author credit and omit
`Co-authored-by` trailers from every commit.

Disc size limit (user rules, 2026-11-27): CE must run from a burned disc on real PS1/PS2
hardware; 80-minute CD-Rs are the primary target (burn `BAG2CE_USA_80MIN.cue`). All game data
ends by 71:00 (sector 319,350); burned padding follows (80-minute image to 79:30, main image
13,500 sectors). Normal-play XA stays inward, ending-only XA outermost; every build regroups the
XA losslessly (`tools/xa_regroup.py`, XA file numbers 1/9 by file parity) and LZB-compresses the
disc copy of BUST2.BIN (`archive_dir.package_disc`; `files/` stays uncompressed). `tools/disc_layout.py`
enforces this and fails the build; never shrink the padding, raise the limit or hard-code disc
sectors. Check `BAG2_build/candidate/DISC_LAYOUT.json` headroom before adding content. Rules,
levers and burning advice: `docs/BUILD_WORKFLOW.md` "Disc size limit".

# Primary CE editing and release workflow

Use `BAG2_ghidra/BAG2CE_Studio.gpr`, opened with `Open BAG2 CE.cmd`.
Read `docs/GHIDRA_WORKFLOW.md`, `ghidra/mcp/README.md`, and `patches/README.md`. Make mapped code/data
adjustments in Ghidra for Studio-owned ranges. For source-owned ranges, edit
the authoritative source and run its guarded import/build workflow.
Python generators remain the backend for assets, allocations, and the CE base;
do not add another generator for a simple mapped instruction/data adjustment.
Preserve the workspace and its exported edits when a baseline check fails.
The feature catalog is `patches/manifest.json`; builds consolidate legacy sources
into two guarded file patches with provenance, then apply Ghidra edits last.

The user's requested release promotes the tested Frida profile explicitly.
Experiments remain blocked by default. After cold-boot tests and shutting down
emulation, use `ce_build.py publish --promote-experiment frida --release-id ID`.
Record actual runtime evidence and limitations, and cold-boot the published disc.
Release `ce-2026-10-19-ghidra` is published; see `notes/RELEASE_2026-10-19.md`.
The launcher opens the CodeBrowser automatically; MCP can switch components,
patch bytes, save, build, and inspect/respond to visible Ghidra dialogs.

# Binary analysis workflow
1. Triage first with bash: `file`, `strings -n 8`, `checksec --file=<bin>`,
   `readelf -h -d` (or `otool -L` on macOS). Note packing, protections, imports.
2. If the binary looks packed (high entropy, few imports, UPX strings), stop
   and report before deep analysis.
3. For logic and control flow, use the Ghidra MCP tools: list functions,
   decompile one function at a time, and follow xrefs from interesting
   imports/strings.
4. Rename functions and variables in Ghidra as you understand them, so later
   decompilations stay readable.
5. If decompiler output looks wrong, cross-check with
   `r2 -qc 'aaa; pdf @ <addr>' <bin>`.
6. Summarize findings in notes.md as you go.

# Generic GhidraMCP continuation

Ghidra concurrency (all LLMs, 2026-11-15): follow the concurrency rule in
`AGENTS.md` and `docs/MULTI_LLM_WORKFLOW.md`. When another LLM owns the existing
window, open your own CodeBrowser with GhidraMCP enabled. The current plugin
automatically allocates a free loopback port when the configured port is busy.
Discover it with `list_ghidra_instances`, verify `get_program_info` with your
port, and pass `instance="<your-port>"` on every call. Do not switch a shared
default or take over/close another client's window. A separate window/port
isolates routing; use a consistent project copy for independent edits and
reconcile its deltas into canonical Studio under the existing locking rules.

Connector source is now `https://github.com/ZippyVirus/GhidraMCP/tree/codex/project-control`
(local checkout `C:/Users/NinSe/Documents/GitHub/GhidraMCP`). Use that fork for
connector maintenance; the CE-specific MCP extension sources are prototype history.
Nine generic project-control tools cover navigation, guarded edits, saving,
analysis, registered scripts and dialogs. The final connector tests were 56 passed,
one POSIX-only case skipped on Windows. All seven Studio components were analyzed
and saved with bytes unchanged. Use the generic MCP `run_project_script` action
for registered BAG2CE_BuildCandidate/BAG2CE_ExportEdits scripts.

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
