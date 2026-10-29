# Options dropdown opening and Soundtrack alignment, 2026-10-27

Candidate only. Built with `python tools/ce_build.py build --experiment community`.
Final disc SHA256: `cb0fe9d37e1c7d278473c92e3d5a240210d7042321178b6de3ceb6f3f1d608f7`.
The mandatory compatibility gate passed its 39 tests and Frida/Hamm checks.

## Changes

- `tools/options_menus/menus.c` supplies `CE_MenuPopupHook`, calling the native
  popup dispatcher first and then the enabled native C opening routine at
  800951E8 for CE dropdowns. It uses Vibration's armed phase, width step 8,
  height step 2 and 42x10 target. Choices and input wait until opening finishes.
- Soundtrack rows now draw at Y=62/90/118/146 instead of 90/118/146/174.
  Direct labels, packed labels/values, cursor and popup share the 28-pixel
  offset. Logical row IDs, setting bits and navigation bounds stay intact.
- Title/Options 80092864 calls the extension at the original pre-panel phase.
  The previous resident hook at 8002EE84 is preserved but bypassed. The packed
  payload has CHARACTER POOL revisions, so its current addresses differ from
  `build_debug_menu.generate()`'s original symbol addresses. Normal text callers
  at 8009E3E0/E408/E500 route to `CE_MenuText`; the shade-aware entry at
  8009E548 is untouched. Choice-text gating is at 8009E390..E39C.
- All changes were guarded Studio transactions, saved and exported. No
  component baseline, original disc, extracted input or existing art changed.
  `menus_base.c` remains frozen. Extra linker bindings do not alter its bytes.

`import_plan.json` and `text_timing_plan.json` record the guarded imports.
`import_popup.py` records the combined import against the original code snapshot;
it is intentionally a one-time migration, not an idempotent build action.
Future C changes must reconcile the current exported bytes and update all
external calls if linked addresses move. `audit.json` checks the reviewed source
against the exported code and all packed differences against these plans.

## Runtime evidence

Cold boots of the final candidate, native DuckStation MCP at port 2346:

- `growth.json`: all four Soundtrack rows and Random Select, including reopen,
  grow through 0x0, 8x2, 16x4, 24x6, 32x8, 40x10, 42x10. Vibration uses the
  same intermediate dimensions. Initial per-frame samples can contain the
  previous popup's resting dimensions before the new press is processed.
- Screenshots `soundtrack_top.png`, `comet_05.png`, `comet_13.png`,
  `kelly_13.png` and `random_select_13.png` show top alignment, intermediate
  growth without premature choices, expanded choices, cursor and bottom-row
  geometry. All four Soundtrack popup cancellations and return navigation passed.
- `settings.json`: native SOUND's 86x10 popup still grows normally. Soundtrack
  confirmation toggles the correct bit, cancellation preserves it, and a second
  confirmation restores it. Random Select ON/OFF also round-trips to the
  original setting. Before and after CE setting bytes are both 0. The final
  emulator status confirms candidate running at normal speed on Options with
  the persistent card mounted. Its SHA256 still matches the hash below.
- `heat_campaign.json` and `frida_campaign.json`: ordinary ONE PLAYER selection
  and gameplay, game type 1, packed identities 00/01 and 40/01 respectively.
- `debug_stage_select.json`: controller-1 sequential player/opponent selection,
  stage 0 and gameplay reached, track 0.
- `hamm_conditional_vs.json`: cold boot, native loader-entry breakpoint, then
  only game type set to 2. Packed identity 80/01 and post-load intro/controller
  phase reached. With one controller this remains waiting, track -1. This is
  conditional loader coverage, not a played two-controller VS match.

`runtime.py`, `loading.py` and `settings.py` use current relinked BSS translation
for old resident symbols. No emulator save states were loaded. Popup/menu and
ordinary campaign/debug checks use pad input and reads only; conditional VS
explicitly writes the game-type field at the loader entry as described above.

## Iteration notes and limits

The first harness used pre-relink BSS addresses and ran past the title while
waiting for the wrong state. The corrected harness translates resident BSS by
0x14A0. Native Vibration closes with Cross; Triangle is not its cancel control.
An initial MIPS text gate incorrectly copied v0 in the call delay slot, causing
premature choices. The final gate tests v0 after return; final screenshots and
growth logs were rerun after the corrected build.

An exploratory CHARACTER POOL return check sent inputs before its loading
finished. That run was abandoned by cold boot, without saving; the persistent
card hash remained `d80b05369577b7238001419b00834ce5d74873559f1daee7f57f7e2fa2d06bd2`.
`character_pool.png` and `settings_current.png` are exploratory captures, not
evidence of a completed pool-return test. Full matches, song-version playback,
hardware execution and CHARACTER POOL save/return are not covered by this UI pass.
No publication or memory-card replacement/reset was performed.
