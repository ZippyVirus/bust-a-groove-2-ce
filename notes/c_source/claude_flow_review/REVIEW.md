# Selection flow review: the fourteen functions of `select_flow.c`

Date: 2026-10-22 (America/Chicago). Reviewer: Claude, parallel to Codex.
Scope: `decomp/character_select/readable/character_select/select_flow.c`.
No build input, compiler tool, annotation, exported edit, baseline, Ghidra
program or emulator was touched. Everything here is offline.

## Method and what each claim rests on

- **Bytes.** Each Studio baseline in `BAG2_build/generated/ghidra/baseline/`
  had `patches/ghidra/edits.json` applied, with every `old` value checked
  (`evidence/tools/mkimg.py`). The resulting Main Executable, Character Select,
  Select Extension and Game Flow images match the bodies in
  `BAG2_build/candidate/files/{SLUS_011.59,BUST2.BIN}` byte for byte. The stage
  picker (archive entry 43, not a Studio program) was read from the candidate
  `BUST2.BIN`. Hashes are in `evidence/source_hashes.json`.
- **Concurrent change during the review.** Codex's 10:51:56 build changed
  `edits.json` part way through. The only differences were in seven drawing
  routines (80092A94..80095FBF). The fourteen flow ranges and every hook site
  are byte-identical before and after. All evidence was regenerated against
  the later state.
- **Instructions.** PSn00bSDK `mipsel-none-elf-objdump -z`, annotated by
  `evidence/tools/dis.py`. The full listings are in
  `evidence/flow_live_disassembly.txt` and `evidence/hook_disassembly.txt`.
  The listings, not Ghidra's decompiler output, are the reference.
- **Cross-references.** `evidence/tools/xref.py` scans every word of the four
  images and the picker. It looks for J/JAL targets, 32-bit data words, and
  `lui` plus `addiu`/`ori` pairs that land in 8008F76C..8009105B. A separate
  pass covers conditional branches. Classified results are in section 3.
- **Compilation.** I compiled the unchanged `select_flow.c` and my proposals
  with GCC 12.3.0, using the flags from `tools/ce_c_functions.py`
  `compile_functions()`. Sizes are in `evidence/compile_sizes.txt`. Relocations
  per function are in `evidence/required_bindings.json`.
- **Scratch link.** I linked the proposals at the real slot addresses in my
  scratchpad, not the shared generated folder:
  `ld --gc-sections --no-undefined --fatal-warnings`, with every binding from
  `READY.json` given as `PROVIDE` (`evidence/review_link.ld`). Nothing was left
  unresolved and no unexpected code was pulled in. Every section fits. The
  helper was placed at 800A22AC. The linked listing is
  `evidence/review_linked_disassembly.txt`. This checks symbol resolution and
  fit only. It is not the importer's guarded plan.
- **Labels used below.**
  - *Verified*: read from the instructions.
  - *Inferred*: the purpose or meaning, consistent with all uses but not
    observed.
  - *Untested*: nothing in this review has run on hardware or in the emulator.
    Runtime equivalence of every C body is untested.

## 1. Summary

| Function | Entry | True range (bytes) | Readable C size | Verdict |
|---|---|---|---|---|
| CharacterSelect_Init | 8008F76C | 8008F76C..8008F9AF (580) | 536 | Body matches. **Needs reconciliation**: 3 Ghidra Y-setter edits inside; UV thunk returns into 8008F81C |
| CharacterSelect_Update | 8008F9B0 | ..8008FBA7 (504) | 472 | Ready (bindings) |
| ScreenFade_UpdateExit | 8008FBA8 | ..8008FCE3 (316) | 312 | Ready (4 bytes spare) |
| SelectState_Setup | 8008FCE4 | ..8008FD03 (32) | 32 | Ready (0 spare) |
| SelectCursors_Setup | 8008FD04 | ..800900D3 (976) | 816 | Ready (bindings) |
| SelectState_Choosing | 800900D4 | ..80090357 (644) | **648** | **Corrected C needed** (size only); proposal = 644 |
| SelectState_IconsFlyOut | 80090500 | ..8009066F (368) | 352 | Ready |
| SelectState_EnterStageSelect | 80090670 | ..8009069F (48) | 44 | Ready |
| SelectState_StageSelect | 800906A0 | ..80090873 (468) | 440 | Ready (bindings) |
| SelectState_IconsReturn | 800908D0 | ..80090B33 (612) | 576 | Ready |
| SelectState_BeginExit | 80090B34 | ..80090B4F (28) | 24 | Ready; entered only by `j` (see HOOK_ABIS §1) |
| SelectState_ExitFade | 80090B50 | ..80090D1B (460) | 444 | **Wrong as written**: calls a non-returning hook. Proposal: C helper |
| Challenger_Begin | 80090D1C | ..80090E6B (336) | 292 | Ready |
| SelectState_Challenger | 80090E6C | ..8009105B (496) | 448 | Ready |

