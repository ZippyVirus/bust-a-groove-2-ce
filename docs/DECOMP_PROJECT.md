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
| 2 | Matching check: tool done; compiler = GCC 2.95.2 -O2 -G0 (2.7.2 ruled out); 3 retail functions match | **in progress** |
| 3 | Game Flow, Options and the other overlays | open |
| 4 | Main executable by subsystem (stays at fixed addresses until every overlay is source-built) | open |

Per-function state: [`DECOMP_STATUS.md`](DECOMP_STATUS.md) (generated).

### Progress toward the goal (2026-11-26)

Denominator for vanilla USA: the 2 November retail census, **3,251 function entries, 1,379,824 instruction
bytes** in 56 unique modules (see `DECOMPILATION_ARCHITECTURE_PLAN.md` section 2). The census can grow, so each
percentage holds only for that denominator. Numerators come from the generated `DECOMP_STATUS.md` (`src/select`
has not changed since it was generated on 2026-11-07), limited to the retail Character Select part of the
`select` group (`8008F6C0..80096E70`, 92 split functions, 26,056 bytes).

| Measure (vanilla USA) | Count | % of census code |
| --- | --- | --- |
| C in the whole-program source build (`src`) | 54 functions, 17,136 bytes | **1.24 %** |
| C that also matches the original bytes | 42 functions, 12,816 bytes | **0.93 %** |
| Retail entries with associated readable C (13 Nov audit; whole bodies, not equivalence) | 198 of 3,251 entries | 6.1 % of entries |
| Retail entries compiled into the CE build (13 Nov audit) | 51 of 3,251 entries | 1.6 % of entries |

By component, only Character Select has source-built code: 65.8 % of its bytes are C in `src` (49.2 % match).
Game Flow, Options, Stage Play, Mode 1, the character and stage overlays, the ending hosts and the main executable
are 0 % in the source build. Analysis and readable C cover some of them, but those do not count here.

BAG2CE source build: the `select` group (Character Select, Select Extension and the CE select hooks) is
71 of 140 functions in C, 20,564 of 31,064 bytes (**66.2 %**). Whole-image CE progress has no percentage yet,
because the denominator (every executable range of the final installed image, plan section 11) has not been
classified.

To refresh: run `python tools/bag2_decomp.py status select` (needs the Windows MIPS toolchain and the CE
archive), then recompute this table from the new `DECOMP_STATUS.md`.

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

**Compiled CE C (2026-11-07, Confirmed):** the 71 routines `ce_c.py` compiles into entries 5/40/43 are
compiled again by the decomp build from `decomp/character_select/readable` with ce_c's flags, prototypes and
`-D<Name>=Native_<Name>` bindings (`compile_ce_c_units`), and each is linked exactly where its assembly block
was (every INCLUDE_ASM block is its own `.text.<name>` section). `src/select/*.c` lists them as
`/* Name: compiled CE C ... */` comments. Diagnostic routines in those units are made local, so the assembly
of every routine that is not enabled stays the one used. ce_c's bindings become aliases of this build's
symbols inside the group (`ce_c_bindings.ld`). With `-DBAG2_DECOMP_LINK`, `g_SelectScreen` is a symbol
(`bag2_select_externals.h`; ce_c's own build is unchanged). Result: 53 of the 71 compile to the snapshot's
instructions (the rest differ through the symbolic g_SelectScreen or the old slot padding), entry 5 shrinks
from 0x77B0 to 0x73AC because the padding inside the old fixed slots is gone, and the relocation audit
reports no raw address into the movable entry.

**Jumps into the middle of compiled C (Confirmed, harmless today):** 13 `L_` labels are reached only from
the 14 `CE_Thunk_*` routines in entry 40 (800A2400..800A2518). Nothing in the group or the main exe jumps
to those thunks (scanned 2026-11-07), so they are dead leftovers from before the select code became C
(see `decomp/character_select/CONNECTIONS.md`, dated 2026-10-21). The other inner labels are branches
inside compiled routines that the split cut apart. `inner_labels.ld` keeps all of them at their old offsets
and the build prints them.

## Disc build (Milestone 1, 2026-11-07)

`BAG2CE_DECOMP=select python tools/ce_build.py build ...` installs the select group built from source into
the final (relinked) disc files, right after `tools/relayout.py` in `tools/build.py`
(`bag2_decomp.install`):

1. It stops unless the build's entries 5/40/43 are the snapshot the source was split from (otherwise:
   `split select --rebase`).
2. It builds `select` (the relocation audit must pass), writes entries 5/40/43 (entry 5 keeps its DBI
   header: `'DBI_'`, size, and per-overlay constant minus size; an entry that outgrows its sectors moves to
   the end of BUST2.BIN), and rewrites the fixed references other code makes into the group (`IMPORTS`):
   main-exe state table entries 13/16/17, CE cave jumps 8002D8D0/8002DAB0/8003FA5C/8005FF00, and the three
   `jal PolyFT4_DrawRect` in the select variants package (row 212). Each site must hold the snapshot value
   first.
