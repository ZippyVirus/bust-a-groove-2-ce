# PsyQ library signatures in the BAG2 executables

Checked 2026-11-06 and 2026-11-07 with `tools/psyq_sigmatch.py` and
`tools/psyq_compare.py`. The PsyQ library releases came from the project PC:
`C:\Bust a Groove 2 CE\psyq` (4.6) and the archives from
`https://psx.arthus.net/sdk/Psy-Q/`, unpacked in
`C:\Bust a Groove 2 CE\psyq_releases` (see the table below). The SDKs and
the game files stay outside the repository. This repository holds only the
tools, the resulting name lists (`decomp/main_executable/psyq_symbols_USA.csv`,
`psyq_symbols_JPN.csv`) and this note.

## What it does, in plain words

Bust a Groove 2 was written in C and linked with Sony's PsyQ libraries
(`LIBGPU.LIB` for graphics, `LIBCD.LIB` for the CD drive, and so on). A `.LIB`
file is a bundle of compiled object modules. Each module holds machine code
with holes in it. Every place where the code mentions something whose address
is only known at link time, such as `jal VSync` or the `lui/addiu` pair that
loads a global's address, has a relocation record. The record tells the linker
to fill in the hole.

The tool reads those modules and copies each module's code with every hole
blanked out. It then looks for that pattern in the game's executable. A
function the game linked appears byte for byte, except in the holes. The
holes are where it differs, because the linker put its own addresses there.

A match also reveals more. When a matched function contains `jal SomeName`,
the bytes the linker wrote into that hole show where `SomeName` was placed.
The tool uses that in two ways:

- **Cross-check.** If `SomeName` was also found by its own bytes, both
  addresses must agree. All 141 such pairs agree in the USA exe. One false
  match was caught this way: `SpuRead` and `SpuWrite` differ only in a blanked
  call, so `SpuRead` "matched" at `SpuWrite`. The call target showed it was
  `SpuWrite`, and the tool rejected `SpuRead`.
- **Tie-breaking.** Tiny wrappers are often identical once the holes are
  blanked. For example, `CdPosToInt` and `DsPosToInt` have the same code. The
  name a matched caller actually calls decides which one it is.

Comparing releases works the same way. A module that changed between two
releases matches only the release the game was linked with.

## Which release each game used

| Set | Source archive | Library date (first module) |
|---|---|---|
| 3.0 | `[SONY].PlayStation Programer Tool.iso` (PSX\LIB) | 1995-03-14 |
| 3.5 | `PSYQ_SDK.zip` → `LIB35.ZIP` | 1996-05-15 |
| 4.0 GPU patch | `PSYQ_SDK.zip` → `LIB40.ZIP` (Patches\gpu401, LIBGPU only) | 1997-07-29 |
| 1998 patches | `PSYQ_SDK.zip` → `psyq\psx\lib\patches` (LIBCD, LIBDS, LIBMATH, LIBPAD) | 1998-06/08 |
| 4.4 | `PSYQ_SDK.zip` → `Lib44.zip`; identical to the 4.4 Japan disc | 1998-09-25 |
| 4.5 | `PSYQ_SDK.zip` → `Lib45.zip` | 1999-02-05 |
| 4.6 | `Psy-Q_46.zip`, `Runtime Library 4.6.7z` and the PC copy, all identical | 1999-07-23 |
| 4.7 | `Psy-Q_47.zip` | 2000-02-16 |

The DTL-S3030, S3035 and S3040 discs contain debugger and compiler tools, not
libraries. The 4.5 MFD archive is a split RAR that bsdtar could not unpack;
`Lib45.zip` stands in for it. `psyq-4.7-converted` is 4.7 converted to GNU
format, so it was not needed. Releases 3.6 to 4.3 are not in the collection.

