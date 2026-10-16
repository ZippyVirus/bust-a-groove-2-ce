# Debug menu / shortcut research plan (2026-10-15)

**Goal:** reach the ending (and other late-game states) without beating the game every time.

Continuation (2026-10-15): see `notes/DEBUG_MENU_CLAUDE_HANDOFF.md` for the user's
title-screen black/white debug menu requirement, verified final-stage route and
ending conditions, title/input hook candidates, reproducible source audit, and
runtime MCP limitations. `0x8005FC7C` is a byte in game code. The state table has
34 individual function pointers, not 34 pairs. No debug-menu patch exists yet.
Later the same day, the MCP timeout was resolved: port 2346 serves HTTP MCP,
not GDB. Native memory reads, registers, and disassembly now pass through
`tools/duckstation_http.py`; Codex's server configuration now uses the HTTP URL.
See the handoff's connection-correction section before using the old adapter.

## What we know already
- **No debug text found.** Text scans of both exes and all BUST2.BIN entries find no debug menu text, only Sony library messages (`SetGraphDebug`, MDEC) and the credits line "DEBUG & TEST PLAY" (a staff role). TCRF lists no debug menu either ([TCRF: Bust a Groove 2](https://tcrf.net/Bust_a_Groove_2)). The game draws most text from images, so a hidden menu would not necessarily show up as text. **Unknown**, not ruled out.
- **Leads (Confirmed static, meaning still Unknown):**
  - The JP disc has two small overlays the US disc lacks: JP BUST2.BIN entry 3 (DBI_, 4.3 KB) and entry 6 (BPE_, 2 KB). Everything after them is shifted by 2 in JP. Worth reading first: an extra overlay in the older release is a classic home for test code.
  - US entry 6 (JP 8) is a list of motion names (WAIT, ATTACK, DODGE, FEVER1-5, MISS1-6, WIN1-4...). That looks like a motion viewer's or tester's data. Find who reads it.
- **Game state machine (Confirmed static):** exe table at `0x8004F778` (US) / `0x8004E400` (JP) holds 34 individual function pointers (corrected; older notes said 17 pairs). State 26 (0x1A) is the ending. The flow overlay sets "next state" at `0x80060A44` and "overlay mode" at `0x80060A48` (US), e.g. after the last stage: next = 0x1A, mode = 3.

## Phase 0: stopgap (today, no research)
DuckStation's built-in cheats include **"Start On Last Stage"** (writes 7 to the stage counter `0x8005FC7C`), plus "P1 Max Dance Score". With those and our three ending cheats, a new game on the patched build should reach the ending in a few minutes. Then make a fresh save state on the patched disc just before the last stage. It won't switch discs and won't need the cheats. **Untested.**

## Phase 1: look for leftover debug features (static first, then runtime)
1. Read the JP-only overlays (entries 3 and 6): what loads them, and what they do.
2. Find who reads the motion-name list (US entry 6).
3. State machine: list every place that writes `0x80060A44`, and look for states or modes nothing in normal play reaches.
4. Controller: find the pad-read routine and every button check, and look for button combos the normal game never asks for (title screen, character select, pause).
5. Unreferenced code in overlays (`dead2.py` already covers the exe and overlays) to spot orphaned menus.
6. Check old GameShark/Action Replay lists and Japanese fan sites for stage-select or ending codes.

## Phase 2: if nothing usable exists, build a CE debug shortcut
- A cheat first: on the title screen, a button combo sets winner = chosen character, next state = 0x1A, mode = 3. That jumps straight to that character's ending.
- Then a real patch in the free exe space (the dead-code pool), later a small CE debug menu: character select, ending, stage, sound test.

## What you'll learn
How a game reads the controller, and how a state machine picks the next screen.

## Findings 2026-10-15 (static, cloud)
- JP-only entry 3 = resident 3D render helpers at 0x8008E780 (US has the same code in the exe). JP entry 6 = "disc lid open" error screen. Neither is a debug menu. **Confirmed**
- **Orphaned viewer mode found.** US entry 6 (overlay mode 1; JP entry 8) has the motion names plus a viewer menu: NEUTRAL ROUTE RANDOM SPEED CAMERA MOVE DISPLAY ZOOM OUT ZOOM IN BACK. **Confirmed** (strings)
  - Exe states 24/25 (word-indexed table 0x8004F778) run it: init 0x800354EC calls 0x80091C30 and sets state 0x19; update 0x80034FC8 loads a scene (0x80033324(1)), then 0x80091D5C and 0x8008FAC4. Start (pad +2 & 0x800) exits to the title (mode 4, state 6). **Confirmed** (static)
  - No code sets mode 1 or next state 0x18 (every write to 0x80060CC4/0x80060CC0 checked in the exe and overlays 2-5). Same in JP. **Confirmed** (static). Whether it was a dev tool or a cut "Dance View" feature: **Unknown**.
  - State vars: current state 0x8005E7B4; loader state 0x21 (0x8002A798) loads mode byte 0x80060CC4, then switches to state 0x80060CC0. Pad block 0x8005FD60 + 8*player (byte 0x8005FBB8), +2 = pressed.
  - Entry recipe: byte 0x80060CC4=1, word 0x80060CC0=0x18, word 0x8005E7B4=0x21. Live test pending.
- Unreferenced helper in US entry 5 (char select) at 0x8008FBA8: fade, then go to (state a0, mode a1, next a2). Possibly a debug remnant. **Likely**

## CORRECTION 2026-10-15 (Dylan)
The "orphaned viewer" is NOT orphaned: it is a normal unlockable mode. Dylan's test save had nothing unlocked. Static proof I missed: char select (US entry 5) at 0x80090BBC..0x80090BF8 stores next state 0x18 and mode 1 into its struct (0x80096CBC+0x20/+0x22) when game type == 4, and the title menu sets type 4 (ov2 0x80099B6C). My scan only looked for literal stores to 0x80060CC0/CC4 and missed values passed through a struct. Lesson: check unlocks on a full save before calling anything cut or hidden. The state-jump recipe itself is still valid.

## Direction set by Dylan (2026-10-15)
Build a NEW CE debug menu: a text overlay drawn on top of the title screen (state 7), opened with a button combo, as in many games.
References: Dance Summit 2001's surviving debug menus (sound debug from Option > Sound, level editor, model/animation viewer; GameShark codes 202770A0 xxxxxxxx swap a title-menu handler pointer). The BAG2 May 25, 2000 prototype (on Dylan's PC) is being checked for leftovers (not Dance View).
Design sketch (not decided):
- Hook: one jal in the exe main loop, or in the title update, that runs our menu code when state == 7 and the combo is pressed.
- Code and data: in the exe dead-code pool (0x80048CB0 area; part of it is already used by the XA tables, so measure what's left).
- Text: no PsyQ debug-font names survive in the retail exe (stripped), so either find the lib's font routines by signature or draw with the game's own font images.
- Items: open ending for character X (state-jump recipe: game type 5, mode 3, state 0x1A + winner), stage select, Dance View, sound test, unlock toggles; later the JP/EN audio switch.

## May 25, 2000 prototype ("Reviewable" disc) — checked 2026-10-15, no debug menu
- Same exe size and name (SLUS_011.59) and same BUST2.BIN layout (501 entries) as retail US. State table (34 entries, at 0x8004F77C) and mode table are unchanged, just shifted 4-8 bytes. **Confirmed**
- Real differences: the save signature is "BUST_A_MOVE_2" (vs "BUST_A_GROOVE_2"), the button prompts use ○ to confirm, and ~14 small code changes in prompt drawing. Overlays 2/4/5/6 are identical (loaded at 0x8008F6C8); overlay 3 differs only in relocated buffer pointers. **Confirmed**
- No debug strings, extra states or editor/sound-test code. **Confirmed**. Copies: C:\Bust a Groove 2 CE\extracted\PROTO\.
- Conclusion: build our own CE debug menu (Dylan's direction).
