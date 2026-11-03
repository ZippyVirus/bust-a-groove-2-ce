# Controller remapping

New PS1 implementation is C, compiled with the existing MIPS-I toolchain:

* `tools/options_menus/remapping.c`: Controller Remap under Tweaks, player
  selector, four shoulder rows, native animated dropdown, Reset to Default and
  automatic saving on exit with native memory-card saving and rollback on failure.
* `tools/options_menus/remap_input.c`: both per-controller timing-history rings.
* `tools/controller_remapping.py`: compiler/linker glue and guarded Studio import.

`raw/` contains the vanilla Main Executable Ghidra C exports inspected for this
feature, with addresses in filenames. These are analysis output, not enabled C
replacements. Ghidra's inferred types are not treated as proof of an ABI.
The recognizer's Normal/Mix special-button tables at 8004EDBC/8004EDC0 are
8/2 (R1/R2); Easy at 8004EDC4/8004EDC8 uses 32/64 (Circle/Cross).

The new menu source and generated symbol map are the source of truth for the
compiled additions. Current source-space allocation is CE Options Menus
800A2000..800A3EFF: code/data below 800A3600, Japanese selector TIM at
800A3600, two save-base pointer words at
800A37E0/4, resident helper hex transport at 800A3800. The supplied 252x25
Controller Remap TIM is byte-identical at 800A1000 (original copied to
`tools/assets/options/controller_remap.tim`). Retail command icons are at
800A7AC0, clear of independent code at 800A7A20..800A7AAF. Both assets are
compiled from `assets/remap_art.c` and guarded by the import receipt.
The original menu component baseline and its supplied logos remain unchanged.
The footer calls existing CE_MenuHelpSprite at 800A0100 with the same records,
dimensions and offsets as Tweaks. Its record pointers are eight bytes into
TimSprite, so that helper reads U/V at +6/+7, CLUT +0xC and tpage +0xE.
The custom cursor uses a complete TimSprite at 8009BFE8.
The P1/P2 selector uses the Japanese character-select arrow from JPN BUST2.BIN
archive child 15 / TIM child 5, with its original 12x12 texels and CLUT. The
right arrow is the horizontal reflection used by the retail selector. Its
24x12 atlas is at VRAM (960,304), CLUT (960,502), separate from the colored
gameplay command arrows. See `notes/controller_remap_players_20261028/japanese_arrows/`.

The final relink places the resident helper at 8004EDCC only after moving both
original command tables to their expanded homes. It installs a register-preserving
o32 call bridge at 800229FC after data-flow analysis, because the C target holds
table data before relocation. Studio retains the original table bytes and the original
history implementation. The helper's source is C and its compiled transport is
preserved as guarded Studio bytes, not regenerated over Studio on every build.

The expanded save's +0x3F/+0x40 stores P1's four mapping nibbles. Version 2 at
+0x91 enables separate P2 nibbles at +0x92/+0x93. Version 0/1 inherits P1 for P2.
Those two trailing bytes are serialized: native MemCard_Save (800239CC) copies
through the +0x80 tail word, remapped to +0x90 by save_block.py. LoadRecord copies
all 0x94 bytes for any nonzero version. No struct enlargement is required.
Pool schema 3 uses low two bits of +0x91 as its layout tag and the upper bits
for extra pool choices. Remap commits preserve this byte when its tag is 3;
input translation accepts the flagged versions as independent P1/P2 layouts.
The pool codec migrates a shared legacy P2 mapping before setting tag 3. See
`notes/rivals_roster_20261028/HANDOFF.md` and the compiled-code regression tests.
The original unlock, route, character-pool and ranking fields are preserved.
Values: 0 current default (L1/R2 Dodge, other shoulders native), 1 Unused, 2 Jammer, 3 Dodge, 4 Up, 5 Right,
6 Down, 7 Left, 8 Triangle, 9 Circle, 10 Cross, 11 Square. Jammer and Dodge
follow each controller's selected command mode. Raw menu/pause controls are
unchanged. The timing-history records are translated only in gameplay states
15/19/23; attract/demo state 11 remains unchanged.

Zero is not a dropdown choice. The menu displays the effective native action
for zero, including L1/R2 Dodge, and only Reset to Default writes zeros to the selected player's draft.
P1/P2 drafts remain independent while switching players. Triangle from the
closed menu commits both changed profiles before returning to Tweaks. An
unchanged exit does not write the card. Triangle inside a dropdown only closes
that dropdown. Reset is the last of six rows; there is no Apply row.
Automatic exit saving sets version 2, synchronizes sound settings like
the existing pool autosave and calls MemCard_ProbeRetry (80023D90) then
MemCard_SaveRetry (80023E3C). Success updates the Options working copy. Failure
restores the active profile/version/sound fields and retains the drafts in the
menu. Pressing Exit again retries. Success transitions to Tweaks automatically.
The extra save functions' Ghidra C exports are in `raw/`.

The expanded dropdown tracks the selected shoulder row at y=52/70/88/106.
Its 240x56 content area groups action text, direction icons and face icons in three
columns. Reset to Default is always drawn at y=182, below every dropdown,
including its extra 8px frame border on each side and during expansion.
The native opening animation and frame helper use
the same row-relative origin as the choices and their orange cursor. Left/Right
changes columns, preserving the visual row where possible.
The complete choice group is inset 8px beyond its earlier position, keeping
the orange cursor inside the native frame edge rather than on the border.

Run the normal `python tools/ce_build.py build --experiment community` after
guarded import/export. Never change `menus_base.c`, a component baseline, or
compatibility checks to make the feature build.

After changing either C source, run `python tools/controller_remapping.py --apply`,
export Studio with BAG2CE_ExportEdits, then run
`python -c "import sys;sys.path.insert(0,'tools');import controller_remapping as r;r.record_import()"`.
The committed `imported.json` pins both C source hashes and the source-space
allocation bytes. The normal build rejects stale source or independent allocation
changes until reconciled. Baselines are never regenerated by this workflow.

Shared campaign repair: the pre-existing autosave shim at Main 8002EF70..8B
overlaps the first two bytes of ROUTE_PRISTINE at 8002EF8A. The final relink now
maps that 68-byte backup to 8004F41C, in the vacated CharDanceBytes table. The
older 8004EF88 home cannot hold the enlarged per-player input helper; the long
table tail is owned by AddedStage_Load at 8004F18C..8004F24B. Its first two
bytes are recovered from the verified original route table, with a strict check
of all 66 remaining bytes and the known 6A A5 overlapping instruction halfword.
The autosave instructions and all Studio bytes remain intact. Main's reset copy
and Select Extension's pool comparison are both retargeted by data flow.

Shared linker repair: Main 8003FA5C's jump to 800A2124 belongs to Select
Extension. `relayout.MAIN_OVERLAY_ENTRIES` resolves it explicitly. The previous
proximity heuristic also followed CE Options Menus at the same numeric address
and added the BSS shift to unrelated C object-member loads, corrupting the
footer. The regression test follows a real global-base handoff through two
overlays at one address and checks that only Select's global load is retargeted.
