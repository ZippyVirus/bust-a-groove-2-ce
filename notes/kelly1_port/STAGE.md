# Kelly (BAG1)'s stage (ST_KERY, BAG1 stage/song id 4) in BAG2: evidence (2026-11-07)

Builder: `tools/kelly1_stage.py` (Strike (BAG1)'s layout, Gas-O's field rewrites). Scripts: `research/stage_inventory.py`
(children, JP/USA, entries, indirect jumps, exe calls; writes `stage_body_usa.asm`/`stage_body_jp.asm`),
`research/stage_coverage.py`, `research/fieldflow.py` (writes `fieldflow.txt`), `research/calls_map.py`.

## 1. Package (Confirmed)

| child | USA | JP | use |
|---|---|---|---|
| 0 DBI_ | 8780 | 9452 | stage code; different compiles (JP loads at 801DCDF8) |
| 1 SEDT | 148472 | same | ids 0x3000 x6; nothing in BAG2 plays it: shared `stage_sound_bank` policy |
| 2..5 TIM | 33120, 33280, 33280, 33248 | same | four texture records (BAG1 800584B4 = 80058F94[4]) |
| 6 model | 28696 | 27724 | stage model; **differs by region**, USA used |
| 7 path | 1812 | same | intro path (150 frames) |

Every BAG1 stage loads at 801E17B0 (exe 800120A4). DRAW 801E2220 (80056D7C[4]), INIT 801E3548 (80058FC4[4]).
Code 801E17B4..801E3800 (801E17B0 is a padding word, `slt zero,zero,zero`); data follows; bss to 801E586F.

## 2. Indirect calls (Confirmed)

- 801E2494 `jalr v0`: table built in bss at 801E3A20 = {801E273C, 801E3170}, indexed by BAG1's pause byte 800674A4
  (BAG2 8005E7C4, shared REMAP). Found as lui/addiu pairs.
- 801E2854 `jalr v0`: static table at 801E39E0 in her data = {801E286C, 801E293C, 801E2B8C, 801E2DF4}, indexed by her
  bss halfword 801E5860 (reset to 0 by INIT). The body keeps its load address, so the words stay valid; the four
  targets are relocation entries. With DRAW, INIT and these six entries the analysis reaches all 2067 code words.

## 3. Fields rewritten (22, each old immediate asserted)

From `fieldflow.txt` (tag flow from every 800979D4 load):
- stage object nodes +0x0C -> +0x20: 801E1EA8, 801E2ACC, 801E2D2C, 801E2F48, 801E35C4;
- node 13 mesh pointer BAG1 0xDDC (0x100*13 + 0xDC) -> 13*0xB0 + 0x8C: 801E1EB0, 801E2AD4, 801E2D34, 801E2F50. The reads
  through it (mesh +4 -> point list, halfwords 0..0x2A) are the converted mesh's own layout, kept (Gas-O node 16, Heat
  (BAG1) node 4 read theirs the same way);
- positions +0x18 -> +0x2C: 801E2370, 801E2388, 801E23A0; per-object matrices +0x14 -> +0x28: 801E23C4..801E243C (8);
- INIT sets node 1's transform scale x/y/z to 0x1000: BAG1 node 1 = nodes + 0x100, BAG2 + 0xB0
  (801E35CC addiu 0x100 -> 0xB0, then +0x0C/+0x10 kept; 801E35D8 0x108 -> 0xB8). The 40-byte transform is the same in
  both games (bag2_assets.h Bag2NodeTransform: scale at +0x08..+0x10; decomp/main_executable/readable/model_nodes.c).

No character access, no BAG1 game-flow flags (80068704), no beat index, no sound calls.

## 4. Calls (calls_map.py)

8002A2B8 -> 80022D48, 8002ACA0 -> 80023504, 8004A48C -> 800452DC, 8004AFFC/B02C/B08C -> 80045F4C/7C/DC, 8004FB0C ->
8004AE6C, 800500FC -> 8004B5DC (shared table); 8004B50C -> 8004613C, 8004C11C -> 80046C8C, 8004D044 -> 800482F4 (Gas-O's
map); 80035F10 (billboard) -> private copy at 801DBAA8 (Pinky's/Gas-O's).

## 5. Layout of the built package

prefix 801DB1B8 (timeline, chart at +0x40, stub/init +0x100, draw wrapper +0x500, hype +0x700/+0x701, texture records
+0x800), billboard copy 801DBAA8, camera block 801DBD00, shared camera.c 801DF250 (3116 B), her body 801E17B0..801E5870.
Package end 801E5870, below Gas-O's 801E9DA4 (PACKAGE_LIMIT, the VS loading stack).

## 6. Chart and songs

USA 800513DC[4] = 800511E8 and JP 8004D980[4] = 8004D78C are the same chart: first beat 558, 6633 frames, 192 beats,
sections (32,0) (16,1) (16,2) (64,0) (16,2) (16,1) (+ tail 32). Songs: DANCEXA1.XA channel 4 on both discs, 2349 sectors
each, different recordings (57 of 2349 sectors equal). USA -> XA track 16, JP -> track 19 (BUST2_03.XA channels 0/3).
