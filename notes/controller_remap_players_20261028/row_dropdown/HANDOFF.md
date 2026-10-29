# Dropdown follows selected shoulder row; Reset remains visible

2026-10-28 candidate SHA256:
`657427bebcd25420e9e1856b62fecdc8168d98dbea8800d9f134344eafdc17c6`.

The expanded dropdown's Y origin follows L1/L2/R1/R2 at 52/70/88/106.
The native animation, finished frame, choice labels/icons and orange cursor
use the same origin. Three compact columns group actions, directions and
face buttons. The first column has three choices, the others four; Left/Right
preserves the visual row where possible and clamps the shorter column.
Up/Down retains the existing sequential choice navigation.

Reset to Default is always rendered, including during popup opening. It is
now at y=182 with its cursor at y=180. The 240x56 content area has an additional
8px native frame border on every side, so the lowest frame ends at y=178,
clear of Reset. Save status/error text uses the vacant y=162 line when the
popup is closed. Saving on exit and all mappings remain unchanged.

Evidence for the frame extent: Ghidra decompilation of Title and Options
Options_DrawPopupFrame 80096990: fill starts at x+8/y+8, bottom corners are
at y+height+8 with height 8. Existing raw C is
decomp/options/raw/studio/80096990.c. The initial 64px content prototype
overlapped the R2 Reset line because its outer height was 80px. Its visual
check failed; the final 56px body explicitly accounts for the complete border.

C source: tools/options_menus/remapping.c. Current Ghidra functions:
CE_RemapUpdate 800A2338, CE_RemapPopup 800A2B60, CE_RemapDispatch 800A2C24.
Final raw C exports are decomp/controller_remapping/raw/row_dropdown_final_*;
the earlier row_dropdown_* exports describe the initial 64px prototype.
The guarded Studio import/export receipt and function metadata were preserved.

Final build: ce_build.py build --experiment community; mandatory 39 port
compatibility checks and exact relink verification passed. All 21 existing
compiled-MIPS remapping tests passed. The added geometry check executes each
row's opening and finished-frame path and checks the complete frame bounds,
including the native border. Directional choice bounds remain covered.

Native DuckStation cold-boot checks on this exact candidate: opened all four
shoulder dropdowns and checked their position, sizes and Left/Right navigation;
also checked P2 R2. Captured R2 partway through expansion and fully open.
All screenshots, including L1/L2/R1/R2 and r2_opening.png, were visually inspected:
Reset remains visible and separate from the frame. runtime.json records the
positions and growth samples. The persistent card hash and draft profiles
were unchanged. Candidate is running at normal speed on Controller Remap, P1.

No save states, card writes/reset/replacement or publication were used in this
layout check. The wrapper verified its normal OneDrive ROM copy. Autosave
round-trip, campaign/Debug/conditional-VS loading and full matches were not
repeated for this layout-only follow-up; preceding tests are in the parent
handoff and auto_exit/HANDOFF.md.
