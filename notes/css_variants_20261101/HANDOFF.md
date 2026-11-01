# Character select variants (L1/R1, number, hint, FIRST GROOVE): handoff

Date: 2026-11-01. Client: Claude (primary checkout, branch `feature/css-variants` from
`gaso-port` 062bff9). Emulator: shared DuckStation on port 2346 (PID 7476), persistent card
`BAG2_build/memorycards/BAG2CE.mcd` (never written by these tests: no match was finished and no
Options save was made). Studio: canonical BAG2CE_Studio on port 8080; every byte import ran under
`tools/multi_llm.py run --resource ghidra`. Another client (`.claude/worktrees/command-bar-fill-fix`,
own Ghidra and own DuckStation PID 41784) was active at the same time; no shared files were touched
and my Studio imports waited until its build released the lock.

## What the player sees

- Each icon is a family. **L1** = previous variant, **R1** = next; both wrap. Cross or Circle
  confirm the variant shown (Circle no longer means "costume 2"); Triangle still cancels.
- A two-digit number (01, 02, ...) between `L1` and `R1` appears on every switch, stays for one
  second after the last switch and fades over a quarter second (timed in vblanks from libetc
  VSync(-1), 60/s on the NTSC disc). It uses the stats font (font 1) in font palette 7 (white fill,
  blue outline: the stats palette's complement), with an STP copy of the palette so the fade blends.
- `L1  R1` stays at the outer top corner of the player's portrait while a family with two or more
  variants is highlighted (font 1, palette 5: the Controller Remap screen's font and colours).
  Hidden for one-variant families, after confirming, in stage select and while exiting.
- `FIRST GROOVE` (one shared 132x16 texture from the Lettering Studio) beneath the name of every
  BAG1 variant, in the name's own palette/command-mode colour, scale animation and dimming; it
  follows the name into stage select. Never "SECOND GROOVE". Burger Dog's two-line name is drawn
  8 px higher so the label ends on line 231 (overscan-safe; DuckStation shows lines 8..231).
- P1 and P2 are independent (VS, challenger). The confirmed variant reaches gameplay.

## How it is built

| Piece | Where |
| --- | --- |
| Registry (data) | `tools/select_variants.json` (24 families; any number of variants; `requires` per variant) |
| Test fixture | `tools/select_variants_fixture.json` (counts 1/3/4/5, temp art, explicit identities) |
| Generator | `tools/select_variants.py` (availability, registry C, compile at 800CB200, attach to row 212) |
| Package (NEW CE C) | `decomp/character_select/readable/select_variants/select_variants.{c,h}` |
| Hooks (Studio C) | `variants_frame` in select_pool.c (Profile_FormatText slot); `variants_label` in select_panels.c (CommandModeLabel_Draw slot); `ce_c_functions.LOCAL_FUNCTIONS` |
| Row 212 | `tools/build_gaso.py` calls `select_variants.attach()`: Gas-O preview + label + package |
| Label asset | `tools/assets/select/first_groove.{tim,json}` (Studio preset export, validated by the generator) |

Placement: the select setup chain (Gaso_SelectSetup) already loads row 212 to 800C7800 on every
CharacterSelect_Init, before the music; the package starts at +0x3A00 = 800CB200 (4,700 bytes:
code, registry, label pixels, state). Its budget ends at 800F8CF8 (decompressed entry 13). RAM check:
800CB180..800F8CF8 did not change during select (1P cursor sweep), and the package code/registry
were intact in VS stage select. Main-exe globals it uses are emitted at their relinked addresses
(`relayout.linked`), because row 212 is outside the relinked modules. VRAM: label at words
(960,376) 33x16 and number CLUT row (944,440): both empty at select; the label stayed byte-exact
through all 17 stage-ring slots (`runtime/vram_label.json`).

Commit path: native confirm sets the cursor costume from the button; the package (after the native
frame) replaces it with the variant's costume. Variants with an explicit identity (`identity: 'port'`
for BAG1 versions of BAG2 characters) replace the stored character id after the native commit chain,
keeping the native mirror rule's costume. Unavailable variants are dropped, never remapped.

Decompiled for this task (user rule 2026-11-01): Font_DrawText, Font_TextWidth
(`decomp/main_executable/readable/font_text.c`), VSync, Archive_LoadEntry/StartRead/PollRead,
CdPosToInt/CdIntToPos/CdControl/CdRead/CdReadSync, Sfx_Play (`archive_load.c`), the CE confirm-state
fragment 800240FC (CharacterCursor_Input's readable C was stale), and the current commit identity
chain (`external/ce_external_hooks.c`). Names in `decomp/main_executable/annotations.json`, Ghidra
renames saved; PlayerPanel_Draw and CharacterCursor_Input re-checked against the Studio decompiler.

## Builds

- Candidate `BAG2_build/candidate/BAG2CE_USA.cue`, BIN SHA-256
  `8bb2855c309f73a76f1abc16fc63eba6133eecae7d0fc828d03722d9db9b7423`; port gate 94/94; rebuilt from the
  final sources byte-identically; copied to the OneDrive ROM folder by the build. Left cold-booted at
  the title in DuckStation 2346.
- Prototype/fixture test image `BAG2_build/tests/css_variants_fixture` (built with
  `BAG2CE_SELECT_VARIANTS=tools/select_variants_fixture.json`), gate 94/94. Not for release.
- Published snapshot `BAG2_build/BAG2CE_USA.cue` untouched (rollback path, plus git history).

## Tests (cold boots, real pad input, no save states)

Static: `tools/test_select_variants.py` 14/14; `tools/test_bag2font.py` 14/14 (uv); `test_ce_c.py` OK;
`test_ce_c_functions.py` 16/17 (the failing count assertion, 20 translation units vs an expected 19,
fails identically on clean HEAD 062bff9: pre-existing).

Runtime (`runtime/*_results.json`, `runtime/regress_*.json`): all checks PASS.
- Fixture prototype 1P: counts 5/1/3/4; R1/L1 wrap at 5, 3 and 4; single-variant family ignores
  L1/R1 and shows no hint; number visible at 0.7 s, gone at 1.9 s; temp portrait (TEMP ART); Heat
  family variant 03 (explicit Frida identity) committed as id 0 costume 2 and loaded as packed 0x40
  in gameplay (state 15).
- Fixture 2P: P1/P2 independent; same family different variants (Heat 03 vs 05).
- Candidate 1P: 23 families x 2, reserved cell 0; Heat 02 -> costume 1 -> packed 0x20 at load;
  FIRST GROOVE under Frida, Hamm, Pinky, Gas-O, Burger Dog; Frida 02 -> id 0 costume 3 -> 0x60 with a
  CPU rival loaded (campaign).
- Candidate VS: Frida 02 vs Gas-O 01; Kelly 01 vs 02 -> 04/24 at load on the Heat stage; native
  mirror (both Kelly 01) -> later player costume 1.
- Practice: Gas-O 02 -> id 22 costume 1 -> 0x36. Dance View: straight to decided with costume 1.
- Pool editor: variants inactive, X toggling unchanged (restored in RAM, not saved). Debug Stage
  Select: native controls, match loads. Challenger: P2 switches independently.

Screenshots: `screenshots/` (1-6 as requested, prototype fixture shots, contact sheet; committed).
The full set of runtime frames (`runtime/*.png`, 17 MB) is kept locally, not committed.

## Limitations / not done

- No final alternate-costume portraits exist; every variant shows its family's portrait. The
  per-variant `portrait` field works (fixture shows temporary art, labelled TEMP ART on screen).
- No BAG1 version of a BAG2 character is ported: 18 declared variants (Heat, Strike, Kelly, Shorty,
  Kitty-N, Hiro, Capoeira, Robo-Z, Columbo, BAG1 costumes 1/2) stay unavailable until registered in
  `tools/bag1_ports.json` with a native id.
- Debug Stage Select and the pool editor keep their native controls (no variants there).
- The variant resets to 01 on each select visit and family change (not remembered).
- Same family and same variant for both players: the native mirror rule still gives the later
  player the other costume; the number shown is the player's choice.
- Hamm and Pinky still use Heat's select portrait (pre-existing placeholders).
- The Tengoku Mix uppercase T has a curved bar and reads close to a Y at 16 px (font design).
- Lettering Studio hosted site (ChatGPT Sites project appgprj_6adb8c926a808191a730cddf8cff0711) was
  NOT redeployed: this environment has no Sites deployment tool. The site source repo
  (`sites/bag2-web-tools`, local only) has commit 79c3e4f with the updated dist.
- DuckStation only; no physical PlayStation test.
