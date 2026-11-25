# Columbo (BAG1) / "Columbo (1G)" port: plan and decisions (2026-11-25)

User request 2026-11-25: "On candidate, port Columbo from BAG1, to BAG2CE. He is a clone character of Shorty from
BAG1, and his associated stage is Shorty's 1st groove stage. This is the final ported character from that game."

Worktree `C:/workspace/columbo1-port-20261125`, branch `claude/columbo1-port-20261125`, base `candidate-20261110`
2b33eb3 (= origin/candidate-20261110). Recipe: docs/PORTING_BAG1.md s7a, Burger Dog (a character on another port's
stage, notes/bdog_port/) and Shorty (1G) (the same overlay code, notes/shorty1_port/). Isolated BAG2_build
(own `generated`, `tests`; junctions to candidate, ghidra, memorycards, archive, exports).

## Identity (Confirmed from tables, research/bag1_tables.py, research/dis_exe.py)

| | value | source |
|---|---|---|
| BAG1 id | 12 (file stem PET_) | USA name table 800594B8[12] = `P_PET_A1.DFS` |
| BAG2 counterpart | Columbo, BAG2 id 12, select object 12, BaseCharacter[12] = 5 (Shorty's clone) | retail 80052684 |
| roster id / template | **40** / BAG2 Columbo id 12. 39 is left to the unmerged Banbi slot (claude/banbi-slot-20261116, rows 632..638) | s7a |
| select | Columbo's variants 03/04 (already declared, `requires port:Columbo (BAG1)`) | `select_variants.json` object 12 |
| rows | tex1 640, tex2 641, model 642, alt_tex1 643, alt_tex2 644, alt_model 645, fever 646 (no stage row) | 8 per character |
| stage | **shared with Shorty (BAG1)**: stage 21, row 599, tracks 200 (USA, default) / 203 (JP alt) | BAG1 80032264 / 80021358: stage 12 -> 5, the song follows the stage (notes/bdog_port/HANDOFF.md) |
| BAG1 actor scale | 800558FC[12] = **34** (Heat 128): draw_param 85*34/128 = 22 (BAG2 Columbo's own: 26) | USA |
| BAG1 floor offset | bind 800309D0: id 12 -> -64 (`bag1_draw_offset`) | USA |
| BAG1 winner voice | 80054E3C[12] = 0x1C03 -> 0x2E03 | USA |
| BAG1 victim | 80054E78[12] = (202, 1), as Shorty's and BAG2 Columbo's | USA, BAG2 HitReactionClip[12] |
| BAG1 name calls | 80059B78[12] = 0x20C0 / 0x20C1 | USA |
| BAG2 Columbo rows | overlay/tex P1 113 / P2 114 (costume 2: 185 / 186), model 149 (costume 2: 150), Fever CharAnimBlock[12][0] = 18 (FeverClipCount 3), name voice 0x30C0 | retail 80056778 / 80056850 / 80056704 |
| SFX renumber | BAG1 0x1Cxx -> **0x2Exx** (CE Frida owns 0x1Cxx; Robo-Z (1G) 0x2D) | collision rule s7 |

## Files (byte comparison, USA)

- `P_PET_A1`: 8 children: 0-2 BAG1 2D art (never used), 3 DBI overlay (5748 B body), 4/5 model TIMs **byte-identical to
  P_SYOWA1 4/5** (Columbo is textured from Shorty's sheets), 6 SFX SEDT (0x1Cxx), 7 name calls.
- `P_PET_A3` (costume 2): children 4 and 5 differ (costume 2's TIMs).
- `P_PET_A2` = `P_PET_A4`: [model 13796 B = Shorty's child 2 (24 nodes), 84 clips (45 equal to Shorty's)]. No prop.

## Overlay (research/cmp_shorty.py, research/pet_a1.lst)

BAG1 Columbo's overlay is BAG1 Shorty's without her pigtails, her blink A and the Columbo jump: node map 801DA77C =
Shorty's file's Columbo map 801DA9F0 (identical), attack 801DAA1C and the eleven candy helpers byte-identical to hers
(masked), hand 801DA828 = her face place B only (codes 0, 101..103; code 0 writes x +0x31), frame 801DBC04 = one blink
plus the candy waves, init 801DBD64. Landing sound 0x1C06. BAG1 exe id-12 branches: 800309D0 (floor offset -64),
800392A0 (the companion loader's direct node-map call; not reached for a main actor). BAG2 retail id-12 branches:
8002C0B8 (companion pose hook, side + 2 only) and 800308C4 (companion node map): neither applies to a main actor, so
no `template_branches`.

Implementation: Shorty (1G)'s C (`decomp/shorty1/overlay/shorty1_attack.c`) compiled a second time for Columbo with
variant macros (one implementation of the candy attack); Shorty (1G)'s compiled bytes must not change.

## Rival pool (decided by the user, 2026-11-25: "expand the pool")

Nine entries (pool bits 23..31); Columbo (1G) is entry 8 ([12, 40]). See HANDOFF.md.

## Work split

- Overlay (agent): `tools/columbo1_overlay.py`, `decomp/columbo1/overlay/`, `tools/test_columbo1_overlay.py`, `OVERLAY.md`.
- Main session: assets (`tools/columbo1_assets.py`, `columbo1_asset_export.py`, `decomp/columbo1/assets`), registry,
  roster.py shared roster stage, gate tests, build, runtime.
