# Whole-program decomp (C + extracted assembly)

Started 2026-11-07. Goal: every BAG2 program (main executable and each overlay) builds from one source tree,
so anyone (Dylan, or an LLM) can rewrite any function in C and build it into BAG2CE. Functions not yet
converted stay as extracted retail assembly. Byte-matching the original compiler is a bonus, never a gate.

This is separate from `tools/ce_c.py` (`Build Edited C.cmd`), which still builds today's CE disc by
inserting compiled functions at their original addresses. Milestone 1 connects the two.

## Status

| Milestone | What | State |
| --- | --- | --- |
| 0 | Character Select: split, rebuild byte-identical, relocation audit, status table | **done 2026-11-07** |
| 1 | Character Select in the CE build: source split from the CE bytes (done), move the compiled CE C in, plug into the disc build, campaign/VS test | **in progress** |
| 2 | Matching check with the right PsyQ compiler (needs the library/compiler version finding) | open |
| 3 | Game Flow, Options and the other overlays | open |
| 4 | Main executable by subsystem (stays at fixed addresses until every overlay is source-built) | open |

Per-function state: [`DECOMP_STATUS.md`](DECOMP_STATUS.md) (generated).

## CE source baseline (Milestone 1, 2026-11-07)

Dylan chose to split the source from the **CE bytes**, not retail. `character_select` is now the CE overlay
(entry 5 of `BAG2_build/candidate/files/BUST2.BIN`, 0x77B0 bytes, 8008F6C0..80096E70); `character_select_retail`
is kept, assembly only, as the retail reference for matching work. The CE snapshot's SHA-1 is in
`decomp/splat/character_select.yaml`; first snapshot `225bc9c0…` (2026-11-07 candidate).

- Names: `symbols.csv` plus the compiled CE C helpers, read from ce_c's linked ELF
  (`select_functions.elf`, sections `.fn.<owner>` of Character Select routines only). Where compiled C moved
  a body (IconGrid_Draw now at 800945D8), the old entry, now a jump, is `<name>_entry`.
- The CE tail code (80096DD4..80096E70) is `src/character_select/character_select_tail.c`, linked after the
  data as in the file.
- Jumps into other programs (`j 800A1900` etc.) get fixed addresses in `undefined_extra.txt`.
- Data tables are split as words (`type:u32`), so pointers inside them become symbols. Otherwise spimdisasm
  typed tables by the compiled C's halfword reads.

**Rebasing.** The rest of the CE build (Studio edits, port tools that patch this overlay at fixed offsets,
`ce_c.py`) keeps changing entry 5. `split` refuses a new snapshot; `split --rebase` accepts it and regenerates
the assembly, while functions already converted to C in `src/` stay as written.

**Relocation hazards (Confirmed, 5):** CE C compiled by `ce_c.py` shares one `lui $s0, 0x8009` across several
globals (CharacterSelect_Init, SelectCursors_Setup, SelectState_Choosing, Challenger_Begin), so no
relocation pairs with it. Those functions must be in `src` as C before the overlay is relinked; the audit
lists them on every build.

## Commands

```
python tools/bag2_decomp.py split character_select    # extract the CE snapshot + names, run splat
python tools/bag2_decomp.py split character_select --rebase   # accept a newer CE candidate
python tools/bag2_decomp.py build character_select    # compile + link from source, audit, compare
python tools/bag2_decomp.py build character_select --match   # also fail unless byte-identical
python tools/bag2_decomp.py status                    # rewrite docs/DECOMP_STATUS.md
```

`build` runs `split` by itself on a fresh checkout. One-time setup, from the project folder
(`C:\Bust a Groove 2 CE`, not a worktree):

```
python -m venv .venv_decomp
.venv_decomp\Scripts\python -m pip install -r tools\requirements-decomp.txt
```

The compiler and binutils are the existing `tools/toolchains/psn00bsdk-0.24` (mipsel-none-elf GCC), the same
ones `ce_c.py` uses. `BAG2_MIPS_BIN` and `BAG2_PROJECT` override where they and `extracted/` are found.

## Files

| Path | Committed | What |
| --- | --- | --- |
| `decomp/splat/<program>.yaml` | yes | splat config: where code, data and bss start |
| `src/<program>/*.c` | yes | **the source**: C functions plus `INCLUDE_ASM` lines for the rest |
| `include/common.h`, `include_asm.h`, `macro.inc` | yes | types, the INCLUDE_ASM macro, label macros |
| `decomp/splat/tested.json` | yes | test evidence per function (feeds the status table) |
| `tools/bag2_decomp.py`, `tools/bag2_decomp_status.py` | yes | the driver and the status table |
| `BAG2_build/decomp/<program>/` | **no** | retail bytes, symbol list, assembly, linker script, objects, ELF |

