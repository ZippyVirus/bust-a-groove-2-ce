# Yellow battle names and Mix input feedback, 2026-11-04

Status: source implemented and MIPS-tested; guarded Studio import, disc build,
native cold-boot validation and canonical integration remain pending. NOT a
completed playable-candidate handoff and NOT ready for automatic integration.

Base: b0e9003, branch codex/hud-names-mix-20261104.
Worktree: C:/workspace/hud-names-mix-20261104.
Owned scope: timing_display.c, tools/timing_display.py, focused HUD tests,
original input-reader analysis comment and name-table annotation.

## Changes and evidence

- Game Flow NameLabel_ClutRowByMode at prelink 8009EBFC changes the first three
  entries from retail {5,12,7} to {5,5,5}. Row 5 is the original yellow name
  palette; blue hints continue to use row 12 independently. This deliberately
  gives all three modes yellow names, as requested. The fourth byte is untouched.
  The asset generator never changed the name palette itself.
- CE_TimingRead snapshots native steps_entered before PadJudge_ReadBar. Mix face
  buttons are masked from display feedback unless the entry steps were already
  complete, or native matching completed entry AND final in this sampled batch.
  Finishing only the last command entry does not show a timing marker. The
  native matcher and judgment are unchanged. Shoulder masks and Easy/Normal
  feedback are unchanged.
- Progress is native aggregate progress, not a new per-event command matcher.
  Conservatively, if entry completion and a too-early final attempt both occur
  inside one sampled batch, that attempt is suppressed unless native matching
  recognizes a completed final. Native validation must cover frame batching.
- Reviewed existing readable PadJudge_ReadBar and CountCommandSteps; timestamp
  writes are independent of command completion. Added an original-behavior
  explanation to pad_input.c and refreshed both Main Executable context packs.
- Five 8-byte tail-call roots now occupy their original entry directly instead
  of having a redundant jump/nop in front. Linker checks root addresses and
  every original slot size. Code/data plus veneers: 10476/10484 reviewed bytes.
  No new reservation, expanded allocation, gate bypass or baseline reset.

## Verification

python -m unittest discover -s tools -p test_timing_display.py
49 tests pass, including native GPU packet differential tests and new both-side
checks for yellow name CLUTs and Mix entry/final/shoulder display gating.
Tests isolate the native input reader with controlled before/after progress;
they do not claim full-game native input validation.
Compiler scratch for tests is isolated by worktree under BAG2_build/tests/timing-mips.
A guarded import plan was generated successfully but was NOT applied.
No emulator controlled, no card writes, no disc build/publication/push.

## Integration dependency

The shared registry select-1p-c-20261104 still lists select1p as working, with
worktree C:/workspace/select-1p-c-20261104. Its native runtime process PID 14092
has candidate on its command line. Canonical Studio is shared. Preserve that
client and obtain explicit Studio/emulator ownership before import/build.
Do not infer completion from silence or a paused process.

Once ownership is available, reconcile current canonical exports, guarded-import
this timing C and its data-only CLUT edit, refresh/import annotations, export
without losing the select client's changes, and build using ce_build.py.
Cold-boot and verify both dancers in ordinary campaign and VS, all command modes,
Mix entry presses (including last entry), early/final timing presses, batched
input, stock/score packets and unchanged blue/red action hints. Run mandatory
port, widescreen and Options gates. Final combined candidate and sealed handoff
are still required. Do not mark this source-only handoff complete.
