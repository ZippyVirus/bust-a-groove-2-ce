# Frida id 19 and Hamm id 20 instead of Heat's costumes (2026-11-18)

User request (2026-11-17, go-ahead "Yes, both" 2026-11-18): "Ensure that Hamm, and any other ported characters are
not using Heat's costume index."

Branch `claude/hamm-frida-ids-20261118` (worktree `.claude/worktrees/gas-o-animation-timing-1f911d`), based on
`c35853b` (Robo-Z pool / VS screen work, itself on candidate `cf3d5c4`). Not merged, not pushed. Test image
`BAG2_build/tests/hamm-frida-ids-20261118` (this worktree's isolated BAG2_build), BIN sha256
`868230656b1d4c3170151411c130010d48558264b6f1af6a8a5e21c6a15e9110`, gate 857 tests OK (849 + the new
`test_frida_hamm_ids`) and all 12 port checks (`build4.log`). `build3.log` was the image before the Dance View fix
(BIN 157c6e21...); the runtime table below ran on it unless marked "final". Emulator: own DuckStation copy `C:/workspace/ds_robo_pool_20261117` (MCP 2421, card copy), cold boots,
no save states, no RAM writes except the parry harness's documented CPU steering.

## Baselines

- Retail: ids 0..17 characters, 18 the ending host; no Frida/Hamm.
- CE before this change: Frida = Heat (id 0) costumes 2/3 (packed 0x40/0x60), Hamm = Heat costumes 4/5 (0x80/0xA0);
  campaign/CPU route values 19/20 were turned into those by Main 800187E8 -> 8004819C -> 800449EC; select object 18/19
  by Main 8002DA6C / 8003FA1C (VS) and `select_commit_identity` (1P C). Every [id] table gave them Heat's row; their
  own rows came from costume tables (Frida: CharOverlayRows/CharModelRows costumes 2/3) or loader hooks reading the
  packed byte (Hamm rows, both Fevers, VS portraits/names, HUD label, ending model, Frida SFX/stage). Heat v
  Frida/Hamm flipped Heat's costume (same id); Frida v Frida never mirrored in a campaign.

## What changed (all NEW CE)

Native-id plan step 2 (notes/native_ids/SCOPE.md, Strategy): Frida id 19, Hamm id 20, costumes 0/1.

- Registry `tools/bag1_ports.json`: `native_ids` records Frida (19) and Hamm (20), template 0, `studio_rows: true`
  (their code rows are Studio components, so `port_registry.code_rows` skips them and the gate scans their
  `attack.reflect.rows`), rows = the rows they used (Frida tex 34/36, alt 44/45, model 37, Fever 42, stage 41; Hamm
  46/47/48, alt 134/136/138, Fever 50, stage 49), `portraits` (38/39, 130/132), `vs_name` (`in_code`: the Studio
  FRIDA/HAMM strings 8004AA3C/800482E4), `name_label` (the Studio HUD records 8004AA34/800482EC), victim (202, 1),
  Hamm `prop: 1`. `ports`: `char_id` 19/20 instead of `costumes`. `added_stages` Hamm `identity` 20 (was 128).
- `tools/native_tables.py`: optional `winner_voice` (Frida/Hamm keep Heat's ids: Frida's SFX remap and Hamm's bank
  serve them), new `portraits` -> LoadPortraits, `vs_name.in_code` strings are not re-placed.
- `tools/roster.py`: `PROP_FIRST` 22 -> 19 (PropClass's 8 bytes now cover ids 19..26), `prop_table` takes the
  registry `prop` of native ids (Hamm = id 4's class, the burger, as before). Calls `frida_hamm_ids.install`.
- `tools/frida_hamm_ids.py` (new, final link, every word guarded): 800187E8 CPU costume = retail
  `costume[other] = 0` (routes 19/20 stay the CPU's id; the native mirror rule covers them); 8003FA28.. object 19 ->
  id 20; 8002DA7C/8002DA9C object 18 -> id 19 (costume kept); Frida SFX remap 8002D894, stage gate 8002D9A8 and
  Frida_StageLoad 80018830/34, ending model 80048538 test id 19 (packed & 0xDF == 0x13).
- Dance View (found by runtime, fixed): Mode 1's scene setup (80091C30, Studio component "Mode 1", row 6) takes the
  stage from the dancer's id, the secrets 12..18 through 80052E14[id - 12] (native_tables.RANGE_FIXES). Id 20 loaded
  stage 20 and stopped in the sound-bank loader (8002CBE0, SystemError 'V'; `runtime/dv_*.py`, `dv_vab_19_new.json`).
  The range is now 12..20: Frida's and Hamm's indices 7/8 are the zero bytes after the table, so they take host stage 0
  as when they were Heat, and the stage hooks load their own stage by P1's identity (notes/hamm_port/dance_view_fix.py).
  Ids 21..24 are unchanged (stage = id; Gas-O's index 10 is not zero), as before this change.
- Select C `select_commit_identity` (select_cursor.c): 19 -> 20, 18 -> 19 (imported into Studio Character Select:
  CommandMode_Input region; `patches/ghidra/edits.json` Character Select only).
- `tools/select_variants.json`: Frida/Hamm variants require `port:Frida` / `port:Hamm` (no costume condition).
- Readable C/docs: `ce_external_hooks.c` (commit chain), `hud_score_and_match_setup.c` (CPU costume, mirror),
  `select_cursor.c`, `docs/PORTING_BAG1.md` s1 update.
- Tests: new `tools/test_frida_hamm_ids.py` (registry, table rows, the rows equal the old Heat-costume rows, prop
  class, edits applied, VS commit fragments and CPU costume run in unicorn); `test_bdog_port.test_prop_class_hook`
  (8 bytes, Hamm 4), `test_port_registry` (Frida's one model for both costumes), `test_port_floor_contact` (Studio
  rows have no generated clip C), `check_port_compatibility.check_reflect` (explicit rows for id ports).

Retired but left in place (they never match now; their values are the registry rows): Hamm loader hooks
80047DDC..80047E18, VS portrait/name hooks (8004A940/96C/998/9C8 -> 800482B8, 8003ACCC, 8003ACF8, 80038D34), HUD label
helper paths (80041AD8 -> 8004AA18 / 80041B10), Fever hooks 80038D64 / 8004AA70, campaign mirror exception 8002DB10,
CPU costume helpers 8004819C / 800449EC, the costume >= 2 test of CE_VsPresentationMode. Removing them (and the
4-costume axis of CharOverlayRows/CharModelRows) is a later clean-up in Studio; nothing reads them for 19/20.

## Runtime evidence (`runtime/ids_rt.py` -> `runtime/ids_rt.json`, logs `runtime/rt_*.log`, sheets in `runtime/shots`)

| Case | Packed P1/P2 | Actors (id, costume) | Other | Result |
|---|---|---|---|---|
| VS Frida v Hamm | 13 / 14 | (19,0) (20,0) | Hamm prop loaded; HUD FRIDA / HAMM; both models (sheet_vs_frida_hamm.jpg) | PASS |
| VS Hamm alt v Frida alt | 34 / 33 | (20,1) (19,1) | Hamm alt costume shown | PASS |
| VS Heat v Frida | 00 / 13 | (0,0) (19,0) | Heat keeps costume 0 (was flipped before) | PASS |
| VS Heat v Hamm | 00 / 14 | (0,0) (20,0) | prop | PASS |
| VS Frida v Frida | 13 / 33 | (19,0) (19,1) | mirror | PASS |
| VS Hamm v Hamm | 14 / 34 | (20,0) (20,1) | both props | PASS |
| Debug Stage Select, stage 13 / 14, rival Comet | 00 / 02 | | Frida stage 801DB214 / Hamm stage 801DB6B8 | PASS |
| Debug, CPU rival Frida, stage 13 | 00 / 13 | (0,0) (19,0) | her stage + song (sheet_cpu.jpg) | PASS |
| Debug, CPU rival Hamm, stage 14 | 00 / 14 | (0,0) (20,0) | his stage + song, prop | PASS |
| Debug, Hamm v CPU Hamm, stage 14 | 14 / 34 | (20,0) (20,1) | native campaign mirror rule | PASS |
| ONE PLAYER as Frida / Hamm | 13 / 00, 14 / 00 | (19,0) / (20,0) | first match loads | PASS |
| Dance View Frida / Hamm (final) | 13 / FF, 14 / FF | (19,0) / (20,0) | own stage (801DB214 / 801DB6B8), Hamm prop (sheet_dance_view.jpg); black screen before the Mode 1 fix | PASS |
| Final image re-run: VS Frida v Hamm, CPU Hamm on stage 14, ONE PLAYER as Frida (`runtime/rt_final.log`) | 13/14, 00/14, 13/00 | (19,0)(20,0), (0,0)(20,0), (19,0)(0,0) | prop, Hamm stage | PASS |
| DEBUG > ENDING VIEWER Frida, Hamm, Hamm alt | P1 (19,0) (20,0) (20,1) | | credits ending to timer 7042 / 6632 / 6534, no hang (sheet_viewer.jpg) | PASS |

Parry reflect (`runtime/reflect_rt.py`, copy of the 2026-11-17 harness; logs `runtime/reflect_hamm.log`,
`reflect_frida.log`, JSON/frames in `runtime/runtime/`): Hamm (id 20) 4 countered attacks, pair swaps to Hamm, parrier
plays 0xAC, re-counters swap back, 3 reflected hits on Hamm: ALL PASS. Frida (id 19) 1 countered attack, same checks,
1 reflected hit: ALL PASS.

## Not verified / limitations

- A campaign played through to its end as Frida or Hamm (only the first match and the Ending Viewer ran).
- Ranking: name entry stores the winner's id; the display's icon table (Title 8009BE8C) has 18 entries, so ids 19/20
  now read past it as Pinky/Gas-O/1st Groove ids already do (docs/PORTING_BAG1.md, Ranking audit). Before, Frida and
  Hamm showed Heat's icon. Not fixed here.
- Save: a campaign cleared as Frida/Hamm now sets `cleared[19]` / `cleared[20]` instead of Heat's `cleared[0]`;
  nothing reads those bytes (select_grid.c keeps objects 18/19 available).
- Frida's announcer/winner voice still goes through her SFX remap (Heat's ids 0x1000..0x1007 + 0xC00, now for id
  19); not listened to on this image.
- The Studio itself still holds the old words at the rewritten sites (the rewrite is at final link, guarded, like
  tools/vs_presentation.py); a Studio clean-up should make them the source.

## Build notes / pitfalls

- Same worktree pitfalls as notes/robo_z_pool_20261117/HANDOFF.md (BAG2CE_MAIN, BAG2CE_SCRIPT_ROOT, isolated
  BAG2_build). C receipts hash CRLF copies of four options-menu sources and three game-flow headers; they were
  converted locally for the sync/build and restored to the committed bytes before the commit.
- `ce_c` sync only imports regions whose C changed since this worktree's last import, so other sessions' Studio C
  (Gas-O Game Flow / timing display) stayed; `sync_mine.py` kept only Character Select in edits.json.
