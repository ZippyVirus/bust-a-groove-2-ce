# Build and save consolidation, 2026-10-15

Current DEBUG revision: `notes/ENDING_VIEWER_IMPLEMENTATION.md` documents the
new ending viewer, compressed overlay payload and runtime launch checks. Read
that before using the historical stage-only addresses below.

New ending defect investigation: see `notes/ENDING_ISSUES_CLAUDE_HANDOFF.md`.
Heat's initial subtitle texture descriptor is unprepared at runtime. Host
effect dispatch and one palette action were verified, but the remaining
reported visual effects failure has not yet been isolated. No new patch applied.

Read `docs/BUILD_WORKFLOW.md` and `AGENTS.md` first. Main CE is now
`C:/BAG2_build/BAG2CE_USA.cue`; obsolete debug build folders were removed.
Use `tools/ce_build.py build` and `publish` for all new work.
A persistent completed card is configured at `C:/BAG2_build/memorycards/BAG2CE.mcd`.
Earlier build paths below are historical.

# Debug menu research handoff for Claude

Research date: 2026-10-15. USA source.

**Implementation continuation:** see `notes/DEBUG_MENU_IMPLEMENTATION.md` and
`tools/build_debug_menu.py`. The user changed the entry point to a fourth
Options item named DEBUG using the original font. Guarded disc patches now
exist and both boss launches have been observed. A score-assisted Pander win
reached ending state 27 with Heat's script advancing; the final image also
passed a cold boot and original Options submenu checks. The earlier research and
proposed chord design below are historical; current design/test status is in
the implementation document.

**MCP blocker resolved later on 2026-10-15.** The timeout report below is historical.
Port 2346 is native Streamable HTTP MCP, not GDB RSP. See the connection correction
at the end of this document. Live memory, registers, disassembly, and mounted-disc
status now work. No final-boss gameplay experiment has been performed yet.

## User requirements

User requested continued research with a written handoff: a button command at the
title screen opens an opaque black overlay with simple white text. Its first
feature is stage select with the appropriate final-boss progression state,
Robo-Z or Pander, so winning the boss battle reaches the ending for testing.
Do not substitute a direct ending viewer for this requested battle-to-ending path.
The specific button command has not been chosen by the user.

## What this session actually verified

All game findings below are static checks against the original USA executable and
BUST2.BIN, unless explicitly described as inherited research. Runtime tests remain
necessary. Source hashes, disassembly, and candidate xrefs are in
`notes/debug_menu_research/`. Reproduce with:

```
python tools/debug_menu_audit.py
python tools/build.py --check
```

Both commands passed this session. The second verifies the existing three ending
patches against source bytes; it does not test ending playback or a debug menu.
The audit guards 12 decisive instructions and the state/route tables. Capstone
5.0.7 is installed in the current Python environment.

## Final-stage behavior, confirmed static

`0x8005FC7C` is an **unsigned byte** progression index. Existing cheat notes describe
a halfword write; the actual reset, reads, and advancement use `sb` / `lbu`.
Use byte writes in a new implementation to preserve the adjacent byte.

The route is selected at `0x8005FB50` and indexes four rows of 17 bytes at resident
EXE address `0x800526AC`:

```
route 0: 2 1 8 9 4 3 7 11 5 4 0 7 11 10 7 11 6
route 1: 7 4 1 3 2 9 8 11 10 2 5 8 11 0 8 11 6
route 2: 8 2 4 0 7 5 1 11 9 7 10 1 11 3 1 11 6
route 3: 1 7 2 5 8 10 4 11 0 8 3 4 11 9 4 11 6
```

Every row has character/stage 11 (Robo-Z according to existing character mapping)
at indices 7 and 12, and 6 (Pander) at index 16. Do not label 7/12/16 as proven
difficulty settings. The reason for these alternative completion positions still
needs tracing. Character names inherit the project's mapping; the byte values
and indexing are directly verified here.

Flow overlay entry #4, function `0x800962F4`, initializes the next battle:

- `0x80096334..0x80096350` computes route[row * 17 + progression].
- `0x8009637C` writes that value as a halfword to `0x8005FB56` (arena index).
- `0x80096360..0x80096398` chooses the other player slot using
  `(0x8005FBB8 + 1) & 1`, then writes the opponent to the word array at
  `0x8005FB90` (P1) / `0x8005FB94` (P2).
