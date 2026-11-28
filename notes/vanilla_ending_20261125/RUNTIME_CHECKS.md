# Runtime checks: campaign clear -> ending ("Stage Play") -> Title (retail USA, cold boot)

Each row: where to stop or what to watch, and what the static reading (`STATIC_MAP.md`, `ending_flow_retail.c`,
`ending_host_retail.c`) predicts. Execution breakpoints on the PCs, read registers/RAM there. Entry-3 PCs
(8008F6C0..8009A331) are valid only after T4: check word 80092450 == `27BDFFE8` and 800927F8 == `27BDFF38` first.
Stage-12 PCs (801DB1B8..) only after the ending's sub-step 5; host PCs (801D3B64..) after sub-step 3.
Values assume winner Heat (id 0), costume 0, player on side 0. Untouched retail disc only; no code patches.

## 0. Memory card safety

State 32 writes the card when `g_Save+0x80` (byte **8004F6D0**) is 1 (80024F5C). Run without a card or with a scratch
card, or write byte 8004F6D0 = 0 before state 32 phase 1 (any time between the final win and two frames after
80024EA0 first runs; simplest at the E1 breakpoint). With 0, state 32 lasts three frames (phases 0, 1, 100) and does
no card I/O. Never let it run against the persistent completed card.

## 1. Reaching a campaign clear reproducibly (RAM fixtures only)

The node byte 8005FC7C decides the ending: GameFlow_FinishMatch queues it when the active side wins on node 7, 12 or
16 (80096B88..80096BA8). Route 8005FB50 (0..3, rand at 8001FE74) and node 0 are set by Campaign_InitNewRun 8001FE24 when
1P starts from the Title (e2 80099A80). Route table exe 800526AC (u8 [4][17]); node 7 = opponent/stage 11 (Robo-Z) on
every route, node 12 = 11, node 16 = 6 (Pander). Node states u8 8005FB78[17] (1 = reached, 2 = node-9 secret encounter).

**Fixture A (faithful, one win, recommended for T1..T11).**
1. Cold boot, Title -> GAME START (1P). Optional check: after 8001FE24 returns, 8005FC7C = 0, 8005FB50 in 0..3,
   8005FB78 = {1, 0 x16}.
2. Character Select: pick the winner (Heat, costume 0).
3. Breakpoint **800972BC** (GameFlow_Init, state 14 entry, first hit after select). Write u8 **8005FC7C = 7**; optionally
   u8 8005FB79..8005FB7F = 1 (cosmetic: nodes 1..6 reached; Match_Prepare reads 8005FB78[7] only for the secret test,
   which needs >= 2). Do not touch 8005FB50.
4. Continue. Match_Prepare sub-step 0 (80096320..8009637C) reads route[r][7] = 11: expect g_StageId 8005FB56 = 11,
   opponent 8005FB94 = 11 (Robo-Z, stage entry 241).
5. Win that match. Stands in for clearing nodes 0..6 on the short path (branches 2 -> 3 and 4 -> 5 taken,
   Route_BranchTable 8009EC80), i.e. an 8-match campaign ending on Robo-Z.

**Fixture B (no skill needed, still through GameFlow_FinishMatch).** After any finished 1P match (simplest: win the
first one; after a loss let the CONTINUE countdown run out), breakpoint **80096A94** (GameFlow_FinishMatch entry) and write
u8 8005FC7C = 7, u8 8005FB89 = (u8 8005FBB8) + 1, u8 8005FB71 = 0. FinishMatch then takes the final-win branch. Stands in
for winning a final node; the stage/opponent of that match are not Robo-Z, which entry 3 never reads.

