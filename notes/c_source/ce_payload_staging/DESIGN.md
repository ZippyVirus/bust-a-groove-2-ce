# Step 3 staging: DEBUG/TWEAKS controller from C

Status 2026-10-22. Staged only. Another agent was editing `tools/ce_c.py`,
`tools/ce_c_functions.py` and `BAG2CE_CompileC.java`, and was using DuckStation. By
the user's choice, nothing shared has been changed: no build, no Studio edit, no
emulator use. Everything below lives in this folder and its `out/` directory.

## What is staged

| File | Purpose |
|---|---|
| `ce_pages.c` | Build-grade source; it will replace `decomp/options/readable/ce_pages.c`. It is the reviewed reconstruction plus a commented **Editable controls** block: `CEOptions_RowY`, the cursor layout (in a build-only `.ce_layout` section), LABEL_X, VALUE_X, popup offsets and frame size, palettes, colors, sound ids, page rows/strings, row ranges, Back targets, setting bits, value labels and DEBUG launch progressions. |
| `ce_c_payload.py` | Payload compiler; it will become `tools/ce_c_payload.py`. MIPS-I o32 `-Os -G0` (same flags as the function compiler, without the select prototypes include). Links one flat `.payload` image at 8009DF00 with `CEOptions_Update` first. Uses 10 explicit absolute bindings. Rejects relocations, undefined symbols, unreviewed globals, wrong bindings, a misplaced entry and anything past 8009E800. Writes a receipt with compiler/ELF/payload hashes. |
| `run_staged.py` | Compiles the staged source without touching shared paths. |
| `equivalence.py` | Offline MIPS-I interpreter check of the generator assembly against the compiled C (below). |

Compiled result, `out/payload.bin`: 2100 bytes, SHA256 `79e9f33dc956c6f3…`,
1549 bytes packed with the current encoder (1529 with an optimal parse).
Entry and hooks: Update 8009DF00, PopupHook 8009E3C4, TransitionHook 8009E430,
MainLabels 8009E454, RowY 8009E460, State 8009E468, PageRows 8009E46C.

## Review against the generator (`build_debug_menu.py::generate`)

Branch-for-branch match:

- Main-list entry: rows 3/4 with X, blocked when the native submenu, popup,
  0x80191AA8 or the transition is active.
- The shared state+3 byte: popup choice 0/1, or 2 for a pending Stage Select
  fade.
- Popup cancel, toggle and confirm, including the setting-byte read-modify-write.
- Back targets, including the saved main row.
- Wrapping Up/Down, with Up winning when both are pressed.
- The TWEAKS, DEBUG and STAGE pages' actions.
- Both launch paths, with identical RAM writes.
- Input blocking of all four pad halfwords.
- Label pointer fill, then the native update, then rows 3-4 and the value
  column, then the open popup's choices.
- The popup frame stays in the hook (layering).
- The transition hook returns 0 while Stage Select is pending.

## Offline equivalence evidence

`equivalence.py` runs one frame of `CEOptions_Update`, `CEOptions_PopupHook` and
`CEOptions_TransitionHook` in both builds, across:

- every page and row;
- popup on and off;
- choice 0, 1 and 2;
- nine pad combinations on either pad;
- three setting-byte values;
- peak 0 and 1;
- a saved main row of 3 or 4;
- native popup busy.

Game routines are stubs that record their arguments, with strings dereferenced
and stack arguments included. Each case must produce the same call sequence,
the same writes to game RAM and the same page/popup/saved-row/choice state.
Every C entry must also return with sp, s0-s7, gp and fp preserved.

- Result: **13,470 runs equivalent.**
- Negative controls: changing LABEL_X, a Back row or a setting write each
  produced a reported mismatch, so the harness discriminates.
- Limits: the stubs do not model the native update's own side effects, the
  interpreter ignores MIPS-I load-delay timing, and this is not a runtime test.

## Blocker: packed capacity

