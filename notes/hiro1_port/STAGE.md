# Hiro (1G): BAG1 Hiro's stage (USA ST_HIRO, the disco) as roster stage 22 (2026-11-13)

Tool `tools/hiro1_stage.py` (Kelly's recipe, `build() -> (package, slots, report)`), test `tools/test_hiro1_stage.py`
(18 tests, pass). Research: `tools/bag1_stage_research.py {inventory,coverage,fieldflow,calls,args} HIRO`, outputs and
helpers in `notes/hiro1_port/stage/` (`usa_hiro_stage.lst` listing at 801E17B0, `objscan.py`, `offscan.py`,
`exe_dis.py`, `tims.py`). Built package: `BAG2_build/generated/hiro1/stage/stage.dfs` + `stage_report.json`.
Runtime: section 8.

## 1. Source and region (Confirmed: byte comparison)

`STAGEE/ST_HIRO.DFS`, 9 children: 0 DBI_ (11988 B + bss 252, load 801E17B0, ends 801E4780), 1 SEDT, 2..6 TIMs (child 5
is a CLUT-only TIM, child 6 the 252x192 emblem sheet), 7 model (29 nodes, node 1 a type-3 point list, no type-2 node),
8 camera path (only the intro path, 135 frames). JP differs only in child 0 (separate compile) and child 4 (floor
logo: JP "BUST A MOVE", USA "BUST A GROOVE"). DRAW 801E3B54 / INIT 801E4330 (BAG1 80056D7C[8] / 80058FC4[8]).
Texture records: 80058F94[8] = 80058AB4, 5 records + terminator -> TEX (BASE+0x800).

## 2. Code

- 801E17B4..801E17C7 is data (vector (0, 4096, 0, 0), word 0xC0C0) copied by DRAW; code 801E17C8..801E45C4.
  DRAW + INIT reach all 2943 code words. **No jr/jalr** (other than `jr ra`), no static or runtime call table.
- BAG1 game-flow flags 80068704 and beat index: not read. No sound call. No character overlay call.
- Heap: INIT passes a0 to 801E1B5C, which returns a0 + 0x2D00 (801E1C74 / 801E1CA0).

### Exe calls (`bag1_stage_research.py calls HIRO`, all exact twins unless noted)

Shared `frida_stage_ovl.CALLS` plus 80019D0C, 8001E1A4 (Heat (BAG1)'s: register-swapped twin), 8004B50C, 8004B53C,
8004B56C, 8004C11C (rcossin address differs), 8004D044 (MoveImage), 800500EC, and new here 8004F96C -> 8004ACFC,
8004FA6C -> 8004ADCC, 8004FAEC -> 8004AE4C, 8004FB2C -> 8004AE8C, 8004FB8C -> 8004AEEC. 80035F10 (billboard) is a
private copy at 801DBAD8.

### Globals

Shared REMAP plus: hype 80068714 / 800979D0 -> BASE+0x700/0x701 (Kelly's draw wrapper, thresholds 5000 / 14999);
**frame counter 800673A0 -> 8005E6C4** and **frame parity 800674A8 -> g_FrameParity 8005E7C8** (Confirmed: BAG1 main
loop 8001DA84..8001DAA8 and BAG2 8001EA48..8001EA70 increment/store the same neighbouring fields; parity is the word
after the shared pause byte in both). The counter only alternates a floor colour 0x40 / 0x50 by its bit 0.

## 3. Field rewrites (63, each old value asserted; test equals the independent CFG scan)

| What | pcs | BAG1 -> BAG2 | Evidence |
|---|---|---|---|
| stage object nodes | 801E3D5C, 801E44C4 | +0x0C -> +0x20 | shared (s6) |
| node 1 mesh pointer (20-point list) | 801E3D64, 801E44CC | 0x1DC -> 0xB0+0x8C | Kelly/Heat/Gas-O node-mesh rule; points read unchanged (+4, x/y/z) |
| per-object matrices | 801E3E98 | +0x14 -> +0x28 | shared |
| stage light matrix (DRAW) | 801E3BEC..801E3C1C (8) | +0x20.. -> +0x5C.. | BAG1 8003A6FC / 80037C48 vs BAG2 80032940 / 8002F46C |
| stage colour matrix (DRAW) | 801E3B94..801E3BC4 (8) | +0x40.. -> +0x7C.. | BAG1 8003A6B0 / 80037A18 vs BAG2 800328E0 / 8002F238 |
| stage colour matrix column 2 | 801E1E64/74/88 | 0x44/0x4A/0x50 -> 0x80/0x86/0x8C | same block, +0x3C |
| character position | 801E1D2C, 801E1D3C | 0x36F4/0x36FC -> 0x810/0x818 | shared |
| character colour matrix column 2 | 801E1DC8/CC/D4 | 0x4424/2A/30 -> 0x1580/86/8C | Gas-O / Pinky map (0x4420 -> 0x157C) |
| character light matrix (INIT, 4 actor slots) | 801E4394.. (32) | 0x4400.. -> 0x155C.. | BAG1 80031084 / BAG2 8002BFC0 light pointers |
| actor id | 801E25E4, 801E261C | +2 -> +4 | struct map (s4) |

Order check (Confirmed): BAG2 Scene_LoadStep writes actor light defaults (80034310 -> 80032AC0) before the stage INIT
(800344AC -> 800329B4 -> 80031DE0 -> INIT), so his light matrices stay, and actors exist when INIT runs.

## 4. Floor emblem (NEW CE logic; the other behaviour change is the TV preset, s9)

Floor-pattern case 3 (801E25C0) picks a random dancer and shows his emblem: BAG1 indexes 801E461C (14 bytes) by BAG1
id; values 0..11 select a 64x64 emblem of TIM child 6 (Heat, Frida, Strike, Hamm, Kelly's bunny, Shorty, Hiro's "I
love ME", Pinky, Gas-O, Kitty-N, Capoeira, Robo-Z). BAG2 ids differ and reach 26, so the lookup (801E2618/801E2620)
reads `EMBLEMS` (256 bytes at 801DBD30) indexed by BAG2 id: Heat 0, Strike 1, Kelly 4, Shorty 5, Kitty-N 7, Hiro 8,
Capoeira 10, Robo-Z Gold 11, Columbo 12 (Shorty's, as BAG1), Pinky 21, Gas-O 22, Heat (BAG1) 23, Strike (BAG1) 24;
everyone else (BAG2-only characters, the roster slots 25/26, Frida/Hamm/Burger Dog through id 0 / slots) shows Hiro's
own emblem 6. Limitation: roster characters (Burger Dog, Kelly (1G), Shorty (1G), Hiro (1G)) are slots 25/26 in the
actor and show emblem 6 rather than their BAG1 one (would need g_Roster[side]).

## 5. Presentation (shared, as every ported stage)

frida_camera director with BAG1 event handlers (Fever / win / lose shots), score-lead cap, camera.c (framing 132,
anchors +-784, Ready/Go, BAG1 intro over 300 ticks, attack camera, retry restart, solo floor clamp), ported camera
paths (intro + BAG1 common dance paths + native result paths, 28), groove/lamp bonus callback
(`stage_bonus_bridge.install`, update slot 80052F10 = 801E1780), stage sound bank by the shared policy (BAG2 Heat's
effects + native announcers; his SEDT has no 0x50xx effects). Hype: 801E1E8C (floor mode on a hype change: 0 plain,
2 / 3 animated; modes kept in bss 801E4688), 801E23EC (floor letter grid machine, cases -1/1/0..3), spotlights at hype
>= 2 (DRAW 801E3C5C.. -> 801E3348, rotating with the frame counter). All plain jal; no table-driven hype code.

## 6. Values for the registry / build

- `hiro1_stage.build()[0]` = package (DBI_ + sounds + 5 TIMs + model + camblock), 399,036 B (Kelly's 398,532).
- Body end **801E4780** (PACKAGE_LIMIT 801E9DA4); private end 801E0018 (< bonus callback 801E1780 < OLD 801E17B0).
- Slots: Gas-O's host values except slot 12 (Main 80013E18) = `jal FridaCamera_Update` 801DF380 (0x0C077CE0).
  `gaso_comparison() == [12]`.
- Texture records at 801DB9B8 (slot 80055F64), camera C 801DF380..801E0018.
- `test_stage_bonus_bridge.STAGES` needs his stage row (607) added by the integration (not done here).

## 7. Not verified / to compare at runtime with a BAG1 run

Nothing ran. Compare with BAG1 USA (2P, Hiro v Hiro on his stage, hype forced via 80068714 / 800979D0): the intro path,
the disco floor (12 x 12 coloured tiles, colour under each dancer feeding his colour-matrix column 2), the floor
letter/emblem grid modes (hype changes), hype-2 rotating spotlights from node 1's 16 anchors, the "BUST A GROOVE" floor
logo, light/colour on the dancers (stage light matrix vs BAG2's defaults), and the emblem chosen for native and roster
opponents. Watch for the stage INIT's unconditional writes to actor slots 0 and 2 (fine when both dancers exist: VS,
1P, Debug, Practice; roster stages are not reachable from Dance View).

## 8. Runtime fix and checks (2026-11-13, task emulator 2381, image BAG2_build/tests/hiro1)

**Freeze before the first beat (fixed).** Native Hiro v CPU Comet on stage 22: frames stopped, COP0 cause IBE (instruction
bus error), EPC/BadVaddr 040001A0, ra 80029884 (model mesh draw). `runtime/stub_probe.py` (Kelly's recipe: breakpoint on
the draw wrapper 801DB6B8, stub routines with `jr ra`) bisected it: DRAW stubbed -> runs; 801E18C8 / 801E2F90 stubbed ->
still crashes; **801E23EC (floor-letter machine) stubbed -> runs**. Cause: that routine sets `lui t8, 0x8005` once
(801E2A9C), spills t8 to 0x60(sp) around its calls and forms BAG1's packet pointer 80056D48 as `0x6D48(t8)` at six sites
(801E2B18, 801E2C78, 801E2CF4, 801E2D08, 801E2F18, 801E2F28). `reloc.analyse` does not follow a register through a
stack slot, so those lo halves stayed 0x6D48 while the other 11 uses moved to BAG2's 80052E10: BAG2 80056D48 is other
data, the floor letters took and advanced a wrong packet pointer, and the frame crashed. Fix: `hiro1_stage.SPILLED_LO`
rewrites the six lo halves to 0x2E10 (hi 0x8005 unchanged; every word asserted; 80052E10 is not moved by the relink).
New test `test_no_unrelocated_lo_half` scans the relocated body for any load/store/addiu that still carries the lo half
of a mapped BAG1 address (this class; it found exactly these six). RAM preview (`stub_probe.py none spill`) and the
rebuilt image both run.

Rebuild: `ce_build.py build --experiment community --out BAG2_build/tests/hiro1` (`runtime/stagefix_build.log`): gate
553 of 554 OK, the one failure the expected `test_stage_ring_places_ports_before_random` (RANDOM slot 21, Studio C import).

| Check (`runtime/hiro_rt.py`) | Result |
|---|---|
| bisect_stage: native Hiro v CPU Comet on stage 22 | PASS: beat 6 reached |
| crowd: P1 score forced 0 / 6000 / 16000 (8005FBE8) | PASS: hype byte 801DB8B8 = 00 / 01 / 02; floor and spotlights drawn (`shots/crowd_hype_*`); Fever ran on the stage (18 samples, `crowd_fever_*`) |
| rosterfull: Hiro (1G) (slot 25) CPU 80 v CPU on stage 22, whole match | PASS: state 15 -> 33 after the song (track 206), back to OPTION MODE (Debug route); 36 P1 clips incl. attack 74; peak scores 21680 / 13160 (hype 2 reached by play); one garbage anchor sample before the actor initialised, as Shorty's |

Not checked: side-by-side with BAG1, the emblem picture for each opponent, VS / 1P campaign on this stage, Practice.

## 9. The frame-buffer TV and the stripe under it (2026-11-25)

User report: "the corrupted stripe of pixels at the bottom of the tv" (screenshot taken during the intro, the song
title showing). Readable C: `decomp/hiro1/stage/tv_monitor.c`; task notes and runtime evidence: `notes/hiro_tv_20261125/`.

**What the TV is (Confirmed: listing + runtime).** Floor mode 0 of the floor machine 801E23EC draws the monitor (four
corners at 801E4758) as one POLY_FT4 textured from the buffer drawn in the previous frame: `GetTPage(2, 0, x,
parity ? 0 : 256)` (801E2988..801E29C4, 16-bit), brightness 0x40/0x50 by frame-counter bit 0, UVs (u, v)..(u+w-1,
v+h-1) from the halfwords u/x, v, w, h at bss 801E4692/94/96/98 (801E29D8..801E2A30). Modes 1..3 draw the letter grids
instead (801E287C). A runtime frame aimed at the frame showed a live copy of the screen, HUD included.

**Cause (Confirmed).** Only case 0 (801E24AC..801E24E8: mode 0 entered from another mode, at a 512-frame boundary)
stores the rectangle: u = (rand & 1) << 8, v 0x47, w 0x100, h 0x61 (rows 71..167). INIT calls the machine with -1
(801E4364), which resets the mode to 0 and the letters but not the rectangle, so from the first frame the TV draws with
bss zero: u+w-1 and v+h-1 wrap to 0xFF and it samples all 256 rows of the left half. Runtime (candidate B4AA5B6F, VS
Hiro (1G) v CPU Hiro (1G) on stage 22): 801E4690.. read all zero through the intro and the first modes (0 -> 1 -> 3);
the VRAM dump shows the buffers at y 0 and 256 and CE's song-title text in rows 240..255 / 496..511
(`tools/song_title.py` band A/B, added 2026-11-12). Those 16 rows are the stripe. BAG1 left them unused.

**Fix (NEW CE data).** `hiro1_stage.preset_tv_rect` writes `TV_RECT_PRESET` = {0, 0, 0x100, 0xF0} into the package's
bss (asserted: inside bss, zero in BAG1, the only stores are case 0's four `sh`). The opening TV keeps BAG1's whole-frame
picture of the left half, cut to the 240 visible rows (about 6 % taller); case 0 later switches to the band as in BAG1.
Test `test_hiro1_stage.test_tv_samples_only_visible_rows`. Shared rule in `docs/PORTING_BAG1.md` s5 (song titles) and
the Hiro section.
