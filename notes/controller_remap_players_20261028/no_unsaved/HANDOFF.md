# Remove the UNSAVED label

2026-10-28. Candidate disc SHA256:
`37cb14b5487fb2c828d121a117a5dc8161e70504821e234fd32b886e61a675eb`.

Removed the UNSAVED draw call and its now-unused dirty helper from
tools/options_menus/remapping.c. Pending drafts, Reset to Default, Apply and
the native save result messages retain their previous behavior. The guarded
C import/export receipt and Ghidra function extents were refreshed and saved.
The current draw routine's Ghidra C export is
decomp/controller_remapping/raw/no_unsaved_800A2BB0_CE_RemapDispatch.c.

Built through ce_build.py with the existing community experiment: mandatory
39 compatibility checks and exact relink verification passed. All 17 existing
compiled-MIPS remapping tests passed after the build.

Cold-booted the candidate in native DuckStation, changed an L1 draft, selected
Reset to Default's row and visually checked changed_mapping_reset_row.png:
the UNSAVED text is absent. Exited without applying, reopened and confirmed
the original draft was restored. Persistent card SHA256 was unchanged.
runtime.json records the checks. Candidate remains on Controller Remap, P1.
No save states or card reset/replacement were used. No publication requested.
Campaign/Debug/conditional-VS runtime loading was not repeated for this label
removal; the earlier checks are in the parent handoff.