The ranges are contiguous. Each ends with `jr ra` plus its delay slot, and the
next routine starts at the next word. StageSelect_Open (80090358..800904FF)
and StageSelect_Cancel (80090874..800908CF) sit between them and are not part
of this file.

"Ready" means four things:

- the readable C matches the instructions, statement for statement;
- the compiled C fits the original slot;
- nothing jumps into the routine's interior;
- the routine is entered only at its entry with an ordinary o32 call.

It also needs the explicit bindings listed in `READY.json`. It does **not**
mean runtime-equivalent. That is untested.

## 2. Hazards that apply across the file

1. **Ghidra edits inside the flow ranges.** The current `edits.json` has five
   Character Select changes inside 8008F76C..8009105B (verified):
   - `8008F88C`, `8008F8D4`, `8008F95C`: imm `22` -> `2C`. These are the three
     GridY_Setter instructions (`li a2,34` -> `li a2,44`). The
     BAG2CE_GridPosition helper owns them.
   - `80090461`: `08` -> `28`. This is in StageSelect_Open, not in this file.
   - `80090BC8`: `ff4202` -> `36b600`. This changes `j 80090BFC` into
     `j 8002D8D8`, the Debug Practice detour inside ExitFade.

   An in-place C Init or ExitFade overwrites those words. The importer needs
   pinned original/edited guards for them, as it already has for grid X and the
   preview jump. Once Init is C, the GridPosition helper's Y edit fails its
   precondition, and the Y value lives in C (`44` in three calls). This
   contradicts the current docs statement that "ordinary Y setter editing still
   targets the original callers". `docs/C_SOURCE_WORKFLOW.md` and
   `docs/GHIDRA_WORKFLOW.md` would need updating together with the import.
2. **Generator-owned CE base words inside Init.** These are part of the CE
   base (`tools/frida_select_plan.py` / `select_icons`), not Ghidra edits:
   - `8008F7F0`: `jal 80096E3C`
   - `8008F814`: `j 800A243C`
   - `8008F834`: `jal 800A20A4`

   A C Init reproduces their effect with ordinary calls. The baseline digest is
   unaffected, but the provenance of those three words moves to C.
3. **Interior entry 8008F81C.** `CE_Thunk_IconUV_Init` (800A243C) runs
   `lui a2,0x800A; addiu a2,a2,0x2840; lui v0,0x8009; j 8008F81C`. It re-creates
   both a2 (the UV table) and v0, which Init uses as the base for
   `SelectUiSprites` at 8008F81C. The only jump to 800A243C is 8008F814, inside
   Init (verified by scan). Replacing Init therefore leaves the thunk dead. It
   is not a binding target and must not become one.
4. **Interior entry 80090BFC.** `CE_DebugPractice_Finish` (8002D8D8) leaves on
   both paths with `j 0x80090BFC` (8002D93C). This is the reason the readable
   ExitFade is wrong (§4.12; HOOK_ABIS §3).
5. **Ghidra's body for Init is truncated.** `raw/linked/_index.csv` records
   `8008f76c-8008f81b`, because flow stops at the `j 800A243C`. The true range
   runs to 8008F9AF. Any slot derived from the Ghidra function body would be
   580 − 176 = 404 bytes too small, and would leave live code behind.
6. **Select Extension residency.** The C helpers at 800A2600 and 800A2200 are
   in entry 40 memory. Init loads entry 40 itself through CE_Select_LoadRow40
   (8008F7F0). A C Init must make no call into Select Extension code before
   that call. The readable order satisfies this:
   - before the load: `Frame_ResetGraphics`, `memset`, `SelectAssets_Load`;
   - first extension use: `CE_IconGrid_InitWrapper`, after the load.

   Keep that order.
7. **Entry ABI.** The main-executable dispatcher (8001E914..8001E99C) calls
   `table[g_GlobalState]` with `jalr a0`, no arguments, and discards v0
   (`evidence/hook_disassembly.txt`). The table at 8004F778 holds Init at
   index 16 and Update at 13 and 17. Index 12 holds CE_SelectType_Practice
   (8002D8B0), which tail-jumps (`j 8008F76C`) into Init with the dispatcher's
   ra. A plain `void f(void)` C function at the same entry is compatible with
   all three.
