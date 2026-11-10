# Shorty (1G)'s stage (ST_SYOW, BAG1 stage/song id 5) in BAG2: evidence (2026-11-09)

Builder: `tools/shorty1_stage.py` (Kelly (BAG1)'s recipe and slot order, Heat (BAG1)'s flag emulation and private
80036AE8 copy). Tests: `tools/test_shorty1_stage.py` (17, pass). Research: `tools/bag1_stage_research.py` (new, generic:
`inventory|coverage|fieldflow|calls|args <STEM> [--entries A,B]`; Kelly's per-port scripts generalised, Kelly's files
unchanged). Outputs here: `stage/stage_body_usa.asm` (USA body listing), `stage/fieldflow.txt`. Nothing has run in an
emulator yet.

## 1. Package (Confirmed: bytes)

| child | USA | JP | use |
|---|---|---|---|
| 0 DBI_ | 14343 | 15243 | stage code; different compiles; **USA used** |
| 1 SEDT | 126960 | same | five banks, id 0x3000 each, no 0x50xx: shared `stage_sound_bank` (BAG2 Heat bank 0 + BAG2 announcers), as Kelly |
| 2..14 TIM | 13 TIMs | same | records 800585A4 = 80058F94[5] (13 + terminator 80058814). Child 12 is CLUT-only (image 0x0): BAG2 native stage rows (231..245) and Hamm's ported stage have such TIMs too |
| 15 model | 30300 | same | 20 nodes after `expand_reused_meshes`, node 0 type 1 |
| 16 path | 1812 | same | intro path (150 frames) |

Load 801E17B0 (padding word `sltu zero,zero,zero`), **static switch table 801E17B4..801E17CB** = {801E2C0C, 801E2D88,
801E2F24, 801E2F78, 801E2FD0, 801E3034}, code 801E17CC..801E4C90 (last `jr ra` 801E4C88), data to 801E4FAB, bss to
**801E5C8C**. DRAW 801E3A58 (80056D7C[5]), INIT 801E4C00 (80058FC4[5]). TIM VRAM x 512..832, y 0..256, CLUTs x 960..1023
y 32..58: inside Heat (BAG1)'s stage extents (x 512..896), which run in BAG2 (Likely safe).

## 2. Control flow (Confirmed)

- One indirect jump: `jr v0` at 801E2C04, `sltiu v0, v1, 6` at 801E2BE4 on her state byte 801E5BBD, table 801E17B4. The
  body keeps its address, so the words stay valid; the six targets are entries. 801E4DF8 (`jalr`) is a data word.
- No runtime-built call table: with DRAW, INIT and the six targets the lui-pair fixed point adds nothing and reaches
  **3377 of 3377** code words.

## 3. Fields rewritten (18, each old immediate asserted; `fieldflow` scan == this list, test-enforced)

- stage object (800979D4 -> 8008A2C8) nodes +0x0C -> +0x20: 801E20C0, 801E3124, 801E3170, 801E31C4, 801E31F0, 801E321C, 801E3248;
- node k at BAG1 stride: 801E20C8 0xC00 -> 0x840 (12), 801E31CC 0x500 -> 0x370 (5), 801E31F8 0x200 -> 0x160 (2),
  801E3224 0x400 -> 0x2C0 (4), 801E3250 0x300 -> 0x210 (3);
- node 0 type +0xF0 -> +0xA0: 801E312C (sw zero, hide), 801E3178 (sw 1, show). Same rewrite as Frida's runtime-tested
  `tr_node_hide/show`; BAG2's stage draw draws type 1 only (model_nodes.c), node 0 is type 1 (asserted);
- per-object matrices +0x14 -> +0x28: 801E317C (matrix 0 written, elements +0..+0x1C kept);
- positions +0x18 -> +0x2C: 801E1E54, 801E1E70, 801E1E8C (elements +0/+4/+8 kept).

**Node +0x28 is kept** (10 reads, `NODE_MATRIX_READS`): it is the node's matrix pointer, passed to RotMatrix and
RotMatrixX / 8004BA5C. BAG2 keeps that word at +0x28 (`model_nodes.c`: 40-byte transform + the +0x28 word) and BAG2
Strike's own overlay (row 107 +0x1CB0) does `lw a1,0x28(node); jal 8001EEF8; ...; lw a1,0x28(node); jal 80046AEC`, the
exact sequence of her stage (Confirmed, test-enforced). The research note's open question about "BAG2's offset for BAG1
node +0x28" is answered: same offset.

