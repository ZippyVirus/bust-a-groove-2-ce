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