8. **State handler table** `SelectStateHandlers` (80096A78) holds the seven
   handler entries 8008FCE4, 800900D4, 80090500, 800906A0, 800908D0, 80090B50,
   80090E6C (verified words). In-place replacement keeps these valid. The
   compiled C Update tail-calls the handler (`jr t9` after restoring its frame)
   where the original used `jalr` and then returned. This is equivalent,
   because the handler's v0 then reaches the dispatcher, which discards it.

## 3. Cross-reference scan (into 8008F76C..8009105B)

The raw list is in `evidence/xrefs_raw.txt`. Classification:

- **Real references into these functions.** All are listed with their kind.
  - `8002D8D0 j 8008F76C`: entry (CE_SelectType_Practice tail jump).
  - `8004F7B8 word 8008F76C`, `8004F7AC`/`8004F7BC word 8008F9B0`: entries,
    from the dispatcher table.
  - `8002DAB0 j 80090B34`: entry (Frida_Select_PreserveCostume tail jump).
  - `80096E34 j 80090B34`: entry, but in unreferenced dead code
    80096E08..80096E38, the remainder of the old FIX block after
    `80096E00 j 8002DA6C`. The scan of 80096E04..80096E3B found nothing in
    Character Select. The one main-executable word, 8004F7B4, is the
    state-15 Game Flow pointer.
  - CS-internal `jal`s to 8008FBA8, 8008FD04 (×2), 80090358 (StageSelect_Open,
    from CharacterSelect_TryCommit 800918E0), 80090670, 80090874 (×2),
    80090D1C: entries.
  - The seven `SelectStateHandlers` words: entries.
  - **`800A2448 j 8008F81C`: interior** (hazard 3).
  - **`8002D93C j 80090BFC`: interior** (hazard 4).
- **Intra-function jumps** (`8008F8D8`, `8008FC7C`, `8008FE84`, `8008FF64`,
  `80090BB4/BD0/BE0/BF4`, `80090C8C`, `80090CF0`, `80090DEC`). These do not
  obstruct in-place replacement. Note that `80090BB4 j 80090BFC` is the other
  in-function user of the continuation.
- **Not Character Select.** The overlays share 8008F6C0. Each main-executable
  hit was checked against all five overlays for a prologue at the target:
  - `8002EDBC`/`8002EDE0 j 8008F92C`: a Title and Options function.
  - `800350B0 jal 8008FAC4`: Mode 1.
  - `8002ECA8 word 8008FA90`: Stage Play.
  - `8004F780 word 8008F858`: Title/Stage Play.
  - `8004F7E8..F4`: Title.

  The remaining `lui 0x8009` + immediate hits are data addressing. None feeds
  a `jr`/`jalr`: the only two such sequences, at 8002C654 and 80033F60, reload
  the register with `lui 0x8001` jump tables.
- **Conditional branches across functions.** None inside Character Select. The
  three hits in Select Extension (8009AA88, 8009E898, 800A2F38) are words in
  the texture and table data, below the code at 800A2000 or inside
  Select_NameLabels.

## 4. Per function

Registers follow the o32 convention unless a difference is noted. "Callers"
means every reference the scan found.

### 4.1 CharacterSelect_Init — 8008F76C..8008F9AF (580 B)

- **Callers.** Dispatcher table index 16 (pointer); `j` from
  CE_SelectType_Practice (8002D8D0); `void(void)`; v0 is discarded.
  The original leaves v0 = 13 by coincidence (`li v0,13` for g_GlobalState).
- **Verified behaviour, in order.**
  1. Copy the 8 bytes at 8008F6CC (CharacterSelect_InitArgs) to sp+32 using
     `lwl`/`lwr` and `swl`/`swr`.
  2. g_SelectFrameCounter (80096F80) = 0, set in the `jal` delay slot.
  3. Frame_ResetGraphics.
  4. g_UnknownE6CC = 0, in the delay slot.
  5. memset(80096CBC, 0, 40).
  6. decide_time[0..1] = 0x7FFFFFFF.
  7. SelectAssets_Load.
  8. CE_Select_LoadRow40.
  9. CharacterSelect_LoadUnlocks.
  10. The UV thunk (a2 = 800A2840, v0 = 0x80090000).
  11. CE_IconGrid_InitWrapper with:
      - a0 = 8009700C, a1 = sp+32, a2 = UV;
      - a3 = lhu SelectUiSprites+0x16 (tpage);
      - sp+16 = lhu +0x14 (clut), sp+20 = 0x80, sp+24 = 0.
  12. memset 32 bytes at each of 80096EFC, 80096F1C and 80096F3C.
  13. Place the panels and icon group by game type.
  14. Write the word state = 0, then g_GlobalState = 13.
