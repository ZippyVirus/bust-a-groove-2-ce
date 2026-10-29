# Hook ABIs on the selection exit and loading chains

All addresses and instructions below are verified against the current bytes:
the Studio baselines plus `patches/ghidra/edits.json`, which equal the
candidate disc (`evidence/source_hashes.json`). The stage picker is archive
entry 43, taken from the candidate `BUST2.BIN`. The listings are in
`evidence/hook_disassembly.txt`. Nothing here has run. "Verified" means read
from the instructions; behaviour at run time is untested.

Rule applied throughout: nothing that is entered by `j` and leaves by `j`
into a fixed interior address may be bound as a C function. Each chain is
followed to the instruction that finally returns. The interface proposed for
it covers the whole operation, from the caller's `jal` to that return.

## 1. Stage commit: StageSelect_TryCommit → … → SelectState_BeginExit

| Step | Address | Entered by | Instructions | Leaves by |
|---|---|---|---|---|
| caller | 800917D0 | — | `jal 800A8090`; delay slot `nop`; ra = 800917D8 | — |
| CE_Picker_Finalize | 800A8090 (entry 43) | jal | `lui t0,0x8009; lbu t0,0x6F59(t0)`, the stage cursor's stage_id; `lui t1,0x8003; ori t0,0x80; sb t0,-0x12B7(t1)` stores to 8002ED49 | `j 800A211C`; delay slot `nop` |
| CE_Select_StoreFixup_Range | 800A211C (Select Extension) | j | for side 0 and 1: `lw` PC; `sltiu t2,t1,19`; if not below 19, PC = 0 (`sw`) and costume = 0 (`sb`) | `j 80096E00`; delay slot `nop` |
| — | 80096E00 (Character Select) | j | — | `j 8002DA6C`; delay slot `nop` |
| Frida_Select_PreserveCostume | 8002DA6C (Main Executable) | j | for side 0 and 1: if PC == 18, PC = 0 and costume = (costume & 1) \| 2. The costume byte is read in a branch delay slot before the store, so the order is harmless. | `j 80090B34`; delay slot `nop` |
| SelectState_BeginExit | 80090B34 | j | state = 5; fade_timer = 0; v0 = 1 | **`jr ra`** → 800917D8 |

- **Live registers.**
  - Clobbered: t0..t3, v0, v1.
  - Untouched: a0..a3, s0..s8, sp, gp, fp, ra.
  - No register carries a value between links except ra, which is the
    caller's.
- **Stack ownership.** No link allocates a frame or touches sp. The final
  `jr ra` returns with the caller's sp.
- **Delay slots.** Every linking `j` has a `nop` delay slot. Finalize's `ori`
  runs before its `sb`, not in a delay slot.
- **Caller's use after return.** It does `li v0,1` and restores its own
  frame. Nothing depends on registers beyond o32.
- **Retail equivalent.** Retail 800917D0 was `jal 0x80090B34`
  (`tools/frida_select_plan.py` asserts word 0x0C0242CD). CE inserted the
  stage store and the two character fix-ups in front of BeginExit.

**Interface.** From the caller's side, the whole chain is one ordinary o32
call:

```c
int CE_Picker_FinalizeAndExit(void);   /* returns 1 */
```

`proposals/ce_select_commit.c` implements it as 32 + 168 bytes of plain C
(`CE_Select_CommitAndExit`, which tail-calls SelectState_BeginExit).

- **Use it** only when StageSelect_TryCommit itself becomes C.
- **Do not** bind 800A8090 instead. Entry 43 is not a Studio component, so the
  existing binding validator cannot guard its bytes. The picker's other
  routines also make no promise to stay at fixed offsets.
- **Do not** bind 800A211C/80096E00/8002DA6C as separate functions either. Only
  the chain as a whole reaches a return.

## 2. Character commit: CharacterSelect_TryCommit → … → BeginExit

The caller is 80091974 `jal 800A211C`, delay slot `nop`, ra = 8009197C. The
chain is §1 minus the stage store: StoreFixup → 80096E00 → Frida → BeginExit
→ `jr ra`. It has the same registers, stack and delay-slot properties. The
caller then runs `li v0,1` (8009197C). Retail was again `jal 0x80090B34`.

**Interface:**

```c
int CE_Select_CommitAndExit(void);   /* returns 1 */
```

This is in `proposals/ce_select_commit.c`. Alternatively, a C TryCommit may
bind `CE_Select_StoreFixup_Range` = 0x800A211C as an ordinary
`int (void)` function:

- It is in a Studio component (Select Extension).
- Its observable contract is that of an ordinary call returning 1.

Its body is a tail-jump chain through two other components, though. The
importer's entry-byte guard checks only the first 16 bytes. The C version
removes that cross-component dependency and is preferred.

Related hazard for a future C `CharacterSelect_TryCommit`:

- 80091954 calls `jal 800187CC` (CE_StageForRouteOpponent). That routine
  returns its result in **a0** (`jr ra; move a0,zero`), or tail-jumps to
  8002EF38.
