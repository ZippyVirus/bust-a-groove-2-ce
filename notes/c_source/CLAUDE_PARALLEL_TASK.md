# Parallel task for Claude: verify selection flow and special-hook interfaces

Work in `C:\Bust a Groove 2 CE`. Codex is continuing the C-to-PS1 compiler,
rendering-function integration, candidate builds and DuckStation testing.
Your independent task is to prepare the remaining flow/hook functions for
integration, with evidence rather than accepting the readable C as correct.

Read AGENTS.md, docs/BUILD_WORKFLOW.md, docs/GHIDRA_WORKFLOW.md,
docs/C_SOURCE_WORKFLOW.md and notes/c_source/EXPANDED_HANDOFF.md first.
At task creation fourteen select-related public C functions entered the candidate.
Codex is expanding the rendering set to twenty-two; inspect the current receipt
for the exact list. Your flow/hook review remains separate from that work.

## Ownership and coordination

Write only under `notes/c_source/claude_flow_review/`. Do not edit compiler
tools, readable build inputs, annotations, exported edits, baselines or Ghidra
program bytes. Do not build, publish, boot, pause or otherwise control
DuckStation while Codex is using it. Do not change the active Ghidra program.
Use existing raw/linked exports, baseline copies, generators and offline
instruction inspection. Record source hashes so later concurrent changes can
be detected. Preserve all existing work; do not clean the shared working tree.

## Deliverables

1. `REVIEW.md`: an evidence-backed review of the fourteen functions in
   `decomp/character_select/readable/character_select/select_flow.c`.
   Prioritize CharacterSelect_Init/Update, SelectCursors_Setup,
   SelectState_Choosing, SelectState_StageSelect and SelectState_ExitFade.
   For each: entry, true contiguous byte range, callers (including pointers),
   argument/return ABI, dependencies, reconstruction discrepancies, original
   slot budget, and proposed runtime tests. Distinguish verified instructions
   from inferred purpose and untested equivalence. Identify every branch/call
   into the middle of a routine that would obstruct in-place replacement.
2. `HOOK_ABIS.md`: trace the complete selection exit/loading chains through
   CE_DebugPractice_Finish, Frida_Select_PreserveCostume,
   CE_LoadStagePickerThenMusic, CE_Picker_Finalize and
   CE_Select_StoreFixup_Range. Establish live registers, stack ownership,
   delay-slot effects, fixed continuations and eventual return address.
   Propose either a normal C interface for the complete operation or a minimal
   assembly adapter. Do not bind an interior continuation as an ordinary C
   function. StagePreview_Upload has already been replaced as a complete C
   routine; its old picker fragment is bypassed.
3. Put any corrected function bodies or proposed adapters in this notes folder
   as reviewable proposals, with a diff and precise reasons for each change.
   Do not copy them into the real build inputs yet.
4. `READY.json`: list recommended next functions, required absolute bindings,
   byte budgets, hazards, confidence and outstanding checks. Report conflicts
   or unknowns honestly rather than marking a function ready from syntax alone.

Useful sources: decomp/character_select/{annotations.json,raw/linked,raw/external},
readable/external/ce_external_hooks.c, ghidra/assembly/frida_runtime.s,
ghidra/assembly/frida_select_costumes.s, tools/build_stage_select.py,
tools/build_debug_stage_select.py, and the preserved Ghidra component mappings.
The Qwen drafts are retired and must not be used as evidence.

Return a concise summary identifying which functions are ready for Codex to
integrate, which need corrected C/adapters, and the paths to your evidence.
