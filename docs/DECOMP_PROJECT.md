# Whole-program decomp (C + extracted assembly)

Started 2026-11-07. Goal: every BAG2 program builds from one source tree, so anyone (Dylan, or an LLM) can
rewrite any function in C and build it into BAG2CE, and a function may grow without "doesn't fit".
Functions not yet converted stay as extracted assembly. Byte-matching the original compiler is a bonus,
never a gate.

This is separate from `tools/ce_c.py` (`Build Edited C.cmd`), which still builds today's CE disc by
inserting compiled functions at their original addresses. Milestone 1 connects the two.

## Status

| Milestone | What | State |
| --- | --- | --- |
| 0 | Retail Character Select: split, rebuild byte-identical, relocation audit, status table | **done 2026-11-07** |
| 1 | `select` link group from the CE bytes (done), move the compiled CE C into src, plug into the disc build, campaign/VS tests | **in progress** |
| 2 | Matching check with the game's compiler (US exe links PsyQ Library 4.7; the compiler version is still Unknown) | open |
| 3 | Game Flow, Options and the other overlays | open |
| 4 | Main executable by subsystem (stays at fixed addresses until every overlay is source-built) | open |

Per-function state: [`DECOMP_STATUS.md`](DECOMP_STATUS.md) (generated).

## Programs and link groups