- `0x8009639C..0x800963D0` checks the per-stage byte at `0x8005FB78 + index`.
  Values >= 2 cause opponent substitution through a table at flow-overlay
  `0x8009EC74`. This is why a stage-only poke or reused cleared-stage history
  can produce an unintended opponent.
- `0x800963EC..0x80096440` also handles same-character/costume conflicts.

The character-select overlay independently uses the same route lookup at
`0x80091930..0x8009196C` when committing selections. Apply a pending final-stage
choice before that lookup if its arena display must agree with the battle.

Flow overlay completion function `0x80096A94`:

- Checks `0x8005FB71` at `0x80096AC0..0x80096B08`; a nonzero value goes to
  another mode instead of the normal single-player completion path.
- `0x80096B14..0x80096B20` requires the byte at `0x8005FB89` to equal
  `0x8005FBB8 + 1`, identifying a win by the active player for this path.
- `0x80096B8C..0x80096BAC` compares the progression byte with 7, 12, 16.
  Any of those values takes the ending branch, before normal stage advancement.
- `0x80096BB0` calls `0x800968CC` (writes completion/unlock data; full meaning
  outside this session's scope).
- `0x80096BC0` sets current state 32, then stores a queued transition:
  `0x80060A40 = 33`, `0x80060A48 = 3`, `0x80060A44 = 26`.
  Preserve this existing transition rather than jumping into ending setup with
  the wrong overlay loaded.

Conclusion: final-stage position 7 is a concrete Robo-Z candidate and 16 a Pander
candidate. Position 12 is another Robo-Z completion position. A win also needs
the ordinary single-player mode, active-player result, and loaded stage context.
There is no evidence here of a separate universal final-boss boolean.

## Initialization and persistence

Resident EXE `0x8001FE24`, called by title's single-player launch at `0x80099A80`,
resets progression (`0x8001FEAC`), stage history, score, and other game context.
It randomizes `0x8005FB50` to one of the four route rows. Stage history starts
with index 0 = 1 and indices 1..16 = 0 (`0x8001FE88..0x8001FEA0`).

The title then requests mode 2/state 12 and sets game type
`0x8005E6A4` (halfword) to 1 (`0x80099A88..0x80099AB8`). This is the normal
single-player character-select launch to reuse.

Recommended prototype: initialize normally, then apply the chosen progression
byte after the reset and before character-select's route lookup. A one-shot
pending selection must survive title-overlay replacement. Its storage is NOT
allocated or proven safe yet. Do not use arbitrary zero RAM or transplant
ending-only free-space assumptions to the title screen.

Whether history[selected_index] should become 1 to mirror a naturally reached
stage is unresolved. The opponent-substitution check permits both 0 and 1.
Compare a natural final-stage snapshot before deciding.

## State dispatch correction

Older documents call `0x8004F778` a table of init/update pairs or 34 entries
without making indexing clear. It is **34 individual 32-bit function pointers**,
indexed directly by current state `0x8005E7B4`.
EXE `0x8001E980..0x8001E998` loads state, shifts by 2, and calls the pointer.
Do not index by state * 8 or read 68 pointers.

```
state 6  = 800987F8   title initialization, title overlay #2
state 7  = 80098A5C   title update, title overlay #2
state 12 = 8008F76C   character-select initialization, overlay #5
state 13 = 8008F9B0   character-select update, overlay #5
state 14 = 800972BC   game-flow initialization, overlay #4
state 15 = 80096E04   game-flow update, overlay #4
state 26 = 80092450   ending initialization, stage overlay #3
state 27 = 800927F8   ending update, stage overlay #3
state 32 = 80024EA0   queued transition processing, resident EXE
state 33 = 8002A798   overlay switch, resident EXE
```

The same virtual address can hold unrelated code in different overlays. Example:
title overlay `0x80099EAC` is code; stage overlay `0x80099EAC` is ending pointer
data. Every hook, breakpoint interpretation, and runtime signature must identify
the loaded overlay as well as the address.

## Controller input and title hook

Resident `0x80022940` processes controller data, called by the main loop before
state dispatch (`0x8001E96C`). Its destination is `0x8005FD60`, 8-byte stride
per controller. Writes at `0x800229DC..0x800229E8` establish:

```
P1 held         u16 8005FD60
P1 new presses  u16 8005FD62
P1 releases     u16 8005FD64
P1 prior held   u16 8005FD66
P2 equivalents      +8
```

The routine inverts the raw bits to active-high, then derives press/release edges
with XOR against previous held. Use held for a multi-button chord and a latch
or edge to open once. Wait for chord release before accepting menu actions.
Validate named-button masks live; do not assume SDK raw pad constants have the
same byte order as this processed representation. Title tests `0x1000/0x4000`
for navigation (`0x80099BA8` onward) and `0x0840` for confirmation
(`0x80099F20`), which provides concrete cross-checks.

Candidate hook: title state-7 wrapper `0x80098A5C`, before it calls a substate
handler through the pointer table `0x8009C810` indexed by `0x80191C3C`
(`0x80098AA4..0x80098AC8`). Actual menu selection logic is around
`0x800999A0..0x80099FF4`. Confirm which title substate represents the settled
menu so the chord cannot activate during the intro, fades, or attract mode.

## Proposed first implementation, not yet tested

1. Title-only chord opens an opaque black menu. Suppress normal menu input,
   transitions, and attract timeout while it is open.
2. White text: DEBUG MENU / STAGE SELECT / ROBO-Z / PANDER / BACK.
   A provisional chord is L1 + R1 + Select; this is a design suggestion only.
3. Confirm selects progression 7 or 16, runs the ordinary single-player reset,
   applies the progression override, and opens normal character selection.
   This lets the tester choose whose ending to test.
4. Normal battle setup derives opponent and arena. Winning follows the original
   completion and ending transition. Cancel returns to title without starting.
5. An expanded stage list can follow after both final-boss paths pass.

Rendering evidence: title already allocates GPU packets using the free pointer
at `0x80052E10`, links them through the ordering-table pointer at `0x8006EE88`,
and calls resident packet helpers. At `0x80098AD0..0x80098B78` it constructs a
full-screen 512x240 polygon and links it into the frame. This is a useful
pattern for a black background, but packet execution order must be validated:
a full-screen packet added in the wrong order could cover the white text.

No general ASCII text drawing function has been identified in this session.
Do not assume Sony's debug-print strings imply FntPrint is available. Options:
identify a usable existing glyph bank, or supply a tiny monochrome bitmap font
and draw glyph sprites through the established packet allocator. VRAM placement,
texture page/CLUT setup, packet budget, and persistent code/data space remain
unverified. The title-logo audit's proposed rectangles are not automatically
safe for a font or compatible with future title-logo changes.

## Runtime session and limitations

Used DuckStation MCP, not direct computer use, during this research.
Connection endpoint is 127.0.0.1:2346. TCP listener ownership was verified as
DuckStation PID 33552. MCP status/connect returned success, but reads of
`0x8005FC70` (32 bytes) and, after reconnecting paused,
`0x8005E6A4` (16 bytes) both returned `Error executing tool read_memory` after
timeouts. Consequently **no current RAM values, breakpoints, or native gameplay
results were verified**. No game memory writes or new breakpoints were issued.
Resume was sent afterward and acknowledged by the client's status bookkeeping;
the MCP running flag alone is not independent proof of CPU execution.
Default log lookup points at a missing file under AppData/Local/DuckStation.
Native background input backend reports available, but was not exercised here.
Resolve RSP request/reply behavior before attempting live patches.

Existing `C:/BAG2_build/MANIFEST.txt` lists ending_pointers, ending_xa_tables,
and ending_host_events. This session did not confirm that image is the currently
mounted disc or that the latest host-events patch plays correctly. See
`docs/ENDINGS.md` section 8 for inherited runtime evidence from earlier work.

## Next experiments and acceptance criteria

1. Restore responsive MCP RAM reads and verify source/patch signatures in RAM.
2. Observe title state 7, processed inputs, substate, and normal launch reset.
3. Prototype the progression override without persistent disk changes. Trace
   mode 2/state 12 into mode 0/state 14/15 with progression 7 then 16.
4. At battle setup, verify active player, opponent, arena, and selected history.
   Test a player matching the boss too, because costume conflict logic exists.
5. Win normally. Verify `0x80096B8C` sees the chosen index, then queued state
   32 -> 33 -> mode 3/state 26 -> 27. A loss must not count as completion.
6. Confirm the chosen player's restored ending runs through dialogue, host
   events, audio, credits, and epilogue. Reaching a black screen is not a pass.
7. Allocate proven safe code/state/font storage, implement the title overlay,
   then package guarded `.patch` files per `patches/README.md`.
8. Test open/close, held chord, both controllers, ordinary new game, attract
   timeout, repeat boss launches, both bosses, and disc rebuild. Record emulator
   and real-hardware results separately; real hardware remains untested.

Handoff is recorded locally. No message has been sent to Claude or another chat.

## Connection correction and successful native MCP verification

The user supplied https://github.com/sadnescity/duckstation-claude-plugin . Its
`.mcp.json` points at `http://localhost:2346/mcp`. The setup reference describes
Streamable HTTP, with legacy initialize-based sessions supported. It does not
require Claude-specific memory decoding or a modified emulator.

The previously configured Codex server was a different project:
`tools/duckstation-mcp`, remote `snowyegret23/Duckstation_MCP`. It translates tools
to GDB RSP and defaults to port 19000. Pointing that adapter at HTTP port 2346
establishes TCP but cannot execute its GDB packets. Its successful connect/running
responses were only socket/client bookkeeping. The memory timeouts were caused
by this transport mismatch, not evidence of incompatible RAM formats.

Fixed Codex configuration using:

```
codex mcp add duckstation --url http://127.0.0.1:2346/mcp
```

Verified `C:/Users/NinSe/.codex/config.toml` now has an HTTP URL for that server
and no stdio command. Original configuration backup:
`C:/Users/NinSe/.codex/config.toml.before-duckstation-http-20261015.bak`.
The current chat may retain its old tool catalog until its MCP connections reload.
Do not use the old `connect` tool on port 2346.

Added `tools/duckstation_http.py`, a standard-library native MCP client that
works immediately without relying on tool catalog refresh. It initializes,
retains the session/protocol headers, sends the initialized notification,
handles JSON or SSE tool replies, reports JSON-RPC errors, and deletes its
session on exit. It never automatically pauses or resumes the CPU.

```
python tools/duckstation_http.py list
python tools/duckstation_http.py call get_status
python tools/duckstation_http.py call read_memory --args-file arguments.json
```

Example arguments file: `{"address":"0x8005FC7C","size":1}`.
Native tool arguments use `size`, not the old GDB wrapper's `length`.
Registers: `read_registers`, execution: `continue`, breakpoint management:
`breakpoint`; discover the schemas before using them.

Runtime verification saved to `notes/debug_menu_research/native_mcp_verification.json`:

- Native server identifies as `duckstation-mcp` v1.1.0; tool discovery returns 95
  tools. Full schemas saved in `native_mcp_tools.json`.
- `get_status(detail="full")`: running, SLUS-01159, Bust A Groove 2 CE, mounted
  game path `C:/BAG2_build/BAG2CE_USA.cue`, NTSC-U.
- `read_memory(0x8005E7B4, size=4)`: `15000000` (state 21 at that instant).
- `read_memory(0x8005FC7C, size=1)`: `00` at that instant.
- `disassemble(0x8001FEA4, count=4)`: verifies the resident reset instructions,
  including `sb zero,-0x384(v0)` at `0x8001FEAC`.
- `read_registers(group="gpr")` returns named registers and PC successfully.
  Registers were read while running, not as a stable single-step snapshot.

Six isolated transport regression tests passed:
`python -m unittest discover -s tools -p test_duckstation_http.py -v`.
These check session lifecycle, SSE notifications and matching response IDs,
JSON-RPC errors, mismatched IDs, preserved tool errors, and tool-list pagination.

Next research step is now the final-stage runtime experiment described above,
using native MCP rather than the old GDB wrapper. Mounted-image identity is now
confirmed, but the ending patches' complete playback remains untested here.

### Native controller test, 2026-10-15

User requested a control test. `list_controllers` returned slot 0 AnalogController
with named bindings. From Options, `input_sequence(slot=0)` with Down for 3 frames,
then no buttons for 3 frames moved the selection from Sound Option to Memory Card,
verified by screenshots `control_before.png` and `control_down.png` in the research
folder. Triangle for 3 frames, then release for 3 frames exited to the title menu;
`control_title.png` confirms it, and the state word became 7. A subsequent
`get_controller_state(slot=0)` showed all buttons released and centered sticks.
All input and captures used native HTTP MCP. No desktop input, RAM writes, reset,
save/load, or game setting changes were used. The screenshot captured one second
after Triangle was still in transition; the following capture showed the title.
