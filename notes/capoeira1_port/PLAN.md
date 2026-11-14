# Capoeira (BAG1) / "Capoeira (1G)" port: plan and decisions (2026-11-13)

User request 2026-11-13: "Port Capoeira from BAG1 to BAG2CE. Port both American and Japanese tracks. Use either
models" (stage select picture attached: `tools/assets/capoeira1/stage_preview.png`, 500x320, already the preview
format; git-ignored: add with `-f`).

Worktree `C:/workspace/capoeira1-port-20261113`, branch `claude/capoeira1-port-20261113`, base `candidate-20261110`
6795ecb (= origin/candidate-20261110: Kitty-N (1G), parry reflect, Hiro (1G), song title, variant MIX, compaction,
JAMMER). Recipe: docs/PORTING_BAG1.md s7a and the Kitty-N (1G) port (notes/kittyn1_port/), the closest earlier port.

## Identity (Confirmed from tables, 2026-11-13)

| | value | source |
|---|---|---|
| BAG1 id | 10 (file stem KAPO) | USA name table 800594B8[10] = `PLAYER1E\P_KAPOA1.DFS` |
| roster id / template | 37 / BAG2 Capoeira id 10 | next free roster id after Kitty-N (1G) 36 |
| select | Capoeira's variants 03/04 (already declared, `requires port:Capoeira (BAG1)`) | `select_variants.json` object 10 |
| rows | tex1 616, tex2 617, model 618, alt_tex1 619, alt_tex2 620, alt_model 621, fever 622, stage 623 | 8 per character after Kitty-N's 608..615 |
| stage id | 24 (roster stage of id 37), ring slot right after BAG2 Capoeira's stage 10 | s7a |
| BAG1 actor scale | 800558FC[10] = **124** (Heat 128) -> draw_param 85*124//128 = 82 | USA |
| BAG1 winner voice | 80054E3C[10] = 0x1A03 -> 0x2C03 | USA |
| BAG1 victim | 80054E78[10] = **(200, 255)** (Robo-Z has the same) | USA; look at it in BAG1 before use (s4 rule) |
| BAG1 name calls | 80059B78[10] = 0x20A0 / 0x20A1 | USA |
| BAG2 Capoeira rows | overlay/tex P1 89 / P2 90 (costume 2: 161 / 162, byte-identical to 89/90), model 125 (costume 2: 197: both alien models differ, clips and ship equal), Fever CharAnimBlock[10][0] = 16 | retail 80056778 / 80056850 / 80056704 |
| SFX renumber | BAG1 0x1Axx -> 0x2Cxx (Kitty-N 0x2B) | collision rule s7 |

## Two aliens

- BAG1 `P_KAPOA2` = [model 32084, 84 clips, model 32084] and child 2 is byte-identical to child 0: the second alien.
  `P_KAPOA4` (costume 2) = [model 32156, same clips, model 32156].
- BAG2 Capoeira's model row 125 = [alien A 33196, 101 clips, alien B 33196 (differs from A), spaceship 2192 (1 node)].
  The retail prop chain gives id 10 one prop object (child 2): BAG2 draws the second alien as a prop. The spaceship
  (child 3) is BAG2-only.
- Package for the port: dfs([model, clips, second alien]) as BAG1's, registry `prop` 1 (the overlay work decides how the
  second alien is posed and drawn, from BAG1's overlay).

## Region choices

- **Character: USA** (user: "Use either models"; the tools are built on SCUS_942.63). P_KAPOA1 children 0, 4, 6, 7
  equal across regions; 1, 2 (BAG1 2D art, never used) differ; 3 (overlay, USA 2672 B / JP 2684 B) differs as compiled;
  5 (second model TIM) differs (USA/JP, as Kitty-N's HUD name strip). P_KAPOA2/A4 are byte-identical across regions.
- **Stage: USA** `STAGEE/ST_KAPO.DFS`: child 0 (overlay, 12073 B) and child 2 (33056 B) differ from JP; the rest equal.
- **Songs: both** (user: "Port both American and Japanese tracks"). BAG1 song 10 = `DANCEXA2.XA` channel 2:
  USA "Capoeira" 3231 audio sectors (172.3 s), JP "Uwasa no Capoeira" 3139 (167.4 s). **One chart**: USA 800513DC[10]
  = 80051274 and JP 8004D980[10] = 8004D818 are equal: first beat 650, 8355 frames, 256 beats, sections
  (64,0)(16,1)(16,2)(32,0)(16,2)(16,1)(8,2)(8,1) (+ implicit tail). USA default, JP the SOUNDTRACK alternate.
  - Placement: `BUST2E19.XA` channels 3 / 6 = tracks **179 / 182** (`xa_extend.py channels`: E19 has exactly two
    eligible channels). A 173 s song needs 3394 rows: BUST2E21 ch 6 (24,000 sectors = 3000 rows) is too short for the
    USA song; E19 grows 3152 -> 27,152 sectors (+24,000), the cheapest two-channel option; E20's three channels and
    E21 ch 6 stay free for later songs.
  - Duration entries: USA ceil(3231/18.75) = 173 s (10380 > 650+8355 = 9005); JP 168 s (10080 > 9005).
  - SOUNDTRACK alternate bit: next free bit of save +0x3B (Kelly 1, Shorty 2, Kitty-N 4).

## Work split

- Overlay (BAG1 USA Capoeira's overlay in C on BAG2 Capoeira's layout, second alien, attack + victim + parry reflect,
  template branches): `decomp/capoeira1/overlay`, `tools/capoeira1_overlay.py`, `tools/test_capoeira1_overlay.py`,
  `OVERLAY.md`.
- Stage (USA ST_KAPO): `tools/capoeira1_stage.py`, `tools/test_capoeira1_stage.py`, `STAGE.md`.
- Assets, songs, registry, Studio edits, preview, gate, build, runtime: `tools/capoeira1_assets.py`,
  `capoeira1_asset_export.py`, `build_capoeira1.py`, `capoeira1_studio.py`, `test_capoeira1_port.py`.