**Argument-borne objects (Kelly's pitfall): none.** The scan now seeds DRAW's a0 as the object and passes tagged a0..a3
into direct callees and, through `jalr`, into every table entry. On Kelly's stage it finds the nine 801E2118.. writes of
her 801E1E78 hang (test-enforced); on Shorty's it adds nothing. `args SYOW` lists every a0..a3 access: all are on her bss
struct 801E5BBC, her texture records, the OT (+0x3FFC, as Frida/Heat/Kelly/Hamm stages) or the object loaded at 801E3160
into a1 (covered). The only `sll 8` (801E3098) is arithmetic (x*3*256 >> 12).

## 4. Globals (Confirmed: reloc analysis, every pair mapped)

Shared REMAP: 80051B74, 80056D48 (packet pointer), 800613B8, 800613E8 (camera MATRIX 2), 8006141C, 800674A4 (pause),
80069168..80069328 (light block), 80069368, 800774DC..EC, 800979D4. Private: 80068704 flags -> BASE+0x704,
80068714 / 800979D0 hype -> BASE+0x700/+0x701, records 800585A4..80058843 -> BASE+0x800.. (her code also reaches records
by offset from 80058784/800585D4: the block moves as a whole). The research note's 80075C7A, 8005FE20 and 800600xx /
800700xx were noise from the rough lui scan (e.g. 801E181C `addiu a1,a1,-0x1E0` is record 10 -> record 0); the
control-flow-aware analysis finds no such reference.

**Game-flow flags 80068704**: 9 tests, bits 0x01 (a beat passed) and 0x40 (song's beat count reached) only (asserted);
the draw wrapper maintains them from BAG2's beat index 8005F7C0 and the chart's 292 beats (heat1_stage's wrapper).

## 5. Calls (calls / twins evidence)

Shared table: 8001DED8 -> 8001EEF8 (RotMatrix: same algorithm, register allocation and its own sin table differ;
Frida's map; BAG2 Strike's code above), 8002A2B8 -> 80022D48, 8002ACA0 -> 80023504, 8004A5BC, 8004AFFC/B02C/B08C,
8004B4AC -> **800460DC** (exact bytes; the funcmap's 8004619C is RotTransPers4), 8004BA5C -> 8004633C, 8004C45C -> 8004765C,
8004FB0C -> 8004AE6C, 800500FC -> 8004B5DC. Added: 8004BF7C -> 80046AEC (99/102 words: two branch targets, one j, the
rcossin table address), 8004D044 -> 800482F4 (MoveImage), 8004FB2C -> 8004AE8C (exact). **80036AE8** (projected
sprite, called at 801E2BA8) -> private copy at 801DBC58 (Frida's / Heat (BAG1)'s copy; its 3 data refs and 5 calls map).

## 6. INIT and heap

INIT 801E4C00: lights (8002ACA0, records 801E4C90/4C9C/4CFC), 801E3868 builds 2 x 20 x 20 primitives (0x28 B) in the
stage heap passed in a0 and returns **a0 + 0x7D00**, the same amount as Heat (BAG1)'s runtime-tested INIT (BAG2 80031E38
keeps v0 - a0). Then texture-frame bytes reset and 801E1DBC (reads the object's position list: obj valid at INIT, as
Kelly's INIT wrote node 1 through it).

## 7. Layout of the built package (`report`)

| at | what |
|---|---|
| 801DB1B8 | timeline (28 B), +0x40 chart (871 / 7953 / 292; 9 sections incl. the 36-beat type-0 tail) |
| 801DB2B8 | stub, init wrapper (clears hype / flags / last beat, `j INIT`, a0 untouched) |
| 801DB6B8 | draw wrapper (hype 5000 / 14999, flags 0x01 / 0x40) |
| 801DB8B8 | hype, +1 previous, +4 flags word, +8 last beat |
| 801DB9B8 | 13 texture records + terminator (to 801DBC58) |
| 801DBC58 | private 80036AE8 copy (932 B) |
| 801DC000 | camera block, 801DF550 shared camera.c (3116 B), private end 801E017C |
| 801E17B0 | her body; package end **801E5C8C** (PACKAGE_LIMIT 801E9DA4) |

Host slots: Gas-O's values except slot 12 (Main 80013E18, her per-frame camera call), as every roster stage.
Relink dry run (`relayout.Program` on the Main Executable + her body): no flagged flow (Kelly's body: none either).

## 8. Open / not verified

- Nothing has run: cold-boot Debug Stage Select, campaign rival and VS on stage 21; first frame (Kelly's hang class),
  hype 1/2 and the switch's state machine, Fever/win/lose shots, the intro, a BAG1 side-by-side.
- The CLUT-only TIM (child 12) is loaded by BAG2's stage loader as Hamm's/native ones are (precedent, not watched).
- VRAM: no check against what BAG2 keeps resident beside the stage area on every route (Likely fine: inside Heat (BAG1)'s).
- Scratchpad 1F800000.. is used by her floor-grid routine, as every BAG1 stage port.
- `docs/PORTING_BAG1.md`: add the shared findings (generic research tool, scan through `jalr`, node +0x28 kept) in the
  port recipe; not edited by this fork.
