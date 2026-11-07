# PsyQ library signatures in the BAG2 executables

Checked 2026-11-06 with `tools/psyq_sigmatch.py` against the PsyQ SDK on the
project PC (`C:\Bust a Groove 2 CE\psyq\lib`, Runtime Library 4.6, July 1999).
The SDK and the game files stay outside the repository. This repository holds
only the tool, the resulting name list
(`decomp/main_executable/psyq_symbols_USA.csv`) and this note.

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
  addresses must agree. All 136 such pairs agree in the USA exe. One false
  match was caught this way: `SpuRead` and `SpuWrite` differ only in a blanked
  call, so `SpuRead` "matched" at `SpuWrite`. The call target showed it was
  `SpuWrite`, and the tool rejected `SpuRead`.
- **Tie-breaking.** Tiny wrappers are often identical once the holes are
  blanked. For example, `CdPosToInt` and `DsPosToInt` have the same code. The
  name a matched caller actually calls decides which one it is.

## Results for SLUS_011.59 (USA retail)

| Level in the CSV | Count | Confidence | Meaning |
|---|---|---|---|
| `module` | 340 | Confirmed | The whole object module matches at one unique address. |
| `func` | 14 | Confirmed | That function alone matches at one unique address. |
| `xref` | 8 | Confirmed | A look-alike wrapper, settled by a matched caller's `jal`. |
| `called` | 1 | Likely | A matched caller jumps here, but the bytes differ (`SpuSetReverb` at `0x8003CC1C`). |
| `shared` | 3 | Unknown | Identical code with no caller to tell them apart (`SsSeqPause/Replay/Stop`, `SsSepSetRitardando/Stop`, `CdMix/DsMix`). |

By library: LIBGPU 54, LIBGTE 62, LIBSND 50, LIBSPU 46, LIBAPI 46, LIBCD 40,
LIBPAD 20, LIBCARD 17, LIBETC 15, LIBC 12. The matches cover about 94% of the
library area (`0x8003832C`–`0x8004E340`, 90,300 bytes).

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
CdPosToInt and CdIntToPos. Four project names differ from the SDK names. The
SDK names are recorded in the evidence, and the project names were left
alone because C code uses them:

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
effect on the generated code.

## Library version

- **USA (2000-06-23):** the `$Id` strings embedded in the exe are byte-equal
  to the 4.6 SDK's: `intr.c 1.75`, `bios.c 1.86` and `sys.c 1.140`. The
  `Library Programs (c) 1993-1997` banner is also the same. Most modules match
  4.6 exactly. Some parts do not: a few LIBSPU and LIBSND functions such as
  `SpuSetReverb`, two blocks of about 1.4 KB in LIBCD around `0x8004288C` and
  `0x8004436C`, and LIBPAD `_padSioRW` (91% similar). The game was therefore
  linked against a release close to 4.6 but not identical to it. The exact
  version is **Unknown**. Those `$Id` files did not change between releases,
  so the strings cannot settle it.
- **JPN (SLPM_862.19, 1999-03-07):** 352 addresses matched, with many more
  partial matches in LIBGTE, LIBSND and LIBPAD. The JP exe predates SDK 4.6,
  so it must use an older library release. This is **Likely**. See
  `docs/REGIONAL_DIFFERENCES.md`.

## CE builds reuse unused library functions

The CE workspace's Main Executable no longer has library code at 32 matched
addresses. Examples are ClearOTag, DrawOTag, SetDrawEnv, StoreImage,
`PAD_init`/`InitPAD`/`StartPAD` and the `_spu_F*` helpers. CE code and data
now sit there. None of these 32 functions has a direct `jal` caller or a
pointer to it anywhere in the retail exe, which fits the relink's dead-code
reuse. In the CE candidate exe (`BAG2_build/candidate/files`), 325 addresses
still match. Most of the difference is these 32 functions. The big modules,
such as LIBGPU SYS, also stop matching as a whole, so their tiny wrappers lose
the caller evidence that settled them. `CdSearchFile` and `SetInitPadFlag` no
longer match as a whole either, although their first words are unchanged:
the CE build has altered something inside them. What changed is **Unknown**.
Check this before relying on those two in CE code.

## Ghidra

`ghidra/scripts/BAG2CE_ApplyPsyqSymbols.java` (names only, no byte changes)
applies the CSV to the open program. Before naming an address it checks that
the CRC-32 of the first 8 bytes still matches. On the Studio Main
Executable it renamed 233 default-named functions and added 46 labels where no
function was defined. It kept 4 project names, adding the SDK name as a second
label, and skipped the 32 reclaimed addresses. Each named address has a plate
comment giving the library, module and match level.

## Rerunning

```
python tools/psyq_sigmatch.py --lib "C:/Bust a Groove 2 CE/psyq/lib" \
    --exe "C:/Bust a Groove 2 CE/extracted/USA/SLUS_011.59" \
    --out <scratch>/psyq_report.json --csv decomp/main_executable/psyq_symbols_USA.csv
```

The run takes about 90 s. The JSON report also lists the unmatched gaps with
the best partial matches (`--near`).

## Limits

- A signature with fewer than 4 unmasked words is not searched alone. Such
  functions are found only through their module or through a caller.
- `size` in the CSV is the span to the next exported symbol. It can include
  static helpers that follow a function in the same module.
- LIBGS, LIBHMD, LIBMATH, LIBMCRD, LIBMCX, LIBSIO and LIBTAP had no matches,
  so the game does not link them. This is Likely: any of them could appear
  in a different release.
- Overlays in BUST2.BIN were not searched. They are game code, but a few
  could carry inlined or copied library code.