**Fixture C (shortcut, skips T1..T3, for repeated ending checks).** Title -> GAME START; breakpoint **8002A798**
(state 33 entry) on the hit with byte 80060CC4 = 2 and word 80060CC0 = 12 (the Title's 1P request, right after
Campaign_InitNewRun). Write u8 80060CC4 = 3, u32 80060CC0 = 26, u32 8005FB90 = winner id, u8 8005FB58 = costume (0/1),
u8 8005FBB8 = 0, u32 8005FBA4 = 0. State 33 then performs T4 exactly (it is what state 32 phase 100 hands over). Not
covered: Campaign_RecordClearUnlocks, state 32, the Game Flow overlay (slots and g_StageObject hold Title-time values).

Exit target: at 80095258 write u32 8005FBA4 = 0 to land on Title (state 6), or a value above u32 8004F6CC to land on
name entry (state 30).

## 2. Checks per transition

| # | Where | Expect |
|---|---|---|
| E1 | exec **80096BB0** (jal Campaign_RecordClearUnlocks) | 8005FC7C in {7, 12, 16}; 8005FB89 = 8005FBB8 + 1; 8005FB71 = 0 |
| E2 | exec 80096DF0 after E1 (FinishMatch tail) | 8005E7B4 = 0x20; 80060A40 = 0x21; 80060A44 = 0x1A; 80060A48 = 3; 8005E7B8 = 0; save RAM: 8004F66F + winner != 0, 8004F681 + route != 0 |
| E3 | exec **80024EA0** (state 32), three consecutive hits with 8004F6D0 = 0 | 8005E7B8 = 0, then 1, then 100; screen black, no text (80060A36 = 0); no memory-card calls (80023814 not hit) |
| E3b | (scratch card, 8004F6D0 = 1) | phases 1, 2, 3, (4), 5, 6, 100; 80060A34 = 19 ("SAVING DATA TO MEMORY CARD") for 2 frames, then 20 ("SAVE OK !"); 80060990..80060A13 = g_Save copy at phase 2 |
| E4 | exec **800256F0** (phase 100), then 80025734 | 8005E7B4 = 33; 80060CC4 = 3; 80060CC0 = 26; 8005E7B8 = 0; 8005E6B4 = 1 |
| E5 | exec 8002A7B0 (state 33 -> ModeOverlay_Load), then 8001F7E0 | a0 = 3 at 8002A7B0; Overlay_Install a0 = 801EAF58 with words +4 = 0xAC71, +8 = 0x12FB73, a1 = 8008F6C0; after return 80092450 = 27BDFFE8, 801C9E70..801C9EA3 all 0, 8009F3C0 = 0, *(8008A2C8) still 8009F3C0 (dangling) |
| E6 | exec **80092450** (state 26) once; stop at 80092784 | 8005E6A4 = 5; 8008A318 = 0x00 (Heat c0; costume 1 -> 0x20); 8008A319 = 0x12; 8008A308 = 0x0C; 8008A310 = 8009C7A8; 8008A314 = 80113A44; 8008A304 = 8018ACE0; 8008A2DD = 0; 801C9D88 = 801D915C (Pander: 801E5A78); 801C9E70 = 801D9214 (801E5B24); 801C9E84 = 800996DC; 801C9E93 = 0xFF; 8005E7B4 = 27 |
| E7 | exec **8001F5E8** (Archive_StartRead) during state 27 phase 0 | (a0, a1) = (93, 8009C7A8), (320, 8009C7A8), (245, 8009C7A8), (338, 8009C7A8), (321, 80113A44), one per sub-step 0/2/4/6/8; Pander: (80056778 Pander entry), (410), (245), (412), (411). Entry 8 was read during state 26 (Match_LoadSharedArchive 8001DFAC) |
| E8 | exec 8001F7E0 (Overlay_Install) during phase 0 | a1 = 801CC510, then 801D3B64 (word +4 = 0x578C, +8 = 0x53), then 801DB1B8 (+4 = 0xDCF3, +8 = 0x675). After the host install: words 801D915C = 0, 801D9160 = 0x1F, 801D9214 = 0, 801D9218 = 4 |
| E9 | exec **801DDFF0** (g_StageInit[12]) and 801D6958 (g_CharInit[37], host) | each once, during sub-step 11 / the P2 build; at 801DDFF0: *(8008A2C8) in 8018ACE0.., byte at it = 12 |
| E10 | load-complete frame | exec 80092878 once (Ending_PrepareScene 80094328); 800928A4 jalr target = word 80099900 + 4 * winner (Heat 8008F858); exec 8009278C once with Archive_LoadEntry a0 = 0xF6, a1 = 801EAEB8 (sp chain; record the real value); 80092944 sets 8005E7B8 = 2 - all in one frame |
| E11 | **first director event**: exec 80092994, first hit | word 801C9E70 = 801D9214, 801C9EA0 = 0, byte at 801D9218 = 4. In the same frame: 8009218C hits 4x (a0 = 4, 14, 15, 22), 80092A1C (jal 801DD8E0) 3x (a0 = 3, 12, 11), handler 8008F858 hit twice (once from 800928A4, once from 80092A74) with a0 = 0. After the frame: 801C9E90 = 1, 80060D00 = 0xF0, 80060D4C = 0xF0, words at *(80060E38) + 0x1504/0x1508/0x150C = 0xF00, 801C9E70 = 801D9254 |
| E12 | exec 80035760 (Xa_Play) | a0 = 0x1F, a1 = 0, in the E11 frame (Pander: at 801C9EA0 = 1080); 801C9E93 = 0x1F; 801C9D8C 1 -> 2 -> 3 -> 0 |
| E13 | watch 801C9EA0 | stays 0 for the load-complete frame and at least one more, and while 801C9D8C is 1..3; afterwards grows by word 8006EE8C per frame |
| E14 | watch 801E9514 / 801E9518 (stage-12 credits) | 801E9514 counts vsyncs from 0 after command 4; 801E9518 -> 1 at 0x24A0 |
| E15 | end: exec **8009242C** | 801C9EA0 = 10320 (Pander 11400); 801C9E8C 0 -> 1 -> ... -> 3 -> 0; 800919D0 once (Sfx 0x2212, 0x2213, Xa_StopNow); 80091D64 about 121 hits; then 80095258 once. START (pad of side 8005FBB8) at any frame after loading: 80095258 immediately |
| E16 | exec **80095258**, then 8002A7B0 | 8005E7B4 = 33; 80060CC4 = 4; 80060CC0 = 6 if 8005FBA4 <= 8004F6CC, else 30; ModeOverlay_Load a0 = 4 (entry 2, Overlay_Install +4 = 0xE0E9, +8 = 0xF4541); next state 800987F8 (6) or 8009042C (30) runs |
| E17 | after E16 | 801C9EA0, 801D915C.., 801DB1B8.. keep their ending values (not in entry 2's zero range 8009D7A9..80191CEA); *(8008A2C8) = 8018ACE0 with byte 0 (zeroed record) |
| E18 | VRAM after E10 | (896,0) 27x64 and (923,0) 11x33 halfwords hold entry 246's two 4bpp images; (768,0)/(832,0) 64x256 the stage-12 TIMs; (960,256), (896,256), (832,256) the host TIMs. Record the actual rectangles if they differ (the upload helper may relocate) |
| E19 | write watch 801C99A8..801C9D67 during the show | slot-4 tracks 0..2 only; no write reaches 801C9D68 from the ring |
| E20 | timing | the frame of E11 shows the stage-12 set with both dancers; no loading screen during phase 0 (black) |

## 3. Breakpoint list (copy order)

80096BB0, 80096DF0, 80024EA0, 800256F0, 8002A7B0, 8001F7E0, 80092450, 8001F5E8, 801DDFF0, 801D6958, 80092878, 800928A4,
8009278C, 80092994, 8009218C, 80092A1C, 80035760, 8009242C, 800919D0, 80095258. Remove the overlay ones (801xxxxx,
8009xxxx) before T4 or guard them with the word checks above: the same PCs hold Game Flow / Title code at other times.