3. It writes `DECOMP_INSTALL.json` (+ `DECOMP_INSTALL/row*.bin`). `check_port_compatibility.py` replays that
   receipt on top of the relayout of the prelink files, so `files/` must still be exactly reproducible.

Main-exe hits that belong to other overlays sharing 8008F6C0.. were excluded by the state that runs them
(state table: 2/3 title, 15 GameFlow_Update at 80096E04, 18-31 others). The scan of every archive row found
only row 212 calling into the group.

**Fixes found by the boot test (Confirmed):**
- Compiled C named main-exe globals at their Studio (pre-relink) addresses; the split and install use the
  final files. Names outside the group now go through `relayout.linked()` (both symbol_addrs and ce_c's
  bindings). Symptom: the select screen hung in the sound bank open after the first entry-13 load.
- The select variants package (row 212) reads Character Select data at fixed addresses (g_SelectScreen
  80096CBC.., LabelSheets 80096760) through shared `lui` bases. Character Select's data is now its own
  pinned segment at 800960BC; only the code before it moves (it may grow into the gap the old slot padding
  left, about 0x400 bytes).

**Runtime test, 2026-11-07 (test disc = current candidate + this install, `BAG2_build/tests/decomp_select`):**
cold boot → attract → Start → 1P character select (state 13): grid, cursor, portraits with the wave effect,
profile text, Heat/Comet/Bi-O, command-mode popup; confirm → first campaign match (Bi-O vs Strike) loads and
runs (state 15). CharacterSelect_Update now sits at 8008F9B8 (was 8008F9B0) and the state table follows.
The install replays byte-exactly onto the candidate files.
**Not yet tested:** VS select (states 16/17; statically checked: both table words hold the built
addresses), Debug Stage Select, a full port compatibility run (it needs a full build from one consistent
tree: the candidate was built from another workspace, so relayout cannot be re-run here).

## Milestone 2: matching the game's compiler (started 2026-11-07)

**Compilers on disk** (outside git): `psyq/bin/CC1PSX.EXE` = GCC 2.95.2 19991024 (PsyQ 4.6, Win32, runs
natively) with `ASPSX.EXE` 2.86; `psyq/psyq/CC1PSX.EXE` = GCC 2.7.2.SN.1 (DOS, go32; needs DOSBox, not
installed). No 2.8.x build was found in `psyq_releases/downloads` (the 4.5 and 4.7 archives hold no compiler).

**Tool:** `python tools/psyq_match.py FILE.c [--program character_select_retail]` preprocesses with the
mipsel GCC, compiles with CC1PSX `-O2 -G0`, assembles with ASPSX (which fills delay slots the way the game's
code does), reads the SN object with `tools/psyq_sigmatch.py` (from the PsyQ-signatures branch; record 0x3C
is one byte shorter in ASPSX objects) and compares every function word by word with the retail split,
relocated fields masked.

**First results on the readable select C (retail split):** `Motion_AccelToward`, `Motion_EaseToward` and
`IconGroup_SetPosition` match exactly. `SelectMusic_Start` differs in one instruction only: `lb` in retail
where the readable C has `lbu`, because the header declares `g_ChallengerFlag` as `u8` while the game reads
it as signed. Prologue order, `$ra` slot (0x14 with one saved register), delay-slot use and scheduling all
agree. Most other routines differ at the source level, not the compiler level: the readable C describes CE
behaviour, uses raw-address macros where the game used symbols (`ori` vs `lui/addiu`, and no register
reuse of the base), or has different local variable layouts.

**Compiler (Confirmed for these routines): PsyQ CC1PSX GCC 2.95.2, `-O2 -G0`.** Three routines match the
game exactly with it. The older GCC 2.7.2.SN.1 (run in DOSBox-X, `--cc 2.7.2`) matches none of them except
`IconGroup_SetPosition` (it gets 2/29 on `Motion_AccelToward`, 17/25 on `SelectMusic_Start`, with different
sizes), so it did not build this code. GCC 2.8.x is not on disk and remains untested, but it is not needed:
2.95.2 reproduces the game's instructions. The USA exe also links PsyQ Library 4.7 (Feb 2000), which ships
2.95.2. DOSBox-X 2026.10.01 portable is in `tools_ext/dosbox-x` (not in git).

## What is not known yet

- **Unknown:** whether a relinked group runs in game. Needs the disc integration and campaign 1P, Debug
  Stage Select and VS tests.
- **Unknown:** the main executable's references into the select range. About 39 words in the main exe fall
  in 8008F6C0..80096E70, but other overlays share that RAM, so each needs checking. The main exe CE cave
  (8002D868..8002DB48, `ghidra/assembly/frida_runtime.s`) jumps into select code and is the likely set.
- **Likely:** the retail compiler is GCC 2.x via PsyQ. Modern GCC saves `$ra` at `0x14($sp)` where retail uses
  `0x10($sp)` (seen in `SelectState_Setup`), so modern GCC will not byte-match retail.
