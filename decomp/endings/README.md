<!-- MANUALLY MAINTAINED. -->
# Ending subtitles (overlay #3) decompilation

Retail (USA) logic behind the character-ending subtitles, decompiled for the English subtitle
feature (2026-11-05). Readable C: [readable/ending_subtitles.c](readable/ending_subtitles.c).
Overlay #3 = BUST2.BIN row 3, RAM `0x8008F6C0`. Earlier ending research: `docs/ENDINGS.md`,
`notes/ENDING_SUBTITLES.md`, `notes/ENDING_ISSUES_CLAUDE_HANDOFF.md`.

## How a subtitle reaches the screen (Confirmed)

| Step | Where | Data |
| --- | --- | --- |
| Script slot 3 events | `0x80092FA0..0x80093084` | 16-byte `{start, x, y, type, image, blend, pad, duration}` per character (table `0x80099EAC + 3*0x48`) |
| Active display slots | `0x801C9DA8` (16 x 12 bytes) | `{end, x, y, type, image, blend}` |
| Type-4 draw | `0x80093484..0x8009362C` | image list `0x8009A1A0[winner]` -> `{sprite records *, count}`; record `{desc *, u, v, w, h, dx, dy, pad}`; one SPRT each |
| Text pages | bank files `0x80099C24[winner][6]`, descriptor lists `0x80099CFC[winner][6]` | 4bpp TIMs, white anti-aliased text, CLUT index 0 transparent |
| Bank loads | slot-5 record kind 3, command 3 -> `0x80092238` -> `EndingBank_Load(winner, counter++)` `0x80091F50` | bank 0 loads at start (CE `ending_initial_bank.patch`) |

A "box" (what the player reads as one subtitle) is every type-4 event with the same start time;
each Japanese line is a separate image.

Text pages live in two VRAM slots: A = (512,256) for banks 0, 1, 3, 4 and B = (576,256) for bank 2
(Kelly's and Shorty's bank 0 also have a half page in B). A page stays usable until a later bank
uploads over its VRAM rectangle; `tools/ending_subtitles.py` checks this model against every retail box.

## CE changes (NEW code/data, not decompiled original)

`tools/ending_subtitles.py` (community profile, last generator) for characters 0-5 and 7-10:
- redraws every text page with the English script (`tools/assets/ending_subtitles/english.json`) in
  the CE ending font (MS Gothic matched to the retail "FAMILY TV PROGRAM!" heading,
  `tools/font_assets/ending_msgothic/`);
- keeps every event: the box's first image draws the whole English block (1-2 sprites from the
  character's sprite-record pool), its other images get count 0;
- loads the slot-B bank at frame 0 (bank table entries reordered, its load record moved first) and
  places slot-A loads at box boundaries that balance the text. No record is added or removed.
Robo-Z (11) keeps the Japanese pages (no script yet); Pander (6) has no subtitles.

## Music list and the CE backstory themes (2026-11-06)

Readable C: [readable/ending_music.c](readable/ending_music.c) (Confirmed from the USA bytes): the music-list
step in the ending update (Stage Play 80092AAC..80092BA8), `Xa_Update` 80035AA8 (a clip ends when
elapsed/60 reaches its length entry 80048CB0[track]), `Xa_StopNow` 800358C8 (renamed in Studio), `Xa_Play`'s
refusal rules. One XA channel streams at a time, so `tools/ending_themes.py` mixes each character's theme
(50% of its in-game level) into the backstory clips offline, extends each clip to its successor's request
(length entries raised), and fades the theme out across the cut back to the studio (1 s before to 2 s
into the E03/E04 request). NEW CE code `CE_EndingMusic_SoundtrackTrack` at 800926C8 (called from 80092B08)
moves Comet/Kelly/Shorty/Kitty-N's tracks to their JP-theme copies when TWEAKS > SOUNDTRACK says JP.
The cut to the backstory happens during the black frames around the first backstory request (Heat: E01
stopped by its length at timer 2274, request 2310, CG fades in by 2354); the cut back is at the E03/E04
request (Heat 7146: black at 7138, studio by 7184).

## Open

- `0x80092000..` post-processing in `EndingBank_Load` not read in detail.
- Display types 0/1/5/6/7 only summarised.