**USA (SLUS_011.59, 2000-06-23) linked 4.7. Confirmed.** All 207 matched module
positions agree with 4.7. Five of them match 4.7 and no other release:
`SpuSetReverb` (LIBSPU S_SR), the pad `PDRESRES` module, and three small
LIBGTE/LIBC/LIBAPI modules. Two other hits matched only 4.4 or 4.5, but they
were stray hits of tiny modules lying inside larger 4.7 modules. 4.7 also
explains what looked like version drift against 4.6: SpuSetReverb and
`_padSioRW` now match exactly.

**JPN (SLPM_862.19, 1999-03-07) linked 4.4. Likely.** Eight modules match 4.4
and not 4.5, among them LIBSND VM_F, LIBCD SYS and BIOS, LIBCARD INIT and
PATCH, and LIBPAD PADIF. Some JPN hits match only 4.6 or 4.7. These are the
small modules that later releases split off, such as LIBGTE NOM into NOM_4,
NOM_5 and so on, and each one sits inside a larger 4.4 module that also
matches. The `$Id` strings in both exes are the same (`intr.c 1.75`,
`bios.c 1.86`, `sys.c 1.140`), because those files did not change between
4.4 and 4.7.

## Results for SLUS_011.59 (USA retail, against 4.7)

| Level in the CSV | Count | Confidence | Meaning |
|---|---|---|---|
| `module` | 365 | Confirmed | The whole object module matches at one unique address. |
| `xref` | 12 | Confirmed | A look-alike wrapper, settled by a matched caller's `jal`. |
| `shared` | 3 | Unknown | Identical code with no caller to tell them apart (`SsSeqPause/Replay/Stop`, `SsSepSetRitardando/Stop`, `CdMix/DsMix`). |

By library: LIBGTE 63, LIBGPU 54, LIBSND 51, LIBSPU 47, LIBAPI 47, LIBCD 46,
LIBPAD 24, LIBCARD 17, LIBETC 15, LIBC 13. The whole library area
(`0x8003832C`–`0x8004ED8C`) is accounted for apart from those three wrappers.

Some modules start with a static (file-local) function. The library does not
keep its name, so the tool labels it `<LIB>_<module>_static_0000`. The largest
are `LIBCD_BIOS_1_static_0000` (`0x8004288C`, 1,380 bytes), the CD
interrupt reader that CD_sync, CD_ready and CD_cw call; `LIBCD_CDR_1_static_0000`
(`0x8004436C`); and `LIBSND_SSSTART_static_0000` (`0x800399EC`), which
SsStart and SsStart2 call.

JPN against 4.4 gives 467 entries in `psyq_symbols_JPN.csv`: 462 Confirmed
and 5 shared. It has more LIBGTE entries (119) because the older LIBGTE
modules are larger and pull in more functions.

### The functions already named in the decomp

All of them were confirmed. The coordinator's list:

| Address | Name | Module |
|---|---|---|
| `0x8004010C` | VSync | LIBETC VSYNC |
| `0x80048474` | ClearOTagR | LIBGPU SYS |
| `0x800485EC` | PutDrawEnv | LIBGPU SYS |
| `0x800486AC` | DrawOTagEnv | LIBGPU SYS |
| `0x800487B8` | PutDispEnv | LIBGPU SYS |
| `0x80048234` | LoadImage | LIBGPU SYS |

Every PsyQ routine in `decomp/main_executable/annotations.json` also matched,
51 entries in all. Fifteen were raised from Likely to Confirmed, including
SetPolyFT4, SetSemiTrans, GetTPage, GetClut, SetGeomOffset/Screen,
RotMatrix, SetRotMatrix, ApplyRotMatrixLV, CdControl, CdRead, CdReadSync,
CdPosToInt and CdIntToPos. Their evidence cites the first (4.6) run, and they
match 4.7 identically. Four project names differ from the SDK names. The SDK
names are recorded in the evidence, and the project names were left alone
because C code uses them:

| Address | Project name | SDK name |
|---|---|---|
| `0x80038400` | Spu_GetAllVoiceStatus | SpuGetAllKeysStatus (LIBSPU) |
| `0x80038F64` | Delay_Spin | _spu_Fw1ts (LIBSPU internal wait loop) |
| `0x8004B6BC` | SetDefaultExitFromException | ResetEntryInt (the same BIOS B0:18 stub) |
| `0x8004B6CC` | SetCustomExitFromException | HookEntryInt (the same BIOS B0:19 stub) |

