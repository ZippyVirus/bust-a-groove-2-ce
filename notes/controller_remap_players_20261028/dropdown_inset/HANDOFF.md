# Move dropdown contents and cursor right

2026-10-28 candidate SHA256:
`482d5638d843afda25624990526985494424f2dd8e65b736c6552a1634e8eea7`.

Shifted the complete choice group 8px right in
tools/options_menus/remapping.c: column X origins 248/364/428 -> 256/372/436.
The orange cursor follows the same helper, so its first-column X is now 238,
inside the native frame's 8px edge at X=228. All labels and icons retain their
spacing within the group. The popup frame, row-dependent Y positions, Reset
visibility and automatic exit saving are unchanged.

Guarded C import/export and source receipt refreshed; original Studio edits
and baselines preserved. Function extents are unchanged. Current draw routine
is CE_RemapDispatch 800A2C24; raw Ghidra C export is
decomp/controller_remapping/raw/inset_800A2C24_CE_RemapDispatch.c.

ce_build.py build --experiment community passed mandatory 39 compatibility
tests and exact relink verification. All 21 existing compiled-MIPS remapping
tests passed after the build. The wrapper verified its normal OneDrive copy.

Cold-booted the candidate via native DuckStation and visually inspected the
cursor in the text, direction and face-button columns. Also checked R2's lower
dropdown against Reset to Default. Screenshots and runtime.json are alongside
this file. Card SHA256 and draft profiles were unchanged. Candidate remains
running on Controller Remap, P1, normal speed. No save states, card writes,
card reset/replacement or publication were used.

This is a horizontal inset adjustment. Autosave/cold-reload, animation and
campaign/Debug/conditional-VS loading checks were not repeated beyond this
menu visual check; preceding results are in the parent and sibling handoffs.
