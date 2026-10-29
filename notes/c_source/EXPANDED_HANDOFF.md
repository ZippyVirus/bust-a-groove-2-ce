# Expanded C function build handoff

Historical fourteen-function milestone. Current rendering expansion and evidence:
`RENDER_HANDOFF.md` (twenty-two public functions, same day).

Date: 2026-10-22, America/Chicago.

## Current implementation

The existing launcher, VS Code task and `python tools/ce_c.py build` now link
fourteen public C functions. All ten readable function translation units still
compile for diagnostics. Remaining definitions are not implicitly enabled.

The earlier six relocated helpers are unchanged. Added complete in-place
replacements and maximum original instruction ranges are:

- Portrait_Upload: `80092100`, 184 bytes.
- CharacterCursor_Init: `80092228`, 76 bytes.
- IconGrid_Initialize: `80092274`, 1088 bytes, including its local `link_for`.
- CharacterSelect_LoadUnlocks: `800926B4`, 360 bytes.
- SelectMusic_Start: `80092928`, 96 bytes.
- Profile_FormatText: `80093D90`, 544 bytes.
- FormatDecimal: `80094774`, 324 bytes.

New `StagePreview_Upload` replaces the complete callable function through an
eight-byte jump at `800921B8` to `800A2200`. Its 172-byte body occupies a separate
checked 512-byte zero-padding reservation ending before `800A2400`'s thunks.
This implements both preview paths with an ordinary o32 frame. It bypasses
the assembly picker preview fragment; it does not bind or call the interior
`StagePreview_UploadRetailPath`. Frida's TIM still comes from entry 43.

The linker now places code in named sections, rejects per-slot/reservation
overflow and unexpected allocations, and pads each entire owned range with
NOPs. Final ELF validation checks MIPS-I/o32 flags including rejection of
MIPS16/ABI2 flags, section addresses, symbol ownership, reviewed local helpers,
and exact absolute symbol values. One intermediate attempt named a code
section `.rel.*`; GNU ld classified it as a relocation section, which the
validator rejected before import. Code sections now use `.code.*`.

Sixteen explicit bindings cover nine ordinary retail routines and seven
sprite/table/string ranges. Functions are LoadImage, LoadImage2, strncpy,
strlen, Xa_Stop, Xa_Update, Xa_SeekFile, Xa_ApplyTrackVolume and Xa_Play. Each
target must fit its preserved Studio component. Retail entry bytes must match
the baseline. Live bytes of all bindings are rechecked before any import;
binding ranges are not written. Used addresses and bytes are in the receipt.
These guards establish placement and entry consistency, not full callee proofs.

The region merge permits additive expansion while retaining every previously
owned range and its guard. Removing/moving old regions requires reconciliation.
Two reviewed existing Ghidra edits have exact original/edited byte guards on
first ownership: grid X -94 -> -92, and stage preview's jump to `800A8000`.
Any other edit in those ranges conflicts. No baseline, reference snapshot or
workspace program was regenerated/reimported to make this work.

The original grid initializer read outside its table/row at screen edges,
then overwrote those edge results with zero. The C now guards those reads.
For the validated 1..24 grid permutation, final links and positions match the
prior implementation. Permanent X edits belong in its `k = -92` source loop.
The old Ghidra helper's `center` option will fail its instruction precondition
inside this replaced body; the Y setters in the original callers still work.

## Runtime evidence

All validation used native DuckStation MCP, cold boots and normal controller
input. Breakpoints/steps/readbacks did not inject RAM/code, load old save states
or apply cheats. No publication occurred.

- `expanded_baseline.json`: the thirteen-function intermediate candidate
  cold-booted to ordinary 1P select. Every code region matched its disc receipt.
