# Shorty (BAG1) / "Shorty (1G)": static research (2026-11-08)

Static research only, done in a cloud session on copies of `extracted/` files (no build, no emulator, no Ghidra).
Every fact below comes from the disc files with the scripts in `research/` (run them from the project root; they need
`capstone`). Confidence: **Confirmed** = read from bytes and cross-checked against a known port's values;
**Likely** = consistent evidence, not proven; **Open** = the local session has to settle it.

## 1. Identity (Confirmed)

- **BAG1 id 5.** The per-id file-name table at USA `800594B8` (14 names per group, `research/bag1_names.py`) lists HEAT,
  STRI, FRIE, HAM_, KERY, **SYOW**, PINK, KITY, HIRO, GAS_, KAPO, ROBO, PET_, SHOP: Kelly 4, Gas-O 9 and Burger Dog
  13 (P_SHOP) agree with the registry. The stage list in the same table (+336 words) gives stage 5 = `ST_SYOW`.
- Overlay entry tables `[5]` (same tables as Kelly's OVERLAY.md; `[4]` reproduces her values exactly):

  | | USA | JP |
  |---|---|---|
  | node map 80057EC4 / 80053BDC | 801DA8FC | 801D5A0C |
  | hand 800593B4 / 8005509C | 801DAA9C | 801D5B8C |
  | attack 80059424 / 8005510C | 801DB00C | 801D61AC |
  | frame 80055924 / 80051700 | 801DCFA8 | 801D850C |
  | init 80057F34 / 80053C4C | 801DD2C0 | 801D8870 |

  Load bases (vote over jal targets): USA P1 801DA778, P2 801DDF94; JP P1 801D5888 (the same as Kelly).

## 2. Files: USA vs JP, costume 1 vs costume 2 (Confirmed, `research/dfs_inv.py`)

| File | Children | USA vs JP | Costume 1 vs 2 |
|---|---|---|---|
| `P_SYOWA1` (PLAYER1E / PLAYER1) | 0 portrait, 1 name, 2 caption (BAG1 2D art: **not used**, s0), 3 DBI overlay, 4-5 model TIMs, 6 SFX SEDT, 7 name SEDT | 1, 2, 3 (overlay) and 5 (second model TIM) differ | `P_SYOWA3`: **both** model TIMs (4, 5) differ |
| `P_SYOWA2` (PLAYER2) | 0 model (49780 B), 1 clips (84, 275544 B), 2 **prop model** (13796 B, header word 0x18) | model differs (JP 49708 B); clips and prop are the same | `P_SYOWA4`: **model geometry differs** (same size); clips and prop are the same |
| `ST_SYOW` (STAGEE / STAGE) | 0 DBI, 1 SEDT, **2..14: thirteen TIMs**, 15 model (30300 B), 16 intro path (1812 B) | only the DBI differs (JP 15243 B); model, TIMs and path are identical | n/a |

Consequences:
- Costume 2 needs its own textures **and** its own model row (as Hamm, unlike Frida/Kelly's texture-only change).
- She has a **prop model** (child 2): the registry `prop` field and `roster.prop_hook` apply (Burger Dog has one).
  BAG2 Shorty (id 5) also has one prop in BAG2's loader list. Count the prop's objects before setting `prop`.
- The USA model, TIMs and overlay are used (user rule: port the character from the US version).

## 3. Songs and chart (Confirmed, `research/charts.py`, `research/xa_channels.py`)

- BAG1 song 5 = `DANCEXA1.XA` **channel 5** on both discs (the file table is at USA 80059BD4; Frida 2, Hamm 3 and
  Kelly 4 are channels 2, 3 and 4 of the same file, and the sector counts below match the ports' recorded counts).

  | | USA | JP |
  |---|---|---|
  | audio sectors (ch 5) | **2907** (155.04 s) | **2834** (151.15 s) |
  | duration entry `ceil(sectors / 18.75)` | 156 | 152 |
  | same recording? | no: 2 of 2834 payloads equal (as Kelly's: different recordings) | |

- **One chart for both** (identical bytes; USA `800513DC[5]` = 800511FC, JP `8004D980[5]` = 8004D7A0): first beat
  **871**, **7953** frames, **292** beats, listed sections (96,0) (16,1) (16,2) (64,0) (16,2) (16,1) (16,2) (16,1) =
  256, implicit type-0 tail of 36 beats. BAG1 type 0 -> BAG2 type 3 (`build_frida_song._pack`, intro beats 0).
- Duration check `cutoff * 60 > first_beat + frames` = 8824: USA 156 * 60 = 9360, JP 152 * 60 = 9120. Both pass.
- These are the **longest port songs so far** (Kelly 2349 sectors). Extended BUST2Exx channels must hold 2907 and 2834
  sectors: about 5,741 sectors of disc growth in total.

## 4. Character overlay (USA P1, `research/usa_syow_p1.lst`)

- DBI body 11660 B, bss 1226 (JP 12840 / 1240; Kelly USA 10472 / 412).
- 15 routines are reachable from the five entries and jal targets: 801DA8FC, 801DAA9C, 801DAED0, 801DB00C, 801DB21C,
  801DB22C, 801DBD88, 801DC0F0, 801DC1F4, 801DC2F8, 801DC408, 801DC4DC, 801DC5E8, 801DCFA8, 801DD2C0.
- **Four `jalr` sites use static tables in her data tail** (all inside the file, so the words stay valid at her load
  address; their targets are extra entries, the Hamm reachability pitfall):

  | jalr | table | index | targets |
  |---|---|---|---|
  | 801DB1E0 | 801DD4E0 | byte +0x25 | 801DBE44, 801DBF7C |
  | 801DB4DC | 801DD4EC | half +0x10 | 801DB614, 801DBA10 |
  | 801DBB5C | 801DD4F4 | byte +0x25 | 801DBE44, 801DBF7C |
  | 801DD268 | 801DD4FC | BAG1 pause byte 800674A4 | 801DB3E4, 801DB16C |

  801DB614, 801DBA10, 801DB3E4 and 801DB16C are reached **only** through these tables.
- **Unlike Kelly, her overlay plays sounds itself**: `Sfx_Play 800350E4` five times (ids 0x1504, 0x1507) and
  `80034F40` twice. Renumber those immediates together with the bank and the clip events.
- Other exe calls: 80019D0C (x2, a stage/light routine; Kelly's unentered code called it too), 80036AE8 (x3, see s6),
  8004A0A8, 8004A5BC, 8004BA1C, 8004C45C, 8004D044, 800500FC.
- Clip events (84 clips, USA == JP): sound ids **0x1500..0x1503, 0x1505, 0x1508** (her bank is 0x15xx; Kelly's was
  0x14xx -> 0x28xx, Burger Dog 0x27xx), one attack event (type 0x10) in **clip 63, value 1**. The script also reports
  small type-2 values (0x0..0x1F) and a type-1 value 1500. Check those against `hamm_assets.events()` before
  renumbering; they may be a different record layout.

## 5. Stage `ST_SYOW` (USA)

- DBI body 14331 B, bss 3297, load 801E17B0, data ends 801E4FAB, bss ends **801E5C8C** (Kelly 801E5870; below
  `PACKAGE_LIMIT` 801E9DA4). DRAW **801E3A58** (80056D7C[5]), INIT **801E4C00** (80058FC4[5]).
- The body starts with a **data table** at 801E17B4 (six code words: 801E2C0C, 801E2D88, 801E2F24, 801E2F78,
  801E2FD0, 801E3034), the `jr v0` switch at 801E2C04 on a byte 0..5. Code therefore starts at 801E17CC. The last
  `jr ra` is 801E4C88; everything after 801E4C90 is data (the `jalr`/odd `jal`s the scanner shows there are data words).
  There is no runtime-built call table (all lui/addiu code addresses were classified, `research/ptrs.py`).
- **Thirteen texture records** (BAG1 80058F94[5] = 800585A4: syowst1, syowst2, syowstb1..3, ame1, candy1, aisu1,
  soft1, kan1, syowclt1, kanran, hata; terminator at record 13). Kelly had four. 14 x 48 = 672 B. **This does not
  fit Kelly's prefix layout** (records at +0x800, billboard copy at 801DBAA8 leaves 240 B), so move the private
  helper copies and the camera block. The stage code also addresses its own records absolutely (800585A4 + 48k);
  remap those addresses to the new records.
- Field accesses through the stage object 800979D4 (`research/fieldflow.py`, the Kelly tool with Shorty's entries):
  - nodes +0x0C -> +0x20: 801E20C0, 801E3124, 801E3170, 801E31C4, 801E31F0, 801E321C, 801E3248;
  - **node offsets at BAG1's 0x100 stride**: node 12 (801E20C8 addiu 0xC00), 5 (801E31CC 0x500), 2 (801E31F8 0x200),
    4 (801E3224 0x400), 3 (801E3250 0x300) -> k * 0xB0. Each then reads the node's **+0x28** (passed to
    8001DED8 and 8004BA5C/8004BF7C). **Open: BAG2's offset for BAG1 node +0x28** (`model_nodes.c`; Kelly mapped node
    +0xDC -> +0x8C, and the 40-byte transform is common);
  - node 0 type +0xF0 -> +0xA0: 801E312C, 801E3178 (writes 1);
  - per-object matrices +0x14 -> +0x28: 801E317C (eight words written);
  - positions +0x18 -> +0x2C: 801E1E54, 801E1E70, 801E1E8C.
  801E3160 loads the object into a1 and 801E3170/317C use it through a1. That is the same object (not argument-borne
  like Kelly's 801E1E78). No `index << 8` node stride was found (801E3098's `sll 8` is arithmetic). INIT receives a0
  and passes it to 801E3868. Check what that argument is in BAG2's call before relying on it.
- Exe calls, byte evidence against BAG2 USA (`research/calls_map.py`, `research/cmp.py`):

  | BAG1 | uses | BAG2 | evidence |
  |---|---|---|---|
  | 8004AFFC, 8004B02C, 8004B08C, 8004FB0C, 8004FB2C, 800500FC | | 80045F4C, 80045F7C, 80045FDC, 8004AE6C, 8004AE8C, 8004B5DC | exact bytes |
  | **8004B4AC** | 1 | **800460DC** | exact bytes; **the funcmap's 8004619C is wrong** |
  | 8004A5BC, 8004BA5C, 8004C45C, 8004D044 | | 8004540C, 8004633C, 8004765C, 800482F4 | masked (one candidate each) |
  | **8004BF7C** | 1 | **80046AEC** | two masked candidates; 80046AEC differs only in branch targets and one global (80046E2C is a different struct layout) |
  | 8002A2B8, 8002ACA0 | 1 each | 80022D48, 80023504 | as Kelly's stage (STAGE.md s4) |
  | **8001DED8** | 5 | none (funcmap 8001EEF8 is the same algorithm with a different register allocation and sin table 80051B74 -> 8004F800) | Open: map with evidence or carry a private copy |
  | **80036AE8** | 1 (+3 in the overlay) | none (funcmap 8002E580 is fuzzy 0.74 with a different argument layout) | Open: like Kelly's 80035F10 billboard, carry a private copy. It calls 8004AFFC, 8004B08C, 8004B47C, 8004FB0C, 8004FA0C |

- BAG1 globals the stage uses that Kelly's stage did not (`research/globals2.py`, a rough lui-pair scan, so expect
  some noise): **80068704** (BAG1 game-flow flags, 8 sites: 801E205C, 801E2124, 801E2C10, 801E2D7C, 801E2F28, ...),
  **800613E8** (2, in DRAW), **80056D48** (16), **80075C7A** (4), **8005FE20** (1), her own texture records 800585A4..
  800587E4, and the 800600xx / 800700xx groups. Each needs an entry in the stage remap, or a reason it is dead.
  Already handled for Kelly: 800674A4 (pause byte), 80068714, 800613B8, 8006141C, 80069168.., 800774DC..EC, 80051B74.

## 6. What this changes in PLAN.md

- BAG1 id 5 (was Unknown). Charts, channels, sector counts and durations above.
- A costume-2 model row is required, and the `prop` field.
- The overlay plays SFX itself and has four static call tables.
- The stage has thirteen texture records, a switch table at its start, two unmatched exe routines (one shared with the
  overlay), an incorrect funcmap entry and new BAG1 globals (80068704 first).
