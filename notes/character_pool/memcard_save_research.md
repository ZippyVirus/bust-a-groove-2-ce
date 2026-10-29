# BAG2 USA (SLUS-01159) memory-card save: static research for a CE autosave

2026-10-22. Static only: retail `extracted/USA/SLUS_011.59` and the BUST2.BIN overlays (extracted
with `tools/overlays.py` to scratch), listings from `tools/context_pack.py --out <scratch>` and
`tools/ollama/mips_tools.py`. I did not use DuckStation or change any project file.

Tags: **Confirmed** = read in the instructions. **Likely** = inference. **Unknown** = not
determined. "Runtime" means nobody has measured it yet.

## 1. Low-level card layer (main exe, always resident)

| Addr | Proposed name | What it does | Tag |
|---|---|---|---|
| 80023EE4 | MemCard_Init | Opens 4 SwCARD (F4000001) and 4 HwCARD (F0000011) events for IOE/ERROR/TIMEOUT/NEWCARD (0x4/0x8000/0x100/0x2000), stores them at 800608E0..FC, enables them, then calls InitCARD(0) wrapper 8004B15C, StartCARD 8004B1EC and _bu_init A(0x70) 8004B0CC. It has one caller, Game_Main 8001E8C0 at boot, so the card system is always initialised. | Confirmed |
| 8002362C / 800236C8 | MemCard_WaitEvent / ClearEvents | These work on the SwCARD handles. WaitEvent spins (busy-waits) and returns 0 IOE, 1 ERROR, 2 TIMEOUT, 3 NEWCARD. | Confirmed |
| 80023720 / 800237BC | HwCARD wait / clear | These are the same on the hardware events 800608F0..FC. | Confirmed |
| 80023814 | MemCard_Probe(chan) | Calls _card_info. ERROR returns -1 and TIMEOUT returns **2 (no card)**. NEWCARD runs _new_card plus a dummy _card_write(chan,0x3F,0) (8004B0FC) and a HW wait. Then _card_load: IOE returns **0 (OK)** and NEWCARD returns **1 (unformatted)**; anything else returns -1. | Confirmed |
| 80023D90 | MemCard_ProbeRetry(chan) | Retries Probe up to 6 times while it returns -1. | Confirmed |
| 800238C0 | MemCard_SetPort(chan) | Patches the device char at 8005284A: chan 0 gives "bu00:", 1 gives "bu10:", anything else returns -1. **Every caller passes chan 0 (slot 1 only).** | Confirmed |
| 80023978 | MemCard_FileMissing(chan) | Does open("bu00:BASLUS-01159", O_RDONLY) then close. It returns **0 if the file exists** and -1 if it is missing. | Confirmed |
| 800239CC | **MemCard_SaveFile(chan)** | See section 2. | Confirmed |
| 80023E3C | **MemCard_SaveRetry(chan)** | Calls SaveFile up to 6 times until it returns 0. It returns 0, 1 (no space) or -1. | Confirmed |
| 80023C90 | MemCard_LoadFile(chan) | Opens read-only, seeks to 0x200 and reads 0x200 bytes. It checks copy A with 80023C48 (XOR of 63 words == word 63) and falls back to copy B. It copies 0x84 bytes **straight into 8004F650** and returns 0 or -1. | Confirmed |
| 80023E90 | MemCard_LoadRetry(chan) | Up to 6 tries. | Confirmed |
| 800238EC / 80023DE8 | MemCard_Format(chan) / FormatRetry | B(0x41) format("bu00:"), then _card_load and wait. | Confirmed |
| BIOS stubs | | B32 open 8004B6FC, B33 lseek 8004B70C, B34 read 8004B71C, B35 write 8004B72C, B36 close 8004B73C, B41 format 8004B74C, B43 nextfile 8004B75C, B4E _card_write 8004B13C, B50 _new_card 8004B14C | Confirmed |

## 2. MemCard_SaveFile 0x800239CC: the routine that builds and writes the file

- Signature: `int MemCard_SaveFile(int chan)`, with a0 = 0. It is **synchronous**: one call does all
  the card I/O and blocks the CPU (busy-waiting on BIOS events and doing synchronous BIOS file I/O).
  There is no per-frame state. It uses a 0x830-byte stack frame. **Confirmed**
