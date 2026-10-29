# Dedicated CE submenu headings and transitions, 2026-10-23

Implemented the supplied `tweaks.tim`, `soundtrack.tim`, `debug.tim` and
`rivals.tim` as the corresponding menu headings in the single candidate.
The published disc was not changed.

## Behavior

- Tweaks, Soundtrack, Debug and Rivals have dedicated drawing and submenu IDs
  3, 4, 5 and 6. Main, Sound and Memory Card remain IDs 0, 1 and 2.
- Entry and Triangle/back queue the native panel flash. The destination changes
  at its peak; pad input is blocked until the flash completes. Parent cursors
  are restored, including Tweaks at main row 3 and Debug at main row 4.
- The existing packed controller retains settings, popups, Debug launch routing
  and the CHARACTER POOL integration. Its old main-page renderer is bypassed for
  the four CE submenus. The value column remains drawn by that controller.
- Headings use exact source palette/texel bytes, with only upload coordinates
  changed. The native scaled-quad helper draws each at 32 pixels high, preserving
  its proportions. Native panels, cursors and X/OK, Triangle/Exit prompts remain.
- A queued GP0 cache clear after a heading upload fixes the missing Rivals logo
  on return from the pool editor. Before that fix, a VRAM dump matched the source
  palette and texels while the heading was invisible. The round trip was repeated
  after the fix and the logo appeared.

## Implementation and preservation

`tools/build_options_menus.py` appends a larger DBI copy at the DF2 archive tail,
preserves all other entry offsets and the original initialized prefix, and keeps
the overlay's total initialized+BSS extent. It runs before Ghidra edits in
`tools/build.py`. Temporary asset-buffer references now use 800B0000.

The new Studio component is **CE Additions/Options/CE Options Menus**, initialized
at 800A0000..800A7FFF. Original Title/Options baselines and analysis were retained;
its locator now maps the original 59369-byte prefix. `overlay_region` maps the
new allocation. The packed component retains its original loader and reservation;
its edited compressed stream is 1456/1561 bytes.

Guarded Studio hooks: state-21 pointer at 8004F7CC; native dispatch call 80092890;
packed enter/back 8009E1F0/8009E220; six temporary-buffer address pairs. The native
overlay-loader frame constants at 8002A6C4/8002A778 increased from 0x15068 to
0x19068. The first expanded-overlay cold boot exposed the original stack-read
limit; subsequent cold boots passed with the increased frame. The generator
checks the sector-rounded read plus saved-register bound.

`menus_base.c` freezes the new component's initial baseline. Current reviewed
source is `tools/options_menus/menus.c`, imported as guarded Ghidra byte edits.
`--compile-edited` produces linked bytes for a reviewed import; source edits alone
do not update Studio. Do not overwrite a baseline. Nine functions/bridges are
named using `decomp/options/menus_annotations.json` and saved in Studio.

## Actual validation

- Built with `python tools/ce_build.py build --experiment frida` after exporting
  Studio edits. Several cold boots through native DuckStation MCP, no save states.
- Visually checked all four supplied headings, panels and selected rows. Checked
  Soundtrack US/JP and Rivals OFF/ON popups and cancellation.
- Recorded entry and back brightness/state samples in `runtime.json`. The source
  page remains active while brightness rises, then the destination appears and
  the flash falls to 180 and turns off. Samples are separate live reads, not
  frame-atomic snapshots.
- Checked nested Soundtrack/Rivals back navigation and saved main rows 3 and 4.
- Enabled RANDOM SELECT using ordinary pad inputs, entered CHARACTER POOL, then
  returned to Rivals row 2. Repeated after the cache fix and after restoring the
  control legend. The logo and prompts appeared. Restored RANDOM SELECT to OFF.
- Opened and exited native Sound and Memory Card on the final candidate.
- 23 `test_ce_ghidra.py` tests and 3 `test_options_menus.py` tests passed.
- `audit.py` checked all 113 mapped components against baseline+exported edits,
  normalizing only the already documented generated Frida texture payloads and
  checking packed code separately. Candidate receipt is copied into `audit.json`.
- Persistent card SHA256 stayed
  `d80b05369577b7238001419b00834ce5d74873559f1daee7f57f7e2fa2d06bd2` throughout.
  No card reset, replacement or emulator memory write was used.

Limitations: Debug Stage Select/Ending Viewer launches, song playback, actual
memory-card save/load and hardware execution were not retested here. The normal
`verified_candidate()` helper still rejects the pre-existing generated Frida
texture differences; the build's explicit texture reconciliation passes. The
separate audit above compares all other bytes exactly. The legacy CE popup growth
and held-button repeat behavior were not redesigned.

Evidence includes `tweaks_with_controls.png`, `soundtrack_controls.png`,
`final_debug.png`, `final_pool_return.png`, native-menu screenshots and
`runtime.json`. Earlier screenshots/log entries document intermediate failures.

## Follow-up: heading alignment

Changed the four custom headings from centered placement to X=48, matching the
native heading's left margin. Kept Y=20 and the existing 32-pixel height.
Updated the reviewed C source and imported the linked bytes through a guarded
Studio edit, retaining the frozen baseline and other edits. Rebuilt the candidate.
Cold-booted it and visually checked all four headings and back navigation.
Screenshots: `tweaks_left.png`, `soundtrack_left.png`, `rivals_left.png`,
`debug_left.png`. The 113-component preservation audit passed again. Card hash
remained unchanged; the published disc was not modified.
