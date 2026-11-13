# Kitty-N (BAG1) / "Kitty-N (1G)" port: plan and decisions (2026-11-13)

User request 2026-11-13: "Port Kitty-N from Bust a Groove 1 to BAG2CE. Business as usual, just use the attached image
for her stage select icon. Import both versions of her song." The picture is `tools/assets/kittyn1/stage_preview.png`
(1535x1152, git-ignored: add with `-f`).

Worktree `C:/workspace/kittyn1-port-20261113`, branch `claude/kittyn1-port-20261113`, base `candidate-20261110`
cb4c108 (Hiro (1G), parry reflect for all nine ports, song title HUD, disc compaction). Recipe: `docs/PORTING_BAG1.md`
"Current port recipe" and the Hiro (1G) section. Closest earlier port: Hiro (1G) (`notes/hiro1_port/`).

## Identity (Confirmed from tables, 2026-11-13)

| | value | source |
|---|---|---|
| BAG1 id | 7 (file stem KITY) | USA name table 800594B8[7] = `PLAYER1E\P_KITYA1.DFS` |
| roster id / template | 36 / BAG2 Kitty-N id 7 | next free roster id after Hiro (1G) 35 |
| select | Kitty-N's variants 03/04 (already declared, `requires port:Kitty-N (BAG1)`) | `select_variants.json` object 7 |
| rows | tex1 608, tex2 609, model 610, alt_tex1 611, alt_tex2 612, alt_model 613, fever 614, stage 615 | 8 per character after Hiro's 600..607 |
| stage id | 23 (roster stage of id 36), ring slot right after BAG2 Kitty-N's stage 7 | s7a |
| BAG1 actor scale | 800558FC[7] = **121** (Heat 128) -> draw_param 85*121/128 = 80 | USA |
| BAG1 winner voice | 80054E3C[7] = 0x1905 | USA |
| BAG1 victim | 80054E78[7] = **(201, 2)** | USA; look at it in BAG1 before use (s4 rule) |
| BAG1 name calls | 80059B78[7] = 0x2070 / 0x2071 | USA |
| BAG2 Kitty-N rows | overlay/tex P1 99 / P2 100 (costume 2: 171 / 172), model 135 (costume 2: 207), Fever CharAnimBlock[7][0] = 23 | retail 80056778 / 80056850 / 80056704 |
| SFX renumber | BAG1 0x19xx -> 0x2Bxx (Burger Dog 0x27, Kelly 0x28, Shorty 0x29, Hiro 0x2A) | collision rule s7 |

## Region choices

- **Character: USA** (as Kelly/Shorty; the tools are built on SCUS_942.63). Byte comparison of the regions:
  P_KITYA1 children 0, 4, 6, 7 equal; children 1, 2 (BAG1 2D art, never used) differ; child 3 (overlay) differs as
  compiled against its own executable (USA 8168 B, JP 8664 B); child 5 (second model TIM) differs: to be looked at.
  P_KITYA2 (model, 84 clips, prop child 2 of 1900 B) and P_KITYA4 are byte-identical across regions. P_KITYA3 =
  the same pattern as A1.
- **Stage: USA** `STAGEE/ST_KITY.DFS`: only child 0 (the overlay) differs from JP; every asset is identical.
- **Songs: both, as Kelly/Shorty** (user: "Import both versions of her song"). BAG1 song 7 = `DANCEXA1.XA` channel 7.
  USA "Bust A Groove" (new US arrangement) 2822 audio sectors; JP "Aozora no Knife" 2840 sectors. Default USA, JP as
  the SOUNDTRACK alternate (`alt_track` / `alt_bit`).
  - **Two charts** (new for a port): USA 800513DC[7] = 80051230: first beat **870**, 7397 frames, 272 beats;
    JP 8004D980[7] = 8004D7D4: first beat **1065**, 7393 frames, 272 beats; the same ten sections
    (72,0)(16,1)(16,2)(80,0)(16,2)(16,1)(16,2)(16,1)(8,2)(8,1). The stage package carries both; the roster record
    selects the JP chart pointer with the JP track (roster.c `alt_chart`). Camera solo ticks are 435 for both
    (16*7397/272 = 435.0, 16*7393/272 = 434.9).
  - Placement: BUST2E22's channels 0/3/6 are taken (Shorty, Hiro). `BUST2E21.XA` channels 1 and 3 (tracks 193 / 195),
    eligible per `xa_extend.py channels`; the file grows to 8 x (ceil(152*18.75) + 150) = 24,000 sectors
    (+21,368), leaving channel 6 (track 198) for a later song.
  - Duration entries: USA ceil(2822/18.75) = 151 s (9060 > 870+7397 = 8267); JP 152 s (9120 > 1065+7393 = 8458).

## Work split

- Overlay (BAG1 USA Kitty-N's overlay in C on BAG2 Kitty-N's layout, attack + victim + parry reflect, template
  branches): `decomp/kittyn1/overlay`, `tools/kittyn1_overlay.py`, `tools/test_kittyn1_overlay.py`, `OVERLAY.md`.
- Stage (USA ST_KITY): `tools/kittyn1_stage.py`, `tools/test_kittyn1_stage.py`, `STAGE.md`.
- Assets, songs, registry, roster alt chart, Studio edits, preview, gate, build, runtime: `tools/kittyn1_assets.py`,
  `kittyn1_asset_export.py`, `build_kittyn1.py`, `kittyn1_studio.py`, `test_kittyn1_port.py`.