Never commit the assembly or the extracted bytes: they are game code. They are regenerated from
`extracted/USA/BUST2.BIN`, whose SHA-1 is checked.

Names come from `decomp/<component>/symbols.csv` (the same names applied in Ghidra). Unnamed functions and
data get splat's `func_`/`D_` names. After renaming things, re-run `split`. Splat never overwrites an existing
`src` file. If a split adds or removes blocks, `build` stops and lists the INCLUDE lines to fix.

## Converting a function

1. Read its assembly, `BAG2_build/decomp/<program>/asm/nonmatchings/<program>/<Name>.s`, and any readable C in
   `decomp/<component>/readable` (that C may describe CE behaviour, so check it against the assembly).
2. Replace its `INCLUDE_ASM(..., Name);` line in `src/<program>/<program>.c` with the C function.
3. `python tools/bag2_decomp.py build <program>`. The output may now differ from retail. That is expected.
   The build fails only on compile/link errors or a failed relocation audit.
4. Test it (differential or runtime), add the evidence to `decomp/splat/tested.json`, and run `status`.

## How the build stays relocatable

splat splits the binary at every function and labelled data block, and spimdisasm writes each address as a
symbol (`%hi(Name)`, `jal Name`, `.word Name`). The linker places everything again from the source order, so a
function that grows pushes everything after it, and every reference follows.

`build` proves this every time. It links with `--emit-relocs` and checks that every address inside the
program has a relocation. That covers `jal`/`j` into the program, `lui` of a program address, and data words
pointing into the program. A bare number would silently keep pointing at the old location.

Two things splat missed, both now handled in `bag2_decomp.py`:

- **Pointers into the middle of rodata.** The name tables point at strings inside one block (for example
  `8008F714`). spimdisasm only symbolizes a data word whose target starts a symbol. `split` therefore adds a
  `D_` label at every in-program address that data points to.
- **New C globals.** splat's linker script keeps only the sections each file had in retail. `build` writes
  `<program>.build.ld`, which also keeps a C file's own `.data`/`.bss`.

Verified 2026-11-07 (**Confirmed**): replacing `SelectState_Setup` with a longer C version moved every later
function by 0x10, updated the calls to them (for example `jal SelectCursors_Setup`), put the new global in
bss after `g_SelectScreen`, and passed the audit.

## What is not known yet

- **Open (Milestone 1):** how the source build replaces entry 5 in the disc build, and which external code
  calls into the overlay at fixed addresses (those entries must stay put or be updated).
- **Unknown:** whether a relinked overlay runs in game. The overlay is loaded from a fixed archive entry with
  fixed RAM after it (the Select Extension at 80098000), so a larger overlay must still fit. That is
  Milestone 1.
- **Likely:** the retail compiler is GCC 2.x via PsyQ. Modern GCC saves `$ra` at `0x14($sp)` where retail uses
  `0x10($sp)` (seen in `SelectState_Setup`), so modern GCC will not byte-match. The PsyQ library version is
  recorded in project memory (USA exe built with PsyQ 4.7). The matching compiler is Milestone 2.
- splat prints "Unable to determine a segment" for the main-executable names in the symbol list. They are
  outside this program on purpose, and the output is unaffected.

## Milestone 1 findings so far (2026-11-07)

**Inbound fixed references (Confirmed by scanning the candidate):** entry 40 (Select Extension) has 35 and
entry 43 (Stage Picker) 38 `j`/`jal`/data words that land inside entry 5, several mid-function (CE hooks
returning into select code, e.g. `j 8008F81C`, `j 80092ED0`). The main exe has ~39 hits in the range, but
other overlays share that RAM, so each needs checking. Proposed: link entries 5, 40 and 43 as one group
(each split, one link) so these become symbols; main exe pinned. Alternative: keep every inbound target fixed.

**Moving the compiled CE C into src (design notes):**
- ce_c compiles whole readable units (`decomp/character_select/readable/character_select/*.c`) with `-Os`,
  `-fno-ipa-ra`, `-include function_prototypes.h` and `-D<Name>=Native_<Name>` for routines defined in other
  units, then keeps only the allowlisted sections. Compiling the same units with the same flags in `src` should
  reproduce the snapshot's instructions, which makes "matches" a real check of the migration.
- `bag2_select_externals.h` reaches five globals by absolute address (`RAM(type, addr)`); g_SelectScreen
  (80096CBC) is inside the overlay and is exactly the shared-base `lui` the audit reports. In the src build
  those must become `extern` symbols.
- After migration, src must be the only home of that C (ce_c stops compiling select units), so the disc
  integration lands in the same step.
