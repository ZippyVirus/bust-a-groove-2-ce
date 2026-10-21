# Shared instructions for Codex and Claude

Read `docs/BUILD_WORKFLOW.md` before building or booting CE.
Use the project's `BAG2_build` folder as the only disc output root. Do not
create more sibling build folders. Use its single `candidate` subdirectory for
work in progress. The top-level `BAG2CE_USA.cue` is the current published CE
disc; publishing moves the previous one into `BAG2_build/archive/`.

Generate and build with `python tools/ce_build.py build`. Cold-boot and test
the candidate through native DuckStation MCP at `http://127.0.0.1:2346/mcp`.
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
workflow for adjustments within already mapped components.

## Reusable development tools

Use the existing BAG2 Lettering Studio as the starting point for additional
Bust a Groove 2 CE development tools. Its source template is
`tools/font_assets/text_studio.html`; the generated site is
`BAG2_build/generated/typeface/BAG2_Lettering_Studio.html`.
The local preview is `http://127.0.0.1:8765/BAG2_Lettering_Studio.html`
when its preview server is running.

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
