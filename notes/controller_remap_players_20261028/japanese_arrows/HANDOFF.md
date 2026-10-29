# Japanese yellow P1/P2 selector arrows

2026-10-28. Latest candidate disc SHA256:
`8da8f145b7af7fb3e8efa02a3a6022cb62138b0618f75f285f7b9c24fc873a25`.
Built with `python tools/ce_build.py build --experiment community`, with the
mandatory 39 compatibility tests and exact relink verification passing.
All 17 existing compiled-MIPS remapping tests passed after this build.

The P1/P2 selector now draws the original Japanese BAG2 character-select arrow:
`extracted/JPN/BUST2.BIN`, archive child 15, TIM child 5. The original asset is
12x12, with pixels at VRAM (534,424), CLUT (512,486). An immutable copy is at
`tools/assets/options/japanese_selector_arrow.tim`. `provenance.json` records
the source/archive/TIM hashes. Original extracted files were only read.

`decomp/controller_remapping/assets/remap_art.c` contains a 208-byte 24x12 TIM:
original left arrow and horizontally reflected right arrow, with the exact
native CLUT. It is compiled and imported at CE Options Menus 800A3600, within
the existing guarded allocation. Code is bounded below this address. Uploaded
pixels (960,304), CLUT (960,502) do not overlap resident retail UI or the other
remap assets; `vram_check.json` records the check. The final linked TIM was
verified byte-identical to the C asset, and both indexed crops/CLUT were checked
against the Japanese original. The dropdown's colored gameplay arrows are
unchanged.

`tools/options_menus/remapping.c` uploads the selector TIM on entry, draws
12x12 arrows at (288,62)/(350,62), and retains existing P1/P2 switching. Current
source-space functions: CE_RemapUpdate 800A2338, CE_RemapPopup 800A2B04,
CE_RemapDispatch 800A2BB4. Ghidra function extents were updated from the exact
ELF symbols and saved. Raw C exports for the new update/draw routines are in
`decomp/controller_remapping/raw/jp_arrows_*`. Studio edits and analysis were
preserved; no baseline was regenerated.

Native DuckStation cold-boot checks passed: P1 -> P2 -> P1 with Right/Left,
expanded dropdown, Triangle back, exit to Tweaks and reopen. `p1.png`, `p2.png`,
`dropdown.png` and `final_menu.png` were visually inspected. `runtime.json`
records the observations and unchanged persistent card SHA256. No save states
or memory-card writes/replacement were used. Candidate remains running at
normal speed on Controller Remap, P1 selected. The wrapper verified its normal
OneDrive ROM copy; no publication was requested.

This was a selector-art change. Campaign/Debug/conditional-VS loading and actual
Apply persistence were checked on the immediately preceding implementation,
documented in the parent handoff; those runtime checks were not repeated for
this artwork-only follow-up. No loader or input-mapping logic changed.
