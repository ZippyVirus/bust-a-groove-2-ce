# Art corrections and latest-candidate policy, 2026-10-24

Implemented the user's explicit follow-up, superseding the earlier blanket
Heat-portrait interpretation and routine publication preference.

Frida's custom source at tools/assets/frida/select_art.png is again converted
by frida_assets/select_art.py for her large character-select sprite. Restored
her prior Frida VS portrait on both sides. Heat remains Hamm's portrait fallback.
The custom composition, transparency and original source are preserved.

The attached hamm.tim is preserved verbatim at tools/assets/hamm/select_name.tim.
The build copies every supplied 176x50 texel and all 16 palette entries, without
redrawing or resampling the H. Only VRAM headers change, and the palette repeats
three times for the selector's command modes. Row 43 stores it at +0x4000,
leaving the existing Heat portrait at +0x5800 intact. Texture placement is
(896,458), 44 words by 50 rows, below native sheet 2's last row at y456.
The three CLUT rows occupy (944,508), 16 words by 3 rows in the gap between
the native sheet and the next texture page. Setup fills the fourth descriptor's
UV/CLUT/tpage fields after the native loader finishes, retaining its empty-name
sentinel. Select_NameLabels[19] is {0,202,176,50,3}. The C validator permits this
exact fourth-sheet use only for Hamm. No retail label is overwritten.

The four supplied Options submenu headings (Tweaks, Soundtrack, Debug, Rivals)
use RGB modulation 96 instead of 128, reducing brightness by 25%. Existing body
text already matched the retail menu and retains its shade. Compiled menus.c,
reviewed the three changed instructions at 800A04FC, 800A0500 and 800A0508,
then applied guarded old/new byte edits to CE Options Menus in live Ghidra and
saved it. The frozen menus_base.c and workspace baselines are unchanged.

C sync initially rejected the previously installed Hamm Xa_Play trampoline.
Reconciled that binding with strict pins on its baseline SHA, full entry bytes
and complete 40-byte helper, preserving the Hamm stage track-27 route. Tests
verify that changed entry or helper bytes are still rejected. No baseline or
existing analysis was reset. The old C table tests also assumed the initial
grid forever; updated their merge fixtures to the current compiled tables and
their compiler round-trip expectation to the reviewed import receipt.

Studio C sync imported one guarded table region and exported existing edits.
Studio BuildCandidate job a1968aa6-0058-42e1-ba9a-3072561e5a3c completed through
tools/ce_build.py, using the preserved Studio profile. The first bare wrapper
attempt refused a mismatched profile before building, as intended. Candidate
disc SHA-256: 64a74e46cdf422ea07418af1a928f6f377ee3e77f1feae5633e6ec8ee38b0c96.
Verified the disc/CUE digests against BUILD.json, the exported edits digest
against its receipt, and the C inputs against their import receipt.

Validation this turn:

- 63 tests passed: Hamm integration 6; custom Frida conversion 2; Ghidra bridge
  23; Options allocation/assets 3; C tables 13; MIPS compiler/ownership 16.
- Cold-booted candidate through native DuckStation MCP at port 2346. Reached
  Frida and the immediately following Hamm using ordinary controller input.
  Inspected the actual screenshots frida.png and hamm.png. Frida shows the
  custom art, Hamm shows the supplied lettering and Heat fallback portrait.
- Navigated normally through all four Options submenus and inspected darker
  headings. Captures: tweaks.png, soundtrack.png, rivals.png, debug.png.
- Refreshed DuckStation's game list. Verified candidate title is now
  "Bust A Groove 2 CE (Latest - Candidate)" and published title is
  "Bust A Groove 2 CE (Published Snapshot)". Updated BUILD_WORKFLOW.md,
  AGENTS.md and build messages so future work leaves candidate as latest.
- Cold-booted candidate again after the refresh and rechecked both select
  images. Left it running at Hamm's slot, speed 1, with no held inputs or
  runtime taints. final_validation.json records mounted path, valid persistent
  BAG2CE.mcd with BASLUS-01159 present, and candidate digest.

The native MCP session sometimes expires during boot. Also, closing a short
session before a scheduled release executes can leave its button held. The
local runtime helper now keeps the pad session open until a two-frame release
finishes, with an explicit release before cleanup. Early failed navigation
attempts were controller/session issues, not evidence about the new assets.

Limitations: visual checks cover P1 selection and the four Options submenus.
This turn did not repeat full matches, P2 selection or all three command modes.
The earlier Hamm gameplay/stage tests remain documented in notes/HAMM_PORT.md.
No save state was loaded, RAM patched, card reset/replaced, or original disc /
extracted input modified. No publication was performed; the published snapshot
remains the older version by design. Always open candidate for the latest.
