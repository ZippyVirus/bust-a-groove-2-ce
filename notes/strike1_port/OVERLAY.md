# BAG1 Strike's overlay (JP disc -> BAG2 Strike's overlay ABI)

Sources `decomp/strike1/overlay/strike1_overlay.c`, `strike1_attack.c`; placement and audit `tools/strike1_overlay.py`;
checks `tools/test_strike1_overlay.py` (30 tests). Labels: **Confirmed**, **Likely**, **Unknown**.

## 1. What runs

Six entries at BAG2 Strike's routine addresses (the executable calls them per [side][id], and id 24 copies id 1's
rows): node map +0x1A78, hand handler +0x1EA0, attack +0x2840, HandlerA +0x2868, frame +0x2870, init +0x2958. The
effect code goes over BAG2 Strike's effect code at +0x10. Bases 801CC510 (P1), 801D3B64 (P2). State starts at
+0x3EB0, past the two bytes the executable reads for Capoeira (+0x3EA7/+0x3EA8), inside BAG2 Strike's own bss.

`audit_dead_range()` proves everything being cleared is unreachable once the six entries are replaced, against a
sha256 of the retail bytes, and `install()` refuses otherwise. The 16 bytes before his code (+0x0..+0x10) stay; only
the replaced code read them (+0xAF8, +0xB20). The command lists and their pointer tables stay as they are.

## 2. Behaviour

- Hand codes 1-6 pick a hand and retarget its root-3 track. 1100-1103 hang or drop a gun. **1104 hangs the flask.**
  1110-1113 swap palettes, 1114-1117 spin the guns, 1120/1121 fire one gun without impact. Code 0 resets all.
- Attack (BAG1 clip 63, BAG2 slot 74): five events at frames 26, 31, 36, 41, 46, each firing both guns. A shot is an
  additive tracer shown for three frames. Twenty frames later, sound 0x2608 and three sparks at the opponent.
- The victim's reaction is the executable's in both games: state 202, effect 1 (JP 800512EC[1], USA 80054E78[1];
  retail BAG2 Strike's row is the same).

## 3. JP and USA

Another compile of the same source: same routines, constants, hand codes and data (routine map
`strike1_overlay.BAG1_ROUTINES`, test `test_strike1_overlay`). **The JP difference the user asked for is in the
model, not this code:** node 28, the prop of hand code 1104 (JP untextured, 17 vertices; USA textured, using two
CLUT rows the USA second TIM adds). Clips are byte-identical. Clip 62 (BAG2 slots 72/73) sends 1104 at frame 44 and
1103 at frame 231.

## 4. Runtime evidence

Cold boots, test image, task DuckStation 2353. Sheets: `runtime/attack/s04_sheet.png` (port),
`runtime/bag1_jp/att_sheet.png` (BAG1 USA, frame stepped from its attack routine).

| Check | Result |
|---|---|
| Attack routine entered on his side, clip 74, tracers and sparks drawn | seen, frame by frame |
| Port against BAG1: same pose, fires to the side, same tracers, sparks at the opponent's feet and chest | looked at, same |
| Flask drink before the first beat | seen in the port (`runtime/shots/select1p_campaign_loading.png`) and in BAG1 JP |
| Both costumes (03 shirtless, 04 yellow shirt) | seen in matches |

**Not tested:** his attack against a human player, a dodge or counter, the gun-spin and palette codes one by one, and
which clip slot 72/73 is on every route (the drink was seen in the campaign and BAG1 openings).