A *program* in `tools/bag2_decomp.py` is a link group: the archive entries that are in RAM together and
call each other. They are split together and linked in one step, so a jump from one into another is a
symbol and follows the code when it moves (Dylan, 2026-11-07: "the option that's easiest and most efficient
for modding").

| Program | Entries | Source |
| --- | --- | --- |
| `select` | 5 Character Select (8008F6C0, 0x77B0), 40 Select Extension (80098000, 0xF574), 43 CE select hooks and assets (800A8000, 0x1C0A0) | the CE candidate's bytes (Dylan, 2026-11-07); snapshot SHA-1 in `decomp/splat/select.yaml` |
| `character_select_retail` | 5, retail USA | reference for matching work; assembly only |

In `select`, Character Select is one splat segment, so its functions can grow and move. Entries 40 and 43
mix code with assets (TIMs, tables) and are split into **pinned regions** for now: their code may not grow
past its region. Both are configured in `PROGRAMS` (`movable=['character_select']`).

**Memory limit (Likely):** Character Select ends at 80096E70 and the buffers after it (entry 13's
compressed copy at 80096FCC, the CE icon group at 80097000) are fixed addresses. A larger overlay therefore
has about 0x15C bytes of headroom until those buffers are given linker-defined addresses too.

## Commands

```
python tools/bag2_decomp.py split select              # extract the CE snapshot + names, run splat
python tools/bag2_decomp.py split select --rebase     # accept a newer CE candidate
python tools/bag2_decomp.py build select              # compile + link from source, audit, compare
python tools/bag2_decomp.py build select --match      # also fail unless byte-identical to the snapshot
python tools/bag2_decomp.py status select             # rewrite docs/DECOMP_STATUS.md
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
| `decomp/splat/<program>.yaml` | yes | splat config: segments, code/data regions, snapshot SHA-1 |
| `src/<program>/*.c` | yes | **the source**: C functions plus `INCLUDE_ASM` lines for the rest |
| `include/common.h`, `include_asm.h`, `macro.inc` | yes | types, the INCLUDE_ASM macro, label macros |
| `decomp/splat/tested.json` | yes | test evidence per function (feeds the status table) |
| `tools/bag2_decomp.py`, `tools/bag2_decomp_status.py` | yes | the driver and the status table |
| `BAG2_build/decomp/<program>/` | **no** | bytes, symbol list, assembly, splat's C listing, linker script, objects, ELF |

Never commit the assembly or the extracted bytes: they are game code.

## Converting a function

1. Read its assembly, `BAG2_build/decomp/<program>/asm/nonmatchings/<file>/<Name>.s`, and any readable C in
   `decomp/<component>/readable` (that C may describe CE behaviour, so check it against the assembly).
2. Replace its `INCLUDE_ASM(..., Name);` line in `src/<program>/<file>.c` with the C function.
3. `python tools/bag2_decomp.py build <program>`. The output may now differ from the snapshot; that is
   expected. The build fails only on compile/link errors or a failed relocation audit.
4. Test it (differential or runtime), add the evidence to `decomp/splat/tested.json`, and run `status`.

## How the split and build work (and the splat gaps they cover)

- **Names.** `decomp/character_select/symbols.csv` (the names applied in Ghidra) plus the compiled CE C
  helpers read from ce_c's ELF (`select_functions.elf`; only sections owned by this group: `.fn.<owner>`,
  the select cave `.text`, relocated `.code.*`). Where compiled C moved a body (IconGrid_Draw now at
  800945D8), the old entry, now a jump, is `<name>_entry`. Unnamed routines get `func_<addr>`.
- **Unnamed routine starts.** CE hand-written code packs routines together; `split` marks every
  `addiu $sp, -N` that follows a `jr`/`j` + delay slot or zero padding as a routine start.
- **Cross-program labels.** CE hooks jump into the middle of select routines (`j 80092ED0`). `split` runs
  splat, finds every in-group address referenced but not defined in the referring file, and names it:
  `L_<addr>` (a global label) inside a routine, `func_<addr>` when it is called (`jal`) or starts right
  after a `jr`/`j` (a routine tail whose prologue lives in another program, e.g. 800921C0). It reruns splat
  until nothing is left (normally two runs).
- **splat's C listing.** splat only writes assembly for functions an existing C file lists, so it always
  writes a fresh listing to `BAG2_build/decomp/<program>/generated_src`. Missing `src/` files are created
  from it; existing ones are never rewritten, and `build` lists any difference (`check_sources`).
- **Pointers into data.** A `D_` label is added at every in-group address that data points to, and
  word-aligned tables are split as words (`type:u32`), so their pointers become symbols.
- **Jumps out of the group** (`j 800A1900`-style targets with no record) get fixed addresses in
  `undefined_extra.txt`.
- **Linker script.** `<program>.build.ld` adds new C `.data/.bss` to each output section and links code
  that follows the data in the file (the CE tail of entry 5) after it.
- **Relocation audit.** The link keeps its relocations (`--emit-relocs`). Every `jal`/`j`, `lui` pair and
  data word that reaches a movable entry must be a relocation. Code is recognised by the built function
  symbols, so the audit follows moved code.

**Verified 2026-11-07 (Confirmed):** all three entries rebuild byte-identical to the CE snapshot. Growing
`SelectState_Setup` by 0x10 bytes moved every later Character Select function, and the Select Extension's
`j L_80092ED0` (CE_Thunk_Portraits_Panel) and entry 43's jumps followed (`j 80092EE0`).

**Open relocation hazards (Confirmed, 6):** CE C compiled by `ce_c.py` shares one `lui $s0, 0x8009` across
several globals (CharacterSelect_Init, SelectCursors_Setup, SelectState_Choosing, Challenger_Begin), and
`CE_Thunk_IconUV_Init` (800A2444) passes `lui $v0, 0x8009` into the middle of CharacterSelect_Init. No
relocation pairs with these, so Character Select must not actually move until those functions are C in
`src/`. The audit lists them on every build.

## Next: moving the compiled CE C into src

- ce_c compiles whole readable units (`decomp/character_select/readable/character_select/*.c`) with `-Os`,
  `-fno-ipa-ra`, `-include function_prototypes.h` and `-D<Name>=Native_<Name>` for routines defined in other
  units, then keeps only the allowlisted sections. Compiling the same code with the same flags in `src`
  should reproduce the snapshot's instructions, which makes the status table's "matches" column a real
  check of the move.
- `bag2_select_externals.h` reaches five globals by absolute address (`RAM(type, addr)`). g_SelectScreen
  (80096CBC) is inside the overlay and is exactly the shared-base `lui` the audit reports. In `src` those
  must become `extern` symbols.
- After the move, `src/` is the only home of that C (ce_c stops compiling the select units), so the disc
  integration lands in the same step: the build writes entries 5, 40 and 43 from `select`.

## What is not known yet

- **Unknown:** whether a relinked group runs in game. Needs the disc integration and campaign 1P, Debug
  Stage Select and VS tests.
- **Unknown:** the main executable's references into the select range. About 39 words in the main exe fall
  in 8008F6C0..80096E70, but other overlays share that RAM, so each needs checking. The main exe CE cave
  (8002D868..8002DB48, `ghidra/assembly/frida_runtime.s`) jumps into select code and is the likely set.
- **Likely:** the retail compiler is GCC 2.x via PsyQ. Modern GCC saves `$ra` at `0x14($sp)` where retail uses
  `0x10($sp)` (seen in `SelectState_Setup`), so modern GCC will not byte-match retail.