- The caller stores that a0 with `sh a0,-0x4AA(v1)` in the delay slot at
  8009196C. It relies on **v1** (set to 0x80060000 before the call) surviving.

That is not o32. Do not declare it as `int f(int)`.

## 3. ExitFade → CE_DebugPractice_Finish → 80090BFC

Entry is from SelectState_ExitFade, only when not yet exiting and
g_GameType ≥ 3 and ≠ 4:

```
80090BC0  beq  v1(type),v0(4),80090BE8
80090BC4  addiu v1,s2,0x6CBC        ; delay slot: v1 = &g_SelectScreen (both paths)
80090BC8  j    8002D8D8             ; Ghidra edit (was j 80090BFC)
80090BCC  li   v0,22                ; delay slot: v0 = default exit_state 0x16
```

State on entry to 8002D8D8:

| Register | Value |
|---|---|
| v0 | 0x16 |
| v1 | 0x80096CBC |
| s0 | 0x80096CBC |
| s1 | 0x80060000; the continuation needs it for `lh -0x195C(s1)` (g_GameType) at 80090C04 |
| s2 | 0x80090000 |
| sp | ExitFade's 32-byte frame (ra, s0..s2 saved at +16..+28) |
| ra | ExitFade's caller. CharacterSelect_Update's `jalr` return, or the dispatcher if the C Update tail-calls. |

Hook body (8002D8D8..8002D940):

- `t0 = 0x80030000`; `t1 = lbu 0x8002ED48`.
- If t1 ≠ 2, take `j 80090BFC` with v0 still 0x16.
- Otherwise:
  1. Clear 8002ED48.
  2. Read the stage: `t3 = lbu 8002ED49 & 0x7F`; if t3 == 13, t3 = 19. The
     two following words, 8002D90C and 8002D910, are `nop`.
  3. Write route node 0: `sb t3` to 800526AC, 800526BD, 800526CE and
     800526DF.
  4. `sb zero` to 8005FC7C (g_RouteNode) and 8005FB71 (challenger).
  5. `sh 1` to 8005E6A4 (g_GameType).
  6. `v0 = 14`; take `j 80090BFC`.
- Registers clobbered: t0..t4, v0. Untouched: v1, s0..s8, sp, ra.

Continuation at 80090BFC:

- `sh v0,32(v1)` (exit_state) and `sh zero,34(v1)` (exit_mode).
- It then continues in ExitFade's drawing tail at 80090C04, using ExitFade's
  frame and returning with ExitFade's epilogue.
- The detour therefore depends on v0, v1, s1 and sp being exactly as above.

This is an interior continuation. It cannot be called from C, and a C
ExitFade that replaces 80090B50..80090D1B destroys its target.

### Option A — recommended: complete C operation

`proposals/ce_debug_practice.c`:

```c
s16 CE_DebugPractice_ExitState(void);   /* returns 0x16, or 0x0E after rerouting */
```

- It is an ordinary o32 leaf: 104 bytes, no frame, clobbering only v0, v1,
  a0 and a1. It does the same stores in the same order.
- `select_flow.proposed.c` ExitFade calls it only for g_GameType ≥ 3 && ≠ 4,
  which is the same condition as the detour. It stores the result as
  exit_state with mode 0.
- ExitFade becomes 444 bytes (slot 460). The helper cannot be inlined: that
  gives 524 bytes.

Required for integration:

- **Placement.** The helper needs 104 bytes in an existing checked
  reservation. Candidates:
  - the free tail of `C_StagePreviewCode` (800A2200..800A23FF, 172 bytes
    used);
  - the `C_FunctionCode` cave (800A2600..800A27FF, 388 used, 124 free).

  Both are Select Extension memory, resident after Init's
  CE_Select_LoadRow40. That always runs before state 5.
- **Pinned guard for 80090BC8.** Original `080242FF` (`j 80090BFC`), edited
  `0800B636` (`j 8002D8D8`). This is the same mechanism as the existing
  stage-preview pin.
- **Main Executable unchanged.** 8002D8D8..8002D940 becomes dead but stays in
  place. Reverting the C import restores 80090BC8 and the asm detour works
  again unchanged. This reversibility is why Option A is preferred.
- **Single source of truth.** Mark `frida_runtime.s` `debug_finish` as
  superseded when the C import is enabled, so the two do not diverge.

### Option B — minimal assembly adapter (not recommended)

Make the detour a callable leaf by editing one Main Executable word, and add
a two-word stub that sets its v0 input:

```
stub:      j     0x8002D8D8           ; 0x0800B636, ra = C caller (from its jal)
           addiu v0, zero, 0x16       ; 0x24020016 (delay slot)
8002D93C:  jr    ra                   ; was 0x080242FF (j 80090BFC)
8002D940:  nop                        ; unchanged
```

- With these, the detour clobbers only t0..t4 and v0 and returns the exit
  state in v0.
- The cost is a Main Executable edit, which the C pipeline does not own
  today. It also breaks the asm ExitFade: if the C import is reverted while
  8002D93C keeps `jr ra`, the asm ExitFade's `j 8002D8D8` would return to
  ExitFade's *caller* with ExitFade's frame still allocated.