- **VS layout (verified).** Slot 0 and slot 1 get y = 0; their x comes from
  PanelSlot_X_BySide[0] and [2]. IconGroup_SetPosition(80097000, lw 800960C4,
  44) is called twice.
- **1P layout (verified).**
  - `slot[active].x = X_BySide[active*2]`, with active loaded by `lb`.
  - `slot[active].y = 0`.
  - `other = (s8)(lbu active ^ 1)`.
  - `slot[other].x = -152`, then 512 when other == 1.
  - `slot[other].y = 0`.
  - `SetPosition(80097000, lw IconGroup_OriginX_1P[active], 44)`.
- **Readable C discrepancies.**
  - **Reviewed and harmless:** statement order of the g_UnknownE6CC store; a
    full-word `lw` argument passed as `(short)` to a callee whose C prototype
    takes `s16` and stores with `sh` (values 123/256/388).
  - **None material.** The compiled C (`evidence/compile_sizes.txt`, 536 B) has
    the same argument registers and stack offsets for the wrapper call,
    verified in the compiled listing.
- **Dependencies and bindings.**
  - Function bindings: memset 8004B5CC, Frame_ResetGraphics 8002CA20,
    SelectAssets_Load 8009281C, CE_Select_LoadRow40 80096E3C,
    CE_IconGrid_InitWrapper 800A20A4.
  - Data bindings: CharacterSelect_InitArgs 8008F6CC (8 B),
    IconGroup_OriginX_1P 800960BC (8 B), IconGroup_OriginX_VS 800960C4 (4 B),
    PanelSlot_X_BySide 800960C8 (8 B), Select_Icon_UV 800A2840 (96 B).
  - SelectUiSprites is already bound. CharacterSelect_LoadUnlocks and
    IconGroup_SetPosition are already C.
- **Obstructions.** Hazards 1, 2, 3, 5 and 6. The binding validator must also
  accept CE_Select_LoadRow40 and CE_IconGrid_InitWrapper as ordinary functions.
  They are ordinary o32 (HOOK_ABIS §4).
- **Verdict.** The body is correct. Integrate only together with the pinned Y
  reconciliation and the docs change.

### 4.2 CharacterSelect_Update — 8008F9B0..8008FBA7 (504 B)

- **Callers.** Dispatcher indices 13 and 17 (pointer); `void(void)`.
- **Verified behaviour.**
  1. Frame_Begin; Sound_UpdateVoiceSlots.
  2. FrameCounter += g_FrameStep (8006EE8C); Xa_Update(0).
  3. The exit condition is any one of:
     - PAD_PRESSED(0) (8005FD62) & 0x10 with cursor0.state == 1;
     - PAD_PRESSED(1) (8005FD6A) & 0x10 with cursor1.state == 1;
     - lh 8008A350 == -1.
  4. When it holds, and if neither exiting (+0x25) nor g_ChallengerFlag is
     set: Xa_RequestFade(15), exiting = 1, fade_timer = 0, exit_state = 6,
     exit_mode = 4.
  5. Then, if XA == -1 and challenger is set, for each side whose state is 1:
     - Sfx_Play(0x201, -1, -1, -1);
     - +0x1F = 0, +0x1C = 0, +0x18 = 0, state = 3;
     - decide_time[side] = FrameCounter, reloaded after Sfx_Play.
  6. ScreenFade_UpdateExit(33, lh +0x22, lh +0x20).
  7. `jalr` SelectStateHandlers[state].
- **Discrepancies.** None.
  - The compiled C merges `state = 3; command_mode = 0` into one `sh 3, 30(c)`
    and the exit pair into `sw 0x00040006, 32(s0)`. Both are little-endian
    equivalent.
  - The handler call becomes a tail call (hazard 8).
- **Bindings.** Frame_Begin 8002C7F0, Sound_UpdateVoiceSlots 8002CFCC,
  Xa_RequestFade 80035A80, Sfx_Play 8002D230, SelectStateHandlers 80096A78
  (28 B data). ScreenFade_UpdateExit is a peer: bind it to 8008FBA8 or
  replace both together. Xa_Update is already bound.