- It builds a 0x400-byte buffer on the stack (sp+0x10):
  - Bytes 0x000-0x1FF are copied from 0x8005285C, the PS1 save header and icon. They start
    "SC", 0x13 (3-frame icon), 0x01 (1 block), followed by the SJIS title
    "ＢＵＳＴ　Ａ　ＧＲＯＯＶＥ　２", the CLUT and 3 icon frames. **Confirmed**
  - Copy A sits at 0x200: 0x84 bytes from 8004F650, zero padding, and the checksum at **0x2FC**.
  - Copy B sits at 0x300: the same 0x84 bytes, with the checksum at **0x3FC**.
  - Checksum = XOR of the 63 words at buf+0x200..0x2F8. Both copies hold the same value. **Confirmed**
- Sequence:
  1. MemCard_Probe(chan) must return 0, otherwise the routine returns -1.
  2. If FileMissing, it creates the file: open(name, (hdr[3]=1)<<16 | 0x200 O_CREAT) and close. **If
     creation fails, it returns 1**, which the screens show as "1 BLOCK IS REQUIRED / NO BLOCKS
     AVAILABLE". It does **not** format. An unformatted card fails at step 1.
  3. open(name, O_WRONLY=2), write 0x400 bytes, close. If fewer than 0x400 bytes are written, it returns -1.
  4. open(name, O_RDONLY), read 0x400 bytes into sp+0x410, close. It compares all 0x400 bytes and
     returns -1 on a mismatch.
  5. It returns 0 on success. **Confirmed**
- It saves the RAM block exactly as it is. The live sound settings are **not** copied by
  SaveFile. The callers copy them first: block+0x10 = byte 8005E6B8, +0x12 = 8008A332,
  +0x14 = 8006EFA8. Vibration (+0x16) and the CE byte (+0x37) are live in the block already. **Confirmed**
- How long it takes: **Unknown (runtime)**. I estimate one probe (_card_info + _card_load), 8
  sectors written plus a directory update on create, and 8 sectors read back: about 0.2-0.5 s on
  hardware, during which the game draws no frames. SaveRetry can repeat this up to 6 times. **Likely**

## 3. The screens (main exe, run through function pointers)

Shared message system: line count 80060A36, first message id 80060A34, y 80060A38, timer 80060A3A
and yes/no result 80060A3D. The yes/no box is 80026B28. It returns -1 while open, 0 for YES and 1
for NO. The text table is at *0x80052B44 = 0x80052AAC; for example 19 is "SAVING DATA TO MEMORY
CARD" and 20 is "SAVE OK !". **Confirmed**

Options (state 21) dispatches its sub-screens on g_FlowStep 0x8005E7BC through the table at overlay-2
0x8009C578 (dispatcher 80094A74). **Confirmed**
- step 0 = 80094AB4, the Options main list (overlay)
- step 1 = **80026038 SAVE DATA**
- step 2 = 80025844 LOAD DATA
- step 3 = **8002414C, run when AUTO SAVE is switched ON**. The ON/OFF popup at overlay 800955D8 sets
  block+0x80 = 1, fades and sets step 3 at 80095640. Overlay strings: "SAVE DATA", "LOAD DATA",
  "AUTO SAVE" at 8008F7C8/D4/E0.

- **SAVE DATA 80026038** (phases from jump table 0x8001089C): probe, then an exists check.
  "DO YOU WANT TO OVERWRITE YOUR PREVIOUSLY SAVED GAME?" and the yes/no box come next. It shows
  "SAVING" for a timer, then copies the live sound settings into the block (80026364). **SaveRetry**
  runs at 800263A0. On success it copies the block (0x84 bytes) into the Options snapshot
  0x80191B60 and shows "SAVE OK". No merge: the **RAM block overwrites the card**. It does not call
  Xa_Stop, so saving while Options BGM plays is retail behaviour. **Confirmed**
