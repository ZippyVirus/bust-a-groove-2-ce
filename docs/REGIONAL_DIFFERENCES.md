# REGIONAL_DIFFERENCES.md

Base version for CE: **USA** (user decision). JPN is used for comparison and porting.
Per-channel audio details: **XA_AUDIO_MAP.md**. Function address map: **notes/funcmap_USA_JPN.csv**. Endings: **ENDINGS.md**.

## Summary table
| Area | USA | JPN | Status |
|---|---|---|---|
| Exe | SLUS_011.59, entry 0x80038270, 0x4E800 bytes | SLPM_862.19, entry 0x80035D98, 0x4D000 bytes | Confirmed |
| Build dates (ISO timestamps) | exe 2000-06-23 | exe 1999-03-07 | Confirmed |
| Functions found / matched | 721 / 640 matched | 683 | Likely (funcmatch) |
| Function layout | different link order from JPN | | Confirmed (e.g. USA 80035C48 = JPN 80018CD0) |
| PsyQ libraries | Library 4.7 (2000-02): every module matches 4.7, five match only 4.7 | Library 4.4 (1998-09): eight modules match 4.4 and not 4.5 | USA Confirmed, JPN Likely (docs/PSYQ_SIGNATURES.md) |
| BSS end / main overlay address | 0x8008F6C0 / 0x8008F6C0 | 0x8008E780 / 0x8008F890 | Confirmed (startup code, exe table 0x80010E50 / 0x80010CDC) |
| Resident overlay | none (that code is in the exe) | entry #3 (4.3 KB) at 0x8008E780 | Likely |
| Overlay mode table | 0x80052CBC: modes 0-4 → #4,6,5,3,2; mode 5 → #0 (not code) | 0x80051934: → #5,8,7,4,2; mode 5 → #6 (BPE, disc-lid error screen) | Confirmed (static) |
| XA files looked up at boot | 4 (`BUST2_01-04`) | 28 (`BUST2_01-04` + `BUST2E01-24`) | Confirmed (name tables) |
| XA play limit | track < 32 | track < 224 | Confirmed (static) |
| XA length / volume tables | 32 entries (0x80056B88 / 0x80056BC8) | 224 entries (0x800555A8 / 0x80055768) | Confirmed |
| BUST2E01-24.XA | on disc, byte-identical to JPN, not named by the exe | used | Confirmed |
| **Ending scripts** | set-up 0x80092450 hard-codes the "no ending" scripts (char 6 keeps his own); per-character tables still present at 0x80099EAC but unreferenced | set-up 0x8009269C reads table[t][character] at 0x8009A1CC | Confirmed (static) |
| Ending update | handles 7 of 10 script slots | handles 10 | Confirmed (static) |
| Ending host overlays (#252, 274, 294, 320, ...) | DBI_ 22,424 bytes | 22,604 bytes; textures/SEDT identical | Confirmed |
| Character themes | Comet/Kelly/Shorty/Kitty-N English in BUST2_01; JP originals moved to BUST2_03 | JP in BUST2_01 | Confirmed (hash + ear) |
| Title / select announcer | re-recorded (BUST2_02 ch4-6) | original | Confirmed (hash + ear) |
| BUST2.BIN entries | 501 (156 USA-only) | 467 (122 JPN-only) | Confirmed |
| BUST2.BIN contents | 801 TIM images, 104 code overlays | 671 TIM, 106 overlays | Confirmed (inventory) |
| Ending-show images | still present (e.g. #270, #314, #419), identical to JPN | used | Confirmed (seen + hash) |

## Where the BUST2.BIN differences are (USA top-level entry ranges with no identical JPN copy)
2-6 (all 5 top-level code overlays), 8-11, 13-14, **51-122** (a block of 72), 131-132, 159-194, 199-200, 203-204, 231-245, plus single entries 252, 274, 294, 313, 320, 344, 360-361, 366, 384, 387, 410, 415, 423, 448, 485.
- 87-122 (USA) = per-character code overlays (JPN 53-88); they carry some of the ending scripts, relocated. Confirmed.
- 231-245 = the 15 stages (each with its own code overlay); stage 12 = #245 is the ending TV studio. Confirmed.
- 252, 274, 294, 320, 344, 366, 387, 410, 415, 423, 448, 485 = the 12 per-character ending host blocks (US code overlay changed). Confirmed.
- The rest: **Unknown** (probably localized images).

Entry number mapping (from content hashes): USA 15-32 = JPN +2; USA 123-230 ≈ JPN −33/−34; USA 246-500 ≈ JPN −34.

## Integration notes for CE
- **JP/EN theme option:** the JP themes are already on the US disc, so no audio needs adding. See the session-2 answer key for the code side.
- **Endings:** see ENDINGS.md. All data survives (audio, scripts, models, images). Code work: pointer choice in overlay #3, three event loops in the ending update, and XA support for tracks 32-223 in the exe (names, positions, limit, length and volume tables). The dialogue images carry Japanese text.
- **Never port by address:** the link order differs, so always go through the function map and verify in Ghidra.

## Open questions
- What is in the rest of the USA-only entries 51-86?
- What are the 38 TIMs that failed to convert?
- What do the 429 "other" blocks and 190 SEDT blocks hold?

## Hiro (cigarette)
JPN Hiro has a cigarette; USA removed it from both meshes and texture pages, replaced the attack icon and the character-select icon with "I ♥ ME", and removed the calls to the smoke routines (the routines remain in the USA overlays). **Confirmed** (bytes; icons seen). Details and restore tool: notes/hiro_jp_restore/FINDINGS.md.
