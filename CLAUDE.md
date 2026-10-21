# CE project workflow

Follow `AGENTS.md` and `docs/BUILD_WORKFLOW.md` for build output, publication,
the persistent completed memory card, and MCP testing.
Current Options (TWEAKS/DEBUG/Soundtrack/ending viewer/boot skips) implementation:
`notes/OPTIONS_TWEAKS_IMPLEMENTATION.md`. Older debug-menu history:
`notes/DEBUG_MENU_IMPLEMENTATION.md` and `notes/DEBUG_MENU_CLAUDE_HANDOFF.md`.

# Primary CE editing and release workflow

Use `BAG2_ghidra/BAG2CE_Studio.gpr`, opened with `Open BAG2 CE.cmd`.
Read `docs/GHIDRA_WORKFLOW.md`, `ghidra/mcp/README.md`, and `patches/README.md`. Make mapped code/data
adjustments in Ghidra and run BAG2CE_BuildCandidate to export and build.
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

## Local model (Qwen) drafts

A background worker decompiles queued functions with the local model qwen3.8-decomp. To queue one, drop
`{"addr": "0x8003564C"}` (or a .txt list of addresses) into `notes/qwen_queue/inbox/`. Read drafts in
`notes/qwen_out/` (`INDEX.md` lists them). Every draft is UNVERIFIED: check it before using it, and never
copy it into RESEARCH.md as Confirmed. Details: `notes/qwen_queue/README.md`; setup, tuning results and limits: `docs/LOCAL_LLM.md`.


## Qwen (local LLM) changes

Everything the local model writes is logged in `notes/qwen_out/CHANGES.md` (from the append-only
`CHANGES.jsonl`): time, source (queue job or Open WebUI chat), action, path, backup and diff
(`notes/qwen_out/diffs/`). Its drafts are in `notes/qwen_out/` (`INDEX.md`). New .md/.txt files it creates
start with a "Written by Qwen ... UNVERIFIED" comment. Treat all of it as unverified: check it in
Ghidra/DuckStation, move what holds into `docs/RESEARCH.md` or the right doc, then mark the entry reviewed by
adding `<id> <reviewer> <note>` to `notes/qwen_out/REVIEWED.txt`. Details: `docs/LOCAL_LLM.md`.