- **AUTO SAVE ON 8002414C**: probe (phase 1, with block copied to temp 0x80060900). In phase 2 the
  file exists: if no setting differs from the snapshot it skips to the exit; otherwise it loads and
  merges. If the file is missing it saves directly. The merge works like state 32 (below) and **sets
  block+0x80 = 1** at 80024508. SaveRetry runs at 80024514. On success it refreshes the
  snapshot 0x80191B60. **Confirmed**
- **State 1 80024B18 (boot)**: probe, then LoadRetry into 8004F650 ("LOADING DATA..."). The save
  is auto-loaded at boot. **Confirmed**

## 4. The game already autosaves: state 32 = 0x80024EA0 (state table 0x8004F778[32])

Caller contract: set `g_GlobalState 0x8005E7B4 = 0x20` and `g_FlowPhase 0x8005E7B8 = 0`. The
return values are 0x80060A40 (state to resume), 0x80060A44 (written into g_NextState 80060CC0) and
0x80060A48 (written into g_NextOverlayMode 80060CC4). All of the code is in the main exe, so no
overlay is needed. **Confirmed**

Phases (jump table 0x8001056C):
- 0: Frame_ResetGraphics, **Xa_Stop**, phase 1.
- 1: if block+0x80 (8004F6D0, **AUTO SAVE flag**) != 1, it goes straight to phase 100 (exit, no save).
  The state therefore checks the flag itself.
- 2: ProbeRetry(0). 0: copy the block to temp 0x80060990 and go to phase 3. 1 (unformatted): phase 20
  (format dialog). 2 (no card) / -1: error type 2/1, phase 10.
- 3: if the file exists go to phase 4; otherwise set timer 2 and go to phase 5.
- 4: **LoadRetry into 8004F650**. Then OR-merge from temp: unlocks +0x17..0x1E, Dance View
  +0x1F..0x30, route clears +0x31..0x34. Phase 5.
- 5: show "SAVING DATA TO MEMORY CARD" for 2 frames. Then restore the live sound settings into
  +0x10/+0x12/+0x14 and vibration +0x16 from temp, and copy temp+0x38..0x7F (the name/score table)
  back. Phase 6.
