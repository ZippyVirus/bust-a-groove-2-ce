# PS1 C function build handoff

Historical six-helper milestone. Current implementation and evidence:
`EXPANDED_HANDOFF.md` (fourteen public functions, same day).

Date: 2026-10-22, America/Chicago.

## Delivered scope

`Build Edited C.cmd`, VS Code Ctrl+Shift+B, and `python tools/ce_c.py build`
now compile real PS1 function bodies, import their bytes into the existing
BAG2CE_Studio programs, export guarded edits and build the single candidate.
No publication was performed. The Studio profile still includes `frida`.

The official PSn00bSDK v0.24 Windows compiler-only archive was downloaded into
`tools/toolchains/` and extracted into `psn00bsdk-0.24/`. GCC reports 12.3.0.
Network access was verified in this session, rather than assumed unavailable.
Archive SHA256:
`51df48145d5ef4b396d3932b72ccba538cc605c7c7745b32c58c277aa00523c5`.
This is a recorded download hash, not an independently signed upstream digest.

`tools/ce_c_functions.py` compiles all ten function-source files as MIPS-I/o32,
soft-float, no PIC/abicalls, `-G0`. It links only six reviewed ordinary entries:

- `IconGroup_SetPosition` at original entry `80092218`.
- `IconGrid_ClearCursorBits` at `800920E0`.
- `Cursor_MarkIcon` at `80092084`.
- `Motion_AccelToward` at `80095FC0`.
- `Motion_EaseToward` at `8009602C`.
- `Motion_DecayVelocity` at `8009606C`.

The actual editable bodies remain in `readable/character_select/select_grid.c`
and `select_draw_helpers.c`. The prototype header is now a persistent input at
`decomp/character_select/c_build/function_prototypes.h`; declarations are not
linker bindings or ABI proof. Other function bodies are diagnostic inputs only.
Every build prints the integration allowlist explicitly.

Original entries become eight-byte `j compiled_address; nop` hooks. The six
compiled bodies occupy 388 bytes in Select Extension's existing 512-byte
reservation at `800A2600..800A27FF`. It is after the existing thunks, before
the tables, and loaded with entry 40 before the helpers execute. The linker
and ELF checks reject overflow, extra allocations, BSS/data, unknown globals,
unresolved calls/relocations, PIC and non-MIPS-I/o32 output. No external function
addresses are currently bound. Shrinking code clears the whole reserved tail.

Initial imports require preserved baseline bytes or the exact desired result.
Later imports require the previous C receipt or desired result. Conflicting
Ghidra edits and references into the replaced entry instructions stop import.
Changing/removing the region set requires explicit reconciliation rather than
silently leaving old hooks. Source changes during compilation abort the plan.

`BUILD.json` records source hashes, toolchain version/hash/flags, linked ELF
hash, placement bytes and symbol addresses. Final sources, applied receipt and
candidate provenance were checked for agreement. Generated compiler artifacts
are in `BAG2_build/generated/c_source/functions/` (ELF, map, disassembly, binary).

Ghidra required instruction definitions to be cleared before replacing code.
The first attempt rolled back without accepting a receipt. Code-only ranges
now have their definitions cleared and are disassembled again. Existing named
functions and unrelated analysis remain. A later export found GhidraScript's
outer transaction prevented saving the active program. The exporter now exports
live bytes and defers that program's save; affected programs were saved through
MCP after the job ended. No workspace reimport or baseline regeneration occurred.

## Actual verification

- The original body cold-booted to ordinary 1P character select at Y=44.
  `function_baseline.json` and `.png` record that test.
- A real source edit changed `origin->y = y` to `origin->y = (s16)(y + 8)`.
  It compiled, imported through Ghidra, packed into the candidate and cold-booted
  to Y=52. A breakpoint at `800A2600` intercepted the compiled function reached
  from the original caller. All seven code/hook regions in live RAM matched
  the candidate receipt. See `function_y52_demo.json` and `.png`.
- The source was restored byte-for-byte, rebuilt, and cold-booted at Y=44.
  Its SHA256 matches `select_grid.before_function_demo.c.txt`:
  `e11d3d81a4a06c32c8bcc7f12847969adab2cbf788fa486f3f1d7b7c48f00711`.
- `step_out` stops on `jr ra`, before its delay slot. The baseline/demo/first
  restored evidence's `return_registers` field therefore records the return
  instruction, not an already completed return. Final instrumentation explicitly
  stepped through the return and delay slot. `function_final_abi.json` verifies
  PC=`8008F984`, v0=1, unchanged sp/gp/fp/s0..s7, and origin=(388,44).
- Final P1 navigation Right, Down, Left, Up produced object indices 2,10,3,0.
  At every step exactly the current icon had P1's cursor bit, exercising the
  compiled clear/mark functions. Cross entered command mode (state 2); another
  Cross committed the selection and left the select overlay for state 15.
  Characters were Heat (0) versus Kitty-N (7), stage 7. The initial bounded smoke
  loop pressed Start repeatedly, so its final screenshot shows the match pause
  menu. It proves match loading, not a completed song. See
  `function_navigation.json`, `function_navigation.png`, `function_match_smoke.png`.
  One subsequent Start press dismissed the game pause menu. The emulator was
  paused again during actual gameplay; `function_match_running.png` visually
  confirms Heat versus Kitty-N with active dance commands and scores. The final
  emulator state is paused on this restored candidate's match. No song was completed.
- The native endpoint was initially offline and became available after the user
  restored DuckStation. All runtime tests used native MCP, cold boots and input.
  No old save state, cheat, injected executable, or RAM/code write was used.
- The persistent card remained at `BAG2_build/memorycards/BAG2CE.mcd`, valid,
  containing `BASLUS-01159`. It was never reset/replaced.
- `function_preservation.json` compares initial exported edits (clean HEAD at
  session start) with final exports. There are no changes outside the seven
  owned regions in the two select programs; other five component exports match.
- The existing CE suite passed 36 tests, then the added region-removal guard
  brought coverage to 37 distinct tests. The final function test run passed
  all 8 function tests. Negative tests intentionally produce one undefined-symbol
  linker diagnostic. Existing `build.py` file-handle ResourceWarnings occurred
  in patchset tests; they did not fail the tests. `git diff --check` passed for
  the changed tracked workflow files.

## Limits and next work

This delivers genuine function-body editing for six helpers, not replacement
of the entire character-select reconstruction. Compilation of the remaining
functions proves only that GCC accepts their C. Their behavior, dependencies,
allocation and ABI still need review before enabling additional roots.

The five special jump-entry hooks retain their existing assembly. In particular,
`StagePreview_UploadRetailPath` remains unbound and must not become an ordinary
C call to an interior instruction. Future expansion needs assembly adapters or
restructured complete routines, plus checked symbol bindings and additional
allocation. Do not increase the 512-byte reservation into tables to make it fit.

P2 input, VS/Debug Practice/Dance View, stage-picker paths, all six helpers over
their full argument ranges, a completed song and original/recompiled behavioral
equivalence have not been verified. No claim of exhaustive correctness is made.
The existing editable tables still use Clang's data-only i386 object backend;
only MIPS code from the separate function compiler enters executable regions.

The candidate remains `BAG2_build/candidate/BAG2CE_USA.cue`. Published disc bytes
were not changed. Follow the normal test/publish policy before promoting it.
Final disc BIN SHA256:
`24154d94f82a6a7443a7d84f0ef435e1fa20fa3f09220b1f9faf21b479e7b7c2`.
