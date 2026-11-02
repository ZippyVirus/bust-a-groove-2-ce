# Widescreen sprite and Options styling follow-up, 2026-11-02

## Result and ownership

Native DuckStation MCP **http://127.0.0.1:2346/mcp** is this task's client.
The user explicitly authorized that already-open client. No input, reset,
shutdown or setting change was sent to Claude's active Heat-port client 2351.
That client mounts the shared candidate, preventing replacement of its BIN.
Do not stop it or treat silence as completion.

The verified playable test image is
`BAG2_build/tests/widescreen-followup-20261102/BAG2CE_USA.cue`.
BIN SHA256: `aa0ae8cdf7f036a351ee66dd375787a88ca6bec9cf77d8fa3cba4de97b3c9d86`.
2346 was cold-booted onto this exact copied image at the end; `runtime_verified.json`.
It is a test image, not a completed promotion to candidate. Nothing published or pushed.

## Changes

- `tools/widescreen/resident.S` and readable `reference.c`: sprite-to-quad UV
  endpoints now respect exclusive polygon edges. Previously v+h-1 omitted the
  bottom texel row, particularly visible on five-pixel score digits. Endpoints
  now use u+w/v+h, saturating the unrepresentable page-edge 256 to 255.
  The frame/rectangle allocations remain within their original reserved slots.
  `test_widescreen.py` executes actual installed MIPS, including score/pause
  dimensions, final sampled rows, page boundaries and existing OT protections.
- Widescreen and Rivals boolean popups show ON above OFF, keeping the stored
  OFF=0/ON=1 bit semantics. The Widescreen row keeps Claude's prior behavior:
  no value when the popup is closed. Soundtrack keeps US above JP.
- Verified the retail popup at Title/Options 800952DC, renamed in canonical
  Studio to `Options_UpdateBooleanPopup`. Its exact choice offsets are +3/+14,
  not the older CE +3/+15 approximation. Readable retail excerpts and evidence:
  `decomp/options/boolean_popup_reference.c`, annotations and `native_popup.asm`.
  Main Executable frame/font context packs refreshed.
- Shared `options_style.h`, `docs/OPTIONS_STYLE.md`, root instructions, and
  mandatory `ce_build.py` gates protect order, padding, palette, compiled Studio
  equality and sprite conversion. Native SOUND's wider content width is retained.
- Canonical Studio imports used full-export equality, expected bytes, serialized
  transactions and source hashes. Only the owned menu allocations/references
  changed. Resident widescreen support remains the established final-link code.
  `prepare_import.py` and `BAG2CE_ImportOptionsStyle.java` record the transaction.

## Settings companions

`tools/emulator_profile.py` emits `EMULATOR_SETTINGS.json`,
`DuckStation-BAG2CE.ini`, and `EMULATOR_SETTINGS.txt` on successful builds.
`BUILD.json` hashes them; the JSON also hashes the exact BIN/CUE. Publication
verifies and copies them. Include all three in patch downloads/derived bundles.
They are **not automatically applied** by a disc or by merely being beside it.
A launcher/patcher must consume them, or a player must merge the INI into the
selected game profile. Preserve unrelated settings, cards, bindings and volume.
SLUS-01159 is shared with retail BAG2; isolated profiles/custom serials avoid
applying the overrides to retail.

Applied to the existing user client: 16:9; emulator Widescreen Rendering OFF;
PGXP/depth buffer OFF; nearest textures/sprites; automatic internal resolution;
Force 4:3 for FMVs ON; Cubeb; Resampling; buffer 20 ms; minimal output latency.
Other chosen scaling preferences retained. In-game WIDESCREEN is ON.
The audio panel estimated 27 ms maximum after the change versus 87 ms before.
Runtime latency statistics vary; this is not a physical speaker-to-ear measurement.
No listening/underrun stability certification. Increase buffer to 30/50 ms if
the player's device crackles; resampling changes pitch when emulation slows.

The companions were also attached to the **existing candidate** after verifying
its original BIN/CUE hashes. Its disc bytes remain unchanged. This metadata-only
step must not be mistaken for promotion of the new game code.