- Both changes would have to be applied and reverted together.

## 4. Loading: Init → CE_Select_LoadRow40 → … → SelectMusic_Start

| Step | Address | Entered by | Frame | Work | Leaves by |
|---|---|---|---|---|---|
| caller | 8008F7F0 | — | — | `jal 80096E3C`; delay slot `lui s0,0x8009`, executed before the call and **expected to survive**; ra = 8008F7F8 | — |
| CE_Select_LoadRow40 | 80096E3C (CS) | jal | −24, ra at +16 | Archive_LoadEntry(40, 0x80098000), with a1 set in the delay slot by `ori`; LoadImage(0x8009802C, 0x80098034), with a1 = a0 + 8 in the delay slot | restores ra; `j 800A2000`, with `addiu sp,24` in the delay slot |
| CE_Select_LoadIconsAndDescriptors | 800A2000 (Select Extension, just loaded) | j | −24, ra at +16 | LoadImage(0x800A320C, 0x800A3214); copies 216 words from 80096160 to 800A2900; replicates the first 12 words 6 times after them; stores 0x80098814 and 0x80098A20 at 800A2C78 and 800A2C7C (t0..t4 only) | restores; `j 8002D9B4`, with `addiu sp,24` in the delay slot |
| CE_LoadStagePickerThenMusic | 8002D9B4 (Main Executable) | j | −24, ra at +16 | Archive_LoadEntry(43, 0x800A8000) | restores; `j 80092928`, with `addiu sp,24` in the delay slot |
| SelectMusic_Start | 80092928 (C, in place) | j | its own | ordinary `int (void)` | **`jr ra`** → 8008F7F8 |

Each link restores its frame before jumping, so every link is entered with
the caller's sp and the caller's ra.

- **Registers.** No link writes s0..s8, and the callees (Archive_LoadEntry,
  LoadImage, C SelectMusic_Start) are ordinary o32. The chain is therefore
  o32-clean. s0 survives, which Init needs.
- **Return value.** v0 is SelectMusic_Start's result. Init ignores it.
- **Interface.** `CE_Select_LoadRow40` can be bound as an ordinary
  `int CE_Select_LoadRow40(void)` at 0x80096E3C (Character Select, function
  kind, 16-byte entry guard). The readable Init already calls it that way. No
  adapter is needed.
- **Ordering constraint.** Code in Select Extension (800A2000, 800A20A4, the
  C cave 800A2600, the preview at 800A2200) is valid only after this call
  returns. A C Init must not call into it earlier (REVIEW hazard 6).
- **Related ordinary binding.** `CE_IconGrid_InitWrapper` at 800A20A4
  (Select Extension):
  - Its signature matches IconGrid_Initialize: 7 arguments, a0..a3 plus caller
    sp+16, +20 and +24.
  - It zeroes 0x80097000..0x800972AB *before* allocating its frame, using t0
    and t1. It then copies the three stack arguments into its own outgoing
    area, makes a `jal` to 80092274 (C IconGrid_Initialize), and sets
    tpage = 15 for all 24 icons.
  - It returns 1 with `jr ra`. Ordinary o32.

## 5. Other CE detours touching the selection code

1. **State 12 → Init.** CE_SelectType_Practice (8002D8B0) is the dispatcher
   entry for state 12. If 8002ED48 == 2, it sets g_GameType = 3, then
   `j 8008F76C` with the dispatcher's ra and sp. It is a tail call into Init's
   entry, so Init must stay at 8008F76C as an ordinary `void(void)` (it does).
2. **UV thunk.** 8008F814 `j 800A243C` → `a2 = 800A2840; v0 = 0x80090000;
   j 8008F81C`. This is an interior continuation into Init. It becomes dead
   when Init is replaced. It is never callable.
3. **Random stage.** StageCursor_Input 80091628 `j 800A8064` (delay slot
   `nop`) → `jal rand`; then `v0 = rand % 13` using `divu`; 12 becomes 13;
   then `j 80091658` with `addu v0,v0,s5` in the delay slot. s5 = 0x800960F8
   (StageRing_StageIds) is live across the detour, and its own `jal rand`
   clobbers ra. That is harmless only because StageCursor_Input saved ra in
   its frame.
   - If StageCursor_Input becomes C, this must become an ordinary call:

     ```c
     int CE_Picker_RandomSlot(void) { int r = rand() % 13; return r == 12 ? 13 : r; }
     ```

     The table lookup `StageRing_StageIds[r]` happens in the caller.
   - Its picker address is not bindable (entry 43).
4. **Old preview fragment.** 800A8000 still contains
   `addiu sp,-32; sw s1,20(sp); j 800921C0` into StagePreview_UploadRetailPath.
   It is unreachable now: 800921B8 is `j 800A2200`, the C preview. The scan
   of 800A8000..800A8063 finds only 8002D9C0, which is the Archive_LoadEntry
   destination address, not a control transfer. Leave it unbound.
5. **CE_StageForRouteOpponent.** Non-o32 (§2). It matters only for a C
   CharacterSelect_TryCommit.