- **Verdict.** Ready.

### 4.3 ScreenFade_UpdateExit — 8008FBA8..8008FCE3 (316 B)

- **Callers.** Only `jal` from Update (8008FB54).
- **ABI.** `int (int next_global_state, s8 mode, int state)`. The caller
  passes a1 as a sign-extended halfword; the callee stores only its low byte
  (`sb` to 80060CC4).
- **Verified behaviour.** If exiting:
  1. fade_timer++.
  2. If the timer is below 16, Tile_Draw(v, v, v, 0, 0, 512, 240, 3,
     g_OrderingTableTop) with `v = (timer & 0xFF) << 4 & 0xFF`, which is the
     same as `(timer & 15) << 4`.
  3. Otherwise draw white, and if the timer is at least 19 (`slti 19`):
     - g_GlobalState = a0, g_NextOverlayMode = a1 (byte), g_NextState = a2;
     - Sound_SetMixLevel(0, 0);
     - Sound_CloseBanksFrom(lbu +0x24);
     - Frame_ResetGraphics.

  Returns 1.
- **Discrepancies.** None.
- **Bindings.** Sound_SetMixLevel 8002D574, Sound_CloseBanksFrom 8002CE88,
  Frame_ResetGraphics 8002CA20. Tile_Draw is already C.
- **Verdict.** Ready, with 4 bytes of margin. A future edit can easily
  overflow it.

### 4.4 SelectState_Setup — 8008FCE4..8008FD03 (32 B)

- Handler 0 (pointer). Calls SelectCursors_Setup and returns 1.
- The compiled C is exactly 32 bytes: zero margin.
- Peer binding: SelectCursors_Setup 8008FD04.
- **Ready.**

### 4.5 SelectCursors_Setup — 8008FD04..800900D3 (976 B)

- **Callers.** `jal` from Setup (8008FCEC) and from SelectState_Challenger
  (80090FFC). v0 is ignored.
- **Verified behaviour.** It writes the word state = 1 first. Then:

| Mode | Cursor | Character | Side | State | Timer | Panel |
|---|---|---|---|---|---|---|
| VS, no challenger | 0 | g_PlayerCharacter[0] | 0 | 1 | 99 | slot 0 |
| VS, no challenger | 1 | g_PlayerCharacter[1] | 1 | 1 | 99 | slot 1 |
| VS, no challenger | 2 | `(s8)` Stage_RingSlotById[lh g_StageId] | `lb` active | 0 | 99 | slot 2 |
| VS challenger | active | PC[active] | active | 3 | 0 | slot[active] |
| VS challenger | other | other*2 | other | 1 | 99 | slot[other] |
| VS challenger | 2 | 9999 | active | 0 | 99 | 80096F74 |
| Other modes | active | PC[active] | active | 1 | 99 | slot[active] |
| Other modes | other | PC[other] | other | 0 | 99 | slot[other] |
| Other modes | 2 | as in VS without challenger | active | 0 | 99 | slot 2 |

- In the VS challenger case, three stores happen before the second Init:
  decide_time[active] = 0, +0x1C = lbu g_PlayerCostume[active], and
  +0x1F = lbu g_PlayerCommandMode[active].
- In all modes: if g_StageRandom, cursor2 +0x1A = 12. Then
  Portrait_Upload(c0) and Portrait_Upload(c1).
- In the non-VS modes only: Profile_FormatText(lb cursor[active] +0x1A).
- Finally Sound_SetMixLevel(40, 40), returning 1.
- **Discrepancies.** The readable code passes `(s8)9999` (15); the original
  passes the full 9999 in a1. The C CharacterCursor_Init stores it with `sb`
  only (80092228..: `sb a1,26(a0)`), so both give 0x0F. Equivalent.
- **Bindings.** Sound_SetMixLevel 8002D574, Stage_RingSlotById 80096108 (16 B
  data). CharacterCursor_Init, Portrait_Upload and Profile_FormatText are
  already C.
- **Verdict.** Ready.

### 4.6 SelectState_Choosing — 800900D4..80090357 (644 B)

