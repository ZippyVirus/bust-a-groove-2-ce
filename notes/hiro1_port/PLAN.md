# Hiro (BAG1) / "Hiro (1G)" port: plan and decisions (2026-11-13)

User request 2026-11-13: "Port Hiro from Bust a Groove 1 to Bust a Groove 2 CE ... Port his character from the
Japanese version. His stage and song can be from either version, but determine what is the best one here. Use the
attached image as his stage select icon." Same day: replace Hiro's US icon in the remaining character icon sheet with
the JP one (done in `tools/hiro_jp.py`, select package row 13; `notes/hiro_jp_restore/FINDINGS.md`).

Worktree `C:/workspace/hiro1-port-20261113`, branch `claude/hiro1-port-20261113`, base `candidate-20261110` dcc840b
(Shorty (1G), Kelly (1G), variant MIX, JAMMER, disc compaction). Recipe: `docs/PORTING_BAG1.md` "Current port recipe".

## Identity (Confirmed from tables)

| | value | source |
|---|---|---|
| BAG1 id | 8 (file stem HIRO) | USA name table 800594B8 |
| roster id / template | 35 / BAG2 Hiro id 8 | `bag1_ports.json` roster (next free) |
| select | Hiro's variants 03/04 (already declared, `requires port:Hiro (BAG1)`) | `select_variants.json` object 8 |
| rows | tex1 600, tex2 601, model 602, alt_tex1 603, alt_tex2 604, alt_model 605, fever 606, stage 607 | 8 per character after Shorty's 592..599 |
| stage id | 22 (roster stage of id 35), ring slot right after BAG2 Hiro's stage 8 | s7a |
| BAG1 actor scale | 800558FC[8] = **144** (Heat 128) -> draw_param 85*144/128 = 95 | USA = JP |
| BAG1 winner voice | 80054E3C[8] = 0x1705 | |
| BAG1 victim | 80054E78[8] = **(201, 2)** | to be looked at in BAG1 before use (s4 rule) |
| BAG1 name calls | 80059B78[8] = 0x2080 / 0x2081 | |
| BAG2 Hiro rows | overlay/tex 95 / 96 (costume 2: 167 / 168), model 131 (203), Fever CharAnimBlock[8][0] = 21 | retail 80056778 / 80056850 / 80056704 |
| BAG2 name voice | 0x3080 (LoadNameVoice pattern 0x30n0) | to confirm |
| SFX renumber | BAG1 0x17xx -> 0x2Axx (Burger Dog 0x27, Kelly 0x28, Shorty 0x29) | collision rule s7 |
| overlay bases | P1 801CC510, P2 801D3B64 (BAG2 Hiro); retail P1 row 95 child 1, P2 row 96 child 0 | `hiro_jp.OVERLAYS` |

## Region choices

- **Character: JPN** (user rule). `PLAYER1/P_HIROA1.DFS` etc. JP differs from USA in: model (A2 child 0, +664 B, the
  cigarette as in BAG2 JP), both model TIMs (children 4/5), the overlay (child 3, 7938 B against 7514: the extra code
  is to be identified, expected cigarette smoke as in BAG2), and the SFX bank (child 8, 31520 B against 18448).
  Children 0..2 are BAG1 2D art: never used. Costume 2: A3 children 4 and 6 differ from A1, A4 model differs
  (geometry changes, as Hamm/Shorty).
- **Stage: USA** (`STAGEE/ST_HIRO.DFS`). Byte comparison with JP: the only asset difference is texture child 4, the
  floor logo: JP "BUST A MOVE" (the JP title), USA "BUST A GROOVE" (the series name CE uses). The overlays (child 0)
  differ only as two compilations against their own executables; the existing BAG1 function map and stage tools
  are built on SCUS_942.63. So USA is both the matching brand and the supported executable.
- **Song: USA, one song.** BAG1 song 8 = `DANCEXA2.XA` channel 0 in both regions, 2906 audio sectors each (154.99 s),
  different recordings (58 of 2906 payloads equal), **one chart** for both (USA 800513DC[8] = 8005124C, JP
  8004D980[8] = 8004D7F0: first beat 750, 7628 frames, 244 beats, sections (64,0)(16,1)(16,2)(72,0)(16,2)(16,1)).
  USA is the default the user chose for Kelly/Shorty and matches the US-language build and the US stage logo.
  Placement: `BUST2E22.XA` channel 6 = **XA track 206**, which Shorty's port left free "for a later song at no extra
  disc space" (her 2907-row extension already covers 2906 + 150 silent rows): zero disc growth. A JP alternate would
  need another extended file (about 23,000 sectors) until the XA track map branch (`claude/xa-track-remap-25100e`)
  frees song-length channels; noted as a follow-up, not built.
- Duration entry: ceil(2906 / 18.75) = 155 s; 155*60 = 9300 > 750 + 7628 = 8378. OK.

## Work split

- Overlay (BAG1 JP Hiro's overlay in C on BAG2 Hiro's layout): `decomp/hiro1/overlay`, `tools/hiro1_overlay.py`,
  `tools/test_hiro1_overlay.py`, `notes/hiro1_port/OVERLAY.md`.
- Stage (USA ST_HIRO): `tools/hiro1_stage.py`, `tools/test_hiro1_stage.py`, `notes/hiro1_port/STAGE.md`.
- Assets, song, registry, Studio edits, preview, gate, build: `tools/hiro1_assets.py`, `hiro1_asset_export.py`,
  `build_hiro1.py`, `hiro1_studio.py`, `test_hiro1_port.py`.