- 6: **SaveRetry(0)**. 0 shows "SAVE OK" and goes to phase 100. 1 gives error 3 ("1 BLOCK
  REQUIRED... CONTINUE?"). -1 re-probes and gives error 4 / 2 / format.
- 10-13: error and "continue?" yes/no. YES leads to "PLEASE PUSH X WHEN A MEMORY CARD HAS BEEN
  PLACED", then phase 1. NO goes to phase 100. 20-24: format flow. 30-31: "continue the save?".
- 100: g_FlowPhase = 0, 8005E6B4 = 1, Frame_EndCleanup. Then g_GlobalState = [80060A40],
  NextOverlayMode = [80060A48], NextState = [80060A44]. **Confirmed**

Callers:
- **Options exit**: Options_UpdateRetail (overlay 2, 80092828) at 80092F48-80093014. When the exit
  fade completes (80191AA8 == 2 and 8009638C() != 0), the autosave runs only if block+0x80 == 1
  **and** something changed: 8005E6B8 != snap+0x10, 8008A332 != snap+0x12, 8006EFA8 != snap+0x14,
  8004F666 != snap+0x16, or snap+0x80 != 1. In that case it sets state 0x20, phase 0 and
  80060A40 = 6 (title). Otherwise it sets state 6. The snapshot 0x80191B60 (0x84 bytes) is taken in
  Options_Init 80092564 (at 8009276C) and refreshed after a successful SAVE DATA or AUTO SAVE ON.
  **Confirmed.** The **CE byte 8004F687 (snap 0x80191B97) and the unlock flags are not compared.**
  **Confirmed**
- Game Flow overlay (#4) at 80096BB8: after progression 7/12/16 clears (800968CC), it sets
  state 0x20 with return 0x21, next 0x1A (ending) and overlay 3. This is the campaign-clear
  autosave. **Confirmed**
- Title overlay 800903D4 (state 30/31 area): copies a working copy at 801919F8 into the block, then
  state 0x20 with return 6. Probably name/record entry. **Likely**
- The CE debug wrapper still calls Options_UpdateRetail (`tools/build_debug_menu.py:334`), so the
  exit autosave still runs in CE. **Likely**

## 5. Hazards found

1. **The state 32 merge loses the CE byte.** After LoadRetry, bytes +0x35..+0x37 (8004F685..87,
   which includes CE 8004F687) and +0x80..0x83 keep the **card's** value. Neither the OR loops nor
   the +0x38 copy restore them. In current CE, any autosave that finds an existing file (Options exit
   with another setting changed, campaign clear, name entry) therefore reverts an unsaved TWEAKS
   change in RAM, and saves the old value. The same merge exists in 8002414C (temp 0x80060900).
   **Likely** (static reading; not run).
2. State 32 also reloads block+0x80 from the card. If the card copy holds 0, the RAM AUTO SAVE flag
   silently drops to 0. **Likely**
3. SaveFile/SaveRetry overwrite without confirmation and write RAM as it is. Without the merge, a
   swapped card or a boot with no card (default block) overwrites card progress. Gating on
   block+0x80 == 1 limits this to the retail autosave semantics. **Likely**
4. Calls block the frame (0.2-0.5 s, up to 6x longer on retries) and no frame is drawn. Retail draws
   "SAVING" for 2 frames first. **Likely**
5. Only slot 1 (chan 0). An unformatted card is never formatted by SaveFile. **Confirmed**
6. State 32 exit always writes g_NextState/g_NextOverlayMode from 80060A44/48, even when the caller
   set only 80060A40, as the Options exit path does. Retail lives with this. **Likely harmless**
7. The card events/BIOS are initialised once at boot, so no per-screen setup is needed. Events must
   not be closed or disabled by CE code. **Confirmed (init) / Likely (no other requirement)**

## 6. Recommendation

**A. Model it on retail: save on Options exit through state 32, with error UI and AUTO SAVE gating.**
1. Extend the exit compare: also branch to the state 0x20 path when `*(u8*)0x8004F687 !=
   *(u8*)0x80191B97`. This is a hook in Options_UpdateRetail between 80092F98 and 80092FEC, or a
   check in the CE wrapper before it calls 80092828 (with 80191AA8 == 2 and 8009638C() != 0, set
   0x8005E7B4 = 0x20, 0x8005E7B8 = 0, 0x80060A40 = 6).
2. Fix the merge so it keeps the RAM CE byte. In state 32 phase 5 (the end of the block at
   800251B8, `j 0x80025738`), copy `lbu 0x800609C7 -> sb 0x8004F687`. In 8002414C phase 4 (end at
   8002450C), copy `0x80060937 -> 0x8004F687`. Optionally do the same for +0x35/0x36 and +0x80.
   Success/failure is handled on screen. Completion = the state leaves 0x20 (it returns to 6).

**B. Save immediately when a CE page closes (stay in state 21).** Do this from the payload:
- Precondition: `*(u8*)0x8004F6D0 == 1` (respect AUTO SAVE) and `*(u8*)0x8004F687 !=
  *(u8*)0x80191B97` (something changed).
- Frame N: show a message or just set a pending flag.
- Frame N+1, in one synchronous step:
  1. `r = ((int(*)(int))0x80023D90)(0)`. If r != 0, fail: 2 = no card, 1 = unformatted, -1 = error.
  2. Copy the live sound settings into the block, as SAVE DATA does: +0x10 = byte 8005E6B8,
     +0x12 = byte 8008A332 (as halfword), +0x14 = halfword 8006EFA8. If you skip this, sound
     changes are simply not persisted.
  3. `r = ((int(*)(int))0x80023E3C)(0)`. 0 = OK, 1 = no free block (only when the file was
     missing), -1 = failed.
  4. If r == 0, copy 0x84 bytes 8004F650 -> 80191B60 so the retail exit test does not save again.
- No merge (same as SAVE DATA). Needs about 2.2 KB of stack. It is called from state 21 while the
  overlay is loaded and BGM plays, as SAVE DATA does.

Use B for the immediate "on leaving the CE page" behaviour. Fix A.2 in any case, because the
CE-byte revert also affects the campaign-clear autosave.

## Not verified
None of the above was run. Durations, the CE-byte revert (hazard 1) and the behaviour of
state 32 with no card or an unformatted card need a runtime test on a backed-up card.