- Handler 1 (pointer).
- **Verified behaviour.**
  1. IconGrid_ClearCursorBits(80097000).
  2. Command-mode loop: for side 0 then 1 with state 2, CommandMode_Input then
     Cursor_MarkIcon.
  3. Choosing loop: for side 0 then 1 with state 1, CharacterCursor_Input then
     Cursor_MarkIcon. The state is reloaded, so a cursor changed by step 2 is
     seen here.
  4. Per side with state ≠ 0: PlayerPanel_Draw. If the pad has Triangle and
     either state == 3 with no challenger or state == 2, then state = 1,
     +0x1F = 0, and Portrait_Upload.
  5. IconGrid_Draw.
  6. If g_GameType ≠ 2 and cursor[(s8)(active^1)].state == 0, Profile_Draw.
     Then, if the game type is 1 and PAD_PRESSED(other) & 0x800: store
     cursor[other] +0 = 80097000 and call Challenger_Begin.
  7. PanelBackground_Draw, Heading_Draw(0, 0, 1), CharacterSelect_TryCommit.
     Returns 1.
- **Discrepancies.** None in behaviour. **Size:** GCC -Os fully peels the
  two-iteration loops, giving 648 bytes, 4 over the slot.
- **Proposal.** `proposals/select_flow.proposed.c` adds
  `#pragma GCC unroll 1` to the three loops. Behaviour is unchanged and the
  result is 644 bytes, an exact fit with **zero margin**. A smaller rewrite is
  advisable before anyone edits this function.
- **Bindings.**
  - CharacterCursor_Input 80091C4C, CommandMode_Input 80091A2C.
  - IconGrid_Draw 80092988, PlayerPanel_Draw 80092EB0,
    PanelBackground_Draw 80094B20.
  - CharacterSelect_TryCommit 800917EC.
  - Challenger_Begin 80090D1C: peer.
  - Already C: Profile_Draw, Heading_Draw, Cursor_MarkIcon,
    IconGrid_ClearCursorBits, Portrait_Upload.
- **Verdict.** Needs the corrected C.

### 4.7 SelectState_IconsFlyOut — 80090500..8009066F (368 B)

- Handler 2.
- **Verified behaviour.**
  1. origin.y += 10.
  2. For 24 icons: vy += 1, x += vx, y += vy.
  3. Motion_EaseToward(80096F74, 80096F7C).
  4. timer++.
  5. Heading_Draw(0, −2·timer, 1); PanelBackground_Draw;
     StagePanel_DrawPreview(80096F74); IconGrid_Draw.
  6. VS: PlayerPanel_Draw for c0 and c1, then
     CenterEmblem_Draw((timer+1)<<8, ((timer+1)<<8) & 0xF00).
  7. Game type 3: PlayerPanel_Draw(c[active]) and Profile_Draw.
  8. If timer > 16, EnterStageSelect. Returns 1.
- **Discrepancies.** None.
- **Bindings.** CenterEmblem_Draw 80093D04, IconGrid_Draw, PanelBackground_Draw,
  PlayerPanel_Draw, StagePanel_DrawPreview 80093610. EnterStageSelect is a peer.
- **Verdict.** Ready.

### 4.8 SelectState_EnterStageSelect — 80090670..8009069F (48 B)

- `jal` from FlyOut (80090648).
- Sets state = 3 in the delay slot, then StagePreview_Upload(80096F3C), which
  is C (relocated). Returns 1.
- **Ready.**

### 4.9 SelectState_StageSelect — 800906A0..80090873 (468 B)

- Handler 3.
- **Verified behaviour.**
  1. For 24 icons: vy += 1, stored. If lh y ≥ 241, vy = 0. Then x += vx and
     y += vy, using the new vy.
  2. If cursor2.state == 1:
     - StageCursor_Input(80096F3C);
     - if PAD(lb active) has Triangle, stage_owner (+0x26) = lbu active and
       StageSelect_Cancel;
     - then, independently, if PAD(active^1) has Triangle and the game type
       is 2, stage_owner = other and StageSelect_Cancel.
  3. IconGrid_Draw; StagePanel_DrawPreview; StagePanel_DrawName(lb +0x1D);
     Heading_Draw(0, 0, 0); PanelBackground_Draw.
  4. VS: two panels and CenterEmblem_Draw(0x1000, 0x1000). Game type 3: the
     panel and Profile_Draw.
  5. StageSelect_TryCommit. Returns 1.
- **Discrepancies.** None.
- **Bindings.** StageCursor_Input 8009105C, StageSelect_Cancel 80090874,
  StageSelect_TryCommit 80091700, StagePanel_DrawName 80093AD0, plus the draw
  set.
- **Note.** StageCursor_Input and StageSelect_TryCommit contain CE detours
  (HOOK_ABIS §5, §1). They are reached by ordinary `jal` and stay asm, so this
  does not obstruct.
- **Verdict.** Ready.

### 4.10 SelectState_IconsReturn — 800908D0..80090B33 (612 B)