The stream must fit Title and Options' archive padding. Entry 2 had 0x70B bytes
of padding and the generator already uses 0x700 of it. The loader takes 228
bytes, leaving **1561** for the stream.

| Payload | Unpacked | Packed (current encoder) | Optimal parse |
|---|---|---|---|
| generator assembly | 2053 | 1463 | 1445 |
| compiled C | 2100 | 1549 | 1529 |

The C fits today, with 12 bytes to spare. Step 4 (cursor pulse, held repeat and
popup growth on the added pages) will add code and will not fit.

Tried without success:

- Compiler options: `-Os` is already the smallest; disabling inlining or using
  `-O2` is larger.
- Restructuring the tables: smaller unpacked, but packed got worse (1576–1629).
- LZSS split variants (10/6, 12/4, 13/3): 1529–1558.

Deflate would reach about 1290 bytes, but an inflate decoder does not fit the
loader space.

Options for more room, each needing emulator access to prove:

1. **Integrate now as is** (12 bytes spare). C becomes authoritative, and
   capacity is solved before step 4.
2. **Move the loader into proven-dead exe code** (about +200 bytes). The static
   dead list in `notes/frida_port_research/roster/dead.txt` is unreliable: one
   "dead" range contains `strlen`/`strncpy`, which the C build calls. The
   remaining free candidates are 100–204 bytes each, so a smaller loader would
   be needed, plus a runtime breakpoint proof.
3. **Load the payload uncompressed from a repurposed archive entry** with the
   game's file reader during Options init. This gives large capacity and makes
   the Studio component a plain `entry` locator with no repacking. It needs a
   proven-unused entry (entries 0 and 1 are DFS archives of 31 KB and 313 KB,
   only noted as "unused or unknown") and the Options file-read routine.
4. **Move the temporary file buffer above 8009E800** to raise the 2304-byte
   unpacked limit. This does not help the packed limit by itself.

## Integration plan (once shared files are free)

The goal is the existing C-function model: the base stays stable and C arrives
as guarded Studio edits.

1. The base generator stops authoring behavior. `build_debug_menu.py` keeps the
   loader, archive growth, buffer move and hook sites, and its payload becomes
   a frozen reference: the compiled C at integration time, recorded with its
   hashes, as table_reference.json is for the tables. `generate()` is deleted.
2. The C importer (`ce_c.py` plan) adds guarded regions:
   - CE Options Pages: the whole payload.
   - Title and Options hook sites:
     - `jal` at 80092864 (popup hook) and 80093364 (transition hook);
     - lui/lw pairs at 80093420/70/BC (MainLabels);
     - native label y at 8009C3C8+8n;
     - cursor table at 8009C454;
     - VIBRATION y at 80093278.

   These regions are built from the C symbols, `CEOptions_RowY` and
   `.ce_layout`, so moving functions or rows in C never needs Python. The
   loader's end constant is owned too if the payload size varies.
3. One-time Studio rebase, with an explicit guarded tool:
   - Recompute the Title and Options and CE Options Pages baselines from the
     new base.
   - Refuse if any exported edit overlaps a changed range.
   - Update the program bytes, the baseline option and the block size.
   - Record the provenance.

   Existing edits elsewhere are kept byte for byte.
4. Test:
   - unit tests and the equivalence harness;
   - build;
   - a cold boot of every route (TWEAKS, SOUNDTRACK, RIVALS, DEBUG Stage
     Select and Ending Viewer, Back paths, popup confirm and cancel);
   - native Options and VIBRATION;
   - card hash unchanged;
   - one reversible C edit (for example LABEL_X), then restore.

## 2026-10-22: live payload changed in Studio

The CHARACTER POOL work (`notes/CHARACTER_POOL.md`) edited the CE Options Pages program and two
Title and Options hook sites; the popup hook now lives in the exe at 8002EE84. `ce_pages.c` here
still reproduces the older generator payload. Port those changes before integrating it.
