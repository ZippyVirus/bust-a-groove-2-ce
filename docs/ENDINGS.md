# ENDINGS.md: how the US build skips the character endings, and how to restore them

English subtitles (2026-11-05): `notes/ending_english_20261105/HANDOFF.md`, `decomp/endings/`.
Backstory themes (2026-11-06, removed 2026-11-13): why they cannot be continuous, `notes/ending_theme_preload_20261112/FINDINGS.md`; history `notes/ending_themes_20261106/HANDOFF.md`; music list `decomp/endings/readable/ending_music.c`.

Current defect investigation (2026-10-15):
`notes/ENDING_ISSUES_CLAUDE_HANDOFF.md` records a runtime-confirmed unprepared
subtitle texture descriptor and a working host palette-event dispatch. The
remaining reported missing effect is not yet isolated. Older plans/status
statements below are historical and do not establish subtitle/effects success.

Status tags as in RESEARCH.md. Everything here is **static analysis** (reading code and data) unless marked otherwise.
Nothing has been tested in DuckStation yet. Reproduce the evidence with:
`python tools\bag2endings.py extracted\USA extracted\JPN` (output saved in `notes\endings_report.txt`).

---

## 1. Short answer

The US game **still runs the ending scene**. What changed is which script it is given.

- The ending set-up function lives in the stage overlay: **USA `0x80092450`** (BUST2.BIN entry #3), **JPN `0x8009269C`** (entry #4).
- In JPN it reads **10 script pointers per character** from 10 tables of 18 pointers (`table[t][character]`, JPN `0x8009A1CC`-`0x8009A49B`).
- In USA the same 10 tables are **still in the overlay, correctly relocated, at `0x80099EAC`-`0x8009A17B`**, but **no code reads them**.
  Instead the US set-up hard-codes: *character 6 → character 6's scripts, everyone else → the "no ending" scripts*
  (the ones JPN uses for the six hidden characters: the credits theme starts at once, no dialogue audio).
- **Confirmed (static):** 0 code references to the USA tables (JPN: 10); all 180 USA table entries point at data identical to what the JPN entries point at (`bag2endings.py`).

So the "pointer that skips the endings" is the **music-script pointer `0x801C9D88`** (and its 9 sibling pointers), which the US set-up always fills with `0x801D915C` ("play the credits theme at time 0") instead of `table[0][character]`.

Restoring that pointer choice is necessary but **not enough** on its own. The US build also removed three things the ending needs (section 5).

---

## 2. How the ending is reached (both regions, Confirmed static)

| Step | USA | JPN |
|---|---|---|
| Game-flow overlay sets "next state" after the last stage (stage counter = 7, 12 or 16) | entry #4, `0x80096BE0`: next = state **26**, overlay mode **3** | entry #5, `0x80096BA8`: same values |
| State table (pairs of init/update functions) | exe `0x8004F778`; [26] = `0x80092450`, [27] = `0x800927F8` | exe `0x8004E400`; [26] = `0x8009269C`, [27] = `0x800929E0` |
| Overlay mode → BUST2.BIN entry | exe `0x80052CBC`: mode 3 → #3 | exe `0x80051934`: mode 3 → #4 |

The trigger is identical in both regions, so the US game does reach the ending state. **Likely** (needs a runtime check): what a US player sees after the last stage is the TV-studio scene with the host while the credits theme plays, i.e. the JPN "hidden character" ending.

## 3. What the ending set-up does (Confirmed static)

| | USA | JPN |
|---|---|---|
| Game type set to 5 ("ending") | `0x8005E6A4` | `0x8005D2C4` |
| Winner's character → `s0` | `0x8005FB90`/`FB94` chosen by `0x8005FBB8` | `0x8005E6A0`/`E6A4` chosen by `0x8005E6C8` |
| Scene: stage 12 (TV studio), P2 = character `0x12` (the host) | stage 12 = entry #245 (exe table `0x80056958`) | stage 12 = entry #211 (`0x80055360`) |
| Host model/overlay for this winner (game type 5 and P2 = `0x12`) | exe `0x80056808` → entries 320, 448, 294, ... | exe `0x80055210` → 286, 414, 260, ... |
| Per-character ending data (props etc.) | exe `0x80056910` | exe `0x80055318` |
| **10 script pointers** | **hard-coded** (`0x80092540`-`0x80092708`) | `table[t][s0]` (`0x800927C0`-`0x80092960`) |

Where the script data lives at run time (overlay load addresses **Likely**, from jal alignment; the USA ones also match the exe's own table at `0x80010E50`):
stage overlay `0x8008F6C0` (USA) / `0x8008F890` (JPN); winner's character overlay `0x801CC510` / `0x801CC090`; host overlay `0x801D3B64` / `0x801D37D0`; stage-12 overlay `0x801DB1B8` / `0x801DAF10`. The developers spread the 12 characters' scripts over all four.

### The 10 script slots

| # | JPN table | JPN var | USA var | US value (char 6 / others) | Read by the US update? |
|---|---|---|---|---|---|
| 0 | `0x8009A1CC` | `0x801CA138` | `0x801C9D88` | `0x801E5A78` / **`0x801D915C`** | yes: **music list** (time, XA track) |
| 1 | `0x8009A214` | `0x801CA140` | `0x801C9D90` | `0x801E5A88` / `0x801D916C` | yes |
| 2 | `0x8009A25C` | `0x801CA144` | `0x801C9D94` | `0x801E5A90` / `0x801D9174` | yes |
| 3 | `0x8009A2A4` | `0x801CA148` | `0x801C9D98` | `0x801E5ACC` / `0x801D918C` | yes |
| 4 | `0x8009A2EC` | `0x801CA21C` | `0x801C9E6C` | `0x801E5ADC` / `0x801D919C` | yes |
| 5 | `0x8009A334` | `0x801CA220` | `0x801C9E70` | `0x801E5B24` / `0x801D9214` | yes |
| 6 | `0x8009A37C` | `0x801CA228` | `0x801C9E78` | `0x801E5B9C` / `0x801D92A4` | **no** |
| 7 | `0x8009A3C4` | `0x801CA22C` | `0x801C9E7C` | `0x801E5BA4` / `0x801D92AC` | **no** |
| 8 | `0x8009A40C` | `0x801CA230` | `0x801C9E80` | `0x801E5BAC` / `0x801D92B4` | **no** |
| 9 | `0x8009A454` | `0x801CA224` | `0x801C9E74` | `0x801E5B94` / `0x801D929C` | yes |

USA table = JPN table address − `0x320`; USA vars = JPN vars − `0x3B0`.
Slots 1-5 and 9: meaning **Unknown** (probably camera, props, host moves; to read next).
Slots 6 and 7 each call an actor method (`0x8003190C` JPN) on the second actor slot (`0x8005F808`+8, **Likely** the host); slot 8 calls `0x8002E478` (JPN), **Likely** a sound effect. The JPN update handles them at `0x80092CD0`-`0x80092E0C`; **the US update has no code for them** (only the init writes these vars).

The US "others" scripts (host overlay `0x801D915C`...) are byte-identical to the JPN scripts used for characters 12-17 (`0x801D8E7C`...). **Confirmed.**

## 4. The music lists (Confirmed static)

Each list is pairs of signed 32-bit `(time, track)`, ending with time < 0. Time is in **1/60 s** (**Likely**: the gaps match the clip lengths in the JPN length table, e.g. Heat's credits start at 7956 = 132.6 s and his epilogue at 7956 + 172 s × 60 = 18276). Track = file × 8 + channel, files 4-27 = BUST2E01-24.

Character numbers follow the theme order (**Likely**; 4 checks agree: char 0 → model 129 Heat, 2 → 127 Comet, 9 → 123 Bi-O, 10 → 125 Capoeira):
0 Heat, 1 Strike, 2 Comet, 3 Tsutomu, 4 Kelly, 5 Shorty, 6 Pander, 7 Kitty-N, 8 Hiro, 9 Bi-O, 10 Capoeira, 11 Robo-Z, 12-17 hidden characters.

- Characters 0-5 and 7: BUST2E01 (opening) → E07, E09 ... E23 (one clip per scene) → E03 → credits (track 31) → E05 (after the credits). Channel = character number.
- Characters 8-10: the same pattern on the even files (E02, E08 ... E22, E04, credits, E06), channel = character − 8.
- Character 11 (Robo-Z): E02 ch3, credits at 38 s, E04 ch3.
- **Character 6 (Pander): credits at 18 s, no BUST2E audio, in JPN too.** That's why BUST2E01 has no channel 6, and why the US code kept a special case for him.
- Characters 12-17: credits at 0 s (no ending, in both regions).

Full per-character timings: `notes\endings_report.txt`.

## 5. Everything the US build removed (what a restoration needs)

| # | Part | Where (USA) | What JPN has | Status |
|---|---|---|---|---|
| 1 | **Script pointer choice** | overlay #3, `0x80092540`-`0x80092708` | `table[t][character]` | tables survive; code needs rewriting |
| 2 | Three script slots (6, 7, 8) not processed | overlay #3 update `0x800927F8` | three event loops (~60 instructions) | code must be added back (needs free space) |
| 3 | XA play limit | exe `0x80035774` `slti v0,s1,32` | `< 224` | 1 instruction |
| 4 | XA file names | exe `0x80010E00` (4 strings), pointer table `0x80056B78` (4) | 28 names | 24 strings + 24 pointers; the US table is followed directly by other data, so it must move |
| 5 | XA file positions | `0x8008A338` (4 × 4 bytes; `0x8008A350` is in use right after) | 28 entries | move to a larger free area |
| 6 | XA lookup loop | exe `0x8003567C` `addiu s0,zero,3` (counts 4 files) | 28 files | 1 instruction (plus the moved tables) |
| 7 | Clip length table | exe `0x80056B88`, 32 halfwords | JPN `0x800555A8`, 224 halfwords (ending clips 2-54 s) | grow to 224 entries (move) |
| 8 | Clip volume table | exe `0x80056BC8`, 32 bytes (read by `0x80035BE0`) | JPN `0x80055768`, 224 bytes | grow to 224 entries (move) |
| 9 | Dialogue images | BUST2.BIN (e.g. #270, #314, #419) | same files | present, but the text is Japanese (translate = redraw images) |

Data that **survives** on the US disc: all 24 BUST2E files (identical), every character's ending scripts (relocated), host models/overlays, stage 12, ending props, ending images.

**Notes**
- Without parts 3-8, a restored script would ask for track 32+ and the US play function would refuse it (returns −1). What the ending does then (waits, skips, hangs) is **Unknown**.
- The host overlays (#252, 274, 294, 320, ...) are US-specific: the DBI_ is 180 bytes smaller than JPN's (same code for all 12 characters). The textures and SEDT blocks are identical. What the 180 bytes were is **Unknown** (probably the code behind slots 6-8 or text display).
- Free memory for the larger XA tables and the extra code: **Unknown**, to be measured at run time. Candidates to investigate: unused US-only code/strings in the exe; memory after the end of overlay #3 (`0x8009A331`), if nothing else uses it.

## 6. Restoration plan (proposed, needs your go-ahead)

1. **Runtime look (DuckStation, no patches).** Beat single-player once (or reach state 26 with a save state). Breakpoint at `0x80092450`, confirm it runs, and watch `0x801C9D88` = `0x801D915C`. Confirms sections 2-3 at run time.
2. **Proof of concept: pointers only.** Rewrite `0x80092540`-`0x80092708` (114 instructions of space) as: keep its other stores (`0x801C9EA0`, `9D84/85`, `9D8C`, the −1 fill loop, the `9D68`/`9D78` clears), then 10 × `lw vN, table_t(s0*4)` / `sw`. Patch target: BUST2.BIN entry #3, file offset = `0x64000 + 12 + (addr − 0x8008F6C0)` (init at `@0x66D9C`, tables at `@0x6E7F8`). Then poke XA tables in DuckStation memory, or first watch what happens without audio.
3. **XA support in the exe** (parts 3-8). Needs a free-memory decision first.
4. **Re-add the three event loops** (part 2), copied from JPN `0x80092CD0`-`0x80092E0C` with US addresses.
5. **Text:** decide between Japanese-with-subtitles, redrawn English images, or leaving Japanese.

Each step gets its own `.patch` file and test notes, per the project rules.

## 7. Open questions
- What a US player actually sees after the last stage (step 1).
- Meaning of slots 1-5 and 9 (camera? props? image display?).
- Where the ending's dialogue images are referenced from.
- Why the stage counter values are 7, 12 and 16 (probably course length per difficulty).
- Whether the ending still runs to the end with the music list blocked (affects the order of steps 2 and 3).

---

## 8. Runtime results (DuckStation, 2026-10-14)

- **Confirmed (runtime):** the US ending set-up runs. Execution breakpoint at `0x80092708` hits after the last stage, with s0 = winner (Heat = 0).
  Before any change, `0x801C9D88` = `0x801D915C` (the "no ending" music list), as predicted.
- **Confirmed (runtime):** poking Heat's 10 pointers (from the unused tables, `notes\ending_poke_table.md`) at that breakpoint makes the
  US game start the real ending show: the "Dancing Heroes" sign appears.
- **Likely:** it then freezes on that shot (game still at 30 FPS, not crashed). The music state at `0x801C9D8C` sits at 1:
  waiting for Heat's opening clip (track 32), which the US play function `0x80035760` refuses (`slti v0,s1,32` at `0x80035774`).
- A first attempt had two mistyped pointer bytes (black screen); redone cleanly from a save state.

### Music-list state machine (US update, `0x80092AAC`-`0x80092BA8`, Confirmed static)
`0x801C9D8C` = state. 0: when timer `0x801C9EA0` >= entry time: stop (`0x800358C8`), set volume (`0x80035BE0`), play (`0x80035760`), state 1.
1: wait until `0x8005F7D4` < `0x8008A34C` (audio position moved), then pointer += 8, state 2. 2-3: count up, then back to 0.

### Pointer fix as code (overlay #3)
`0x80092540`-`0x800925EF` rewritten to load `table[t][s0]` from `0x80099EAC` and keep every other store of the original, then `j 0x80092708`.
Checked with Unicorn emulation of old vs new code for characters 0-17: 6 and 12-17 byte-identical; 0-11 differ only in the 10 pointers, equal to the table.
- DuckStation cheat: `notes\ending_cheat.txt` (guard `C0092490 C798` = only while overlay #3 is in RAM; `90` lines = 32-bit writes). Not yet run.
- Disc patch: `patches\ending_pointers.patch.off` (BUST2.BIN raw offsets; disabled until the audio works, or the ending freezes).

### Audio code map (US exe, Confirmed static)
| What | Where | Note |
|---|---|---|
| Boot lookup of XA files | `0x8003564C`; count `0x8003567C` (`addiu s0,zero,3` = 4 files) | names via pointer table `0x80056B78` (only ref `0x80035678`) |
| File positions (CdlLOC, 4 bytes each) | `0x8008A338` | refs `0x80035670`, `0x8003580C`, `0x8003584C`, `0x80035958`; `0x8008A348`+ are other audio vars |
| Play | `0x80035760`; limit `0x80035774`; refused path `0x800357A8` (`j 0x800358A0`, v0 = -1) | file = track >> 3, channel = track & 7 |
| Clip length table | `0x80056B88` | only ref `0x80035AEC` |
| Volume table | `0x80056BC8` | only ref `0x80035BF0` (function `0x80035BE0`) |

### Free memory
- No obvious free 1.4 KB in the US exe (the long zero runs are all referenced).
- **Likely free during the ending:** `0x801C9EA4`-`0x801CC4CF` (~9.7 KB), between overlay #3's BSS end (header: body `0xAC71`, BSS `0x12FB73` → ends `0x801C9EA4`) and the
  P1 character overlay `0x801CC510`. No static reference from the exe or overlay #3; overlay #4 (game flow) uses `0x801CC4D0`+ for its BSS. Needs a runtime check.
- Design options under discussion: ending-only hook for tracks 32+ (recommended) vs Japanese-style 224-entry tables in permanent RAM.

## 9. Restoration status (2026-10-14, end of session)

Tested live in DuckStation: Heat, from save state 2 (the last stage), original USA disc, RAM patches.
- **Confirmed (runtime):** `ending_pointers` (cheat `notes/ending_cheat.txt`) plus `ending_xa_tables` (exe patch written to RAM) play Heat's ending with its audio (BUST2E01/E07 read from disc), then the credits, then back to the title screen. No freeze.
- **Confirmed (runtime):** a built disc (`C:\BAG2_build`, with both patches enabled) boots and fills all 28 XA positions correctly (0x80038988).
- **Confirmed (runtime):** slots 6-8 restored by `ending_host_events` v2 (cheat `notes/ending_host_cheat.txt`): the host's mouth movements are back, and all three lists stay on schedule. US equivalents: actor method `0x80030600` on the host `*(0x80060E38)`, sound `0x8002D230(id,-1,-1,-1)`. v1 failed because of an R3000 load-delay hazard after `lw a1,0(s0)` (Unicorn doesn't model it).
- **Still missing:** the cake model at the start and its sound effects (slot 8 cues 0x2204/0x2206 fire but nothing is heard), the fire behind the host, the smoke at the end. Not slots 6-8. Next step: compare with a JP save state at the same point (asked Dylan for one).
- **Still broken:** subtitles are garbled until the CG images; fine afterwards.
- Checked equal in both regions (so not the cause): ending set-up apart from the pointer choice, the prop file loader (`0x8009278C`, BUST2.BIN 246/212), the per-character ending prop table (exe `0x80056910`/`0x80055318`, entries offset by 34), the per-character function tables, and the host action handler (host overlay `0x801D5370`).
- Device state: `patches\ending_pointers.patch` and `ending_xa_tables.patch` are enabled; `ending_host_events.patch` is only in the shared folder so far.