- Handler 4.
- **Verified behaviour.**
  1. origin.y −= 10; EaseToward(slot 2).
  2. timer++, in the delay slot of the pad test.
  3. If PAD(lbu owner ^ 1) has Triangle, owner < 4 (unsigned) and the game
     type is 2: owner += 4.
     - The pad index can be 4 or 5 when owner ≥ 4. That reads past the two
       pads. It is an original quirk; the readable C has the same quirk.
  4. Draws, as in FlyOut, without the emblem.
  5. If timer > 16:
     - s = owner & 3;
     - CharacterCursor_Init(&c[s], PC[lb c.side], group, c.side, 1, 99,
       &slot[c.side]), then +0x1F = 0;
     - if owner ≥ 4, the same for s ^ 1;
     - state = 1.
- **Discrepancies.** None.
- **Verdict.** Ready.

### 4.11 SelectState_BeginExit — 80090B34..80090B4F (28 B)

- **Callers.** Only `j` from 8002DAB0 (Frida_Select_PreserveCostume), plus
  dead code at 80096E34.
- **ABI.** The original TryCommits called it with `jal` (retail word
  0x0C0242CD, asserted in `tools/frida_select_plan.py`). It is reached with ra
  = the TryCommit return address and sp = the TryCommit frame.
- **Verified behaviour.** state = 5, fade_timer = 0, v0 = 1. It clobbers only
  v0 and v1.
- **Verdict.** Ready. Callers use only s registers after the return
  (800917D8: `li v0,1`; 8009197C: `li v0,1`).

### 4.12 SelectState_ExitFade — 80090B50..80090D1B (460 B)

- Handler 5.
- **Verified behaviour.** If not exiting:
  1. Xa_RequestFade(15); exiting = 1; fade_timer = 0.
  2. Choose the exit state:

| Game type | exit_state | exit_mode | Path |
|---|---|---|---|
| 2 | 0x12 | 0 | |
| 1 | 0x0E | 0 | |
| < 3, other | 0x16 | 0 | `j 80090BFC` with v0 = 22 |
| 4 | 0x18 | 1 | |
| ≥ 3, not 4 | (from the hook) | 0 | `j 8002D8D8` with v0 = 22 (delay slot) and v1 = &g_SelectScreen (delay slot of the `beq` at 80090BC0) |

  The 80090BFC tail stores `sh v0,32(v1)` and `sh zero,34(v1)`.

  3. Draw tail. **g_GameType is read again here (80090C04)**, after the hook
     may have set it to 1.
     - VS without challenger: IconGrid, two panels, preview, name,
       emblem(0x1000, 0x1000), Heading(0, 0, 0), PanelBackground. Returns 1.
     - Otherwise: PlayerPanel(c[active]), IconGrid, PanelBackground. Then, if
       c[(s8)(lbu active ^ 1)].state == 3, PlayerPanel(that cursor) and
       return 1; else Profile_Draw and return 0.
