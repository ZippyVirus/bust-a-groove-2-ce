# Runtime checks for the static lifecycle map (retail USA, cold boot)

Each line: where to stop or what to watch, and what the static reading (`MEMORY_MAP.md`) predicts. Use execution
breakpoints on the listed PCs and read registers there. Overlay PCs are only valid while that overlay is installed
(check the first word at the PC first). Suggested flow: Title -> 1P Character Select -> a 1P match on Shorty's
stage (stage 5) -> pause -> RETRY -> pause -> QUIT; then VS and Practice for the loader differences.

## Boot

| # | Check | Expect |
|---|---|---|
| R1 | sp at 8001E840 (Game_Main entry) | `0x80200000` (not 801FFF00) |
| R2 | word 80038320 | `0x00200000` |
| R3 | 8004F778..8004F7FF (state table) | as `MEMORY_MAP.md`; [14] = 800972BC (retail, not the CE 80018920 stub) |
| R4 | 80052CBC u16[6] | 4 6 5 3 2 0 |
| R5 | 80052F10/44/78, 80055F98 [5] | 801E2DAC / 801E2DCC / 801E2DF4 / 801E2E14 at every point of the run (write watchpoint on 80052F10..80052FAC and 80055F98..80055FCB: no hit) |

## Mode changes

| # | Breakpoint | Expect |
|---|---|---|
| M1 | 8002A7B0 (state 33 calls ModeOverlay_Load) | a0 = 80060CC4 byte: 2 entering select, 0 entering the match, 4 after QUIT |
| M2 | 8002A700 (Archive_LoadEntry in ModeOverlay_Load) | a0 = 5 / 4 / 2; a1 = sp+0x10 with sp = 801EAF48 (a1 = 801EAF58) |
| M3 | 8002A76C (Overlay_Install) | a0 = 801EAF58, a1 = 8008F6C0; after return: word at 8008F6C0.. equals the entry payload (sha256 of 0xF73B bytes at 8008F6C0 = body of entry 4) |
| M4 | 8001F834 (after the zero loop) while installing entry 4 | s1 = dest + body + zero = 801CC509; 8009EDFB..801CC508 all zero; 801CC510.. (P1 slot) untouched |
| M5 | 8008FC54 (select request) | s2 = 0x21, s3 (mode) = 0, s1 (next) = 14 for 1P |
| M6 | 8002A7D0 | a0 = next state (14 after select, 6 after QUIT) |

## Scene load (1P, Shorty's stage)

| # | Breakpoint | Expect |
|---|---|---|
| S1 | 80096574 (Match_Prepare calls Scene_LoadStep(0)) | 8008A310 = 800DDF98, 8008A314 = 80155234, 8008A304 = 8009F3C0, 8008A308 = 5 |
| S2 | 800322AC (entry 8 load) | a0 = 8, a1 = 800DDF98 |
| S3 | 80033FB8 (sub-step 0 read) | a0 = 80056778[P1 id] (e.g. 97 for char 4 costume 0), a1 = 800DDF98 |
| S4 | 800323B0 (P1 install) | a1 = 801CC510; a0 = DBI child inside 800DDF98.. |
| S5 | 8003255C (P2 install) | a1 = 801D3B64 |
| S6 | 800341C4 (stage read) | a0 = 242 (0xF2), a1 = 800DDF98 |
| S7 | 80032734 (stage install) | a1 = 801DB1B8; after return 801E4363..801E67D8 zero; 801DB1C4.. = entry 242/0 payload (sha256 of 0x91AB bytes = payload of `4f911a04..4854` minus its 12-byte header) |
| S8 | 800328A4 (Stage_Build) | a1 = 8009F3C0, a2 = 8008A2C8; after return 8008A2C8 = 8009F3C0 (Likely), 8008A2CC > it |
| S9 | 800342B0 / 800343F4 (model reads) | a1 = 800DDF98 / 80155234 |
| S10 | 80031E30 (first stage init jalr) | v0 = 801E2E14, a0 = 8008A2CC value; 801E67D8 = 0 after 801DB2BC |
| S11 | 80013644 first hit after S10 | first per-frame stage update; g_FlowPhase (8005E7B8) = 1 |
| S12 | the scratch 800DDF98..80152764 at S6 vs S9 | stage package bytes, then overwritten by the P1 model package |

## Retry / Continue / exit

| # | Breakpoint / watch | Expect |
|---|---|---|
| T1 | 8009761C (RETRY) | 8005FC92 becomes 1 |
| T2 | 80032234 (Retry's stage init jalr) | v0 = 801E2E14, a0 = the same value as at S10 (8008A300) |
| T3 | after RETRY | **no** hit on 8001F5E8 (Archive_StartRead) and 8001F7E0 (Overlay_Install) until the match runs again; 801E67D8 reset to 0; Match_Prepare reaches 8009659C (step 3) with no step 1/2 |
| T4 | 80096668 | 8005FC92 cleared |
| T5 | QUIT: 80097664..80097680 | 8005E7B4 = 33, 80060CC4 = 4, 80060CC0 = 6; then M1/M2 with entry 2 |
| T6 | after QUIT install | 801DB1B8.. still holds Shorty's overlay; 8008A2C8 still 8009F3C0, which reads 0 (zeroed by the entry 2 install only up to 80191CEA: 8009F3C0 is inside) |
| T7 | 1P loss -> CONTINUE | 80096768 sets 8005FC92; FinishMatch 80096D70 calls 80031E70; no archive read |

## Stack (for the render link)

| # | Check | Expect |
|---|---|---|
| R7 | sp at 80029F04 entry (Stage_DrawNodeList), 1P match | 801EAD98 + 0x15068 = 801FFE00 at entry, 801EAD98 after the prologue |
| R8 | sp at 80029D4C entry (Model_DrawTreeEntry) | 801FFCE0 before, 801EAC80 after the prologue (1P) |
| R9 | minimum sp after the Mesh_Draw prologue (80029588) over a Shorty frame | stage nodes >= 801EA438, dancer nodes >= 801EA198; compare with 801E67D9 (Shorty end) and 801EA098 (stage 11 end) |
| R10 | VS: sp at 80029F04 | 0x48 higher than R7 |

## VS / Practice

| # | Check | Expect |
|---|---|---|
| V1 | VsMatch_LoadScene 80099C9C | same buffers as S1 |
| V2 | Practice: 80034518 or 8003452C | a0 = 12 (Practice) before the character steps; 8008A318 or 8008A319 = 0xFF |
| V3 | VS challenger win | 8009D624 writes 8005E7B4 = 14, no state 33 / no ModeOverlay_Load |