The match also answers two questions in `docs/PS1_SDK_REFERENCE.md`:
`0x800441CC` is **CdControlB** and `0x80040FCC` is **CdSearchFile**, both
Confirmed.

### Struct and header check

The packet structs in `decomp/character_select/readable/bag2_select_externals.h`
(`DR_TPAGE`, `SPRT`, `TILE`, `LINE_G2`, `POLY_FT4`) match `LIBGPU.H` field for
field. `OT_LINK` matches what `addPrim` does: it keeps the length byte and
swaps the 24-bit address. The prototypes there use project types such as
`void *` and `s16 *` where the SDK uses `POLY_FT4 *` and `RECT *`. This has no
effect on the generated code. The check used the 4.6 headers. The game used
4.7, so if a header question ever depends on the exact release, check the 4.7
`INCLUDE` folder in `psyq_releases`.

## CE builds reuse unused library functions

The CE workspace's Main Executable no longer has library code at 32 matched
addresses. Examples are ClearOTag, DrawOTag, SetDrawEnv, StoreImage,
`PAD_init`/`InitPAD`/`StartPAD` and the `_spu_F*` helpers. CE code and data
now sit there. None of these 32 functions has a direct `jal` caller or a
pointer to it anywhere in the retail exe, which fits the relink's dead-code
reuse. In the CE candidate exe (`BAG2_build/candidate/files`), 325 addresses
still match against 4.6. Most of the difference is these 32 functions. The big modules,
such as LIBGPU SYS, also stop matching as a whole, so their tiny wrappers lose
the caller evidence that settled them. `CdSearchFile` and `SetInitPadFlag` no
longer match as a whole either, although their first words are unchanged:
the CE build has altered something inside them. What changed is **Unknown**.
Check this before relying on those two in CE code.

## Ghidra

`ghidra/scripts/BAG2CE_ApplyPsyqSymbols.java` (names only, no byte changes)
applies the CSV to the open program. Before naming an address it checks that
the CRC-32 of the first 8 bytes still matches. On the Studio Main Executable
it has renamed 244 default-named functions in total (233 from the 4.6 list,
then 11 more from 4.7: the static helpers and the pad and CD functions 4.6
missed). It added 49 labels where no function was defined. It kept 4 project
names, adding the SDK name as a second label, and skipped the 32 reclaimed
addresses. Each named address has a plate comment giving the library, module
and match level.

## Rerunning

```
python tools/psyq_sigmatch.py --lib "C:/Bust a Groove 2 CE/psyq_releases/libs/Psy-Q_47.zip/LIB" \
    --exe "C:/Bust a Groove 2 CE/extracted/USA/SLUS_011.59" \
    --out <scratch>/psyq_report.json --csv decomp/main_executable/psyq_symbols_USA.csv
python tools/psyq_compare.py --exe <USA exe> --exe <JPN exe> \
    --set 4.4=<dir> --set 4.5=<dir> --set 4.6=<dir> --set 4.7=<dir> --out <scratch>/compare.json
```

`psyq_sigmatch` takes about 90 s. `psyq_compare` loads every set, searches
each distinct signature once, and lists the releases that match at each
address. Use `C:/` paths, not `/c/` paths, in Git Bash: the `NAME=DIR`
arguments are not converted.

## Limits

- A signature with fewer than 4 unmasked words (6 in `psyq_compare`) is not
  searched alone. Such functions are found only through their module or a
  caller. Tiny modules can also hit by chance, as SCNOFF did in game code.
  Read a single-release hit of a tiny module with care.
- `size` in the CSV is the span to the next exported symbol. It can include
  static helpers that follow a function in the same module.
- LIBGS, LIBHMD, LIBMATH, LIBMCRD, LIBMCX, LIBSIO and LIBTAP had no matches,
  so the game does not link them. This is Likely.
- Overlays in BUST2.BIN were not searched.