- **Readable C defect.** `CE_DebugPractice_Finish(&next)` is modelled as a
  call.
  - At run time it would `j 80090BFC`, into the middle of the replaced body,
    with v1 = whatever the C left. It would store v0 (also not the C's `next`)
    through that v1 and run stale or new bytes. That is a crash or a wild store.
  - The hook reads v0, not a0.
  - The 444-byte size therefore fits a broken program.
- **Proposal.** `proposals/select_flow.proposed.c` plus
  `proposals/ce_debug_practice.c`.
  - ExitFade calls a new ordinary leaf, `s16 CE_DebugPractice_ExitState(void)`
    (104 B). It does exactly the detour's stores and returns 0x16 or 0x0E.
  - The exit_state/exit_mode stores are shared, so ExitFade compiles to 444 B.
  - With the logic inlined, ExitFade compiles to 524 B, which does not fit; the
    helper needs a home in an existing reservation (HOOK_ABIS §3).
- **Further obstruction.** The pinned Ghidra edit at 80090BC8 (hazard 1).
- **Bindings.**
  - Xa_RequestFade, CenterEmblem_Draw, IconGrid_Draw, PanelBackground_Draw,
    PlayerPanel_Draw, StagePanel_DrawName, StagePanel_DrawPreview.
  - Already C: Profile_Draw, Heading_Draw.
  - The helper itself, at its chosen address.
- **Verdict.** Needs the proposal (C interface).

### 4.13 Challenger_Begin — 80090D1C..80090E6B (336 B)

- `jal` from Choosing (8009030C).
- **Verified behaviour.**
  1. Sfx_Play(0x202, -1, -1, -1); g_ChallengerFlag = 1; state = 6; timer = 0;
     IconGrid_ClearCursorBits.
  2. origin.home_y = 46; origin.home_x = lhu 800960C4;
     Motion_AccelToward(80097000, 80097004, 80097008, 40, 0).
  3. For i < 24: home = pos; vx = odd i ? (rand & 15) + 8 : −(rand & 15) − 8.
  4. slot0.home_y = slot1.home_y = 0; slot0.home_x = X_BySide[0];
     slot1.home_x = X_BySide[2]. Returns 1.
- **Discrepancies.** None.
- **Bindings.** Sfx_Play, rand 8004B5DC, IconGroup_OriginX_VS,
  PanelSlot_X_BySide.
- **Verdict.** Ready.

### 4.14 SelectState_Challenger — 80090E6C..8009105B (496 B)

- Handler 6.
- **Verified behaviour.**
  1. Origin: DecayVelocity(vx); AccelToward(x, vx, home, 2, 0); x += vx;
     y += vy; EaseToward(x, home_x).
  2. Each icon: Decay, Accel, then x += vx and y += vy.
  3. Ease slots 0 and 1.
  4. PlayerPanel(other), then PlayerPanel(active); IconGrid_Draw;
     PanelBackground.
  5. timer += g_FrameStep. If timer ≥ 32:
     - PC[active] = lb c[active].index, stored as a word;
     - SelectCursors_Setup;
     - c[other].state = 1;
     - all 24 icons x = home_x;
     - return 0.
  6. Otherwise return 1.
- **Discrepancies.** None.
- **Verdict.** Ready.

## 5. Proposed runtime tests (not run)

Constraints from AGENTS.md apply: a cold-booted candidate, normal controller
input, no save states or cheats. Use an identical input script on a reference
candidate and on the C candidate. At each breakpoint, compare these RAM
ranges:

- g_SelectScreen 80096CBC (40 B), cursors 80096EFC (96 B), panel slots
  80096F5C (36 B), icon group 80097000 (684 B);
- 8005FB4C..8005FBBF, the route table 800526AC (68 B), and 8002ED48..49.

Write breakpoints are not needed. Use execution breakpoints at the entries
and at the instruction after each `jal` in the callers.

1. **Init and Setup, all layouts.** Break at Init's `jr ra` and after
   SelectCursors_Setup returns.
   - 1P, P1-active and P2-active (both sides of the 1P x arithmetic);
     VS; VS with g_StageRandom set; Dance View (type 4).
   - Debug Practice entry through state 12, which leaves g_GameType = 3.
   - Also check that the icon group Y is 44 and X is centred, and that a second
     entry to the screen (after backing out) also works. That covers the
     residency rule.
2. **Update exits.**
   - Triangle on a choosing cursor: exit_state 6, mode 4, global 33 after 19
     fade frames.
   - Music end with no input (XA -1).
   - Challenger match with music end: choosing cursors forced to state 3 with
     decide_time set.
3. **Choosing.**
   - Command-mode Triangle back; decided Triangle back outside a challenger
     match (and refused inside one).
   - A P2 Start press in 1P triggers Challenger_Begin, then a 32-frame slide
     and re-setup.
4. **Stage select (VS).**
   - Commit both players; on each frame of fly-out, the panel and emblem scale.
   - P1 Triangle; P2 Triangle; both on the same frame. For owner+4, check that
     both cursors re-init.
   - Commit the stage: state 5, CE stage byte 8002ED49 = stage|0x80.
5. **ExitFade, by game type.**

| Case | exit_state / exit_mode | Also check |
|---|---|---|
| VS | 0x12 / 0 | |
| 1P | 0x0E / 0 | |
| Dance View | 0x18 / 1 | |
| Debug Practice with flag 2 | 0x0E / 0 | route bytes at +0, +17, +34 and +51 = stage (Frida 13 → 19); 8005FC7C = 0; 8005FB71 = 0; g_GameType = 1; flag 8002ED48 = 0; the following draw tail takes the non-VS path |
| Game type 3 with flag ≠ 2 | 0x16 / 0 | |

6. **Frida.** Select Frida in 1P and VS: g_PlayerCharacter = 0 with costume
   2 or 3. This tests the chain end to BeginExit (HOOK_ABIS §1).

A completed song after each exit is needed to show that the next state
consumed the values. The expanded handoff notes that this has not been tested
for any C candidate yet.