## Tests actually performed

- Wrapper build, community profile, isolated worktree: **3 Options style + 10
  widescreen tests**, mandatory **94 port compatibility tests**, all pass.
  `isolated_build.log`; copied receipt and compatibility JSON beside the image.
- Native cold boot, no emulator save states. Real pad navigation through native
  Vibration, Widescreen, Rivals and Soundtrack popups. ON/OFF order and both
  Widescreen highlights; confirm OFF gives 0x03; cancel preserves it; confirm
  ON gives 0x83. Closed Widescreen row has no value.
- Ordinary ONE PLAYER: Heat versus CPU Frida on her ported stage. Both score
  readouts complete, widened camera constants 0x1334/0x4CCCCCCE, complete
  RETRY/QUIT text and background; native Quit returns to title.
- Attract demonstration: Strike/Comet on Sushi Planet, both score readouts.
- Practice, Heat on Heat's stage through native Stage Select: LEVEL/POINTS/REST
  TIMES and gameplay sprites complete. Some early filenames saying practice
  actually capture an attract demo; only `rebuilt_practice.png` establishes Practice.
- Actual screenshots: `rebuilt_vibration.png`, `rebuilt_widescreen_on.png`,
  `rebuilt_widescreen_off_choice.png`, `rebuilt_widescreen_closed.png`,
  `rebuilt_rivals.png`, `rebuilt_soundtrack.png`, `rebuilt_gameplay.png`,
  `rebuilt_pause.png`, `rebuilt_practice.png`.
- Companions/image hashes checked after copying the playable test bundle into
  the main project's tests folder, followed by a second cold boot on 2346.
- Persistent card path remains `BAG2_build/memorycards/BAG2CE.mcd`. No card reset,
  replacement or SAVE DATA operation. Before-Practice and final checkpoints both
  `e78872e8c266f0fe1bf9b064ce3c22f866f1112464f05405c6c441d4f3a5cb02`.
  No full-task starting hash was captured, so no broader hash-unchanged claim.

An early exploratory live RAM patch targeted the wrong instruction and crashed
the emulator. It was cold-booted afterward. All rebuilt-image evidence above is
from the compiled disc with no live code patches, not that exploratory session.

## Worktree and integration limits

The main checkout is being edited concurrently by the Heat port client. Its
partial syntax/C changes interrupted an initial test build, so they were excluded
from the test base rather than modified or accepted by weakening any gate.
The existing `feature/widescreen` worktree also contains **staged, unmerged prior
Claude work** documented in `notes/widescreen_20261101/MENU_ARROWS_20261102.md`:
stage-arrow fixes, remap-row arrow visibility, and a retry helper. Its index was
never changed. Our isolated regression snapshot used the prior verified C bytes
and canonical menu export, plus these new fixes. Previous select_stage.c and
remapping.c working sources were snapshotted under `prior_worktree/` and restored
afterward. Their staged edits and export remain available for reconciliation.
The closed Widescreen-row behavior was combined into our implementation.

The isolated build needed `BAG2CE_MAIN` pointing at its own worktree so Pinky's
generator writes to its own generated archive. Build/gate failures before that
fix were rejected. Do not boot those failed intermediate outputs as evidence.
The successful build was first emitted under that worktree's BAG2_build/tests,
then its exact verified playable bundle copied to the task-owned main tests path.

Remaining: establish the Heat client's explicit handoff/release, reconcile its
source and Studio delta and the prior staged menu/arrows work, rebuild the one
combined candidate, cold-boot combined regressions, leave candidate on 2346.
New gates are active in the main wrapper for that build. No 2-human VS, full
campaign, every stage, hardware or acoustic timing regression claimed here.
At a texture page boundary 256 still saturates to 255, the representable GPU UV
limit; no general sprite split at a wrapping UV boundary was added.

Scoped Git staging/commit was attempted but blocked by this session's read-only
Git metadata: `Unable to create .git/index.lock: Permission denied`. Source,
Studio exports and evidence are saved, but **not committed**. Do not broadly
stage the main tree, which also contains the active Heat client's edits.