- `expanded_checks.json`: the final fourteen-function candidate's initial grid
  and P1/P2 cursor records match the previous six-helper build byte-for-byte.
  Unlock/stage masks match the loaded save flags. XA track is 13. A controller
  traversal reached all 24 cells; every displayed profile string matched its
  data, including unknown values, weight decimal handling and special units.
  The traversal exercised the new grid, cursor init, portrait, profile and
  decimal routines. Frida's portrait was captured in `expanded_frida.png`.
- `expanded_age21_demo.json` and `.png`: a real source edit in
  Profile_FormatText changed `FormatDecimal(p->age,...)` to `p->age + 1`.
  After compile/import/build/cold boot, Heat's displayed age was 21 while the
  unchanged source table held 20. The edit was restored and rebuilt.
- `expanded_final.json` and `.png`: the restored final candidate cold-booted
  at Y=44 with Heat age 20 and matching live code. The return from the original
  six-helper C entry still had v0=1, the original return PC and preserved
  sp/gp/fp/s0..s7.
- `expanded_preview.json`: a separate final-candidate cold boot entered
  Debug Practice (game type 3). The new C preview function was intercepted for
  retail stage 0 and Frida stage 13. Both returned v0=1 to their actual callers
  (`800904B0` and `800916CC`) with unchanged sp/gp/fp/s0..s7.
  Actual VRAM pixel and palette words matched source data byte-for-byte for
  both stages. Pixel destination rectangle was `(640,256,93,60)` VRAM words;
  palette destination was `(512,511,256,1)`. Frida source pointers were
  `800A9220` and `800A9014`. Retail sources were resolved from its sprite record.
  Screenshots: `expanded_stage_0.png`, `expanded_stage_13.png`.
- `expanded_preservation.json`: compared final exports with
  `expanded_pre_edits.json`, captured before this expansion. No byte differences
  exist outside the sixteen owned code ranges in Main Executable, Character
  Select and Select Extension. Other component exports match exactly. Main
  Executable bytes were not changed. Existing grid/profile/portrait data and
  other Ghidra edits remain intact.
- `expanded_tests.log`: 43 automated tests passed. These include real MIPS
  compiler/linker runs, size overflows, unresolved calls, rejecting an ordinary
  call to the analysis placeholder, rejecting moved absolute bindings,
  preserving existing code ownership and guarding reviewed/unreviewed grid
  edits. Expected negative linker errors and existing build.py ResourceWarnings
  appear in the log. Workflow diffs passed `git diff --check`; changed Python
  sources also passed parsing.

The persistent card remains valid at `BAG2_build/memorycards/BAG2CE.mcd`, with
`BASLUS-01159` present. It was never reset or replaced. Ghidra programs were
saved after the import jobs, including the active program whose save must wait
for GhidraScript's outer transaction to finish.

## Current result and limits

Candidate: `BAG2_build/candidate/BAG2CE_USA.cue`, with the existing frida profile.
Final BIN SHA256:
`f561cb097fd916709f456e6d736578cee5bf224723d89a0e7925adbf083d1a0a`.
Applied receipt, C input hashes and candidate provenance agree. Final emulator
state is paused on ordinary 1P character select, restored to Heat after the
24-cell traversal. The published disc was not changed.

This is still a partial function migration. Drawing, per-frame flow, cursor
input/commit routines, loading wrappers and the other special hooks retain
their existing implementation. Remaining C definitions are diagnostic only.
The old preview fragment retains its assembly bytes but is bypassed.
CE_DebugPractice_Finish, CE_Picker_Finalize, Frida_Select_PreserveCostume and
CE_LoadStagePickerThenMusic still execute as assembly with their existing
continuation conventions.

P2 input, VS/challenger layouts, Dance View unlock filtering, random-stage
selection, all possible function arguments and a completed song were not tested
for this expanded candidate. The prior six-helper build's match smoke test
does not establish match coverage for this expanded build. Full behavior
equivalence remains unproven. Next replacements require the same caller/ABI,
dependency, slot and runtime review; compilation alone is insufficient.
